#include "RivalCombatPolicy.h"
#include "GreyboxRaceMode.h"
#include "DefinedWorldCatalog.h"
#include "RivalRoster.h"
#include "DefinedStartGrid.h"
#include "DefinedSurfaceTuning.h"
#include "VolcanicHeatRules.h"
#include "DefinedRouteRecovery.h"
#include "DefinedTrackTactics.h"
#include "GreyboxSectorProgress.h"
#include "GreyboxHUDLayout.h"
#include "GreyboxHUD.h"
#include "RacerPawn.h"
#include "GreyboxTrack.h"
#include "GreyboxCareerAccess.h"
#include "CareerDefinedTrack.h"
#include "GreyboxHazard.h"
#include "GreyboxProjectile.h"
#include "PrototypeCombatGeometry.h"
#include "GreyboxPickup.h"
#include "PickupContact.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "UObject/Package.h"
#include "CollisionQueryParams.h"
#include "Components/PrimitiveComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "InputCoreTypes.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "Engine/Engine.h"
#include "GameFramework/GameUserSettings.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformMisc.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

AGreyboxRaceMode::AGreyboxRaceMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = ARacerPawn::StaticClass();
    HUDClass = AGreyboxHUD::StaticClass();
}

void AGreyboxRaceMode::BeginPlay()
{
    Super::BeginPlay();
    // Explicit opt-in local twelve-world career, never default development mode.
    bCareerFixture = OptionsString.Contains(TEXT("?CareerPrototype=1"),ESearchCase::CaseSensitive);
    DefinedWorld=RagingRacer::ResolveLaunchWorld(OptionsString,bCareerFixture,GetWorld()->GetOutermost()->GetName());
    bDefinedPrototype=!DefinedWorld.IsEmpty();
#if !UE_BUILD_SHIPPING
    bStartupSmoke=FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke"));
    bFullRaceSmoke=FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke"));
#endif
    if(bStartupSmoke && (bCareerFixture || DefinedWorld!=TEXT("P01")))
    {
        bStartupSmokeDone=true;
        UE_LOG(LogTemp,Error,TEXT("RAGING_RACER_SMOKE_FAILED Invalid launch mode"));
        FPlatformMisc::RequestExit(false);
        return;
    }
    if(bFullRaceSmoke && (bStartupSmoke || bCareerFixture || DefinedWorld.IsEmpty()))
    {
        bFullRaceSmokeDone=true;
        UE_LOG(LogTemp,Error,TEXT("RAGING_RACER_FULL_RACE_FAILED Invalid launch mode"));
        FPlatformMisc::RequestExit(false);
        return;
    }
    bUseDemoMenu=!bCareerFixture && !bStartupSmoke && !bFullRaceSmoke &&
        DefinedWorld==TEXT("P01") &&
        GetWorld()->GetOutermost()->GetName()==TEXT("/Game/Maps/FirstPlayableGenerated") &&
        !FParse::Param(FCommandLine::Get(),TEXT("RRDirectRace"));
    bDemoMenuOpen=bUseDemoMenu;
    if(bDemoMenuOpen)
    {
        LoadDemoSettings();
        DemoMenu.bRaceSetupEnabled=true;
        DemoMenu.bCareerEntryEnabled=true;
        DemoMenu.Open();
        UE_LOG(LogTemp,Display,TEXT("RAGING_RACER_MENU_READY"));
    }
    if (bCareerFixture)
    {
        LoadDemoSettings();
        const FString Directory = FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("CareerPrototype"));
        IFileManager::Get().MakeDirectory(*Directory,true);
        Career = MakeUnique<RagingRacer::FCareerTransactions>(FPaths::Combine(Directory,TEXT("profile.bin")));
        auto Status = Career->Load();
        if (Status == RagingRacer::ESaveStatus::Missing) Status = Career->CreateNew();
        bCareerSaveBlocked = Status != RagingRacer::ESaveStatus::Valid || !Career->IsReady();
        if(!bCareerSaveBlocked)
        {
            SelectedDriver=Career->GetProgress().GetDriverId();
            DriverSelection.Initialize(SelectedDriver);
            bSelectingDriver=true;
        }
    }
}

namespace
{
    FString DemoSettingsPath()
    {
        return FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("FirstPlayableSettings.txt"));
    }
}

void AGreyboxRaceMode::LoadDemoSettings()
{
    FString Data;
    if(!FFileHelper::LoadFileToString(Data,*DemoSettingsPath()))return;
    if(!DemoMenu.DecodeSettings(Data.TrimStartAndEnd()))
    {
        UE_LOG(LogTemp,Warning,TEXT("Invalid demo settings; using safe defaults"));
        return;
    }
    ApplyDemoDisplaySettings();
}

void AGreyboxRaceMode::SaveDemoSettings() const
{
    const FString Path=DemoSettingsPath();
    const FString Temp=Path+TEXT(".tmp");
    if(!FFileHelper::SaveStringToFile(DemoMenu.EncodeSettings(),*Temp,FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM) ||
        !IFileManager::Get().Move(*Path,*Temp,true,true))
        UE_LOG(LogTemp,Warning,TEXT("Unable to save demo settings: %s"),*Path);
}

void AGreyboxRaceMode::ApplyDemoDisplaySettings() const
{
    // Do not resize the editor or alter shared engine settings on disk.
    if(!GetWorld()||GetWorld()->WorldType!=EWorldType::Game||!GEngine)return;
    auto* Settings=GEngine->GetGameUserSettings();
    if(!Settings)return;
    FIntPoint Size=DemoMenu.ResolutionSize(DemoMenu.Resolution);
    const FIntPoint Desktop=Settings->GetDesktopResolution();
    if(Desktop.X>0 && Desktop.Y>0)
    {
        if(DemoMenu.bBorderless)Size=Desktop;
        else Size=FIntPoint(FMath::Min(Size.X,Desktop.X),FMath::Min(Size.Y,Desktop.Y));
    }
    Settings->SetScreenResolution(Size);
    Settings->SetFullscreenMode(DemoMenu.bBorderless?EWindowMode::WindowedFullscreen:EWindowMode::Windowed);
    Settings->ApplyResolutionSettings(false);
}

void AGreyboxRaceMode::ApplyDemoPawnSettings(ARacerPawn* Pawn) const
{
    if(!IsValid(Pawn))return;
    Pawn->SetRaceAudioVolume(DemoMenu.Volume/100.f);
    Pawn->SetRaceAudioMix(DemoMenu.AudioMix);
    Pawn->SetRaceAudioEnabled(DemoMenu.bAudio);
    Pawn->SetPrototypeCamera(DemoMenu.bHeading);
}

void AGreyboxRaceMode::PollDemoMenu(const APlayerController* PC)
{
    if(!PC || !PC->IsLocalController())return;
    using namespace RagingRacer;
    const FString Before=DemoMenu.EncodeSettings();
    const int32 OldResolution=DemoMenu.Resolution;
    const bool OldBorderless=DemoMenu.bBorderless;
    const auto Command=DemoMenu.Update(
        PC->IsInputKeyDown(EKeys::Up)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Up),
        PC->IsInputKeyDown(EKeys::Down)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Down),
        PC->IsInputKeyDown(EKeys::Enter)||PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Bottom),
        PC->IsInputKeyDown(EKeys::Escape)||PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Right)||
        (DemoMenu.bPause && PC->IsInputKeyDown(EKeys::Gamepad_Special_Left)),
        PC->IsInputKeyDown(EKeys::Left)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Left),
        PC->IsInputKeyDown(EKeys::Right)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Right));
    if(Before!=DemoMenu.EncodeSettings())
    {
        SaveDemoSettings();
        if(OldResolution!=DemoMenu.Resolution||OldBorderless!=DemoMenu.bBorderless)ApplyDemoDisplaySettings();
    }
    if(Command==EDemoMenuCommand::Resume)
    {
        bDemoMenuOpen=false;DemoMenu.bPause=false;
        bDemoReturnHeld=PC->IsInputKeyDown(EKeys::Escape)||PC->IsInputKeyDown(EKeys::Gamepad_Special_Left);
        if(IsValid(PlayerRacer.Get()))
        {
            ApplyDemoPawnSettings(PlayerRacer.Get());
            for(const auto& Rival:Rivals)if(IsValid(Rival.Get()))Rival->SetRaceAudioEnabled(DemoMenu.bAudio);
            PlayerRacer->SynchronizeLocalActionButtons();
        }
    }
    else if(Command==EDemoMenuCommand::Restart || Command==EDemoMenuCommand::MainMenu)
    {
        // A live career race may be abandoned only after menu confirmation.
        // Never dispose a pending result or implicitly settle an aborted race.
        if(bCareerFixture && (HasPendingCareerFinish()||bCareerSaveBlocked))return;
        if(bCareerFixture && Director.GetPhase()!=ERacePhase::Running && Director.GetPhase()!=ERacePhase::Countdown)return;
        Director.Abort();
        ResetFixture();
        if(Director.GetPhase()==ERacePhase::Idle)
        {
            DemoMenu.Open();
            if(bCareerFixture)
            {
                bDemoMenuOpen=false;
                if(Command==EDemoMenuCommand::MainMenu)
                {
                    UGameplayStatics::OpenLevel(this,FName(TEXT("/Game/Maps/FirstPlayableGenerated")),true,TEXT(""));
                    return;
                }
                // Restart the same authorized pair; start next tick with a
                // new race ID and empty ledger. No previous rewards survive.
                bDemoReturnHeld=PC->IsInputKeyDown(EKeys::Escape)||PC->IsInputKeyDown(EKeys::Gamepad_Special_Left);
            }
            else bDemoMenuOpen=Command==EDemoMenuCommand::MainMenu;
        }
    }
    else if(Command==EDemoMenuCommand::StartRace)bDemoMenuOpen=false;
    else if(Command==EDemoMenuCommand::StartCareer)
    {
        // Fresh level travel keeps development rewards, actors and selection
        // out of the career transaction. Never reuse the development ledger.
        UGameplayStatics::OpenLevel(this,FName(TEXT("/Game/Maps/FirstPlayableGenerated")),true,TEXT("CareerPrototype=1"));
    }
    else if(Command==EDemoMenuCommand::Quit)
        UKismetSystemLibrary::QuitGame(this,const_cast<APlayerController*>(PC),EQuitPreference::Quit,false);
}

void AGreyboxRaceMode::PollDriverSelection(const APlayerController* PC)
{
    if(!PC || !PC->IsLocalController() || bCareerSaveBlocked || !Career || !Career->IsReady()) return;
    const bool Previous=PC->IsInputKeyDown(EKeys::Left)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Left);
    const bool Next=PC->IsInputKeyDown(EKeys::Right)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Right);
    const bool Confirm=PC->IsInputKeyDown(EKeys::Enter)||PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Bottom);
    if(!DriverSelection.Update(Previous,Next,Confirm)) return;
    const auto Status=Career->SelectDriver(DriverSelection.GetProfile().Id);
    if(Status!=RagingRacer::ESaveStatus::Valid)
    {
        bCareerSaveBlocked=true;
        return;
    }
    SelectedDriver=Career->GetProgress().GetDriverId();
    bSelectingDriver=false;
    GarageConfirmHeld=Confirm;
    const auto Allowed=[this](const FString& W,const FString& V)
    {return RagingRacer::CanEnterGreyboxCareer(Career->GetProgress(),W,V);};
    CareerRaceSetup.EnableOverview();
    bSelectingCareerRace=bReturningFromDriver?
        CareerRaceSetup.Resume(CareerRaceSetup.WorldId(),CareerRaceSetup.VehicleId(),Allowed):
        CareerRaceSetup.Initialize(Allowed);
    bReturningFromDriver=false;
    if(!bSelectingCareerRace)bCareerSaveBlocked=true;
}

void AGreyboxRaceMode::PollCareerRaceSetup(const APlayerController* PC)
{
    using namespace RagingRacer;
    if(!PC || !PC->IsLocalController() || bCareerSaveBlocked || !Career || !Career->IsReady())return;
    const auto Allowed=[this](const FString& W,const FString& V)
    {return CanEnterGreyboxCareer(Career->GetProgress(),W,V);};
    const bool Confirm=PC->IsInputKeyDown(EKeys::Enter)||PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Bottom);
    const auto Command=CareerRaceSetup.Update(
        PC->IsInputKeyDown(EKeys::Up)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Up),
        PC->IsInputKeyDown(EKeys::Down)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Down),
        PC->IsInputKeyDown(EKeys::Left)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Left),
        PC->IsInputKeyDown(EKeys::Right)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Right),
        Confirm,PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Right)||PC->IsInputKeyDown(EKeys::BackSpace),Allowed);
    if(Command==ECareerSetupCommand::Back)
    {
        bSelectingCareerRace=false;
        DriverSelection.Initialize(SelectedDriver);
        bReturningFromDriver=true;
        bSelectingDriver=true;
    }
    else if(Command==ECareerSetupCommand::Overview)
    {
        CareerOverview.Open();
        bCareerOverview=true;
    }
    else if(Command==ECareerSetupCommand::Garage)
    {
        PreRaceGarage.Open(CareerRaceSetup.VehicleIndex());
        GarageFeedback.Reset();
        bPreRaceGarage=true;
    }
    else if(Command==ECareerSetupCommand::Start && Allowed(CareerRaceSetup.WorldId(),CareerRaceSetup.VehicleId()))
    {
        SelectedWorld=CareerRaceSetup.WorldId();
        SelectedVehicle=CareerRaceSetup.VehicleId();
        bSelectingCareerRace=false;
        GarageConfirmHeld=Confirm;
    }
}

void AGreyboxRaceMode::PollCareerOverview(const APlayerController* PC)
{
    if(!PC||!PC->IsLocalController()||!bSelectingCareerRace||!bCareerOverview)return;
    const bool Confirm=PC->IsInputKeyDown(EKeys::Enter)||PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Bottom);
    const bool Back=PC->IsInputKeyDown(EKeys::BackSpace)||PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Right);
    const bool SwitchPage=PC->IsInputKeyDown(EKeys::Left)||PC->IsInputKeyDown(EKeys::Right)||
        PC->IsInputKeyDown(EKeys::Gamepad_DPad_Left)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Right);
    if(CareerOverview.Update(Confirm,Back,SwitchPage))
    {
        bCareerOverview=false;
        CareerRaceSetup.RequireRelease();
    }
}

void AGreyboxRaceMode::PollPreRaceGarage(const APlayerController* PC)
{
    using namespace RagingRacer;
    if(!PC||!PC->IsLocalController()||!bCareerFixture||!bSelectingCareerRace||
        bCareerSaveBlocked||!Career||!Career->IsReady()||Director.GetPhase()!=ERacePhase::Idle)return;
    const auto Command=PreRaceGarage.Update(
        PC->IsInputKeyDown(EKeys::Up)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Up),
        PC->IsInputKeyDown(EKeys::Down)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Down),
        PC->IsInputKeyDown(EKeys::Left)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Left),
        PC->IsInputKeyDown(EKeys::Right)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Right),
        PC->IsInputKeyDown(EKeys::Enter)||PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Bottom),
        PC->IsInputKeyDown(EKeys::BackSpace)||PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Right));
    if(Command==EGarageMenuCommand::None)return;
    if(Command==EGarageMenuCommand::Back)
    {
        bPreRaceGarage=false;
        CareerRaceSetup.RequireRelease();
        return;
    }
    ESaveStatus Status=ESaveStatus::Invalid;
    if(Command==EGarageMenuCommand::BuyVehicle)
    {
        const int64 Price=GarageVehiclePrice();
        if(GarageVehicleOwned()){GarageFeedback=TEXT("Vehicle already owned");return;}
        if(!GarageVehicleUnlocked()){GarageFeedback=TEXT("Home planet locked");return;}
        if(Price<=0||Price>GetCareerBalance()){GarageFeedback=TEXT("Insufficient credits");return;}
        Status=Career->PurchaseVehicle(PreRaceGarage.HomeWorldId(),PreRaceGarage.VehicleId());
    }
    else if(Command==EGarageMenuCommand::BuyUpgrade)
    {
        const auto Category=static_cast<EUpgradeCategory>(PreRaceGarage.GetRow()-1);
        if(!GarageVehicleOwned()){GarageFeedback=TEXT("Purchase the chassis first");return;}
        if(GarageUpgradeLevel(Category)>=MaxUpgradeLevel){GarageFeedback=TEXT("Maximum upgrade level reached");return;}
        const int32 Price=GarageUpgradePrice(Category);
        if(Price<=0||Price>GetCareerBalance()){GarageFeedback=TEXT("Insufficient credits or unavailable");return;}
        Status=Career->PurchaseUpgrade(CareerRaceSetup.WorldId(),PreRaceGarage.VehicleId(),Category);
    }
    if(Status==ESaveStatus::Valid)GarageFeedback=TEXT("Purchase saved");
    else if(Status==ESaveStatus::Invalid)GarageFeedback=TEXT("Purchase rejected");
    else
    {
        bCareerSaveBlocked=true;
        bPreRaceGarage=false;
        GarageFeedback=TEXT("Save failed - reload profile before continuing");
    }
}

bool AGreyboxRaceMode::ReportFixtureStartFailure(const TCHAR* Stage)
{
    if(FixtureStartError!=Stage)
    {
        FixtureStartError=Stage;
        UE_LOG(LogTemp, Error, TEXT("RAGING_RACER_FIXTURE_FAILED Stage=%s World=%s Vehicle=%s"),Stage,*SelectedWorld,*SelectedVehicle);
    }
    return false;
}

bool AGreyboxRaceMode::StartFixture()
{
    auto* PC = GetWorld()->GetFirstPlayerController();
    auto* Pawn = PC ? Cast<ARacerPawn>(PC->GetPawn()) : nullptr;
    if (!PC || bCareerSaveBlocked || bSelectingDriver || bSelectingCareerRace) return false;
    if (!bCareerFixture)
    {
        if(bUseDemoMenu && DemoMenu.bRaceSetupEnabled)
        {
            if(!DemoMenu.IsValidRaceSetup())return ReportFixtureStartFailure(TEXT("Invalid development setup"));
            SelectedWorld=DemoMenu.WorldId();
            SelectedVehicle=DemoMenu.VehicleId();
            SelectedDriver=DemoMenu.DriverId();
            DefinedWorld=SelectedWorld;
            bDefinedPrototype=true;
        }
        else { SelectedVehicle=TEXT("V01"); SelectedWorld=bDefinedPrototype?DefinedWorld:TEXT("P01"); }
    }
    RagingRacer::FTrackDefinition CareerDefinition;
    if (bCareerFixture)
    {
        if(!Career || !Career->IsReady() ||
            !RagingRacer::CanEnterGreyboxCareer(Career->GetProgress(),SelectedWorld,SelectedVehicle))
            return ReportFixtureStartFailure(TEXT("Career access denied"));
        if(!RagingRacer::ResolveCareerDefinedTrack(Career->GetProgress(),SelectedWorld,SelectedVehicle,CareerDefinition))
            return ReportFixtureStartFailure(TEXT("Career defined track geometry"));
        // Freeze the authorized world for this fixture. External development
        // options were ignored during BeginPlay and cannot override this.
        DefinedWorld=SelectedWorld;
        bDefinedPrototype=true;
        SelectedDriver=Career->GetProgress().GetDriverId();
    }
    // Empty development levels may have no PlayerStart. Explicit fallback
    // uses the same grid position as the fixture; no camera spectator required.
    if (!Pawn && !PC->GetPawn())
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        Pawn = GetWorld()->SpawnActor<ARacerPawn>(FVector(1600,0,120),FRotator::ZeroRotator,Params);
        if (IsValid(Pawn)) PC->Possess(Pawn);
    }
    if (!IsValid(Pawn) || PC->GetPawn() != Pawn) return ReportFixtureStartFailure(TEXT("Player pawn possession"));
    // Register the possessed pawn before any fallible setup stage so a
    // partial fixture can end its combat state even before Director.Begin.
    PlayerRacer = Pawn;
    using namespace RagingRacer;
    // Original square test course, clockwise in UE XY coordinates.
    // Gates on straight sections, aligned with the visible track markers.
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(SelectedWorld,Course)) return ReportFixtureStartFailure(TEXT("World catalog"));
    FTrackDefinition Definition=bCareerFixture?MoveTemp(CareerDefinition):Course.MakeTrackDefinition();
    if(!bCareerFixture && bDefinedPrototype && !ResolveDefinedWorld(DefinedWorld,Definition))
        return ReportFixtureStartFailure(TEXT("Defined track geometry"));
    TArray<FRaceGateGeometry> Candidate = Definition.Gates();
    if(Candidate.Num()<2)return ReportFixtureStartFailure(TEXT("Checkpoint generation"));
    if(bDefinedPrototype&&!BuildTrackRoadPlan(Definition,ActiveRoadPlan))return ReportFixtureStartFailure(TEXT("Road plan"));
    ActiveObstacles.Reset();
    if(bDefinedPrototype&&!BuildDefinedTrackObstacles(Definition,ActiveRoadPlan,DefinedWorldZones(DefinedWorld),ActiveObstacles))
        return ReportFixtureStartFailure(TEXT("Obstacle plan"));
    const FVector Origin(2000,0,120);
    TArray<FVector> StartGrid;
    if(bDefinedPrototype && !BuildDefinedStartGrid(Definition,ActiveRoadPlan,StartGrid))
        return ReportFixtureStartFailure(TEXT("Defined grid clearance"));
    const FRotator GridRotation=bDefinedPrototype?Candidate[0].Forward.Rotation():FRotator::ZeroRotator;
    if (IsValid(Track) && BuiltWorld != SelectedWorld)
    {
        Track->SetActorEnableCollision(false);
        Track->Destroy();
        Track = nullptr;
    }
    if (!IsValid(Track))
    {
        Track = GetWorld()->SpawnActor<AGreyboxTrack>(FVector::ZeroVector, FRotator::ZeroRotator);
        if (!IsValid(Track)) return ReportFixtureStartFailure(TEXT("Track actor spawn"));
        if (!(bDefinedPrototype?Track->BuildDefinedRoad(Definition,DefinedWorldZones(DefinedWorld),DefinedWorld):Track->Build(Course)))
        {
            Track->Destroy();
            Track = nullptr;
            return ReportFixtureStartFailure(TEXT("Track mesh construction"));
        }
        BuiltWorld = SelectedWorld;
    }
    const FGuid Id = FGuid::NewGuid();
    const FVector PlayerGridPosition=bDefinedPrototype?StartGrid[0]:Origin-FVector(400,0,0);
    // The generated PlayerStart can already be exactly at the desired grid pose.
    // Validate the actual transform rather than requiring a movement result.
    Pawn->SetActorLocationAndRotation(PlayerGridPosition,GridRotation,false,nullptr,ETeleportType::TeleportPhysics);
    if(!Pawn->GetActorLocation().Equals(PlayerGridPosition,.1) ||
        !Pawn->GetActorRotation().Equals(GridRotation,.1))
        return ReportFixtureStartFailure(TEXT("Player grid placement"));
    Pawn->ResetDrive();
    if (!Pawn->InitializeCombat(SelectedVehicle,100,SelectedWorld)) return ReportFixtureStartFailure(TEXT("Player combat initialization"));
    if ((bCareerFixture || bUseDemoMenu) && !Pawn->SetRaceDriver(SelectedDriver)) return ReportFixtureStartFailure(TEXT("Player driver initialization"));
    Pawn->ApplyPrototypeLivery(0);
    TArray<FRivalRosterEntry> Roster;
    const bool bUseCatalogRoster=(bCareerFixture||bUseDemoMenu)&&!IsTimeTrial();
    if(bUseCatalogRoster && !BuildRivalRoster(SelectedWorld,SelectedVehicle,SelectedDriver,Roster))
        return ReportFixtureStartFailure(TEXT("Rival roster"));
    TArray<FGuid> Grid = {Id};
    const int32 RivalCount=IsTimeTrial()?0:3;
    for (int32 I=0; I<RivalCount; ++I)
    {
        const double Lane = (I-1)*180.0;
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;
        auto* Rival = GetWorld()->SpawnActor<ARacerPawn>(
            bDefinedPrototype?StartGrid[I+1]:Origin+FVector(-800-350*I,Lane,0), GridRotation, Params);
        if (!Rival)
        {
            for (const auto& Existing : Rivals) if (IsValid(Existing.Get())) Existing->Destroy();
            Rivals.Reset(); RivalIds.Reset(); RivalBrains.Reset();
            return ReportFixtureStartFailure(TEXT("Rival spawn"));
        }
        Rival->ResetDrive();
        const TCHAR* VolcanicRivals[] = {TEXT("V02"),TEXT("V03"),TEXT("V04")};
        const TCHAR* AquaticRivals[] = {TEXT("V03"),TEXT("V04"),TEXT("V05")};
        const TCHAR* WindRivals[] = {TEXT("V04"),TEXT("V05"),TEXT("V06")};
        const TCHAR* AcidRivals[] = {TEXT("V05"),TEXT("V06"),TEXT("V07")};
        const TCHAR* GravityRivals[] = {TEXT("V06"),TEXT("V07"),TEXT("V08")};
        const TCHAR* OrganicRivals[] = {TEXT("V07"),TEXT("V08"),TEXT("V09")};
        const TCHAR* CanyonRivals[] = {TEXT("V08"),TEXT("V09"),TEXT("V10")};
        const TCHAR* LunarRivals[] = {TEXT("V09"),TEXT("V10"),TEXT("V11")};
        const TCHAR* UrbanRivals[] = {TEXT("V10"),TEXT("V11"),TEXT("V12")};
        const FString RivalVehicle=bUseCatalogRoster?Roster[I].Vehicle:FString(SelectedWorld == TEXT("P12") ? UrbanRivals[I] : SelectedWorld == TEXT("P11") ? LunarRivals[I] : SelectedWorld == TEXT("P10") ? CanyonRivals[I] : SelectedWorld == TEXT("P09") ? OrganicRivals[I] : SelectedWorld == TEXT("P08") ? GravityRivals[I] : SelectedWorld == TEXT("P07") ? AcidRivals[I] : SelectedWorld == TEXT("P06") ? WindRivals[I] : SelectedWorld == TEXT("P05") ? AquaticRivals[I] : SelectedWorld == TEXT("P04") ? VolcanicRivals[I] : I == 1 ? TEXT("V02") : (I == 2 && SelectedWorld == TEXT("P03") ? TEXT("V03") : TEXT("V01")));
        if (!Rival->InitializeCombat(RivalVehicle,100,SelectedWorld))
        {
            Rival->Destroy();
            for (const auto& Existing : Rivals) if (IsValid(Existing.Get())) Existing->Destroy();
            Rivals.Reset(); RivalIds.Reset(); RivalBrains.Reset();
            return ReportFixtureStartFailure(TEXT("Rival combat initialization"));
        }
        // Keep direct/smoke fixture assignments stable; career and setup
        // share the independently validated catalog roster.
        const int32 WorldSlot=CanonicalCareerIndex(SelectedWorld,TEXT('P'));
        const FString RivalDriver=bUseCatalogRoster?Roster[I].Driver:
            FString::Printf(TEXT("D%02d"),(WorldSlot+I+1)%12+1);
        if (!Rival->SetRaceDriver(RivalDriver))
        {
            Rival->Destroy();
            for (const auto& Existing:Rivals) if (IsValid(Existing.Get())) Existing->Destroy();
            Rivals.Reset(); RivalIds.Reset(); RivalBrains.Reset();
            return ReportFixtureStartFailure(TEXT("Rival driver initialization"));
        }
        Rival->ApplyPrototypeLivery(I+1);
        Rivals.Add(Rival);
        RivalIds.Add(FGuid::NewGuid());
        Grid.Add(RivalIds.Last());
        RivalBrains.AddDefaulted();
        RivalBrains.Last().Initialize(Lane,0.62+0.07*I,Course,ResolveDriverTactics(Rival->GetDriverId()));
    }
    if (!Director.Begin(Grid, Id, Candidate.Num(), 3, 3.0))
    {
        for (const auto& Existing : Rivals) if (IsValid(Existing.Get())) Existing->Destroy();
        Rivals.Reset(); RivalIds.Reset(); RivalBrains.Reset();
        return ReportFixtureStartFailure(TEXT("Race director initialization"));
    }
    if(IsValid(Track.Get()))Track->UpdateStartZoneLighting(Director);
    ActiveWorld = SelectedWorld;
    ActiveCourse=Course;
    if(bFullRaceSmoke){SmokePlayerBrain.Initialize(0,.70,Course);SmokePlayerPickup.Reset();}
    ActiveTrackDefinition=Definition;
    ActiveZones=bDefinedPrototype?DefinedWorldZones(DefinedWorld):TArray<FDefinedEnvironmentZone>{};
    if(bDefinedPrototype && (ActiveWorld==TEXT("P05") || ActiveWorld==TEXT("P06") || ActiveWorld==TEXT("P07") || ActiveWorld==TEXT("P08") || ActiveWorld==TEXT("P09") || ActiveWorld==TEXT("P10") || ActiveWorld==TEXT("P11") || ActiveWorld==TEXT("P12")))
    {
        Pawn->ConfigureDefinedEnvironment(ActiveTrackDefinition,ActiveRoadPlan,ActiveZones);
        for(const auto& Rival:Rivals)
            if(IsValid(Rival.Get()))Rival->ConfigureDefinedEnvironment(ActiveTrackDefinition,ActiveRoadPlan,ActiveZones);
    }
    RivalPickupTargets.SetNum(Rivals.Num());
    if(bUseDemoMenu||bCareerFixture)ApplyDemoPawnSettings(Pawn);
    Pawn->SynchronizeLocalActionButtons();
    PlayerId = Id;
    if(IsValid(Track.Get()))Track->UpdateCheckpointHighlight(Director,PlayerId);
    Gates = MoveTemp(Candidate);
    RaceId = FGuid::NewGuid();
    TrackRecordsAtStart={};
    SplitLayoutRevision=ActiveTrackDefinition.SplitLayoutRevision();
    bool bRewardReady = false;
    if (bCareerFixture)
    {
        QualifiedBeforeRace=GetQualifiedWorldCount();
        bRewardReady = Career && Career->IsReady() &&
            CareerSession.Begin(Career->GetProgress(),ActiveWorld,SelectedVehicle,PlayerId);
        if (bRewardReady)
        {
            RaceId = CareerSession.GetRaceId();
            TrackRecordsAtStart=Career->GetProgress().GetTrackRecords(ActiveWorld);
            Pawn->SetRaceUpgrades(CareerSession.GetUpgrades());
        }
    }
    else bRewardReady = Ledger.Begin(RaceId,PlayerId,ERaceMode::Development);
    if (!bRewardReady)
    {
        Director.Abort();
        CloseFixture();
        return ReportFixtureStartFailure(TEXT("Reward ledger initialization"));
    }
    if (!IsTimeTrial() && !SpawnPickups())
    {
        Director.Abort();
        CloseFixture();
        return ReportFixtureStartFailure(TEXT("Pickup generation"));
    }
    if(IsTimeTrial())
        TrialGhost.Begin({DemoMenu.WorldIndex,DemoMenu.VehicleIndex,DemoMenu.DriverIndex,SplitLayoutRevision});
    for (const auto& Rival : Rivals)
        Rival->OnConfirmedKill.AddUObject(this,&AGreyboxRaceMode::HandleConfirmedKill);
    if(bStartupSmoke)
    {
        SmokeGridPositions.Reset();
        for(const auto& Rival:Rivals) SmokeGridPositions.Add(Rival->GetActorLocation());
        if(Rivals.Num()!=3 || Gates.Num()!=5 || RacePickups.Num()!=12)
            return ReportFixtureStartFailure(TEXT("Smoke fixture cardinality"));
    }
    LastAudibleCountdown=INDEX_NONE;
    RaceAnnouncements.Reset();
    PlayerHazardWarning={};
    IncomingVolley.Reset();
    PickupNotice.Reset();
    RewardNotice.Reset();
    FixtureStartError.Reset();
    UE_LOG(LogTemp, Display, TEXT("RAGING_RACER_FIXTURE_READY World=%s Defined=%d Racers=%d Gates=%d"),*ActiveWorld,bDefinedPrototype?1:0,Grid.Num(),Gates.Num());
    return true;
}

bool AGreyboxRaceMode::CheckStartupSmoke()
{
    using namespace RagingRacer;
    if(!bStartupSmoke)return false;
    if(bStartupSmokeDone)return true;
    const auto Fail=[this](const TCHAR* Reason)
    {
        bStartupSmokeDone=true;
        UE_LOG(LogTemp,Error,TEXT("RAGING_RACER_SMOKE_FAILED %s"),Reason);
        FPlatformMisc::RequestExit(false);
        return true;
    };
    if(!FixtureStartError.IsEmpty())return Fail(*FixtureStartError);
    if(Director.GetPhase()==ERacePhase::Aborted)return Fail(TEXT("Race aborted"));
    if(Director.GetPhase()==ERacePhase::Finished)return Fail(TEXT("Unexpected race finish"));
    if(Director.GetPhase()!=ERacePhase::Running)return false;
    const double Elapsed=Director.GetElapsed();
    if(Elapsed<2.0)return false;
    if(!IsValid(PlayerRacer.Get()) || Rivals.Num()!=3 || SmokeGridPositions.Num()!=3)
        return Fail(TEXT("Missing participants"));
    const auto* PlayerProgress=Director.Find(PlayerId);
    if(!PlayerProgress || RivalIds.Num()!=3)return Fail(TEXT("Missing race progress"));
    if(SmokeCompletedCycles>0 && (RaceId==SmokePreviousRaceId || PlayerId==SmokePreviousPlayerId))
        return Fail(TEXT("Restart reused race or player identity"));
    if(!PlayerRacer->GetActorEnableCollision())
        return Fail(TEXT("Player collision not restored"));
    for(const auto& Rival:Rivals)
        if(!IsValid(Rival.Get()) || !Rival->GetActorEnableCollision())
            return Fail(TEXT("Rival collision not enabled"));
    int32 Moved=0,Advanced=0;
    for(int32 I=0;I<Rivals.Num();++I)
    {
        if(!IsValid(Rivals[I].Get()))return Fail(TEXT("Missing rival"));
        const auto* RivalProgress=Director.Find(RivalIds[I]);
        if(!RivalProgress)return Fail(TEXT("Missing rival progress"));
        if(FVector::DistSquared2D(Rivals[I]->GetActorLocation(),SmokeGridPositions[I])>10000.0)++Moved;
        if(RivalProgress->Checkpoints.GetProgress()>0)++Advanced;
    }
    const bool bPlayerCrossed=PlayerProgress->Checkpoints.GetProgress()>0;
    const bool bPlayerBraked=PlayerRacer->GetVelocity().Size2D()<100.0;
    if(!bPlayerCrossed || !bPlayerBraked || Moved==0 || Advanced==0)
    {
        if(Elapsed<12.0)return false;
        UE_LOG(LogTemp,Error,TEXT("Smoke details PlayerCrossed=%d PlayerSpeed=%.2f MovedRivals=%d AdvancedRivals=%d"),
            bPlayerCrossed?1:0,PlayerRacer->GetVelocity().Size2D(),Moved,Advanced);
        return Fail(TEXT("Drive and checkpoint requirements not met"));
    }
    // The live driving requirements above are complete. Isolate the
    // controlled action/contact checks from the incidental traffic poses.
    // These teleports occur only in the non-shipping startup smoke mode;
    // no motion/gate event or career reward is generated for relocation.
    auto* Pawn=PlayerRacer.Get();
    if(!Pawn->IsDriveEligible())return Fail(TEXT("Player not eligible for action checks"));
    const auto Place=[&](ARacerPawn* Racer,const FVector& Position)
    {
        if(!IsValid(Racer)||!Racer->IsDriveEligible()||!IsInsideRoad(ActiveRoadPlan,Position,200))return false;
        Racer->SetActorLocationAndRotation(Position,FRotator::ZeroRotator,false,nullptr,ETeleportType::TeleportPhysics);
        Racer->ResetDrive();
        return Racer->GetActorLocation().Equals(Position,.01) && Racer->GetActorRotation().Equals(FRotator::ZeroRotator,.01);
    };
    if(!Place(Pawn,FVector(4000,0,120)))return Fail(TEXT("Controlled action player placement"));
    for(int32 I=0;I<Rivals.Num();++I)
        if(Rivals[I]->IsDriveEligible() && !Place(Rivals[I].Get(),FVector(6000+600*I,0,120)))
            return Fail(TEXT("Controlled action rival placement"));
    // The player now starts stationary on a clear straight; the following
    // short pickup sweep still uses the real collision and contact consumers.
    const EActionSlot Slots[]={EActionSlot::Forward,EActionSlot::Rear,EActionSlot::Special,EActionSlot::Defense};
    const auto BeforeTuning=Pawn->GetEffectiveDriveTuning();
    for(const auto Slot:Slots)
    {
        const int32 Before=Pawn->GetActionCharges(Slot);
        UE_LOG(LogTemp,Display,TEXT("Smoke action slot=%d charges=%d capacity=%d cooldown=%.3f"),
            static_cast<int32>(Slot),Before,Pawn->GetActionCapacity(Slot),Pawn->GetActionCooldown(Slot));
        if(Before!=Pawn->GetActionCapacity(Slot)||Pawn->GetActionCooldown(Slot)>0)
            return Fail(TEXT("Unexpected initial action resources"));
        const auto Activate=[&]()
        {
            if(Slot==EActionSlot::Forward)return Pawn->RequestForwardWeapon();
            if(Slot==EActionSlot::Rear)return Pawn->RequestRearWeapon();
            return Pawn->RequestSelfAction(Slot);
        };
        if(!Activate()||Pawn->GetActionCharges(Slot)!=Before-1||Pawn->GetActionCooldown(Slot)<=0)
            return Fail(TEXT("Action activation or resource consumption"));
        if(Activate()||Pawn->GetActionCharges(Slot)!=Before-1)
            return Fail(TEXT("Action cooldown did not reject immediate repeat"));
    }
    const auto BoostTuning=Pawn->GetEffectiveDriveTuning();
    if(!FMath::IsNearlyEqual(BoostTuning.Acceleration,BeforeTuning.Acceleration*1.5,.01)||
       !FMath::IsNearlyEqual(BoostTuning.MaxSpeed,BeforeTuning.MaxSpeed*1.2,.01))
        return Fail(TEXT("Dune-Viper boost did not affect drive tuning"));
    // Isolate a controlled contact fixture after validating the regular
    // twelve-pickup layout at startup. Use real collision-resolved pawn
    // motion and the normal chronological pickup dispatcher.
    for(const auto& Entry:RacePickups)if(IsValid(Entry.Get()))Entry->Destroy();
    RacePickups.Reset();
    const double HealthCapacity=Pawn->GetMaxRaceHealth();
    const double HealthBefore=Pawn->GetRaceHealth();
    if(HealthBefore>HealthCapacity-20)
    {
        if(Pawn->ReceiveRaceDamage({20.0,EDamageKind::Projectile,EHitDirection::Front},nullptr)!=EHealthChange::Damaged)
            return Fail(TEXT("Repair test damage setup"));
    }
    const double DamagedHealth=Pawn->GetRaceHealth();
    if(DamagedHealth<=0||DamagedHealth>=HealthCapacity)
        return Fail(TEXT("Repair test health setup"));
    const auto CreditsAtContact=Ledger.GetCredits();
    const auto ValuesAtContact=Ledger.GetValuePickupCount();
    FRacerMotion ContactMotion;
    ContactMotion.Racer=PlayerId;
    ContactMotion.bContinuous=ContactMotion.bEligible=true;
    FArcadeDriveInput ContactInput;
    ContactInput.Throttle=.6;
    constexpr double ContactStep=.05;
    if(!Pawn->StepDrive(ContactInput,ContactStep,ContactMotion.Previous,ContactMotion.Current,ContactMotion.MotionFraction))
        return Fail(TEXT("Pickup contact drive step"));
    const FVector Delta=ContactMotion.Current-ContactMotion.Previous;
    const double Distance=Delta.Size();
    if(Distance<.01 || ContactMotion.MotionFraction<=0)
        return Fail(TEXT("Pickup contact motion blocked"));
    // Place actors at the entry boundary of the observed sweep, before
    // settling its events. The start must be outside and the end inside.
    const FVector ContactCenter=ContactMotion.Current+Delta/Distance*(170.0-FMath::Min(Distance*.5,1.0));
    double ContactAlpha=0;
    if(!FindPickupContact(ContactMotion,ContactCenter,170,ContactAlpha)||ContactAlpha<=0)
        return Fail(TEXT("Pickup sweep did not enter sphere"));
    const auto SpawnContactPickup=[&](EPickupKind Kind,const FVector& Position)->AGreyboxPickup*
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        auto* Pickup=GetWorld()->SpawnActor<AGreyboxPickup>(Position,FRotator::ZeroRotator,Params);
        if(!IsValid(Pickup))return nullptr;
        Pickup->Initialize(Kind);
        RacePickups.Add(Pickup);
        return Pickup;
    };
    TArray<TWeakObjectPtr<AGreyboxPickup>> ContactItems;
    for(const auto Kind:{EPickupKind::Repair,EPickupKind::Recharge,EPickupKind::Value})
    {
        auto* Item=SpawnContactPickup(Kind,ContactCenter);
        if(!Item)return Fail(TEXT("Contact pickup spawn"));
        ContactItems.Add(Item);
    }
    const TArray<FRacerMotion> ContactMotions={ContactMotion};
    if(!AdvanceWithPickups(ContactMotions,ContactStep))
        return Fail(TEXT("Pickup contact dispatch"));
    for(const auto& Item:ContactItems)
        if(IsValid(Item.Get())&&Item->IsAvailable())return Fail(TEXT("Contact pickup not consumed"));
    const double ExpectedHealth=FMath::Min(HealthCapacity,DamagedHealth+35.0);
    if(!FMath::IsNearlyEqual(Pawn->GetRaceHealth(),ExpectedHealth,.01)||
       Pawn->GetActionCharges(EActionSlot::Forward)!=Pawn->GetActionCapacity(EActionSlot::Forward)||
       Pawn->GetActionCharges(EActionSlot::Rear)!=Pawn->GetActionCapacity(EActionSlot::Rear)||
       Pawn->GetActionCharges(EActionSlot::Special)!=Pawn->GetActionCapacity(EActionSlot::Special)-1||
       Pawn->GetActionCharges(EActionSlot::Defense)!=Pawn->GetActionCapacity(EActionSlot::Defense)-1||
       Ledger.GetCredits()!=CreditsAtContact+15||Ledger.GetValuePickupCount()!=ValuesAtContact+1)
        return Fail(TEXT("Pickup contact health, resources or credits"));
    FRacerMotion Stationary=ContactMotion;
    Stationary.Previous=Stationary.Current;
    Stationary.MotionFraction=1;
    auto* FullAmmo=SpawnContactPickup(EPickupKind::Recharge,Stationary.Current);
    if(!FullAmmo)return Fail(TEXT("Full ammo pickup spawn"));
    // A second pass over the consumed value must not credit it again.
    if(!AdvanceWithPickups(TArray<FRacerMotion>{Stationary},ContactStep)||
       !IsValid(FullAmmo)||!FullAmmo->IsAvailable()||Ledger.GetCredits()!=CreditsAtContact+15)
        return Fail(TEXT("Full ammo pickup or duplicate credit"));
    Pawn->DiscardPendingCollisionDamage();
    UE_LOG(LogTemp,Display,TEXT("RAGING_RACER_SMOKE_PICKUPS_READY Types=3 Credits=15 FullAmmoRejected=1"));
    ++SmokeCompletedCycles;
    if(SmokeCompletedCycles==1)
    {
        SmokePreviousRaceId=RaceId;
        SmokePreviousPlayerId=PlayerId;
        // Test the same retirement consumer used by the finished-rival path.
        auto* Retired=Rivals[0].Get();
        // Inject a controlled hit through the real actor damage consumer.
        // Advance only this pawn's active combat clock to isolate the
        // respawn boundary from frame timing and unrelated collisions.
        const auto* Hull=Cast<UPrimitiveComponent>(Retired->GetRootComponent());
        if(!Hull || !Retired->IsDriveEligible())return Fail(TEXT("Respawn test target unavailable"));
        const auto Pose=Retired->GetActorTransform();
        const auto ProgressBefore=Director.Find(RivalIds[0])->Checkpoints.GetProgress();
        const auto CreditsBefore=Ledger.GetCredits();
        const auto KillsBefore=Ledger.GetConfirmedDestructions();
        const RagingRacer::FDamageEvent Hit{10000.0,EDamageKind::Projectile,EHitDirection::Front};
        if(Retired->ReceiveRaceDamage(Hit,Pawn)!=EHealthChange::Destroyed ||
           Retired->IsDriveEligible() || Retired->IsRaceBodyVisible() ||
           Hull->GetCollisionEnabled()!=ECollisionEnabled::NoCollision ||
           Retired->GetRaceHealth()!=0 ||
           Ledger.GetCredits()!=CreditsBefore+20 ||
           Ledger.GetConfirmedDestructions()!=KillsBefore+1)
            return Fail(TEXT("Destruction state or confirmed reward"));
        if(Retired->ReceiveRaceDamage(Hit,Pawn)!=EHealthChange::Ignored ||
           Ledger.GetCredits()!=CreditsBefore+20 || Retired->ApplyRepairPickup() ||
           Retired->RequestForwardWeapon())
            return Fail(TEXT("Destroyed vehicle accepted action or duplicate reward"));
        constexpr double CombatStep=1.0/120.0;
        for(int32 I=0;I<119;++I)Retired->AdvanceCombat(CombatStep);
        if(Retired->IsDriveEligible() || Retired->GetRaceHealth()!=0)
            return Fail(TEXT("Respawn occurred before one second"));
        Retired->AdvanceCombat(CombatStep);
        if(!Retired->IsDriveEligible() || !Retired->IsRaceBodyVisible() ||
           Hull->GetCollisionEnabled()!=ECollisionEnabled::QueryAndPhysics ||
           !Retired->GetActorTransform().Equals(Pose,.01) ||
           !FMath::IsNearlyEqual(Retired->GetRaceHealth(),Retired->GetMaxRaceHealth(),.01) ||
           Director.Find(RivalIds[0])->Checkpoints.GetProgress()!=ProgressBefore ||
           Ledger.GetCredits()!=CreditsBefore+20)
            return Fail(TEXT("Respawn transform, health, progress or collision"));
        UE_LOG(LogTemp,Display,TEXT("RAGING_RACER_SMOKE_RESPAWN_READY Steps=120 Seconds=1.000 Credits=20"));
        // Controlled P01 weapon-contact fixture, after race-progress checks.
        // Reuse the production request/spawn/sweep consumers, not direct damage.
        for(int32 I=1;I<Rivals.Num();++I)Rivals[I]->EndCombat();
        for(TActorIterator<AGreyboxProjectile> It(GetWorld());It;++It)
            if(IsValid(*It))It->Destroy();
        for(TActorIterator<AGreyboxHazard> It(GetWorld());It;++It)
            if(IsValid(*It))It->Destroy();
        const FVector ShooterPosition(4000,0,120), FrontPosition(4800,0,120), RearPosition(3760,0,120);
        if(!Place(Pawn,ShooterPosition)||!Place(Retired,FrontPosition))
            return Fail(TEXT("Weapon contact fixture placement"));
        // Clear only the player's previously used action cooldowns/effects.
        const double Wait=FMath::Max(Pawn->GetActionCooldown(EActionSlot::Forward),Pawn->GetActionCooldown(EActionSlot::Rear));
        for(int32 I=0;I<FMath::CeilToInt(Wait/CombatStep)+1;++I)Pawn->AdvanceCombat(CombatStep);
        const double ShooterHealth=Pawn->GetRaceHealth();
        const double FrontHealth=Retired->GetRaceHealth();
        if(!Pawn->RequestForwardWeapon())return Fail(TEXT("Contact rocket activation"));
        AGreyboxProjectile* Rocket=nullptr;
        for(TActorIterator<AGreyboxProjectile> It(GetWorld());It;++It)
        {
            if(!IsValid(*It)||It->IsActorBeingDestroyed())continue;
            if(Rocket)return Fail(TEXT("Unexpected additional rocket"));
            Rocket=*It;
        }
        if(!Rocket)return Fail(TEXT("Contact rocket actor missing"));
        FIncomingProjectile SmokeShot;
        if(Rocket->ConsiderThreatTo(Pawn,SmokeShot)||!Rocket->ConsiderThreatTo(Retired,SmokeShot)||
            !SmokeShot.IsVisible()||SmokeShot.Direction!=EHitDirection::Rear)
            return Fail(TEXT("Rocket forecast, owner exclusion or approach direction"));
        for(int32 I=0;I<120 && IsValid(Rocket)&&!Rocket->IsActorBeingDestroyed();++I)Rocket->Step(CombatStep);
        if((IsValid(Rocket)&&!Rocket->IsActorBeingDestroyed()) ||
           !FMath::IsNearlyEqual(Retired->GetRaceHealth(),FrontHealth-MicroProjectileDamage*Pawn->GetOffenseMultiplier(),.01) ||
           !FMath::IsNearlyEqual(Pawn->GetRaceHealth(),ShooterHealth,.01))
            return Fail(TEXT("Rocket sweep contact or damage"));
        if(!Place(Retired,RearPosition))return Fail(TEXT("Rear contact fixture placement"));
        const double RearHealth=Retired->GetRaceHealth();
        if(!Pawn->RequestRearWeapon())return Fail(TEXT("Contact caltrop activation"));
        AGreyboxHazard* Hazard=nullptr;
        for(TActorIterator<AGreyboxHazard> It(GetWorld());It;++It)
        {
            if(!IsValid(*It)||It->IsActorBeingDestroyed())continue;
            if(Hazard)return Fail(TEXT("Unexpected additional hazard"));
            Hazard=*It;
        }
        if(!Hazard)return Fail(TEXT("Contact caltrop actor missing"));
        // Observe an unarmed trap from the stationary target, without spending
        // a defense or advancing its clock. This is separate from HUD sampling.
        FPlayerHazardWarning SmokeWarning;
        Hazard->ConsiderPlayerWarning(Pawn,SmokeWarning);
        if(SmokeWarning.IsVisible())return Fail(TEXT("Own caltrop warning"));
        Hazard->ConsiderPlayerWarning(Retired,SmokeWarning);
        if(!SmokeWarning.IsUrgent()||!FMath::IsNearlyEqual(SmokeWarning.ContactSeconds,HazardArmSeconds,.001)||
            !SmokeWarning.Position.Equals(Hazard->GetActorLocation(),.01))
            return Fail(TEXT("Incoming caltrop warning or arm delay"));
        const TArray<ARacerPawn*> Targets={Pawn,Retired};
        for(int32 I=0;I<29;++I)Hazard->Step(CombatStep,Targets);
        if(!IsValid(Hazard)||Hazard->IsActorBeingDestroyed() ||
           !FMath::IsNearlyEqual(Retired->GetRaceHealth(),RearHealth,.01))
            return Fail(TEXT("Caltrop triggered before arming"));
        for(int32 I=0;I<2 && IsValid(Hazard)&&!Hazard->IsActorBeingDestroyed();++I)Hazard->Step(CombatStep,Targets);
        if((IsValid(Hazard)&&!Hazard->IsActorBeingDestroyed()) ||
           !FMath::IsNearlyEqual(Retired->GetRaceHealth(),RearHealth-CaltropDamage*Pawn->GetOffenseMultiplier(),.01) ||
           !FMath::IsNearlyEqual(Pawn->GetRaceHealth(),ShooterHealth,.01) ||
           Ledger.GetCredits()!=CreditsBefore+20)
            return Fail(TEXT("Caltrop contact or unexpected reward"));
        UE_LOG(LogTemp,Display,TEXT("RAGING_RACER_SMOKE_WEAPON_CONTACTS_READY Rocket=1 Caltrop=1 OwnerSafe=1"));
        Retired->EndCombat();
        if(Retired->IsDriveEligible() || Retired->GetActorEnableCollision() || Retired->IsRaceBodyVisible())
            return Fail(TEXT("Retired rival still active in traffic"));
        Director.Abort();
        ResetFixture();
        if(Director.GetPhase()!=ERacePhase::Idle || !Rivals.IsEmpty() || !RivalIds.IsEmpty() ||
           !RivalBrains.IsEmpty() || !RacePickups.IsEmpty() || !RivalPickupTargets.IsEmpty() ||
           RaceId.IsValid() || PlayerId.IsValid())
            return Fail(TEXT("Restart cleanup incomplete"));
        for(TActorIterator<AGreyboxProjectile> It(GetWorld());It;++It)
            if(IsValid(*It) && !It->IsActorBeingDestroyed())return Fail(TEXT("Projectile survived restart"));
        for(TActorIterator<AGreyboxHazard> It(GetWorld());It;++It)
            if(IsValid(*It) && !It->IsActorBeingDestroyed())return Fail(TEXT("Hazard survived restart"));
        UE_LOG(LogTemp,Display,TEXT("RAGING_RACER_SMOKE_RESTART_READY"));
        // Next tick builds another fixture through the normal idle path.
        return true;
    }
    bStartupSmokeDone=true;
    UE_LOG(LogTemp,Display,TEXT("RAGING_RACER_SMOKE_PASS Racers=4 Gates=5 PlayerCrossed=1 PlayerBraked=1 MovedRivals=%d AdvancedRivals=%d Elapsed=%.2f Actions=4 Cooldown=1 Boost=1 Recharge=1 Cycles=2 Restart=1 Retire=1 Respawn=1 Pickups=3 WeaponContacts=2"),Moved,Advanced,Elapsed);
    FPlatformMisc::RequestExit(false);
    return true;
}

const ARacerPawn* AGreyboxRaceMode::GetRivalAt(int32 Index) const
{
    return Rivals.IsValidIndex(Index)?Rivals[Index].Get():nullptr;
}

const AGreyboxPickup* AGreyboxRaceMode::GetPickupAt(int32 Index) const
{
    return RacePickups.IsValidIndex(Index)?RacePickups[Index].Get():nullptr;
}

RagingRacer::FArcadeDriveInput AGreyboxRaceMode::BuildAICommand(ARacerPawn* Rival,const FGuid& RacerId,
    const RagingRacer::FRacerProgress* Progress,RagingRacer::FGreyboxRivalBrain& Brain,
    TWeakObjectPtr<AGreyboxPickup>& CachedPickup,double RunningTime,
    const TArray<TWeakObjectPtr<AGreyboxHazard>>& StepHazards)
{
    using namespace RagingRacer;
    // Sphere probes match the approximate pawn hull, ignore self and
    // nonblocking checkpoint markers, and see walls plus other racers.
    FCollisionQueryParams Query(SCENE_QUERY_STAT(RivalObstacle), false, Rival);
    FCollisionObjectQueryParams Objects;
    Objects.AddObjectTypesToQuery(ECC_WorldStatic);
    Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
    Objects.AddObjectTypesToQuery(ECC_Pawn);
    const FVector Start = Rival->GetActorLocation();
    if(bDefinedPrototype)
    {
        FVector Aim=Start;
        bool Recovering=true;
        if(!ResolveDefinedRoute(ActiveTrackDefinition,ActiveRoadPlan,Progress->Checkpoints.GetNextGate(),
            Progress->Checkpoints.GetProgress(),Start,Rival->GetVelocity().Size2D(),Brain.IsRouteRecovering(),Aim,Recovering,ActiveObstacles))
        {
            Aim=Start;
            Brain.NotifyMissingRoute(Rival->GetVelocity().Size2D());
        }
        Brain.SetDefinedRouteTarget(Aim,Recovering);
    }
    else Brain.SynchronizeRoute(Progress->Checkpoints.GetNextGate(),Start,Rival->GetVelocity().Size2D());
    FVector DefinedForward=FVector::ZeroVector;
    double DefinedRemaining=0;
    const bool bDefinedTactics=bDefinedPrototype&&!Brain.IsRouteRecovering()&&
        FVector::DistSquared2D(Start,Brain.GetRouteCorner())>1&&
        DefinedStraightHorizon(ActiveTrackDefinition,Progress->Checkpoints.GetNextGate(),
            Progress->Checkpoints.GetProgress(),Start,DefinedForward,DefinedRemaining);
    const bool bRecoveringRoute=Brain.IsRouteRecovering()||(bDefinedPrototype&&!bDefinedTactics);
    const auto Probe = [&](double Angle)
    {
        const FVector Direction = FRotator(0,Rival->GetActorRotation().Yaw+Angle,0).Vector();
        FHitResult Hit;
        constexpr double Range = 3000;
        return GetWorld()->SweepSingleByObjectType(Hit,Start,Start+Direction*Range,
            FQuat::Identity,Objects,FCollisionShape::MakeSphere(100),Query)
            ? FMath::Clamp(double(Hit.Distance),0.0,Range) : Range;
    };
    const double ForwardClearance = Probe(0);
    const double LeftClearance=Probe(-35),RightClearance=Probe(35);
    FVector PickupTarget;
    double BestPickupScore=0;
    bool bRepairSelected=false;
    const double HealthFraction=Rival->GetMaxRaceHealth()>0?Rival->GetRaceHealth()/Rival->GetMaxRaceHealth():0;
    const auto Strategy=ResolveRaceStrategy(Director.GetRank(RacerId),GetParticipantCount(),
        Progress->Checkpoints.GetCompletedLaps(),3,HealthFraction);
    const auto AmmoFraction=[&](EActionSlot Slot)
    {
        const int32 Capacity=Rival->GetActionCapacity(Slot);
        return Capacity>0?FMath::Clamp(double(Rival->GetActionCharges(Slot))/Capacity,0.,1.):1.;
    };
    const double FrontAmmo=AmmoFraction(EActionSlot::Forward),RearAmmo=AmmoFraction(EActionSlot::Rear);
    const auto Preferences=AdaptDriverPassing(ResolveDriverRacePreferences(Rival->GetDriverId()),
        Director.GetRank(RacerId),Progress->Checkpoints.GetCompletedLaps(),3,HealthFraction);
    const double RepairNeed=RivalResourceNeed(EPickupKind::Repair,HealthFraction,FrontAmmo,RearAmmo)*
        DriverResourcePreference(Preferences,true,HealthFraction);
    const double RechargeNeed=RivalResourceNeed(EPickupKind::Recharge,HealthFraction,FrontAmmo,RearAmmo)*
        DriverResourcePreference(Preferences,false,HealthFraction);
    const auto PreviousPickup=CachedPickup;
    const auto& PickupCourse=Brain.GetCourse();
    const bool Scan=Brain.ShouldScanPickups(RunningTime);
    // Shared moving-traffic validation for all optional tactical maneuvers.
    const auto TacticalTrafficBlocked=[&](const FVector& Target,const FVector& Direction,const ARacerPawn* Excluded)
    {
        const FVector Lane=Target-Start;
        const FVector Right=FVector::CrossProduct(FVector::UpVector,Direction);
        const double TargetAlong=FVector::DotProduct(Lane,Direction);
        const double TargetAcross=FVector::DotProduct(Lane,Right);
        if(Target.ContainsNaN()||Direction.ContainsNaN()||
            !FMath::IsFinite(TargetAlong)||!FMath::IsFinite(TargetAcross)||
            TargetAlong<=0.||FMath::Abs(Direction.SizeSquared2D()-1.)>.001)
            return true;
        const FVector OwnVelocity=Rival->GetVelocity();
        const auto Threatens=[&](const ARacerPawn* Other)
        {
            if(!IsValid(Other)||Other==Rival||Other==Excluded||!Other->IsDriveEligible())return false;
            const FVector Offset=Other->GetActorLocation()-Start;
            if(FMath::Abs(Offset.Z)>=180.)return false;
            const FVector Relative=Other->GetVelocity()-OwnVelocity;
            if(Offset.ContainsNaN()||Relative.ContainsNaN())return true;
            return PassingLaneThreat(FVector::DotProduct(Offset,Direction),
                FVector::DotProduct(Offset,Right),FVector::DotProduct(Relative,Direction),
                FVector::DotProduct(Relative,Right),TargetAlong,TargetAcross);
        };
        if(Threatens(PlayerRacer.Get()))return true;
        for(const auto& Other:Rivals)if(Threatens(Other.Get()))return true;
        return false;
    };
    // Ground traps have no blocking mesh. Validate their timed trigger
    // corridor separately from wall and moving-traffic sweeps.
    const auto HazardBlockedChord=[&](const FVector& A,const FVector& B,double Speed)
    {
        if(StepHazards.Num()==0||bRecoveringRoute)return false;
        const FHazardRouteLeg Leg(Start,A,B,Speed);
        for(const auto& Entry:StepHazards)
            if(const auto* Hazard=Entry.Get();Hazard&&Hazard->BlocksRivalManeuver(Rival,Leg))return true;
        return false;
    };
    const auto HazardBlocked=[&](const FVector& Target){return HazardBlockedChord(Start,Target,Rival->GetVelocity().Size2D());};
    const auto EvaluatePickup=[&](AGreyboxPickup* Pickup)
    {
        if(!IsValid(Pickup)||!Pickup->IsAvailable()) return;
        const FVector P=Pickup->GetActorLocation();
        const double Need=Pickup->GetKind()==EPickupKind::Repair?RepairNeed:
            Pickup->GetKind()==EPickupKind::Recharge?RechargeNeed:0.;
        const double RawScore=(bDefinedPrototype?DefinedPickupScore(ActiveRoadPlan,Start,DefinedForward,DefinedRemaining,P,Need):
            PickupRouteScore(PickupCourse,Start,Brain.GetRouteCorner(),P,Need))*Strategy.PickupWeight;
        const double Score=PickupCommitmentScore(RawScore,PreviousPickup.Get()==Pickup);
        if(Score<=BestPickupScore) return;
        // Revalidate moving traffic even for a cached pickup. The static
        // sweep alone cannot see a racer about to cross the approach lane.
        if(HazardBlocked(P)||TacticalTrafficBlocked(P,(P-Start).GetSafeNormal2D(),nullptr))return;
        FHitResult Hit;
        if(GetWorld()->SweepSingleByObjectType(Hit,Start,P,FQuat::Identity,Objects,FCollisionShape::MakeSphere(100),Query)) return;
        BestPickupScore=Score;
        bRepairSelected=Pickup->GetKind()==EPickupKind::Repair;
        PickupTarget=P;
        CachedPickup=Pickup;
    };
    if(!bRecoveringRoute&&ForwardClearance>350&&(RepairNeed>0||RechargeNeed>0))
    {
        if(Scan)
        {
            CachedPickup.Reset();
            for(const auto& Entry:RacePickups) EvaluatePickup(Entry.Get());
        }
        else EvaluatePickup(CachedPickup.Get());
    }
    if(BestPickupScore<=0) CachedPickup.Reset();
    // Track the nearest slower racer ahead on this straight. Maintain a
    // selected side briefly to prevent oscillation between lanes.
    auto& Passing=Brain.GetPassingState();
    Passing.Advance(RunningTime);
    FVector PassTarget;
    bool bPass=false;
    const FVector Corner=Brain.GetRouteCorner();
    const FVector Along=bDefinedTactics?DefinedForward:(Corner-Start).GetSafeNormal2D();
    const FVector Across=FVector::CrossProduct(FVector::UpVector,Along);
    ARacerPawn* Lead=nullptr;
    double Gap=1401;
    const auto CheckLead=[&](ARacerPawn* Other)
    {
        if(!IsValid(Other)||Other==Rival||!Other->IsDriveEligible()) return;
        const FVector Offset=Other->GetActorLocation()-Start;
        const double G=FVector::DotProduct(Offset,Along);
        if(G>0&&G<Gap&&FMath::Abs(FVector::DotProduct(Offset,Across))<270&&FMath::Abs(Offset.Z)<180)
        {Gap=G;Lead=Other;}
    };
    CheckLead(PlayerRacer.Get());
    for(const auto& Other:Rivals) CheckLead(Other.Get());
    const double Remaining=bDefinedTactics?DefinedRemaining:FVector::Dist2D(Corner,Start);
    const double Closing=Lead?FVector::DotProduct(Rival->GetVelocity()-Lead->GetVelocity(),Along):0;
    const auto& PassCourse=ActiveCourse;
    const bool bUrgentRepair=PrioritizeRivalRepair(HealthFraction,bRepairSelected,BestPickupScore);
    if(!bRecoveringRoute&&!bUrgentRepair&&Lead&&CanContinuePass(Remaining,HealthFraction,Strategy.PassHealth,ForwardClearance))
    {
        const auto TrySide=[&](int32 Side)
        {
            if((Side<0?LeftClearance:RightClearance)<550) return false;
            FVector Target;
            if(!(bDefinedPrototype?DefinedPassTarget(ActiveRoadPlan,Start,Along,Remaining,Lead->GetActorLocation(),Side,Target):MakePassingTarget(PassCourse,Start,Corner,Lead->GetActorLocation(),Side,Target))) return false;
            if(HazardBlocked(Target)||TacticalTrafficBlocked(Target,Along,Lead))return false;
            FHitResult Hit;
            if(GetWorld()->SweepSingleByObjectType(Hit,Start,Target,FQuat::Identity,Objects,FCollisionShape::MakeSphere(110),Query)) return false;
            PassTarget=Target;
            return true;
        };
        if(Passing.GetSide()!=0)
            bPass=TrySide(Passing.GetSide());
        else if(Passing.CanStart()&&CanBeginDriverPass(Preferences,Gap,Closing,Remaining)&&HealthFraction>Strategy.PassHealth)
        {
            const int32 Preferred=PreferredPassingSide(LeftClearance,RightClearance,
                FVector::DotProduct(Lead->GetActorLocation()-Start,Across));
            if(TrySide(Preferred)){Passing.Start(Preferred);bPass=true;}
            else if(TrySide(-Preferred)){Passing.Start(-Preferred);bPass=true;}
        }
    }
    if(!bPass) Passing.Stop();
    // Early one-move defensive line selection, subordinate to passing and pickups.
    auto& Defense=Brain.GetDefenseState();
    Defense.Advance(RunningTime);
    FVector DefenseTarget;
    bool bDefend=false;
    if(!bRecoveringRoute && !bPass && BestPickupScore<=0 && ForwardClearance>1200 && Remaining>=2600 &&
        HealthFraction>=.45 && Director.GetRank(RacerId)==1)
    {
        ARacerPawn* Pursuer=nullptr;
        double RearGap=1801,RearOffset=0;
        bool bAlongside=false;
        const auto InspectRear=[&](ARacerPawn* Other)
        {
            if(!IsValid(Other)||Other==Rival||!Other->IsDriveEligible()) return;
            const FVector Offset=Other->GetActorLocation()-Start;
            if(FMath::Abs(Offset.Z)>180) return;
            const double G=-FVector::DotProduct(Offset,Along);
            const double L=FVector::DotProduct(Offset,Across);
            if(FMath::Abs(G)<650&&FMath::Abs(L)<650) bAlongside=true;
            if(G>=650&&G<RearGap&&FMath::Abs(L)<550)
            {Pursuer=Other;RearGap=G;RearOffset=L;}
        };
        InspectRear(PlayerRacer.Get());
        for(const auto& Other:Rivals) InspectRear(Other.Get());
        const double RearClosing=Pursuer?FVector::DotProduct(Pursuer->GetVelocity()-Rival->GetVelocity(),Along):0;
        const auto& DefensiveCourse=ActiveCourse;
        if(!bAlongside&&Pursuer&&CanDefendLine(1,HealthFraction,RearGap,RearClosing,Remaining))
        {
            const int32 Side=Defense.GetSide()!=0?Defense.GetSide():(RearOffset<0?-1:1);
            // Require a genuine lateral approach before starting a move.
            if((Defense.GetSide()!=0||(Defense.CanStart()&&FMath::Abs(RearOffset)>=100)) &&
                (Side<0?LeftClearance:RightClearance)>1000 &&
                (bDefinedPrototype?DefinedDefenseTarget(ActiveRoadPlan,Start,Along,Remaining,Side,DefenseTarget):MakeDefensiveTarget(DefensiveCourse,Start,Corner,Side,DefenseTarget)))
            {
                const bool bTrafficThreat=HazardBlocked(DefenseTarget)||TacticalTrafficBlocked(DefenseTarget,Along,nullptr);
                FHitResult Hit;
                if(!bTrafficThreat&&!GetWorld()->SweepSingleByObjectType(Hit,Start,DefenseTarget,FQuat::Identity,Objects,FCollisionShape::MakeSphere(130),Query))
                {Defense.Start(Side);bDefend=true;}
            }
        }
    }
    if(!bDefend) Defense.Stop();
    const bool bHazardAhead=!bRecoveringRoute&&!Along.IsNearlyZero()&&Remaining>0.&&
        HazardBlocked(Start+Along*FMath::Min(Remaining,RivalDetourHorizon));
    auto& Detour=Brain.GetHazardDetourState();
    const auto DetourChordClear=[&](const FVector& A,const FVector& B)
    {
        if(!DefinedTacticalChord(ActiveRoadPlan,A,B,150.)||HazardBlockedChord(A,B,Rival->GetVelocity().Size2D())||
            TacticalTrafficBlocked(B,Along,nullptr))return false;
        FHitResult Hit;
        return !GetWorld()->SweepSingleByObjectType(Hit,A,B,FQuat::Identity,Objects,FCollisionShape::MakeSphere(130),Query);
    };
    const bool bDetour=Detour.Update(Start,Along,Remaining,LeftClearance,RightClearance,RunningTime,
        bDefinedTactics&&!bRecoveringRoute&&!Brain.IsMotionRecovering(),bHazardAhead,DetourChordClear);
    if(bDetour)
    {
        Passing.Stop();Defense.Stop();bPass=false;bDefend=false;
        BestPickupScore=0.;CachedPickup.Reset();
    }
    const auto EffectiveTuning=Rival->GetEffectiveDriveTuning();
    const double CurveLimit=bDefinedPrototype&&!Brain.IsRouteRecovering()?
        DefinedBendSpeedLimit(ActiveTrackDefinition,Progress->Checkpoints.GetNextGate(),
            Progress->Checkpoints.GetProgress(),Start,EffectiveTuning,Brain.GetBrakeMargin()*Strategy.BrakeMargin):0.;
    const bool bAllowAcceleration=ClearRivalAccelerationRoute(Rival->GetVelocity().Size2D(),
        ForwardClearance,Remaining,bRecoveringRoute||bPass||bDefend||BestPickupScore>0||bDetour,bHazardAhead,
        [&](double Distance){return HazardBlocked(Start+Along*Distance);});
    const bool bActiveSpecial=bAllowAcceleration&&Rival->GetActionEffectRemaining(EActionSlot::Special)>0.;
    const auto StraightBoost=RivalStraightBoost(Rival->GetVehicleId(),bAllowAcceleration,bActiveSpecial,
        bActiveSpecial&&Rival->GetVehicleId()==TEXT("V05")?Rival->GetWaterDepth():0);
    const double LateralSpeed=FVector::DotProduct(Rival->GetVelocity(),Rival->GetActorRightVector());
    // Keep the crowded run to the first checkpoint at Standard pace.
    const double SportHorizon=RivalSportHorizon(HasSportRivals()&&bDefinedTactics&&Progress->Checkpoints.GetProgress()>=2,bAllowAcceleration,
        Remaining,ForwardClearance,LateralSpeed,[&](double Distance){return HazardBlocked(Start+Along*Distance);});
    auto Command = Brain.Update(Start,
        Rival->GetActorRotation().Yaw, Rival->GetVelocity().Size(), RunningTime,
        ForwardClearance, LeftClearance, RightClearance,
        Brain.NeedsRearProbe(Rival->GetVelocity().Size(),ForwardClearance)?FMath::Min(Probe(180),FMath::Min(Probe(155),Probe(-155))):3000.0,
        EffectiveTuning,LateralSpeed,BestPickupScore>0?&PickupTarget:nullptr,bPass?&PassTarget:nullptr,Strategy,bDefend?&DefenseTarget:nullptr,bDefinedTactics,CurveLimit,StraightBoost,bDetour?&Detour.Target():nullptr,SportHorizon);
    // Only spend extra sweeps on a real HoverLift opportunity. A clear
    // corridor at full height is insufficient if the pawn hits the obstacle
    // while climbing. Use the actual lift rate, deck and hull geometry.
    bool bVerticalCorridorClear=true;
    const bool bCompetingManeuver=bRecoveringRoute||Brain.IsMotionRecovering()||bPass||bDefend||BestPickupScore>0||bHazardAhead||bDetour;
    const double LiftSpeed=FVector::DotProduct(Rival->GetVelocity(),Rival->GetActorForwardVector());
    const auto ClearFlight=[&](const FVector& From,const FVector& To)
    {
        // Nonblocking traps can still trigger on ascent or descent.
        if(HazardBlockedChord(From,To,LiftSpeed))return false;
        FHitResult FlightHit;
        return !GetWorld()->SweepSingleByObjectType(FlightHit,From,To,FQuat::Identity,Objects,
            FCollisionShape::MakeSphere(110),Query);
    };
    if(Rival->GetVehicleId()==TEXT("V06") &&
        Rival->GetActionCharges(EActionSlot::Special)>0 &&
        Rival->GetActionCooldown(EActionSlot::Special)<=0. &&
        Rival->GetActionEffectRemaining(EActionSlot::Special)<=0. &&
        !Rival->IsEMPActive() && !Rival->IsFrozen() &&
        ShouldUseRivalGaleLift(Command,LiftSpeed,ForwardClearance,bCompetingManeuver))
    {
        const FVector Direction=FRotator(0,Rival->GetActorRotation().Yaw,0).Vector();
        const auto* LiftProfile=FindEffect(Rival->GetVehicleId(),EActionSlot::Special);
        bVerticalCorridorClear=LiftProfile&&LiftProfile->Kind==EEffectKind::VerticalLift&&
            ClearRivalGaleRoute(Start,Direction,LiftSpeed,ForwardClearance,
                LiftProfile->DurationSeconds,Remaining,ClearFlight);
    }
    // The suspension jump has a ballistic arc, not a fixed-height hold.
    // Preview the same bounded jump state used by actual movement before
    // requesting a jump. Existing airborne brace handling is unaffected.
    if(Rival->GetVehicleId()==TEXT("V10") && !Rival->IsJumping() &&
        Rival->GetActionCharges(EActionSlot::Special)>0 &&
        Rival->GetActionCooldown(EActionSlot::Special)<=0. &&
        !Rival->IsEMPActive() && !Rival->IsFrozen() &&
        !Rival->GetSelfActionContextHint(EActionSlot::Special) &&
        ShouldUseRivalGaleLift(Command,LiftSpeed,ForwardClearance,bCompetingManeuver))
    {
        const double Gravity=Rival->GetLunarGravity();
        const FVector Direction=FRotator(0,Rival->GetActorRotation().Yaw,0).Vector();
        FRivalJumpPlan Plan;
        bVerticalCorridorClear=PlanRivalSuspensionJump(LiftSpeed,Gravity,ForwardClearance,Remaining,Plan)&&
            ClearRivalJumpRoute(Start,Direction,GaleDeckZ,Plan,ClearFlight);
    }
    const bool bAccelerationCharge=AllowRivalAccelerationCharge(
        Rival->GetActionCharges(EActionSlot::Special),Progress->Checkpoints.GetCompletedLaps(),3,
        Director.GetRank(RacerId),GetParticipantCount(),HealthFraction);
    Rival->ConsiderAISpecial(Command,ForwardClearance,bAllowAcceleration&&!Brain.IsMotionRecovering()&&bAccelerationCharge,EffectiveTuning.MaxSpeed,
        bCompetingManeuver||!bVerticalCorridorClear);
    // V03 braking defense is already evaluated inside ConsiderAISpecial.
    return Command;
}

void AGreyboxRaceMode::LogFullRaceProgress() const
{
    const auto LogRacer=[this](const ARacerPawn* Pawn,const FGuid& Id,int32 Slot)
    {
        const auto* P=Director.Find(Id);
        if(!IsValid(Pawn)||!P)
        {
            UE_LOG(LogTemp,Warning,TEXT("RR_FULL_RACE_PROGRESS Slot=%d Missing participant"),Slot);
            return;
        }
        const FVector Position=Pawn->GetActorLocation();
        UE_LOG(LogTemp,Display,TEXT("RR_FULL_RACE_PROGRESS Time=%.3f Slot=%d Rank=%d Laps=%d Gates=%lld NextGate=%d Eligible=%d Speed=%.2f HP=%.2f XYZ=%.1f,%.1f,%.1f Yaw=%.1f"),
            Director.GetElapsed(),Slot,Director.GetRank(Id),P->Checkpoints.GetCompletedLaps(),
            static_cast<long long>(P->Checkpoints.GetProgress()),P->Checkpoints.GetNextGate(),Pawn->IsDriveEligible()?1:0,
            Pawn->GetVelocity().Size2D(),Pawn->GetRaceHealth(),Position.X,Position.Y,Position.Z,Pawn->GetActorRotation().Yaw);
    };
    LogRacer(PlayerRacer.Get(),PlayerId,0);
    for(int32 I=0;I<Rivals.Num()&&I<RivalIds.Num();++I)
        LogRacer(Rivals[I].Get(),RivalIds[I],I+1);
}

bool AGreyboxRaceMode::CheckFullRaceSmoke()
{
    using namespace RagingRacer;
    if(!bFullRaceSmoke)return false;
    if(bFullRaceSmokeDone)return true;
    const auto Fail=[this](const TCHAR* Reason)
    {
        bFullRaceSmokeDone=true;
        LogFullRaceProgress();
        UE_LOG(LogTemp,Error,TEXT("RAGING_RACER_FULL_RACE_FAILED %s Elapsed=%.3f"),Reason,Director.GetElapsed());
        FPlatformMisc::RequestExit(false);
        return true;
    };
    if(!FixtureStartError.IsEmpty())return Fail(*FixtureStartError);
    if(Director.GetPhase()==ERacePhase::Aborted)return Fail(TEXT("Race aborted"));
    if(Director.GetPhase()==ERacePhase::Running && Director.GetElapsed()>=NextFullRaceReport)
    {
        LogFullRaceProgress();
        NextFullRaceReport=Director.GetElapsed()+10.0;
    }
    if(Director.GetPhase()==ERacePhase::Running && Director.GetElapsed()>(ActiveWorld==TEXT("P01")?900.0:1800.0))
        return Fail(TEXT("Simulated race timeout"));
    if(Director.GetPhase()!=ERacePhase::Finished)return false;
    const auto* Player=Director.Find(PlayerId);
    if(!Player || !Player->Checkpoints.IsFinished() || Player->Checkpoints.GetCompletedLaps()!=3 ||
       Player->LapTimes.Num()!=3 || Player->FinishRank<1 || Player->FinishRank>4 ||
       Player->FinishTime<=0 || !FMath::IsFinite(Player->FinishTime) || !bFixtureClosed)
        return Fail(TEXT("Invalid player result or incomplete cleanup"));
    for(double Lap:Player->LapTimes)
        if(!FMath::IsFinite(Lap)||Lap<=0)return Fail(TEXT("Invalid lap time"));
    int32 Advanced=0,Finished=0;
    for(const auto& Id:RivalIds)
    {
        const auto* P=Director.Find(Id);
        if(!P)return Fail(TEXT("Missing rival result"));
        if(P->Checkpoints.GetProgress()>0)++Advanced;
        if(P->Checkpoints.IsFinished())++Finished;
    }
    if(RivalIds.Num()!=3||Advanced!=3)return Fail(TEXT("Rival race progress missing"));
    if(Ledger.GetCredits()!=Ledger.GetDestructionCredits()+Ledger.GetPickupCredits() ||
       Ledger.GetDestructionCredits()!=20*Ledger.GetConfirmedDestructions() ||
       Ledger.GetPickupCredits()!=15*Ledger.GetValuePickupCount())
        return Fail(TEXT("Race reward accounting"));
    bFullRaceSmokeDone=true;
    UE_LOG(LogTemp,Display,TEXT("RAGING_RACER_FULL_RACE_PASS Laps=3 RivalsAdvanced=3 Rank=%d RivalsFinished=%d Time=%.3f Credits=%lld World=%s"),
        Player->FinishRank,Finished,Player->FinishTime,static_cast<long long>(Ledger.GetCredits()),*ActiveWorld);
    FPlatformMisc::RequestExit(false);
    return true;
}

void AGreyboxRaceMode::CaptureMapReplay()
{
    using namespace RagingRacer;
    const bool Final=Director.GetPhase()==ERacePhase::Finished;
    if(bStartupSmoke||bFullRaceSmoke||!MapReplay.Due(Director.GetElapsed(),Final)||
        GetNetMode()==NM_DedicatedServer||Rivals.Num()!=3||RivalIds.Num()!=3)return;
    FMapReplayFrame Frame;
    Frame.Time=Director.GetElapsed();
    for(int32 I=0;I<4;++I)
    {
        const auto* Car=I==0?PlayerRacer.Get():Rivals[I-1].Get();
        if(!IsValid(Car)||!Frame.ReadCar(I,Director,I==0?PlayerId:RivalIds[I-1],
            Car->GetActorLocation(),Car->IsDriveEligible(),
            Car->IsRaceBodyVisible()&&(I==0||!Car->IsCloaked())))return;
    }
    MapReplay.Record(Frame,Final);
}

void AGreyboxRaceMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if(CheckStartupSmoke()||CheckFullRaceSmoke())return;
    using namespace RagingRacer;
    const auto* PC = GetWorld()->GetFirstPlayerController();
    // Track the fire button through the finish so it cannot open the
    // replay until released. Menu / View keep the existing result actions.
    if(!bStartupSmoke&&!bFullRaceSmoke&&PC&&PC->IsLocalController())
    {
        FMapReplayKeys Keys;
        Keys.Toggle=PC->IsInputKeyDown(EKeys::Tab)||PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Left);
        const double Duration=CanWatchReplay()?MapReplay.Duration():0.;
        if(Duration>0.)
        {
            Keys.Pause=PC->IsInputKeyDown(EKeys::Enter)||PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Bottom);
            Keys.Back=PC->IsInputKeyDown(EKeys::Left)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Left);
            Keys.Forward=PC->IsInputKeyDown(EKeys::Right)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Right);
            Keys.PreviousMoment=PC->IsInputKeyDown(EKeys::Q)||PC->IsInputKeyDown(EKeys::Gamepad_LeftShoulder);
            Keys.NextMoment=PC->IsInputKeyDown(EKeys::E)||PC->IsInputKeyDown(EKeys::Gamepad_RightShoulder);
            Keys.Slower=PC->IsInputKeyDown(EKeys::Down)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Down);
            Keys.Faster=PC->IsInputKeyDown(EKeys::Up)||PC->IsInputKeyDown(EKeys::Gamepad_DPad_Up);
        }
        ReplayPlayer.Poll(Keys,Duration,DeltaSeconds,&MapReplay);
    }
    if(bDemoMenuOpen) { PollDemoMenu(PC); return; }
    if(bCareerFixture && PC && PC->IsLocalController() &&
        GetWorld()->GetOutermost()->GetName()==TEXT("/Game/Maps/FirstPlayableGenerated"))
    {
        const bool Return=PC->IsInputKeyDown(EKeys::Escape)||PC->IsInputKeyDown(EKeys::Gamepad_Special_Left);
        const bool Edge=Return&&!bDemoReturnHeld;
        bDemoReturnHeld=Return;
        if(Edge && !bCareerSaveBlocked && !HasPendingCareerFinish() &&
            FixtureStartError.IsEmpty() &&
            (Director.GetPhase()==ERacePhase::Running || Director.GetPhase()==ERacePhase::Countdown))
        {
            DemoMenu.Open(true,true);
            bDemoMenuOpen=true;
            if(IsValid(PlayerRacer.Get()))PlayerRacer->SetRaceAudioEnabled(false);
            for(const auto& Rival:Rivals)if(IsValid(Rival.Get()))Rival->SetRaceAudioEnabled(false);
            return;
        }
        // Leave only outside a live race, and never interrupt a pending
        // settlement/recovery transaction. Profile remains on disk.
        if(Edge && !HasPendingCareerFinish() && (bSelectingDriver || bSelectingCareerRace || bCareerSaveBlocked ||
            Director.GetPhase()==ERacePhase::Finished || Director.GetPhase()==ERacePhase::Aborted) &&
            (Director.GetPhase()!=ERacePhase::Running && Director.GetPhase()!=ERacePhase::Countdown))
        {
            UGameplayStatics::OpenLevel(this,FName(TEXT("/Game/Maps/FirstPlayableGenerated")),true,TEXT(""));
            return;
        }
    }
    if(bSelectingDriver) { PollDriverSelection(PC); return; }
    if(bCareerOverview) { PollCareerOverview(PC); return; }
    if(bPreRaceGarage) { PollPreRaceGarage(PC); return; }
    if(bSelectingCareerRace) { PollCareerRaceSetup(PC); return; }
    const bool bReturn=bUseDemoMenu && PC && PC->IsLocalController() &&
        (PC->IsInputKeyDown(EKeys::Escape)||PC->IsInputKeyDown(EKeys::Gamepad_Special_Left));
    const bool bReturnEdge=bReturn&&!bDemoReturnHeld;
    if(!bCareerFixture)bDemoReturnHeld=bReturn;
    if(bReturnEdge)
    {
        if(FixtureStartError.IsEmpty() &&
            (Director.GetPhase()==ERacePhase::Running || Director.GetPhase()==ERacePhase::Countdown))
        {
            DemoMenu.Open(true);
            bDemoMenuOpen=true;
            if(IsValid(PlayerRacer.Get()))PlayerRacer->SetRaceAudioEnabled(false);
            for(const auto& Rival:Rivals)if(IsValid(Rival.Get()))Rival->SetRaceAudioEnabled(false);
            return;
        }
        Director.Abort();
        ResetFixture();
        if(Director.GetPhase()==ERacePhase::Idle)
        {
            FixtureStartError.Reset();
            DemoMenu.Open();bDemoMenuOpen=true;
        }
        return;
    }
    // The pre-race garage is now the sole visible career purchase interface.
    const bool bRestart = PC && PC->IsLocalController() &&
        (PC->IsInputKeyDown(EKeys::R) || PC->IsInputKeyDown(EKeys::Gamepad_Special_Right));
    const bool bRestartPressed = bRestart && !bRestartHeld;
    bRestartHeld = bRestart;
    if (bRestartPressed && (!FixtureStartError.IsEmpty() ||
        Director.GetPhase() == ERacePhase::Finished || Director.GetPhase() == ERacePhase::Aborted))
    {
        // A failed fixture must never be recreated every frame. Retry only
        // on a fresh user input, disposing any partially started race first.
        if(!FixtureStartError.IsEmpty()) Director.Abort();
        // Capture only the settled unlock, before disposing the result.
        const int32 Before=QualifiedBeforeRace;
        const bool FinishedCareer=bCareerFixture && Director.GetPhase()==ERacePhase::Finished;
        ResetFixture();
        if(Director.GetPhase()==ERacePhase::Idle)
        {
            FixtureStartError.Reset();
            if(bCareerFixture && !bCareerSaveBlocked && Career && Career->IsReady())
            {
                const auto Allowed=[this](const FString& W,const FString& V)
                {return CanEnterGreyboxCareer(Career->GetProgress(),W,V);};
                CareerRaceSetup.EnableOverview();
                const FString Unlocked=NewlyUnlockedWorld(Before,GetQualifiedWorldCount(),FinishedCareer);
                const FString NextWorld=Unlocked.IsEmpty()?SelectedWorld:Unlocked;
                bSelectingCareerRace=CareerRaceSetup.Resume(NextWorld,SelectedVehicle,Allowed);
                bPreRaceGarage=false;
                bCareerOverview=false;
                if(!bSelectingCareerRace)bCareerSaveBlocked=true;
            }
        }
        return;
    }
    if (!FixtureStartError.IsEmpty()) return;
    if (Director.GetPhase() == ERacePhase::Idle && !StartFixture()) return;
    // Completed/aborted races no longer own a live simulation. In particular,
    // a destroyed player pawn must not emit the same runtime error every tick.
    if(Director.GetPhase()==ERacePhase::Finished)
    {
        if(FinishCameraStartedAt>=0&&IsValid(PlayerRacer.Get())&&!bCareerSaveBlocked)
            PlayerRacer->UpdateFinishCamera(GetWorld()->GetRealTimeSeconds()-FinishCameraStartedAt);
        return;
    }
    if(Director.GetPhase()!=ERacePhase::Countdown && Director.GetPhase()!=ERacePhase::Running)return;
    const auto AbortRuntime=[this](const TCHAR* Stage,int32 RivalIndex=INDEX_NONE)
    {
        UE_LOG(LogTemp,Error,TEXT("RAGING_RACER_RUNTIME_FAILED Stage=%s RivalIndex=%d Elapsed=%.3f"),Stage,RivalIndex,Director.GetElapsed());
        Director.Abort();
        CloseFixture();
    };
    if (!IsValid(PlayerRacer.Get())) { AbortRuntime(TEXT("Player pawn lost")); return; }
    // Validate the parallel rival arrays before indexing or activating any
    // participant. A lost actor during countdown must produce a recoverable
    // runtime error instead of being dereferenced at green.
    if(Rivals.Num()!=(IsTimeTrial()?0:3) || RivalIds.Num()!=Rivals.Num() ||
       RivalBrains.Num()!=Rivals.Num() || RivalPickupTargets.Num()!=Rivals.Num())
    {
        AbortRuntime(TEXT("Rival roster cardinality"));
        return;
    }
    for(int32 I=0;I<Rivals.Num();++I)
    {
        if(!IsValid(Rivals[I].Get()) || !Director.Find(RivalIds[I]))
        {
            AbortRuntime(TEXT("Rival pawn or race progress missing"),I);
            return;
        }
    }
    if(Director.GetPhase()==ERacePhase::Countdown)
    {
        const int32 Count=FMath::CeilToInt(Director.GetCountdown());
        if(Count>0 && Count!=LastAudibleCountdown)
        {
            LastAudibleCountdown=Count;
            PlayerRacer->PlayLocalRaceSound(ERaceSound::Countdown);
        }
    }
    if (!FMath::IsFinite(DeltaSeconds) || DeltaSeconds <= 0) return;
    // Limit catch-up to avoid an unbounded physics loop after a hitch.
    if(!bStartupSmoke&&!bFullRaceSmoke&&IsValid(Track.Get()))
        Track->UpdatePrototypeWeather(DeltaSeconds,PlayerRacer->GetActorLocation());
    constexpr double FixedStep = 1.0 / 120.0;
    Accumulator = FMath::Min(Accumulator + double(DeltaSeconds), 0.25);
    if(!bStartupSmoke&&!bFullRaceSmoke)
    {
        PlayerRacer->PollLocalActions();
        // Keep the live camera toggle and saved menu setting synchronized.
        // Persist only when the mode actually changes, never every frame.
        if((bUseDemoMenu||bCareerFixture) && DemoMenu.bHeading!=PlayerRacer->IsHeadingCamera())
        {
            DemoMenu.bHeading=PlayerRacer->IsHeadingCamera();
            SaveDemoSettings();
        }
    }
    auto Input = PlayerRacer->GetLocalDriveInput();
    if(bStartupSmoke)
    {
        // Test-only straight-line acceleration through the first gate, then brake.
        // Uses the same motion and checkpoint consumers as a human driver.
        const auto* Progress=Director.Find(PlayerId);
        const bool bCrossed=Progress && Progress->Checkpoints.GetProgress()>0;
        Input=FArcadeDriveInput{};
        Input.Throttle=bCrossed?0.0:0.6;
        Input.Brake=bCrossed?1.0:0.0;
    }
    // Local to this tick. Reuse capacity across catch-up steps, never contents.
    TArray<TWeakObjectPtr<AGreyboxHazard>> StepHazards;
    while (Accumulator >= FixedStep)
    {
        Accumulator -= FixedStep;
        double RunningTime = FixedStep;
        if (Director.GetPhase() == ERacePhase::Countdown)
        {
            const double Used = FMath::Min(RunningTime, Director.GetCountdown());
            Director.Advance(Used);
            RunningTime -= Used;
            if (Director.GetPhase() == ERacePhase::Running)
            {
                bool Ready = PlayerRacer->ActivateCombat();
                for (const auto& Rival : Rivals) Ready = Rival->ActivateCombat() && Ready;
                if (!Ready) { AbortRuntime(TEXT("Combat activation")); break; }
                CaptureMapReplay();
                PlayerRacer->PlayLocalRaceSound(ERaceSound::Go);
            }
        }
        if (RunningTime <= 0 || Director.GetPhase() != ERacePhase::Running) continue;
        // Local rear actions have already been polled. Autonomous rear weapons
        // fire after hazard contact, so their new traps join on the next step.
        StepHazards.Reset();
        for(TActorIterator<AGreyboxHazard> It(GetWorld());It;++It)
            if(IsValid(*It)&&!It->IsActorBeingDestroyed())StepHazards.Add(*It);
        FRacerMotion Motion;
        Motion.Racer = PlayerId;
        const bool bPlayerEligible = PlayerRacer->IsDriveEligible();
        PlayerRacer->SetEnvironmentTime(Director.GetElapsed());
        PlayerRacer->SetDefinedIce(bDefinedPrototype&&IsDefinedIce(ActiveTrackDefinition,ActiveRoadPlan,ActiveZones,PlayerRacer->GetActorLocation()));
        PlayerRacer->SetDefinedMud(bDefinedPrototype&&IsDefinedMud(ActiveTrackDefinition,ActiveRoadPlan,ActiveZones,PlayerRacer->GetActorLocation()));
        PlayerRacer->AdvanceCombat(RunningTime);
        if(bFullRaceSmoke)
        {
            if(bPlayerEligible)
            {
                const auto* Progress=Director.Find(PlayerId);
                if(!Progress){AbortRuntime(TEXT("Player race progress missing"));break;}
                Input=BuildAICommand(PlayerRacer.Get(),PlayerId,Progress,SmokePlayerBrain,SmokePlayerPickup,RunningTime,StepHazards);
            }
            else
            {
                SmokePlayerBrain.ResetTransientManeuvers();
                SmokePlayerPickup.Reset();
            }
        }
        if (bPlayerEligible && !PlayerRacer->StepDrive(Input, RunningTime, Motion.Previous,
            Motion.Current, Motion.MotionFraction))
        {
            AbortRuntime(TEXT("Player motion"));
            break;
        }
        if(bFullRaceSmoke&&bPlayerEligible)
            SmokePlayerBrain.NotifyMotionResult(Motion.MotionFraction,FVector::Dist2D(Motion.Previous,Motion.Current),RunningTime);
        Motion.bContinuous = bPlayerEligible;
        Motion.bEligible = bPlayerEligible;
        TArray<FRacerMotion> Motions = {Motion};
        const TCHAR* RivalFailure=nullptr;
        int32 FailedRival=INDEX_NONE;
        for (int32 I=0; I<Rivals.Num(); ++I)
        {
            auto* Rival = Rivals[I].Get();
            const auto* Progress = Director.Find(RivalIds[I]);
            if (!IsValid(Rival) || !Progress) { RivalFailure=TEXT("Rival pawn or race progress missing");FailedRival=I;break; }
            if (Progress->Checkpoints.IsFinished()) { Rival->EndCombat(); continue; }
            const bool bEligible = Rival->IsDriveEligible();
            Rival->SetEnvironmentTime(Director.GetElapsed());
            Rival->SetDefinedIce(bDefinedPrototype&&IsDefinedIce(ActiveTrackDefinition,ActiveRoadPlan,ActiveZones,Rival->GetActorLocation()));
            Rival->SetDefinedMud(bDefinedPrototype&&IsDefinedMud(ActiveTrackDefinition,ActiveRoadPlan,ActiveZones,Rival->GetActorLocation()));
            Rival->AdvanceCombat(RunningTime);
            if (!bEligible)
            {
                RivalBrains[I].ResetTransientManeuvers();
                RivalPickupTargets[I].Reset();
                continue;
            }
            const auto Command=BuildAICommand(Rival,RivalIds[I],Progress,RivalBrains[I],RivalPickupTargets[I],RunningTime,StepHazards);
            FRacerMotion RM;
            RM.Racer = RivalIds[I];
            if (!Rival->StepDrive(Command,RunningTime,RM.Previous,RM.Current,RM.MotionFraction))
            { RivalFailure=TEXT("Rival motion");FailedRival=I;break; }
            RivalBrains[I].NotifyMotionResult(RM.MotionFraction,FVector::Dist2D(RM.Previous,RM.Current),RunningTime);
            RM.bContinuous = true;
            RM.bEligible = true;
            Motions.Add(RM);
        }
        if(RivalFailure)
        {
            AbortRuntime(RivalFailure,FailedRival);
            break;
        }
        if(!AdvanceWithPickups(Motions,RunningTime))
        {
            AbortRuntime(TEXT("Motion and pickup settlement"));
            break;
        }
        if(IsTimeTrial())TrialGhost.Observe(Director,Motion,Gates[0]);
        // Combat decisions after all motion events are settled, never during a sweep.
        if (Director.GetPhase() == ERacePhase::Running)
        {
            // Disable finished rivals before post-motion combat effects.
            for (int32 I=0; I<Rivals.Num(); ++I)
            {
                const auto* Progress = Director.Find(RivalIds[I]);
                if (IsValid(Rivals[I].Get()) && Progress && Progress->Checkpoints.IsFinished())
                    Rivals[I]->EndCombat();
            }
            TArray<ARacerPawn*> Participants = {PlayerRacer.Get()};
            for (const auto& Rival : Rivals) if (IsValid(Rival.Get())) Participants.Add(Rival.Get());
            for (auto* Participant : Participants)
                if (IsValid(Participant)) Participant->ResolvePendingCollisionDamage();
            if (ActiveWorld == TEXT("P04"))
            {
                FGreyboxCourse HeatCourse;
                if (FGreyboxCourse::Resolve(ActiveWorld,HeatCourse))
                    for (auto* Participant : Participants)
                        if (IsValid(Participant))
                        {
                            const bool InHeat=bDefinedPrototype&&IsDefinedHeat(ActiveTrackDefinition,
                                ActiveRoadPlan,ActiveZones,Participant->GetActorLocation());
                            Participant->ApplyEnvironmentalHeat(HeatCourse,RunningTime,bDefinedPrototype,InHeat);
                        }
            }
            for (auto* Participant : Participants)
                if (IsValid(Participant)) Participant->ResolveAcidDamage(RunningTime);
            if (ActiveWorld == TEXT("P09"))
                for (auto* Participant : Participants)
                    if (IsValid(Participant)) Participant->ApplyEnvironmentalSpores();
            if (ActiveWorld == TEXT("P07"))
                for (auto* Participant : Participants)
                    if (IsValid(Participant)) Participant->ApplyEnvironmentalCorrosion(RunningTime);
            // Reuse the trap pass after motion. Forecast only on the last fixed
            // step of this frame and only after each trap has resolved contact.
            const bool bSampleWarnings=Accumulator<FixedStep&&!bStartupSmoke&&!bFullRaceSmoke&&
                GetNetMode()!=NM_DedicatedServer;
            if(bSampleWarnings)
            {
                PlayerHazardWarning={};
                IncomingVolley.Reset();
            }
            for(const auto& Entry:StepHazards)
            {
                AGreyboxHazard* Hazard=Entry.Get();
                if(!Hazard||Hazard->IsActorBeingDestroyed())continue;
                Hazard->Step(RunningTime,Participants);
                if(bSampleWarnings&&IsValid(Hazard))
                    Hazard->ConsiderPlayerWarning(PlayerRacer.Get(),PlayerHazardWarning);
            }
            for (TActorIterator<AGreyboxProjectile> It(GetWorld()); It; ++It)
            {
                AGreyboxProjectile* Shot=*It;
                if(!IsValid(Shot))continue;
                Shot->Step(RunningTime);
                if(bSampleWarnings&&IsValid(Shot))
                    Shot->ConsiderThreatTo(PlayerRacer.Get(),IncomingVolley);
            }
            // The startup smoke isolates deterministic player movement and
            // action consumers from autonomous weapon attacks. Normal races
            // retain the full combat schedule.
            if (!bStartupSmoke) AICombatElapsed += RunningTime;
            if (!bStartupSmoke && AICombatElapsed >= 0.2)
            {
                AICombatElapsed -= 0.2;
                if(bFullRaceSmoke)PlayerRacer->UpdatePrototypeAICombat(
                    SmokePlayerBrain.IsRouteRecovering()||SmokePlayerBrain.IsMotionRecovering());
                for (int32 I=0; I<Rivals.Num(); ++I)
                {
                    const auto* Progress = Director.Find(RivalIds[I]);
                    if (IsValid(Rivals[I].Get()) && Progress && !Progress->Checkpoints.IsFinished())
                        Rivals[I]->UpdatePrototypeAICombat(
                            RivalBrains[I].IsRouteRecovering()||RivalBrains[I].IsMotionRecovering(),
                            Progress->Checkpoints.GetCompletedLaps()==2 && Director.GetRank(RivalIds[I])>1);
                }
            }
        }
        CaptureMapReplay();
        if (Director.GetPhase() != ERacePhase::Running)
        {
            CloseFixture();
            break;
        }
    }
    if(IsValid(Track.Get()))
    {
        Track->UpdateStartZoneLighting(Director);
        Track->UpdateCheckpointHighlight(Director,PlayerId);
    }
    ERaceSound Announcement;
    if(IsValid(PlayerRacer.Get())&&RaceAnnouncements.Sample(Director,PlayerId,GetParticipantCount(),3,Announcement))
        PlayerRacer->PlayLocalRaceSound(Announcement);
}

void AGreyboxRaceMode::HandleConfirmedKill(ARacerPawn* Source, ARacerPawn* Target, uint64 LifeId)
{
    if (Director.GetPhase() != RagingRacer::ERacePhase::Running || Source != PlayerRacer.Get()) return;
    for (int32 I=0; I<Rivals.Num(); ++I)
    {
        if (Rivals[I].Get() == Target)
        {
            const int64 Before=GetTestCredits();
            const bool Accepted=bCareerFixture?CareerSession.RecordDestruction(RaceId,PlayerId,RivalIds[I],LifeId,20):
                Ledger.RecordDestruction(RaceId,PlayerId,RivalIds[I],LifeId,20);
            if(Accepted)RewardNotice.Record(RagingRacer::ERewardNoticeKind::Destruction,Before,GetTestCredits(),Director.GetElapsed());
            return;
        }
    }
}

void AGreyboxRaceMode::CloseFixture()
{
    using namespace RagingRacer;
    if (bFixtureClosed) return;
    bFixtureClosed = true;
    PlayerHazardWarning={};
    IncomingVolley.Reset();
    if(IsValid(Track.Get()))
    {
        Track->UpdateStartZoneLighting(Director);
        Track->UpdateCheckpointHighlight(Director,PlayerId);
    }
    if (bCareerFixture)
    {
        if (Director.GetPhase() == ERacePhase::Finished && Career)
        {
            FRecordedRaceTiming Timing;
            if(const auto* Result=Director.Find(PlayerId))
            {
                if(MakeRecordedRaceTiming(Result->FinishRank,Result->FinishTime,Result->LapTimes,Timing))
                    MakeSavedLapSplits(SplitLayoutRevision,Result->Splits.Best,Timing.BestLapMs,Timing.Split);
            }
            bCareerSaveBlocked = Career->FinishRace(CareerSession,RaceId,Director.GetRank(PlayerId),Timing) != ESaveStatus::Valid;
        }
        else CareerSession.Abort();
    }
    else if (Director.GetPhase() == ERacePhase::Finished)
    {
        FRaceReward Unused;
        Ledger.Finish(RaceId,Director.GetRank(PlayerId),Unused);
    }
    else Ledger.Abort();
    for (TActorIterator<AGreyboxHazard> It(GetWorld()); It; ++It)
        if (IsValid(*It)) It->Destroy();
    for (TActorIterator<AGreyboxProjectile> It(GetWorld()); It; ++It)
        if (IsValid(*It)) It->Destroy();
    for (const auto& Entry:RacePickups) if (IsValid(Entry.Get())) Entry->Destroy();
    RacePickups.Reset(); RivalPickupTargets.Reset();
    if (IsValid(PlayerRacer.Get())) PlayerRacer->EndCombat();
    for (const auto& Rival : Rivals)
        if (IsValid(Rival.Get())) Rival->EndCombat();
    // Play after teardown, which stops all earlier one-shots. CloseFixture
    // is idempotent and only a confirmed finish can produce this signal.
    ERaceSound FinishAnnouncement;
    if(IsValid(PlayerRacer.Get())&&ReadFinishAnnouncement(Director,PlayerId,FinishAnnouncement))
    {
        PlayerRacer->PlayLocalRaceSound(IsTimeTrial()?ERaceSound::Finish:FinishAnnouncement);
        if(!bCareerSaveBlocked)FinishCameraStartedAt=GetWorld()->GetRealTimeSeconds();
    }
}

bool AGreyboxRaceMode::SpawnPickups()
{
    using namespace RagingRacer;
    PickupSeed = (bStartupSmoke||bFullRaceSmoke)?173:static_cast<int32>(FGuid::NewGuid().A);
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(ActiveWorld,Course)) return false;
    const auto Layout=bDefinedPrototype?MakeDefinedPickupLayout(ActiveTrackDefinition,PickupSeed,ActiveZones):MakeGreyboxPickupLayout(PickupSeed,Course);
    if (Layout.Num()!=12) return false;
    for (const auto& Slot : Layout)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        auto* Pickup = GetWorld()->SpawnActor<AGreyboxPickup>(Slot.Position,FRotator::ZeroRotator,Params);
        if (!IsValid(Pickup)) return false;
        Pickup->Initialize(Slot.Kind);
        RacePickups.Add(Pickup);
    }
    return true;
}

bool AGreyboxRaceMode::AdvanceWithPickups(const TArray<RagingRacer::FRacerMotion>& Motions, double Seconds)
{
    using namespace RagingRacer;
    struct FContact
    {
        TWeakObjectPtr<AGreyboxPickup> Pickup;
        FGuid Racer;
        double Time;
        int32 InputOrder;
        int32 PickupOrder;
    };
    TArray<FContact> Contacts;
    int32 PickupOrder = 0;
    for (const auto& Entry:RacePickups)
    {
        auto* Pickup = Entry.Get();
        if (!IsValid(Pickup) || !Pickup->IsAvailable()) continue;
        ++PickupOrder;
        for (int32 I=0; I<Motions.Num(); ++I)
        {
            double Time;
            if (FindPickupContact(Motions[I],Pickup->GetActorLocation(),170,Time))
                Contacts.Add({Pickup,Motions[I].Racer,Time,I,PickupOrder});
        }
    }
    Contacts.Sort([](const FContact& A,const FContact& B)
    {
        if (A.Time != B.Time) return A.Time < B.Time;
        if (A.InputOrder != B.InputOrder) return A.InputOrder < B.InputOrder;
        return A.PickupOrder < B.PickupOrder;
    });
    TArray<FTimedRaceContact> Timed;
    for (int32 I=0; I<Contacts.Num(); ++I) Timed.Add({Contacts[I].Time,I});
    const bool bAdvanced=FRaceMotionBatch::Advance(Director,Gates,Motions,Seconds,Timed,[&](int32 Index)
    {
        const auto& Contact = Contacts[Index];
        auto* Pickup = Contact.Pickup.Get();
        if (!IsValid(Pickup) || !Pickup->IsAvailable()) return;
        const auto* Progress = Director.Find(Contact.Racer);
        if (!Progress || Progress->Checkpoints.IsFinished()) return;
        ARacerPawn* Racer = nullptr;
        if (Contact.Racer == PlayerId) Racer = PlayerRacer.Get();
        else
        {
            const int32 RivalIndex = RivalIds.IndexOfByKey(Contact.Racer);
            if (Rivals.IsValidIndex(RivalIndex)) Racer = Rivals[RivalIndex].Get();
        }
        if (!IsValid(Racer) || !Racer->IsDriveEligible()) return;
        bool bConsume = false;
        switch (Pickup->GetKind())
        {
            case EPickupKind::Value:
                bConsume = Contact.Racer != PlayerId ||
                    RecordPickup(Pickup->GetId());
                break;
            case EPickupKind::Repair: bConsume = Racer->ApplyRepairPickup(); break;
            case EPickupKind::Recharge: bConsume = Racer->ApplyRechargePickup(); break;
        }
        if (bConsume)
        {
            if(Racer==PlayerRacer.Get())
            {
                Racer->PlayLocalRaceSound(ERaceSound::Pickup);
                PickupNotice.Record(Pickup->GetKind(),Director.GetElapsed());
            }
            Pickup->Consume();
        }
    });
    const auto& Course=ActiveCourse;
    if(bAdvanced&&Director.GetPhase()==ERacePhase::Running)
    {
        if(!bStartupSmoke&&!bFullRaceSmoke&&GetNetMode()!=NM_DedicatedServer)
            for(const auto& Entry:RacePickups)
                if(IsValid(Entry.Get())&&Entry->IsAvailable())Entry->UpdatePresentation(Director.GetElapsed());
        for(const auto& Motion:Motions)
        {
            if(!Motion.bContinuous||!Motion.bEligible) continue;
            const auto* P=Director.Find(Motion.Racer);
            if(!P||P->Checkpoints.IsFinished()) continue;
            double Fraction=0;
            if((bDefinedPrototype?IsInsideRoad(ActiveRoadPlan,Motion.Current,0):Course.IsClearRoadPosition(Motion.Current,0))&&ActiveTrackDefinition.SectorFraction(P->Checkpoints.GetProgress(),P->Checkpoints.GetNextGate(),Motion.Current,Fraction))
                Director.UpdateSectorFraction(Motion.Racer,Fraction,true,true);
        }
    }
    return bAdvanced;
}

void AGreyboxRaceMode::ResetFixture()
{
    using namespace RagingRacer;
    const auto Phase=Director.GetPhase();
    const bool bPartialStart=Phase==ERacePhase::Idle && !FixtureStartError.IsEmpty();
    if(Phase!=ERacePhase::Finished && Phase!=ERacePhase::Aborted && !bPartialStart)return;
    CloseFixture();
    if (bCareerSaveBlocked)
    {
        if (!Career || !Career->HasPendingFinish() ||
            Career->RetryPendingFinish(CareerSession) != ESaveStatus::Valid) return;
        bCareerSaveBlocked = false;
    }
    for (const auto& Rival : Rivals)
        if (IsValid(Rival.Get())) Rival->Destroy();
    Rivals.Reset();
    RivalIds.Reset();
    RivalBrains.Reset();
    Gates.Reset();
    PlayerId.Invalidate();
    RaceId.Invalidate();
    if(IsValid(PlayerRacer.Get()))PlayerRacer->RestoreDrivingCamera();
    FinishCameraStartedAt=-1;
    PlayerRacer = nullptr;
    MapReplay.Reset();
    ReplayPlayer=FMapReplayPlayback{};
    Director = FRaceDirectorState{};
    RewardNotice.Reset();
    if(IsValid(Track.Get()))
    {
        Track->UpdateStartZoneLighting(Director);
        Track->UpdateCheckpointHighlight(Director,PlayerId);
    }
    Ledger = FRaceLedger{};
    CareerSession = FCareerRaceSession{};
    bFixtureClosed = false;
    Accumulator = 0;
    AICombatElapsed = 0;
    PlayerHazardWarning={};
    IncomingVolley.Reset();
    PickupSeed = 0;
    GarageFeedback.Reset();
    FixtureStartError.Reset();
    GarageSelection = 0;
    // Keep the possessed pawn; StartFixture replaces track on world change and initializes
    // fresh combat resources, grid, race identities and randomized pickups.
}

bool AGreyboxRaceMode::RecordPickup(const FGuid& PickupId)
{
    const int64 Before=GetTestCredits();
    const bool Accepted=bCareerFixture?CareerSession.RecordValuePickup(RaceId,PlayerId,PickupId,15):
        Ledger.RecordValuePickup(RaceId,PlayerId,PickupId,15);
    if(Accepted)RewardNotice.Record(RagingRacer::ERewardNoticeKind::ValuePickup,Before,GetTestCredits(),Director.GetElapsed());
    return Accepted;
}

int32 AGreyboxRaceMode::GetUpgradePrice(RagingRacer::EUpgradeCategory Category) const
{
    return Career ? Career->GetProgress().GetUpgradePrice(SelectedWorld,SelectedVehicle,Category) : 0;
}

bool AGreyboxRaceMode::HasUpgrade(RagingRacer::EUpgradeCategory Category) const
{
    return Career && Career->GetProgress().GetUpgrades(SelectedVehicle).GetLevel(Category) > 0;
}

void AGreyboxRaceMode::PollGarage(const APlayerController* PC)
{
    using namespace RagingRacer;
    const bool Local = PC && PC->IsLocalController();
    const bool Up = Local && (PC->IsInputKeyDown(EKeys::Gamepad_DPad_Up) || PC->IsInputKeyDown(EKeys::Up));
    const bool Down = Local && (PC->IsInputKeyDown(EKeys::Gamepad_DPad_Down) || PC->IsInputKeyDown(EKeys::Down));
    const bool Confirm = Local && (PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Bottom) || PC->IsInputKeyDown(EKeys::Enter));
    const bool UpEdge = Up && !GarageUpHeld;
    const bool DownEdge = Down && !GarageDownHeld;
    const bool ConfirmEdge = Confirm && !GarageConfirmHeld;
    GarageUpHeld = Up;
    GarageDownHeld = Down;
    GarageConfirmHeld = Confirm;
    const bool Ready = bCareerFixture && !bCareerSaveBlocked && Career &&
        Career->IsReady() && Director.GetPhase() == ERacePhase::Finished;
    if (Ready && UpEdge != DownEdge)
        GarageSelection = (GarageSelection + (UpEdge ? GarageRowCount-1 : 1)) % GarageRowCount;
    const FKey Keys[] = {EKeys::F1,EKeys::F2,EKeys::F3,EKeys::F4};
    int32 Shortcut = INDEX_NONE;
    for (int32 I=0; I<4; ++I)
    {
        const bool Held = Local && PC->IsInputKeyDown(Keys[I]);
        if (Held && !UpgradeHeld[I] && Shortcut == INDEX_NONE) Shortcut = I;
        UpgradeHeld[I] = Held;
    }
    if (!Ready) return;
    if (Shortcut != INDEX_NONE)
    {
        GarageSelection = Shortcut;
        PurchaseGarageUpgrade(Shortcut);
    }
    else if (ConfirmEdge && !UpEdge && !DownEdge) PurchaseGarageUpgrade(GarageSelection);
}

void AGreyboxRaceMode::PurchaseGarageUpgrade(int32 Index)
{
    using namespace RagingRacer;
    if (Index < 0 || Index >= GarageRowCount || !bCareerFixture || bCareerSaveBlocked ||
        !Career || !Career->IsReady() || Director.GetPhase() != ERacePhase::Finished) return;
    if (Index == 17)
    {
        const auto Status=Career->SelectDriver(NextDriverId(SelectedDriver));
        if(Status==ESaveStatus::Valid)
        {
            SelectedDriver=Career->GetProgress().GetDriverId();
            GarageFeedback=TEXT("Driver selected and saved");
        }
        else
        {
            bCareerSaveBlocked=!Career->IsReady();
            GarageFeedback=TEXT("Driver selection save failed");
        }
        return;
    }
    if (Index == 6)
    {
        const FString Candidate = NextGreyboxSelection(Career->GetProgress(),SelectedWorld,SelectedVehicle,true);
        if (Candidate == SelectedWorld)
        {
            GarageFeedback = TEXT("No other qualified world");
            return;
        }
        SelectedWorld = Candidate;
        GarageFeedback = TEXT("World selected for next race");
        return;
    }
    if (Index == 5)
    {
        const FString Candidate = NextGreyboxSelection(Career->GetProgress(),SelectedWorld,SelectedVehicle,false);
        if (Candidate == SelectedVehicle)
        {
            GarageFeedback = TEXT("No other owned chassis");
            return;
        }
        SelectedVehicle = Candidate;
        GarageFeedback = TEXT("Vehicle selected for next race");
        return;
    }
    // Dealer access remains qualification-gated.
    if (Index == 4 && (!IsNextWorldUnlocked() || OwnsNextVehicle()))
    {
        GarageFeedback = OwnsNextVehicle() ? TEXT("Cryo-Fang already owned") : TEXT("Qualify for P02 first");
        return;
    }
    if (Index == 7 && (!IsThirdWorldUnlocked() || OwnsThirdVehicle()))
    {
        GarageFeedback = OwnsThirdVehicle() ? TEXT("Mire-Crusher already owned") : TEXT("Qualify for P03 first");
        return;
    }
    if (Index == 8 && (!IsFourthWorldUnlocked() || OwnsFourthVehicle()))
    {
        GarageFeedback = OwnsFourthVehicle() ? TEXT("Magma-Breaker already owned") : TEXT("Qualify for P04 first");
        return;
    }
    if (Index == 9 && (!IsFifthWorldUnlocked() || OwnsFifthVehicle()))
    {
        GarageFeedback = OwnsFifthVehicle() ? TEXT("Hydro-Dart already owned") : TEXT("Qualify for P05 first");
        return;
    }
    if (Index == 10 && (!IsSixthWorldUnlocked() || OwnsSixthVehicle()))
    {
        GarageFeedback = OwnsSixthVehicle() ? TEXT("Gale-Phantom already owned") : TEXT("Qualify for P06 first");
        return;
    }
    if (Index == 11 && (!IsSeventhWorldUnlocked() || OwnsSeventhVehicle()))
    {
        GarageFeedback = OwnsSeventhVehicle() ? TEXT("Acid-Runner already owned") : TEXT("Qualify for P07 first");
        return;
    }
    if (Index == 12 && (!IsEighthWorldUnlocked() || OwnsEighthVehicle()))
    {
        GarageFeedback = OwnsEighthVehicle() ? TEXT("Gravity-Titan already owned") : TEXT("Qualify for P08 first");
        return;
    }
    if (Index == 13 && (!IsNinthWorldUnlocked() || OwnsNinthVehicle()))
    {
        GarageFeedback = OwnsNinthVehicle() ? TEXT("Spore-Stalker already owned") : TEXT("Qualify for P09 first");
        return;
    }
    if (Index == 14 && (!IsTenthWorldUnlocked() || OwnsTenthVehicle()))
    {
        GarageFeedback = OwnsTenthVehicle() ? TEXT("Canyon-Wraith already owned") : TEXT("Qualify for P10 first");
        return;
    }
    if (Index == 15 && (!IsEleventhWorldUnlocked() || OwnsEleventhVehicle()))
    {
        GarageFeedback = OwnsEleventhVehicle() ? TEXT("Zero-G Striker already owned") : TEXT("Qualify for P11 first");
        return;
    }
    if (Index == 16 && (!IsTwelfthWorldUnlocked() || OwnsTwelfthVehicle()))
    {
        GarageFeedback = OwnsTwelfthVehicle() ? TEXT("Neon-Bastion already owned") : TEXT("Qualify for P12 first");
        return;
    }
    const auto Status = Index == 16 ? Career->PurchaseVehicle(TEXT("P12"),TEXT("V12")) : Index == 15 ? Career->PurchaseVehicle(TEXT("P11"),TEXT("V11")) : Index == 14 ? Career->PurchaseVehicle(TEXT("P10"),TEXT("V10")) : Index == 13 ? Career->PurchaseVehicle(TEXT("P09"),TEXT("V09")) : Index == 12 ? Career->PurchaseVehicle(TEXT("P08"),TEXT("V08")) : Index == 11 ? Career->PurchaseVehicle(TEXT("P07"),TEXT("V07")) : Index == 10 ? Career->PurchaseVehicle(TEXT("P06"),TEXT("V06")) : Index == 9 ? Career->PurchaseVehicle(TEXT("P05"),TEXT("V05")) : Index == 8 ? Career->PurchaseVehicle(TEXT("P04"),TEXT("V04")) : Index == 7 ? Career->PurchaseVehicle(TEXT("P03"),TEXT("V03")) : Index == 4 ?
        Career->PurchaseVehicle(TEXT("P02"),TEXT("V02")) :
        Career->PurchaseUpgrade(SelectedWorld,SelectedVehicle,static_cast<EUpgradeCategory>(Index));
    if (Status == ESaveStatus::Valid) GarageFeedback = Index == 16 ? TEXT("Neon-Bastion purchased and saved") : Index == 15 ? TEXT("Zero-G Striker purchased and saved") : Index == 14 ? TEXT("Canyon-Wraith purchased and saved") : Index == 13 ? TEXT("Spore-Stalker purchased and saved") : Index == 12 ? TEXT("Gravity-Titan purchased and saved") : Index == 11 ? TEXT("Acid-Runner purchased and saved") : Index == 10 ? TEXT("Gale-Phantom purchased and saved") : Index == 9 ? TEXT("Hydro-Dart purchased and saved") : Index == 8 ? TEXT("Magma-Breaker purchased and saved") : Index == 7 ? TEXT("Mire-Crusher purchased and saved") : Index == 4 ? TEXT("Cryo-Fang purchased and saved") : TEXT("Upgrade purchased and saved");
    else if (Status == ESaveStatus::Invalid) GarageFeedback = TEXT("Maximum level or insufficient credits");
    else
    {
        bCareerSaveBlocked = true;
        GarageFeedback = TEXT("Purchase save failed - reload profile before continuing");
    }
}
