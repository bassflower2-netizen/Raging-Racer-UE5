#include "RacerPawn.h"
#include "PrototypeVehicleAudio.h"
#include "PrototypeWorldAudio.h"
#include "PrototypeSpatialAudio.h"
#include "Sound/SoundAttenuation.h"
#include "PrototypeVisualPalette.h"
#include "PrototypeChassisVisual.h"
#include "PrototypeChassisMaterial.h"
#include "PrototypeCombatGeometry.h"
#include "DefinedSurfaceTuning.h"
#include "LocalSurfaceComposition.h"
#include "DriverTactics.h"
#include "RivalCombatPolicy.h"
#include "CollisionDamageRules.h"
#include "VolcanicHeatRules.h"
#include "MagmaCombatRules.h"
#include "AeolusWindRules.h"
#include "CorrosiaRules.h"
#include "BaryonGravityRules.h"
#include "RubiconRules.h"
#include "SeleneRules.h"
#include "AethelgardRules.h"
#include "NeonCombatRules.h"
#include "CanyonCombatRules.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundWaveProcedural.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "UObject/ConstructorHelpers.h"
#include "VehicleActionComponent.h"
#include "VehicleActionInput.h"
#include "LocalDriveInput.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "CollisionQueryParams.h"
#include "DrawDebugHelpers.h"
#include "GreyboxHazard.h"
#include "RearHazardRules.h"
#include "GreyboxProjectile.h"
#include "VehicleCombatComponent.h"

ARacerPawn::ARacerPawn()
{
    PrimaryActorTick.bCanEverTick = false;
    Hull = CreateDefaultSubobject<USphereComponent>(TEXT("Hull"));
    SetRootComponent(Hull);
    Hull->InitSphereRadius(110);
    Hull->SetCollisionProfileName(TEXT("Pawn"));
    Hull->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
    Hull->SetSimulatePhysics(false);
    Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    Body->SetupAttachment(Hull);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    ChassisBox=Cube.Object;ChassisCylinder=Cylinder.Object;ChassisSphere=Sphere.Object;
    // Body is a unit-scale visual parent. Unused pool entries have no mesh,
    // so recursive visibility changes on respawn cannot reveal old parts.
    Body->SetGenerateOverlapEvents(false);
    for(int32 I=0;I<RagingRacer::PrototypeChassisPartLimit;++I)
    {
        auto* Part=CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("ChassisPart%02d"),I));
        Part->SetupAttachment(Body);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetGenerateOverlapEvents(false);
        Part->SetCanEverAffectNavigation(false);
        ChassisParts.Add(Part);
    }
    for(int32 I=0;I<4;++I)
    {
        auto* Part=CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("ActionVisual%02d"),I));
        Part->SetupAttachment(Body);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetGenerateOverlapEvents(false);
        Part->SetCanEverAffectNavigation(false);
        Part->SetCastShadow(false);
        ActionVisualParts.Add(Part);
    }
    for(int32 I=0;I<RagingRacer::GroundVisualLimit;++I)
    {
        auto* Part=CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("GroundVisual%02d"),I));
        Part->SetupAttachment(Body);
        Part->SetAbsolute(true,true,true);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetGenerateOverlapEvents(false);
        Part->SetCanEverAffectNavigation(false);
        Part->SetCastShadow(false);
        GroundVisualParts.Add(Part);
    }
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(Hull);
    Camera->SetAbsolute(false,true,false);
    Camera->SetRelativeLocation(FVector(0,0,1400));
    Camera->SetRelativeRotation(FRotator(-90,0,0));
    Camera->bUsePawnControlRotation = false;
    Camera->SetFieldOfView(90.0f);
    Actions = CreateDefaultSubobject<UVehicleActionComponent>(TEXT("Actions"));
    Combat = CreateDefaultSubobject<UVehicleCombatComponent>(TEXT("Combat"));
}

void ARacerPawn::ApplyPrototypeLivery(int32 Slot)
{
    using namespace RagingRacer;
    FPrototypeChassis Visual;
    FChassisFinishProfile FinishProfile;
    if(!BuildPrototypeChassis(ActiveVehicleId,Visual)||!ResolveChassisFinishProfile(ActiveVehicleId,FinishProfile))return;
    ActiveChassisVisual=Visual;
    CachedDamageVisualBand=0;
    DriveVisual.Reset();DriveVisualAccumulator=0;
    bool Painted=false;
    for(int32 I=0;I<ChassisParts.Num();++I)
    {
        auto* Mesh=ChassisParts[I].Get();
        if(!IsValid(Mesh))continue;
        if(I>=Visual.Parts.Num()){Mesh->SetStaticMesh(nullptr);continue;}
        const auto& P=Visual.Parts[I];
        UStaticMesh* Shape=P.Shape==EChassisShape::Cylinder?ChassisCylinder.Get():
            P.Shape==EChassisShape::Sphere?ChassisSphere.Get():ChassisBox.Get();
        if(!Shape)Shape=ChassisBox.Get();
        Mesh->SetStaticMesh(Shape);
        Mesh->SetRelativeLocation(P.Location);
        Mesh->SetRelativeRotation(FRotator(P.Pitch,P.Yaw,P.Roll));
        Mesh->SetRelativeScale3D(P.Size/100.0);
        const auto Finish=ChassisPartFinish(Visual,FinishProfile,P.Color);
        const FLinearColor Tint=P.Color==EChassisColor::RaceMarker?PrototypeRacerColor(Slot):
            FLinearColor(float(Finish.Tint.X),float(Finish.Tint.Y),float(Finish.Tint.Z));
        if(TintPrototypeMesh(Mesh,0,Tint))
        {
            Painted=true;
            ApplyPrototypeFinishScalars(Mesh,0,Finish.Roughness,Finish.Metallic);
        }
    }
    if(!Painted)UE_LOG(LogTemp,Warning,TEXT("Prototype livery unavailable; retaining base material"));
}

void ARacerPawn::ApplyDriveVisualPose()
{
    using namespace RagingRacer;
    for(int32 I=0;I<ActiveChassisVisual.Parts.Num()&&I<ChassisParts.Num();++I)
    {
        FDriveVisualPose Pose;
        if(!SampleDriveVisualPose(ActiveChassisVisual.Parts[I],DriveVisual,Pose))continue;
        if(auto* Mesh=ChassisParts[I].Get())
        {
            Mesh->SetRelativeLocation(Pose.Location);
            Mesh->SetRelativeRotation(FRotator(Pose.Pitch,Pose.Yaw,Pose.Roll));
            Mesh->SetRelativeScale3D(Pose.Size/100.);
        }
    }
}

void ARacerPawn::UpdateDamageLivery(int32 Band)
{
    using namespace RagingRacer;
    if(Band==CachedDamageVisualBand)return;
    CachedDamageVisualBand=Band;
    for(int32 I=0;I<ActiveChassisVisual.Parts.Num()&&I<ChassisParts.Num();++I)
    {
        const auto& Part=ActiveChassisVisual.Parts[I];
        if(Part.Color!=EChassisColor::Body&&Part.Color!=EChassisColor::Accent)continue;
        const auto Color=DamageLiveryColor(Part.Color==EChassisColor::Body?
            ActiveChassisVisual.MainColor:ActiveChassisVisual.AccentColor,Band);
        if(auto* Mesh=ChassisParts[I].Get())
            TintPrototypeMesh(Mesh,0,FLinearColor(float(Color.X),float(Color.Y),float(Color.Z)));
    }
}

void ARacerPawn::ClearGroundVisuals()
{
    GroundVisual.Clear();GroundVisualAccumulator=0;
    for(auto& Mesh:GroundVisualParts)if(IsValid(Mesh.Get())&&Mesh->GetStaticMesh())Mesh->SetStaticMesh(nullptr);
}

void ARacerPawn::UpdateGroundVisuals(const FVector& Previous,const FVector& Current,double Seconds,bool Braking)
{
    using namespace RagingRacer;
    GroundVisual.Advance(Seconds);
    GroundVisualAccumulator+=Seconds;
    if(GroundVisualAccumulator<.10)return;
    GroundVisualAccumulator=0;
    const int32 DamageBand=DamageVisualBand(GetRaceHealth(),GetMaxRaceHealth());
    UpdateDamageLivery(DamageBand);
    const auto Smoke=DamageSmokeProfile(DamageBand);
    if(Smoke.Kind!=EGroundVisualKind::None)
    {
        const FVector Origin=Current-GetActorForwardVector()*55+FVector(0,0,35);
        const int32 SmokeIndex=GroundVisual.Emit(Smoke,Origin,GetActorRotation().Yaw);
        if(GroundVisualParts.IsValidIndex(SmokeIndex))
            if(auto* Mesh=GroundVisualParts[SmokeIndex].Get())
            {
                Mesh->SetStaticMesh(ChassisSphere?ChassisSphere.Get():ChassisBox.Get());
                TintPrototypeMesh(Mesh,0,FLinearColor(float(Smoke.Color.X),float(Smoke.Color.Y),float(Smoke.Color.Z)));
            }
    }
    const double Speed=FVector::Dist2D(Previous,Current)/Seconds;
    const bool Grounded=!Jump.IsAirborne()&&FMath::Abs(Current.Z-GaleDeckZ)<3;
    const auto Profile=GroundVisualProfile(GroundVisualWorld,ActiveVehicleId,bDefinedIce,bDefinedMud,GetWaterDepth(),Braking,Speed,Grounded);
    if(Profile.Kind!=EGroundVisualKind::None)
    {
        const FVector Heading=GetActorForwardVector(),Side=GetActorRightVector();
        for(double Sign:{-1.,1.})
        {
            FVector P=Current-Heading*55+Side*(Sign*48);
            P.Z=Profile.Rising?20:5;
            const int32 I=GroundVisual.Emit(Profile,P,GetActorRotation().Yaw);
            if(GroundVisualParts.IsValidIndex(I))
                if(auto* Mesh=GroundVisualParts[I].Get())
                {
                    Mesh->SetStaticMesh(Profile.Rising&&ChassisSphere?ChassisSphere.Get():ChassisBox.Get());
                    TintPrototypeMesh(Mesh,0,FLinearColor(float(Profile.Color.X),float(Profile.Color.Y),float(Profile.Color.Z)));
                }
        }
    }
    for(int32 I=0;I<GroundVisualParts.Num();++I)
    {
        auto* Mesh=GroundVisualParts[I].Get();
        if(!IsValid(Mesh))continue;
        const auto* M=GroundVisual.Get(I);
        FVector P,Size;
        if(!M||!SampleGroundVisual(*M,P,Size))
        {if(Mesh->GetStaticMesh())Mesh->SetStaticMesh(nullptr);continue;}
        Mesh->SetWorldLocationAndRotation(P,FRotator(0,M->Yaw,0));
        Mesh->SetWorldScale3D(Size/100.);
    }
}

void ARacerPawn::ClearActionVisuals()
{
    ActionVisual.Clear();
    for(auto& Mesh:ActionVisualParts)if(IsValid(Mesh.Get()))Mesh->SetStaticMesh(nullptr);
}

void ARacerPawn::BeginActionVisual(RagingRacer::EActionSlot Slot)
{
    using namespace RagingRacer;
    const int32 I=static_cast<int32>(Slot);
    if(!ActionVisualParts.IsValidIndex(I)||!IsValid(ActionVisualParts[I].Get())||
        FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke"))||
        FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke")))return;
    if(!ResolveActionVisual(ActiveVehicleId,Slot,ActionVisualProfiles[I]))return;
    const auto& P=ActionVisualProfiles[I];
    if(!ActionVisual.Begin(Slot,P))return;
    // Cloak activation itself must never reveal an AI vehicle.
    if(!IsRaceBodyVisible()||(!IsPlayerControlled()&&Actions->GetEffects().HasEffect(EEffectKind::TargetCloak)))return;
    auto* Mesh=ActionVisualParts[I].Get();
    UStaticMesh* Shape=P.Shape==EActionVisualShape::Sphere?ChassisSphere.Get():
        P.Shape==EActionVisualShape::Cylinder?ChassisCylinder.Get():ChassisBox.Get();
    if(!Shape)Shape=ChassisBox.Get();
    Mesh->SetStaticMesh(Shape);
    FActionVisualPose Pose;
    if(SampleActionVisualPose(Slot,P,ActionVisual.GetRemaining(Slot),Pose))
    {
        Mesh->SetRelativeLocation(Pose.Location);
        Mesh->SetRelativeScale3D(Pose.Size/100.);
    }
    TintPrototypeMesh(Mesh,0,FLinearColor(float(P.Color.X),float(P.Color.Y),float(P.Color.Z)));
}

void ARacerPawn::UpdateActionVisuals(double Seconds)
{
    using namespace RagingRacer;
    ActionVisual.Advance(Seconds);
    const bool Visible=bDriveEligible&&IsRaceBodyVisible()&&
        (IsPlayerControlled()||!Actions->GetEffects().HasEffect(EEffectKind::TargetCloak));
    for(int32 I=0;I<ActionVisualParts.Num();++I)
    {
        auto* Mesh=ActionVisualParts[I].Get();
        if(!IsValid(Mesh)||!Mesh->GetStaticMesh())continue;
        const auto Slot=static_cast<EActionSlot>(I);
        // Removing the mesh rather than toggling visibility prevents a
        // recursive Body visibility update from reviving expired effects.
        if(!ActionVisual.IsVisible(Slot,ActionVisualProfiles[I],Actions->GetEffects().IsActive(Slot),Visible))
        {
            Mesh->SetStaticMesh(nullptr);
            continue;
        }
        FActionVisualPose Pose;
        if(SampleActionVisualPose(Slot,ActionVisualProfiles[I],ActionVisual.GetRemaining(Slot),Pose))
        {
            Mesh->SetRelativeLocation(Pose.Location);
            Mesh->SetRelativeScale3D(Pose.Size/100.);
        }
    }
}

bool ARacerPawn::IsRaceBodyVisible() const
{
    return Body && Body->IsVisible();
}

void ARacerPawn::TogglePrototypeCamera()
{
    if(!Camera || !IsPlayerControlled())return;
    SetPrototypeCamera(!bHeadingCamera);
}

void ARacerPawn::SetPrototypeCamera(bool bHeading)
{
    // Applying unchanged menu settings must not snap the camera on resume.
    if(!Camera || bHeadingCamera==bHeading)return;
    bHeadingCamera=bHeading;
    Camera->SetAbsolute(false,!bHeadingCamera,false);
    CameraFraming.Reset();
    Camera->SetFieldOfView(float(CameraFraming.GetFieldOfView()));
    Camera->SetWorldLocation(GetActorLocation()+CameraFraming.GetOffset(bHeadingCamera));
    // World-aligned overhead remains the original default. In the alternate
    // mode the view rotates with the chassis, while remaining overhead.
    Camera->SetRelativeRotation(FRotator(-90,0,0));
}

void ARacerPawn::UpdateFinishCamera(double Age)
{
    if(!Camera||!IsLocallyControlled()||!IsPlayerControlled())return;
    RagingRacer::FFinishCameraFrame Frame;
    if(!RagingRacer::ReadFinishCameraFrame(CameraFraming.GetOffset(bHeadingCamera),CameraFraming.GetFieldOfView(),Age,Frame))return;
    Camera->SetWorldLocation(GetActorLocation()+Frame.Offset);
    Camera->SetFieldOfView(float(Frame.FieldOfView));
}

void ARacerPawn::RestoreDrivingCamera()
{
    if(!Camera||!IsLocallyControlled()||!IsPlayerControlled())return;
    Camera->SetWorldLocation(GetActorLocation()+CameraFraming.GetOffset(bHeadingCamera));
    Camera->SetFieldOfView(float(CameraFraming.GetFieldOfView()));
}

void ARacerPawn::UpdatePrototypeCamera(double Seconds,double Brake)
{
    if(!Camera || !IsLocallyControlled() || !IsPlayerControlled())return;
    CameraFraming.Advance(GetVelocity(),Seconds,Brake);
    Camera->SetFieldOfView(float(CameraFraming.GetFieldOfView()));
    Camera->SetWorldLocation(GetActorLocation()+CameraFraming.GetOffset(bHeadingCamera));
}

void ARacerPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    StopEngineAudio();
    StopAmbientAudio();
    StopOneShotAudio();
    ResetMusicPlaylist();
    Super::EndPlay(EndPlayReason);
}

void ARacerPawn::SetRaceAudioEnabled(bool bEnabled)
{
    bRaceAudioEnabled=bEnabled;
    if(!bEnabled){StopEngineAudio();StopAmbientAudio();StopOneShotAudio();PauseMusicAudio();}
}

void ARacerPawn::SetRaceAudioVolume(float Volume)
{
    RaceAudioVolume=FMath::Clamp(Volume,0.f,1.f);
    if(RaceAudioVolume<=0){StopEngineAudio();StopAmbientAudio();StopOneShotAudio();PauseMusicAudio();}
}

void ARacerPawn::SetRaceAudioMix(const RagingRacer::FRaceAudioMix& Mix)
{
    using namespace RagingRacer;
    RaceAudioMix=Mix;
    if(Mix.Gain(EAudioChannel::Engine)<=0)StopEngineAudio();
    if(Mix.Gain(EAudioChannel::Ambient)<=0)StopAmbientAudio();
    if(Mix.Gain(EAudioChannel::Effects)<=0)StopOneShotAudio();
    if(Mix.Gain(EAudioChannel::Music)<=0)PauseMusicAudio();
}

bool ARacerPawn::CanPlayRaceAudio() const
{
    return bRaceAudioEnabled && RaceAudioVolume>0 && IsLocallyControlled() && IsPlayerControlled() && GetWorld() &&
        GetNetMode()!=NM_DedicatedServer &&
        !FParse::Param(FCommandLine::Get(),TEXT("nosound")) &&
        !FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke")) &&
        !FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke"));
}

double ARacerPawn::GetRaceAudioGain(RagingRacer::EAudioChannel Channel) const
{
    using namespace RagingRacer;
    if(IsPlayerControlled())return CanPlayRaceAudio()?MixedRaceAudioGain(RaceAudioVolume,1.,RaceAudioMix,Channel):0.;
    if(!GetWorld()||!bRaceAudioEnabled||!bDriveEligible||IsCloaked()||!IsRaceBodyVisible())return 0.;
    const auto* PC=GetWorld()->GetFirstPlayerController();
    const auto* Listener=PC?Cast<ARacerPawn>(PC->GetPawn()):nullptr;
    if(!IsValid(Listener)||!Listener->CanPlayRaceAudio())return 0.;
    return MixedRaceAudioGain(Listener->RaceAudioVolume,RivalAudioGain(FVector::Dist2D(GetActorLocation(),Listener->GetActorLocation()),true),Listener->RaceAudioMix,Channel);
}

UAudioComponent* ARacerPawn::SpawnRaceAudio(USoundWaveProcedural* Wave,float Volume)
{
    if(!IsValid(Wave)||Volume<=0)return nullptr;
    if(IsPlayerControlled())
        return UGameplayStatics::SpawnSound2D(this,Wave,Volume,1.f,0.f,nullptr,false,false);
    // Attach before playback; UE handles stereo spatialization. Manual planar
    // gain avoids the overhead camera's height artificially muting rivals.
    auto* Audio=NewObject<UAudioComponent>(this);
    if(!IsValid(Audio))return nullptr;
    AddInstanceComponent(Audio);
    Audio->SetupAttachment(GetRootComponent());
    Audio->bAutoActivate=false;
    Audio->bAutoDestroy=false;
    Audio->bAllowSpatialization=true;
    Audio->bOverrideAttenuation=true;
    Audio->AttenuationOverrides.bAttenuate=false;
    Audio->AttenuationOverrides.bSpatialize=true;
    Audio->SetSound(Wave);
    Audio->SetVolumeMultiplier(Volume);
    Audio->RegisterComponent();
    if(!Audio->IsRegistered()){Audio->DestroyComponent();return nullptr;}
    Audio->Play();
    return Audio;
}

void ARacerPawn::StopOneShotAudio()
{
    for(auto& Audio:OneShotAudio)if(IsValid(Audio.Get()))
    {Audio->Stop();Audio->DestroyComponent();}
    OneShotAudio.Reset();
}

void ARacerPawn::PlayLocalRaceSound(RagingRacer::ERaceSound Sound,double Strength)
{
    using namespace RagingRacer;
    if(!FMath::IsFinite(Strength))return;
    const double Gain=GetRaceAudioGain(EAudioChannel::Effects)*FMath::Clamp(Strength,0.,1.);
    if(Gain<=0)return;
    if(!IsPlayerControlled()&&Sound!=ERaceSound::Forward&&Sound!=ERaceSound::Rear&&
        Sound!=ERaceSound::Special&&Sound!=ERaceSound::Defense)return;
    OneShotAudio.RemoveAll([](const TObjectPtr<UAudioComponent>& A){return !IsValid(A.Get());});
    if(OneShotAudio.Num()>=RaceOneShotLimit)return;
    TArray<int16> PCM;
    const int32 S=static_cast<int32>(Sound);
    const int32 First=static_cast<int32>(ERaceSound::Forward);
    const int32 Last=static_cast<int32>(ERaceSound::Defense);
    if(S>=First&&S<=Last)
    {
        if(!MakeVehicleActionSound(ActiveVehicleId,static_cast<EActionSlot>(S-First),PCM)&&!MakeRaceSound(Sound,PCM))return;
    }
    else if(!MakeRaceSound(Sound,PCM))return;
    auto* Wave=NewObject<USoundWaveProcedural>(this);
    Wave->SetSampleRate(RaceAudioSampleRate);
    Wave->NumChannels=1;
    Wave->Duration=static_cast<float>(PCM.Num())/RaceAudioSampleRate;
    Wave->bLooping=false;
    Wave->QueueAudio(reinterpret_cast<const uint8*>(PCM.GetData()),PCM.Num()*sizeof(int16));
    // Explicit cleanup even if a procedural wave does not signal natural completion.
    auto* Audio=SpawnRaceAudio(Wave,float((IsPlayerControlled()?.45:.24)*Gain));
    if(!IsValid(Audio))return;
    OneShotAudio.Add(Audio);
    FTimerHandle Handle;
    GetWorld()->GetTimerManager().SetTimer(Handle,FTimerDelegate::CreateWeakLambda(Audio,[Audio]()
    {
        Audio->Stop();Audio->DestroyComponent();
    }),Wave->Duration+.1f,false);
}

void ARacerPawn::StopEngineAudio()
{
    if(IsValid(EngineAudio.Get()))
    {
        EngineAudio->Stop();
        EngineAudio->DestroyComponent();
    }
    EngineAudio=nullptr;EngineWave=nullptr;
}

void ARacerPawn::UpdateEngineAudio()
{
    using namespace RagingRacer;
    const double Gain=GetRaceAudioGain(EAudioChannel::Engine);
    if(!IsPlayerControlled()&&GetRaceAudioGain(EAudioChannel::Effects)<=0)StopOneShotAudio();
    if(!bDriveEligible||Gain<=0){StopEngineAudio();return;}
    if(!IsValid(EngineAudio.Get())||!IsValid(EngineWave.Get()))
    {
        StopEngineAudio();
        if(EnginePCM.IsEmpty()&&!MakeVehicleEngineSound(ActiveVehicleId,EnginePCM)&&!MakeRaceSound(ERaceSound::Engine,EnginePCM))return;
        EngineWave=NewObject<USoundWaveProcedural>(this);
        EngineWave->SetSampleRate(RaceAudioSampleRate);
        EngineWave->NumChannels=1;
        EngineWave->Duration=INDEFINITELY_LOOPING_DURATION;
        EngineWave->bLooping=false;
        for(int32 I=0;I<3;++I)
            EngineWave->QueueAudio(reinterpret_cast<const uint8*>(EnginePCM.GetData()),EnginePCM.Num()*sizeof(int16));
        EngineAudio=SpawnRaceAudio(EngineWave,float(.12*Gain));
        if(!IsValid(EngineAudio.Get())){StopEngineAudio();return;}
    }
    const int32 Bytes=EnginePCM.Num()*sizeof(int16);
    if(EngineWave->GetAvailableAudioByteCount()<Bytes*2)
        EngineWave->QueueAudio(reinterpret_cast<const uint8*>(EnginePCM.GetData()),Bytes);
    const double Speed=FMath::Clamp(GetVelocity().Size2D()/3000.0,0.0,1.0);
    FVehicleAudioProfile Profile;
    const double Range=ResolveVehicleAudio(ActiveVehicleId,Profile)?Profile.PitchRange:1.6;
    EngineAudio->SetPitchMultiplier(static_cast<float>(DriveEnginePitch(Speed,Range,DriveAudioLoad)));
    EngineAudio->SetVolumeMultiplier(float(DriveEngineVolume(Speed,DriveAudioLoad)*Gain*(IsPlayerControlled()?1.:.65)));
}

void ARacerPawn::StopAmbientAudio()
{
    if(IsValid(AmbientAudio.Get()))
    {
        AmbientAudio->Stop();
        AmbientAudio->DestroyComponent();
    }
    AmbientAudio=nullptr;AmbientWave=nullptr;
}

void ARacerPawn::UpdateAmbientAudio()
{
    using namespace RagingRacer;
    const double Gain=GetRaceAudioGain(EAudioChannel::Ambient);
    if(Gain<=0){StopAmbientAudio();return;}
    if(!bAmbientPrepared)
    {
        bAmbientPrepared=MakeWorldAmbientSound(GroundVisualWorld,AmbientPCM);
        if(!bAmbientPrepared)return;
    }
    // A valid silent profile (Selene-V) must never create a sound component.
    if(AmbientPCM.IsEmpty()){StopAmbientAudio();return;}
    if(!IsValid(AmbientAudio.Get())||!IsValid(AmbientWave.Get()))
    {
        StopAmbientAudio();
        AmbientWave=NewObject<USoundWaveProcedural>(this);
        AmbientWave->SetSampleRate(RaceAudioSampleRate);
        AmbientWave->NumChannels=1;
        AmbientWave->Duration=INDEFINITELY_LOOPING_DURATION;
        AmbientWave->bLooping=false;
        for(int32 I=0;I<2;++I)
            AmbientWave->QueueAudio(reinterpret_cast<const uint8*>(AmbientPCM.GetData()),AmbientPCM.Num()*sizeof(int16));
        AmbientAudio=UGameplayStatics::SpawnSound2D(this,AmbientWave,float(.14*Gain),1.f,0.f,nullptr,false,false);
        if(!IsValid(AmbientAudio.Get())){StopAmbientAudio();return;}
    }
    const int32 Bytes=AmbientPCM.Num()*sizeof(int16);
    if(AmbientWave->GetAvailableAudioByteCount()<Bytes)
        AmbientWave->QueueAudio(reinterpret_cast<const uint8*>(AmbientPCM.GetData()),Bytes);
    AmbientAudio->SetVolumeMultiplier(float(.14*Gain));
}

void ARacerPawn::PauseMusicAudio()
{
    if(IsValid(MusicAudio.Get())&&!bMusicPaused){MusicAudio->SetPaused(true);bMusicPaused=true;}
}

void ARacerPawn::StopMusicTrack()
{
    if(IsValid(MusicAudio.Get())){MusicAudio->Stop();MusicAudio->DestroyComponent();}
    MusicAudio=nullptr;MusicWave=nullptr;
    MusicFileBytes.Empty();MusicInfo={};MusicQueued=0;MusicDrainSeconds=0;bMusicPaused=false;
}

void ARacerPawn::ResetMusicPlaylist()
{
    StopMusicTrack();
    MusicFiles.Reset();MusicIndex=0;bMusicScanned=false;
}

bool ARacerPawn::StartNextMusicTrack(double Gain)
{
    using namespace RagingRacer;
    StopMusicTrack();
    if(!bMusicScanned)
    {
        bMusicScanned=true;
        const FString Directory=FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("Music"));
        IFileManager::Get().FindFiles(MusicFiles,*FPaths::Combine(Directory,TEXT("*.wav")),true,false);
        MusicFiles.Sort();
        if(MusicFiles.Num()>MusicTrackLimit)MusicFiles.SetNum(MusicTrackLimit);
    }
    const int32 Count=MusicFiles.Num();
    // Try at most one full pass; an empty or corrupt folder never retries
    // every simulation tick. No internet access or file copying.
    for(int32 Try=0;Try<Count;++Try)
    {
        const FString Name=MusicFiles[MusicIndex];
        MusicIndex=NextLocalMusicIndex(MusicIndex,Count);
        if(FPaths::GetCleanFilename(Name)!=Name)continue;
        const FString Path=FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("Music"),Name);
        const int64 Size=IFileManager::Get().FileSize(*Path);
        if(Size<44||Size>MusicFileLimit)continue;
        if(!FFileHelper::LoadFileToArray(MusicFileBytes,*Path)||!ParseLocalMusicWave(MusicFileBytes,MusicInfo))
        {MusicFileBytes.Reset();continue;}
        MusicWave=NewObject<USoundWaveProcedural>(this);
        MusicWave->SetSampleRate(MusicInfo.SampleRate);
        MusicWave->NumChannels=MusicInfo.Channels;
        MusicWave->Duration=INDEFINITELY_LOOPING_DURATION;
        MusicWave->bLooping=false;
        // Only a short portion of the current file is queued at once.
        const int32 Initial=FMath::Min(MusicInfo.DataBytes,MusicInfo.SampleRate*MusicInfo.Channels*2);
        MusicWave->QueueAudio(MusicFileBytes.GetData()+MusicInfo.DataOffset,Initial);
        MusicQueued=Initial;
        MusicAudio=UGameplayStatics::SpawnSound2D(this,MusicWave,float(.32*Gain),1.f,0.f,nullptr,false,false);
        if(IsValid(MusicAudio.Get()))return true;
        StopMusicTrack();
    }
    MusicFiles.Reset();MusicIndex=0;
    return false;
}

void ARacerPawn::UpdateMusicAudio(double Seconds)
{
    using namespace RagingRacer;
    const double Gain=GetRaceAudioGain(EAudioChannel::Music);
    if(Gain<=0){PauseMusicAudio();return;}
    if(!FMath::IsFinite(Seconds)||Seconds<=0)return;
    if(!IsValid(MusicAudio.Get())||!IsValid(MusicWave.Get()))
    {
        if(bMusicScanned&&MusicFiles.IsEmpty())return;
        if(!StartNextMusicTrack(Gain))return;
    }
    if(bMusicPaused){MusicAudio->SetPaused(false);bMusicPaused=false;}
    MusicAudio->SetVolumeMultiplier(float(.32*Gain));
    const int32 Block=MusicInfo.SampleRate*MusicInfo.Channels*2;
    const int32 Buffered=MusicWave->GetAvailableAudioByteCount();
    if(MusicQueued<MusicInfo.DataBytes&&Buffered<Block/2)
    {
        const int32 Count=FMath::Min(Block,MusicInfo.DataBytes-MusicQueued);
        MusicWave->QueueAudio(MusicFileBytes.GetData()+MusicInfo.DataOffset+MusicQueued,Count);
        MusicQueued+=Count;
    }
    if(MusicQueued==MusicInfo.DataBytes&&MusicWave->GetAvailableAudioByteCount()==0)
    {
        MusicDrainSeconds+=Seconds;
        if(MusicDrainSeconds>=.25)StartNextMusicTrack(Gain);
    }
    else MusicDrainSeconds=0;
}

void ARacerPawn::ResetDrive()
{
    Drive.Reset(GetActorRotation().Yaw);
    DriveAudioLoad={};SurfaceAudioCadence.Reset();
    DriveVisual.Reset();DriveVisualAccumulator=0;
    ClearActionVisuals();
    ClearGroundVisuals();
    ApplyDriveVisualPose();
    CameraFraming.Reset();
    if(Camera && IsPlayerControlled())
    {
        Camera->SetFieldOfView(float(CameraFraming.GetFieldOfView()));
        Camera->SetWorldLocation(GetActorLocation()+CameraFraming.GetOffset(bHeadingCamera));
    }
}

void ARacerPawn::ConfigureDefinedEnvironment(const RagingRacer::FTrackDefinition& Definition,
    const RagingRacer::FTrackRoadPlan& Road,const TArray<RagingRacer::FDefinedEnvironmentZone>& Zones)
{
    if(!HasAuthority() || (!RaceCourse.bAquatic && !RaceCourse.bWindy && !RaceCourse.bCorrosive && !RaceCourse.bGravity && !RaceCourse.bOrganic && !RaceCourse.bCanyon && !RaceCourse.bLunar && !RaceCourse.bUrban))return;
    EnvironmentDefinition=Definition;
    EnvironmentRoad=Road;
    EnvironmentZones=Zones;
    bDefinedEnvironment=true;
}

int32 ARacerPawn::GetWaterDepth() const
{
    // Query the live position for both driving and actions, including after respawn.
    return bDefinedEnvironment?RagingRacer::DefinedWaterDepthAt(EnvironmentDefinition,EnvironmentRoad,EnvironmentZones,GetActorLocation()):
        RaceCourse.WaterDepthAt(GetActorLocation());
}

double ARacerPawn::GetLocalGravity() const
{
    return bDefinedEnvironment?RagingRacer::DefinedGravityAt(EnvironmentDefinition,EnvironmentRoad,
        EnvironmentZones,GetActorLocation()):RaceCourse.GravityAt(GetActorLocation());
}

int32 ARacerPawn::GetLocalOrganicZone() const
{
    return bDefinedEnvironment?RagingRacer::DefinedOrganicZoneAt(EnvironmentDefinition,EnvironmentRoad,
        EnvironmentZones,GetActorLocation()):RaceCourse.OrganicZoneAt(GetActorLocation());
}

bool ARacerPawn::IsLocalGravel() const
{
    return bDefinedEnvironment?RagingRacer::IsDefinedGravel(EnvironmentDefinition,EnvironmentRoad,
        EnvironmentZones,GetActorLocation()):RaceCourse.IsGravel(GetActorLocation());
}

double ARacerPawn::GetLunarGravity() const
{
    return bDefinedEnvironment && RaceCourse.bLunar?
        RagingRacer::DefinedLunarGravityAt(EnvironmentDefinition,EnvironmentRoad,EnvironmentZones,GetActorLocation()):
        RaceCourse.LunarGravityAt(GetActorLocation());
}

int32 ARacerPawn::GetUrbanZone() const
{
    return bDefinedEnvironment?RagingRacer::DefinedUrbanZoneAt(EnvironmentDefinition,EnvironmentRoad,
        EnvironmentZones,GetActorLocation()):RaceCourse.UrbanZoneAt(GetActorLocation());
}

RagingRacer::FArcadeDriveTuning ARacerPawn::GetEffectiveDriveTuning() const
{
    using namespace RagingRacer;
    const bool Anchor=Actions->GetEffects().HasEffect(EEffectKind::GravityStability);
    FLocalSurfaceContext Local;
    Local.Ice=bDefinedIce;Local.Mud=bDefinedMud;
    Local.WaterDepth=GetWaterDepth();
    Local.Gravity=Impairments.GravityImpairment.Gravity(GetLocalGravity(),Anchor);
    Local.LunarGravity=GetLunarGravity();
    Local.UrbanZone=GetUrbanZone();Local.OrganicZone=GetLocalOrganicZone();
    Local.Gravel=IsLocalGravel();Local.Anchor=Anchor;
    Local.MudResistance=Actions->GetEffects().HasEffect(EEffectKind::MudResistance);
    auto EffectiveTuning=ComposeDriveTuning(Tuning,ComposeLocalSurface(Surface,ActiveVehicleId,Local),RaceUpgrades);
    if (Actions->GetEffects().HasEffect(RagingRacer::EEffectKind::GripBoost))
        EffectiveTuning.Grip *= 1.5;
    if (Actions->GetEffects().HasEffect(RagingRacer::EEffectKind::Acceleration))
    {
        EffectiveTuning = ActiveVehicleId==TEXT("V12") ? ApplyUrbanDash(EffectiveTuning) : ApplyAccelerationAbility(EffectiveTuning,ActiveVehicleId == TEXT("V04"));
    }
    EffectiveTuning = ApplyHydroJet(EffectiveTuning,GetWaterDepth(),Actions->GetEffects().HasEffect(EEffectKind::WaterPropulsion));
    Impairments.ApplyToDrive(EffectiveTuning);
    return ApplyDriverDrive(EffectiveTuning,FindDriver(ActiveDriverId));
}

bool ARacerPawn::StepDrive(const RagingRacer::FArcadeDriveInput& Input, double Seconds,
    FVector& OutPrevious, FVector& OutCurrent, double& OutMotionFraction)
{
    if (!HasAuthority() || !bDriveEligible)return false;
    const FVector Wind=bDefinedEnvironment?
        RagingRacer::DefinedWindAcceleration(EnvironmentDefinition,EnvironmentRoad,EnvironmentZones,
            GetActorLocation(),EnvironmentTime,Surface.WindExposure):
        RagingRacer::WindAcceleration(RaceCourse,GetActorLocation(),EnvironmentTime,Surface.WindExposure);
    if (!Drive.Step(Input,GetEffectiveDriveTuning(),Seconds,Wind))return false;
    DiscardPendingCollisionDamage();
    UpdateRespawnCollision();
    OutPrevious = GetActorLocation();
    SetActorRotation(FRotator(0,Drive.GetYaw(),0));
    FHitResult Hit;
    FVector Delta=Drive.GetVelocity()*Seconds;
    if (ActiveVehicleId==TEXT("V06"))
        Delta.Z=RagingRacer::GaleVerticalDelta(GetActorLocation().Z,Actions->GetEffects().HasEffect(RagingRacer::EEffectKind::VerticalLift),Seconds);
    double LandingSpeed=0;
    const double LunarGravity=GetLunarGravity();
    if (ActiveVehicleId==TEXT("V11"))
    {
        if (LunarGravity>.16) bLunarLaunchUsed=false;
        if (!Jump.IsAirborne() && RagingRacer::CanLunarLaunch(LunarGravity,GetVelocity().Size2D(),bLunarLaunchUsed))
        {
            bLunarLaunchUsed=Jump.Start(350);
        }
    }
    const bool bJumping=(ActiveVehicleId==TEXT("V10") || ActiveVehicleId==TEXT("V11")) && Jump.IsAirborne();
    if (bJumping)
    {
        Jump.Advance(Seconds,LandingSpeed,LunarGravity,bRCSReturn);
        Delta.Z=RagingRacer::GaleDeckZ+Jump.GetHeight()-GetActorLocation().Z;
    }
    AddActorWorldOffset(Delta,true,&Hit);
    if (bJumping)
    {
        Jump.Reconcile(GetActorLocation().Z-RagingRacer::GaleDeckZ,Hit.bBlockingHit);
        if (!Jump.IsAirborne())
        {
            if (LandingSpeed>0 && !bRCSReturn)
                PendingLandingDamage=RagingRacer::LandingDamage(LandingSpeed,ActiveVehicleId==TEXT("V11")?.6:.4);
            bRCSReturn=false;
        }
    }
    OutCurrent = GetActorLocation();
    OutMotionFraction = Hit.bBlockingHit ? FMath::Clamp(double(Hit.Time),0.0,1.0) : 1.0;
    if (Hit.bBlockingHit)
    {
        if (!Hit.bStartPenetrating && CollisionCooldown <= 0)
        {
            // Damage is deferred until the coordinator settles motion events.
            // Only the moving pawn is charged, with no opponent credit attribution.
            const double Amount = RagingRacer::CollisionDamage(Drive.GetVelocity(),Hit.Normal);
            if (Amount > 0) PendingCollision = {Amount,RagingRacer::TrackImpactKind(Hit.GetComponent() && Hit.GetComponent()->ComponentHasTag(TEXT("OrganicRoot"))),
                RagingRacer::CollisionDirection(GetActorForwardVector(),Hit.Normal)};
        }
        Drive.ResolveWall(Hit.Normal);
    }
    RagingRacer::AdvanceDriveAudioLoad(DriveAudioLoad,Input,Seconds);
    if(IsPlayerControlled()&&CanPlayRaceAudio()&&SurfaceAudioCadence.Ready(Seconds))
    {
        RagingRacer::ERaceSound SurfaceCue;
        double Strength=0;
        const bool Grounded=!Jump.IsAirborne()&&FMath::Abs(OutCurrent.Z-RagingRacer::GaleDeckZ)<3;
        if(RagingRacer::SelectSurfaceSound(GroundVisualWorld,ActiveVehicleId,bDefinedIce,bDefinedMud,
            GetWaterDepth(),Grounded,Drive.GetVelocity().Size2D(),
            FVector::DotProduct(Drive.GetVelocity(),GetActorRightVector()),Input.Brake,SurfaceCue,Strength))
        {
            PlayLocalRaceSound(SurfaceCue,Strength);
            SurfaceAudioCadence.MarkPlayed();
        }
    }
    // Cosmetic transforms are throttled independently of fixed-step physics.
    if(!FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke"))&&
        !FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke"))&&Body->IsVisible())
    {
        UpdateGroundVisuals(OutPrevious,OutCurrent,Seconds,Input.Brake>.2);
        const double Travel=FVector::DotProduct(OutCurrent-OutPrevious,GetActorForwardVector());
        if(DriveVisual.Advance(Travel,Seconds,Input.Steering,Input.Brake))
        {
            DriveVisualAccumulator+=Seconds;
            if(DriveVisualAccumulator>=1./30.)
            {
                DriveVisualAccumulator=0;
                ApplyDriveVisualPose();
            }
        }
    }
    UpdatePrototypeCamera(Seconds,Input.Brake);
    return true;
}

RagingRacer::FArcadeDriveInput ARacerPawn::GetLocalDriveInput() const
{
    const auto* PC = Cast<APlayerController>(GetController());
    if (!PC || !PC->IsLocalController()) return {};
    return RagingRacer::ResolveLocalDriveInput(
        PC->IsInputKeyDown(EKeys::W),PC->IsInputKeyDown(EKeys::S),
        PC->IsInputKeyDown(EKeys::A),PC->IsInputKeyDown(EKeys::D),
        PC->GetInputAnalogKeyState(EKeys::Gamepad_RightTriggerAxis),
        PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftTriggerAxis),
        PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftX),
        PC->IsInputKeyDown(EKeys::SpaceBar)||PC->IsInputKeyDown(EKeys::Gamepad_RightShoulder));
}

bool ARacerPawn::InitializeCombat(const FString& VehicleId, double Health, const FString& WorldId)
{
    RagingRacer::FWorldDriveProfile CandidateSurface;
    RagingRacer::FGreyboxCourse CandidateCourse;
    if (!HasAuthority() || !RagingRacer::ResolveWorldDrive(WorldId,VehicleId,CandidateSurface) ||
        !RagingRacer::FGreyboxCourse::Resolve(WorldId,CandidateCourse)) return false;
    Combat->OnDestroyed.RemoveAll(this);
    Combat->OnRespawnDue.RemoveAll(this);
    bDriveEligible = false;
    RaceUpgrades = {};
    ActiveDriverId.Reset();
    Impairments.Clear();
    AcidSource.Reset();
    GaleBurst.Clear();
    Jump.Clear(); PendingLandingDamage=0;
    bRCSReturn=false; bLunarLaunchUsed=false;
    DiscardPendingCollisionDamage();
    CollisionCooldown = 0;
    StopEngineAudio();
    StopAmbientAudio();
    StopOneShotAudio();
    ResetMusicPlaylist();
    CombatCue.Clear();
    ActionAttempts.Clear();
    ActionRejectAudio.Clear();
    BaseRaceHealth = MaxRaceHealth = Health;
    if (!Combat->InitializeRace(VehicleId,Health)) return false;
    Surface = CandidateSurface;
    bDefinedIce=false;
    bDefinedMud=false;
    bDefinedEnvironment=false;
    EnvironmentDefinition={};
    EnvironmentRoad={};
    EnvironmentZones.Reset();
    RaceCourse = CandidateCourse;
    EnvironmentTime = 0;
    if(ActiveVehicleId!=VehicleId)EnginePCM.Reset();
    ActiveVehicleId = VehicleId;
    if(GroundVisualWorld!=WorldId){AmbientPCM.Reset();bAmbientPrepared=false;}
    GroundVisualWorld=WorldId;
    bPawnCollisionDeferred = false;
    Hull->SetCollisionResponseToChannel(ECC_Pawn,ECR_Block);
    Actions->OnActionActivated.RemoveAll(this);
    Actions->OnActionActivated.AddUObject(this,&ARacerPawn::HandleAction);
    Combat->OnDestroyed.AddUObject(this,&ARacerPawn::HandleDestroyed);
    Combat->OnRespawnDue.AddUObject(this,&ARacerPawn::HandleRespawn);
    Body->SetVisibility(true,true);
    SetActorEnableCollision(true);
    Hull->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    ResetDrive();
    return true;
}

bool ARacerPawn::ActivateCombat()
{
    bDriveEligible = Combat->EnableCombat();
    return bDriveEligible;
}

void ARacerPawn::EndCombat()
{
    StopEngineAudio();
    StopAmbientAudio();
    StopOneShotAudio();
    ResetMusicPlaylist();
    CombatCue.Clear();
    ActionAttempts.Clear();
    ActionRejectAudio.Clear();
    bDefinedIce=false;
    bDefinedMud=false;
    bDefinedEnvironment=false;
    EnvironmentDefinition={};
    EnvironmentRoad={};
    EnvironmentZones.Reset();
    Combat->EndRace();
    // Finished rivals leave active traffic, without deleting their rank or
    // invalidating the coordinator's participant reference. A reused player
    // pawn restores collision on the next InitializeCombat.
    Body->SetVisibility(IsPlayerControlled(),true);
    SetActorEnableCollision(false);
    bPawnCollisionDeferred=false;
    Impairments.Clear();
    AcidSource.Reset();
    GaleBurst.Clear();
    Jump.Clear(); PendingLandingDamage=0;
    bRCSReturn=false; bLunarLaunchUsed=false;
    DiscardPendingCollisionDamage();
    CollisionCooldown = 0;
    bDriveEligible = false;
    ResetDrive();
}

bool ARacerPawn::IsDriveEligible() const { return bDriveEligible; }
void ARacerPawn::AdvanceCombat(double Seconds)
{
    if (bDriveEligible) { Impairments.Advance(Seconds); CollisionCooldown = FMath::Max(0.0,CollisionCooldown-Seconds); }
    Combat->AdvanceRaceTime(Seconds);
    UpdateEngineAudio();
    if(IsPlayerControlled()){UpdateAmbientAudio();UpdateMusicAudio(Seconds);}
    if (bDriveEligible) Body->SetVisibility(!IsCloaked() || IsPlayerControlled(),true);
    UpdateActionVisuals(Seconds);
    if(!IsRaceBodyVisible())ClearGroundVisuals();
    if (bDriveEligible && GaleBurst.Advance(Seconds)) SpawnGaleFollowup();
}

RagingRacer::EHealthChange ARacerPawn::ReceiveRaceDamage(const RagingRacer::FDamageEvent& Event, ARacerPawn* Source)
{
    const uint64 LifeId = Combat->GetLife().GetLifeId();
    auto Adjusted = Event;
    Adjusted.Amount /= RagingRacer::UpgradeMultiplier(RaceUpgrades,RagingRacer::EUpgradeCategory::Defense);
    // React to actual terrain/ongoing damage in one place. Direct weapon
    // encounters remain governed by the predictive rival combat policy.
    using namespace RagingRacer;
    if(HasAuthority() && bDriveEligible && !IsPlayerControlled() && !IsEMPActive() &&
        FMath::IsFinite(Adjusted.Amount) && Adjusted.Amount>0. &&
        Actions->GetState().CanActivate(EActionSlot::Defense) &&
        Actions->GetEffects().CanStart(EActionSlot::Defense,BuildSelfActionContext()))
    {
        const auto* Guard=FindEffect(ActiveVehicleId,EActionSlot::Defense);
        const bool bReact=Guard && ShouldReactToRivalDamage(Guard->Kind,Adjusted);
        if(bReact)RequestSelfAction(EActionSlot::Defense);
    }
    const double HealthBefore=GetRaceHealth();
    const auto Result = Combat->ReceiveDamage(Adjusted);
    if(IsPlayerControlled()&&Result==RagingRacer::EHealthChange::Damaged&&GetMaxRaceHealth()>0&&
        (Event.Kind==RagingRacer::EDamageKind::Collision||Event.Kind==RagingRacer::EDamageKind::Obstacle||
         Event.Kind==RagingRacer::EDamageKind::Landing))
        CameraFraming.NotifyImpact((HealthBefore-GetRaceHealth())/GetMaxRaceHealth());
    if(Result==RagingRacer::EHealthChange::Damaged && GetWorld() && IsRaceBodyVisible() &&
        CombatCue.Begin(RagingRacer::ECombatCue::Hit,GetActorLocation(),GetWorld()->GetTimeSeconds()))
        PlayLocalRaceSound(RagingRacer::ERaceSound::Hit);
    if (Result == RagingRacer::EHealthChange::Destroyed && IsValid(Source) && Source != this)
        OnConfirmedKill.Broadcast(Source,this,LifeId);
    return Result;
}

void ARacerPawn::HandleDestroyed(uint64 LifeId)
{
    StopEngineAudio();
    StopOneShotAudio();
    PlayLocalRaceSound(RagingRacer::ERaceSound::Explosion);
    if(GetWorld() && IsRaceBodyVisible())
        CombatCue.Begin(RagingRacer::ECombatCue::Destruction,GetActorLocation(),GetWorld()->GetTimeSeconds());
    else CombatCue.Clear();
    ActionAttempts.Clear();
    ActionRejectAudio.Clear();
    Impairments.Clear();
    AcidSource.Reset();
    GaleBurst.Clear();
    Jump.Clear(); PendingLandingDamage=0;
    bRCSReturn=false; bLunarLaunchUsed=false;
    DiscardPendingCollisionDamage();
    CollisionCooldown = 0;
    bDriveEligible = false;
    ResetDrive();
    Body->SetVisibility(false,true);
    Hull->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ARacerPawn::HandleRespawn(const FTransform& Transform)
{
    SetActorTransform(Transform,false,nullptr,ETeleportType::TeleportPhysics);
    if (ActiveVehicleId==TEXT("V10") || ActiveVehicleId==TEXT("V11"))
        Jump.RestoreAtHeight(GetActorLocation().Z-RagingRacer::GaleDeckZ);
    ResetDrive();
    UpdateDamageLivery(0);
    Body->SetVisibility(true,true);
    // Keep exact respawn position. Ignore pawn blocking only while overlapping;
    // world collision remains enabled and combat vulnerability is unchanged.
    bPawnCollisionDeferred = true;
    Hull->SetCollisionResponseToChannel(ECC_Pawn,ECR_Ignore);
    Hull->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    UpdateRespawnCollision();
    bDriveEligible = Combat->EnableCombat();
    if(bDriveEligible && GetWorld())
    {
        CombatCue.Begin(RagingRacer::ECombatCue::Respawn,GetActorLocation(),GetWorld()->GetTimeSeconds());
        PlayLocalRaceSound(RagingRacer::ERaceSound::Respawn);
    }
}

void ARacerPawn::HandleAction(RagingRacer::EActionSlot Slot, FName ActionId)
{
    // Supported self-effects are consumed directly by drive and damage resolution.
    UE_LOG(LogTemp, Verbose, TEXT("Racer action %s"), *ActionId.ToString());
    BeginActionVisual(Slot);
    using namespace RagingRacer;
    switch(Slot)
    {
        case EActionSlot::Forward: PlayLocalRaceSound(ERaceSound::Forward);break;
        case EActionSlot::Rear: PlayLocalRaceSound(ERaceSound::Rear);break;
        case EActionSlot::Special: PlayLocalRaceSound(ERaceSound::Special);break;
        case EActionSlot::Defense: PlayLocalRaceSound(ERaceSound::Defense);break;
    }
}

RagingRacer::FEffectContext ARacerPawn::BuildSelfActionContext() const
{
    RagingRacer::FEffectContext Context;
    Context.bGrounded=!Jump.IsAirborne() && FMath::Abs(GetActorLocation().Z-RagingRacer::GaleDeckZ)<1;
    Context.bInWater=GetWaterDepth()>0;
    Context.bHasMovementImpairment=Impairments.HasMovementImpairment();
    return Context;
}

const TCHAR* ARacerPawn::GetSelfActionContextHint(RagingRacer::EActionSlot Slot) const
{
    using namespace RagingRacer;
    if(Slot!=EActionSlot::Special&&Slot!=EActionSlot::Defense)return nullptr;
    const auto* Profile=FindEffect(ActiveVehicleId,Slot);
    if(!Profile)return TEXT("UNAVAILABLE");
    const auto Context=BuildSelfActionContext();
    if(Slot==EActionSlot::Special)
    {
        if(ActiveVehicleId==TEXT("V03")&&!Surface.bMud)return TEXT("NEED MUD");
        if(ActiveVehicleId==TEXT("V11")&&(!Jump.IsAirborne()||bRCSReturn))return TEXT("NEED AIRBORNE");
    }
    if(CanTriggerEffect(*Profile,Context))return nullptr;
    switch(Profile->Kind)
    {
        case EEffectKind::GroundedJump:return TEXT("NEED GROUND");
        case EEffectKind::AirborneReturn:return TEXT("NEED AIRBORNE");
        case EEffectKind::WaterPropulsion:return TEXT("NEED WATER");
        case EEffectKind::ClearSlow:return TEXT("NO IMPAIRMENT");
        default:return TEXT("UNAVAILABLE");
    }
}

bool ARacerPawn::RequestSelfAction(RagingRacer::EActionSlot Slot)
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible || (ActiveVehicleId != TEXT("V01") && ActiveVehicleId != TEXT("V02") && ActiveVehicleId != TEXT("V03") && ActiveVehicleId != TEXT("V04") && ActiveVehicleId != TEXT("V05") && ActiveVehicleId != TEXT("V06") && ActiveVehicleId != TEXT("V07") && ActiveVehicleId != TEXT("V08") && ActiveVehicleId != TEXT("V09") && ActiveVehicleId != TEXT("V10") && ActiveVehicleId != TEXT("V11") && ActiveVehicleId != TEXT("V12"))) return false;
    if (Impairments.EMP.IsActive()) return false;
    // Do not spend charges on weapons or other chassis effects without a consumer.
    if (Slot != EActionSlot::Special && Slot != EActionSlot::Defense) return false;
    if(GetSelfActionContextHint(Slot))return false;
    const auto Context=BuildSelfActionContext();
    if (!Actions->RequestAction(Slot,Context,true)) return false;
    if (ActiveVehicleId==TEXT("V11") && Slot==EActionSlot::Special) bRCSReturn=true;
    if (ActiveVehicleId==TEXT("V10") && Slot==EActionSlot::Special) Jump.Start();
    if (ActiveVehicleId==TEXT("V09") && Slot==EActionSlot::Special)
        Body->SetVisibility(IsPlayerControlled(),true);
    if (ActiveVehicleId==TEXT("V07") && Slot==EActionSlot::Special)
    {
        Impairments.ClearMovement();
        AcidSource.Reset();
    }
    return true;
}

void ARacerPawn::SynchronizeLocalActionButtons()
{
    const auto* PC=Cast<APlayerController>(GetController());
    if(!PC || !PC->IsLocalController())return;
    const FKey Keyboard[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four};
    const FKey GamepadKeys[]={EKeys::Gamepad_FaceButton_Left,EKeys::Gamepad_FaceButton_Right,
        EKeys::Gamepad_FaceButton_Top,EKeys::Gamepad_FaceButton_Bottom};
    for(int32 I=0;I<4;++I)
        PreviousButtons[I]=PC->IsInputKeyDown(Keyboard[I])||PC->IsInputKeyDown(GamepadKeys[I]);
    bCameraButtonHeld=PC->IsInputKeyDown(EKeys::C)||PC->IsInputKeyDown(EKeys::Gamepad_RightThumbstick);
}

void ARacerPawn::PollLocalActions()
{
    using namespace RagingRacer;
    const auto* PC = Cast<APlayerController>(GetController());
    if (!PC || !PC->IsLocalController()) return;
    const bool bCameraDown=PC->IsInputKeyDown(EKeys::C)||PC->IsInputKeyDown(EKeys::Gamepad_RightThumbstick);
    if(bCameraDown&&!bCameraButtonHeld)TogglePrototypeCamera();
    bCameraButtonHeld=bCameraDown;
    const FKey Keyboard[] = {EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four};
    const FKey GamepadKeys[] = {EKeys::Gamepad_FaceButton_Left,EKeys::Gamepad_FaceButton_Right,
        EKeys::Gamepad_FaceButton_Top,EKeys::Gamepad_FaceButton_Bottom};
    for (int32 I=0; I<4; ++I)
    {
        const bool Down = PC->IsInputKeyDown(Keyboard[I]) || PC->IsInputKeyDown(GamepadKeys[I]);
        if (Down && !PreviousButtons[I])
        {
            const auto Slot = ResolveActionKey(Keyboard[I]);
            // Snapshot the availability before the actual request. A successful
            // request may spend the last charge or start a cooldown.
            const auto Before=FCombatHUDReadout::Status(bDriveEligible,Impairments.EMP.IsActive(),
                GetActionCharges(Slot),GetActionCooldown(Slot),GetActionEffectRemaining(Slot),
                !GetSelfActionContextHint(Slot));
            bool PlacementBlocked=false;
            const bool Accepted=Slot==EActionSlot::Forward?RequestForwardWeapon():
                Slot==EActionSlot::Rear?RequestRearWeapon(&PlacementBlocked):RequestSelfAction(Slot);
            if(bDriveEligible&&GetWorld())
            {
                const auto Notice=Accepted?EActionAttemptNotice::Accepted:
                    ReadRejectedActionNotice(Before,PlacementBlocked);
                const double Now=GetWorld()->GetTimeSeconds();
                ActionAttempts.Record(Slot,Notice,Now);
                ERaceSound Cue;
                // Existing successful action sound is already emitted by
                // HandleAction. Only local rejected edges need this cue.
                if(CanPlayRaceAudio()&&GetRaceAudioGain(EAudioChannel::Effects)>0.&&
                    ActionRejectAudio.TryCue(Notice,Now,Cue))
                    PlayLocalRaceSound(Cue,.55);
            }
        }
        PreviousButtons[I] = Down;
    }
}

bool ARacerPawn::RequestForwardWeapon()
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible || !GetWorld()) return false;
    if (Impairments.EMP.IsActive() || !Actions->GetState().CanActivate(EActionSlot::Forward)) return false;
    FForwardBeamProfile Beam;
    if (ResolveForwardBeam(ActiveVehicleId,Beam))
    {
        if (!Actions->RequestAction(EActionSlot::Forward,FEffectContext{},true)) return false;
        FCollisionQueryParams Query(SCENE_QUERY_STAT(ForwardBeam),false,this);
        FCollisionObjectQueryParams Objects;
        Objects.AddObjectTypesToQuery(ECC_WorldStatic);
        Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
        Objects.AddObjectTypesToQuery(ECC_Pawn);
        const bool bIon=ActiveVehicleId==TEXT("V02");
        const bool bLaser=ActiveVehicleId==TEXT("V09");
        const FColor Color=bIon?FColor::Cyan:ActiveVehicleId==TEXT("V12")?FColor::Magenta:FColor::Green;
        const float Width=bIon?6.f:bLaser?5.f:4.f;
        // Collect every beam contact before applying damage, including simultaneous hits.
        TMap<ARacerPawn*,double> Hits;
        for(int32 I=0;I<Beam.Count;++I)
        {
            FVector Start,End;
            if(!BuildForwardBeamRay(Beam,I,GetActorLocation(),GetActorForwardVector(),GetActorRightVector(),Start,End))continue;
            FHitResult Hit;
            const bool Blocked=GetWorld()->LineTraceSingleByObjectType(Hit,Start,End,Objects,Query);
            DrawDebugLine(GetWorld(),Start,Blocked?Hit.ImpactPoint:End,Color,false,.12f,0,Width);
            auto* Target=Blocked?Cast<ARacerPawn>(Hit.GetActor()):nullptr;
            if(IsValid(Target)&&Target!=this&&Target->IsDriveEligible())Hits.FindOrAdd(Target)+=Beam.Damage;
        }
        for(const auto& Pair:Hits)
        {
            auto* Target=Pair.Key;
            // Keep the ion weapon's original source-relative impact direction.
            const FVector Incoming=bIon?(GetActorLocation()-Target->GetActorLocation()).GetSafeNormal():-GetActorForwardVector();
            const auto Direction=ClassifyImpact(FVector::DotProduct(Target->GetActorForwardVector(),Incoming));
            Target->ReceiveRaceDamage({Pair.Value*GetOffenseMultiplier(),EDamageKind::Energy,Direction},this);
        }
        return true;
    }
    if (ActiveVehicleId == TEXT("V11"))
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        auto* Shot=GetWorld()->SpawnActor<AGreyboxProjectile>(GetActorLocation(),GetActorRotation(),Params);
        if (!IsValid(Shot)) return false;
        if (!Actions->RequestAction(EActionSlot::Forward,FEffectContext{},true))
        { Shot->Destroy(); return false; }
        Shot->Initialize(this,nullptr,EProjectileProfile::Vacuum);
        return true;
    }
    if (ActiveVehicleId == TEXT("V10"))
    {
        TArray<AGreyboxProjectile*> Shots;
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        for (double Angle:RapidRocketAngles)
        {
            auto* Shot=GetWorld()->SpawnActor<AGreyboxProjectile>(GetActorLocation(),FRotator(0,GetActorRotation().Yaw+Angle,0),Params);
            if (!IsValid(Shot)) {for (auto* S:Shots) S->Destroy(); return false;}
            Shots.Add(Shot);
        }
        if (!Actions->RequestAction(EActionSlot::Forward,FEffectContext{},true))
        {for (auto* S:Shots) S->Destroy(); return false;}
        for (auto* S:Shots) S->Initialize(this,nullptr,EProjectileProfile::Rapid);
        return true;
    }
    if (ActiveVehicleId == TEXT("V07"))
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        auto* Shot=GetWorld()->SpawnActor<AGreyboxProjectile>(GetActorLocation(),GetActorRotation(),Params);
        if (!IsValid(Shot)) return false;
        if (!Actions->RequestAction(EActionSlot::Forward,FEffectContext{},true))
        { Shot->Destroy(); return false; }
        Shot->Initialize(this,nullptr,EProjectileProfile::Acid);
        return true;
    }
    if (ActiveVehicleId == TEXT("V06"))
    {
        if (GaleBurst.IsActive()) return false;
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        auto* Shot=GetWorld()->SpawnActor<AGreyboxProjectile>(GetActorLocation(),GetActorRotation(),Params);
        if (!IsValid(Shot)) return false;
        if (!Actions->RequestAction(EActionSlot::Forward,FEffectContext{},true))
        {
            Shot->Destroy();
            return false;
        }
        Shot->Initialize(this,nullptr,RagingRacer::EProjectileProfile::Rotary);
        GaleBurst.Start();
        return true;
    }
    if (ActiveVehicleId == TEXT("V04"))
    {
        TArray<AGreyboxProjectile*> Salvo;
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        for (double Angle : MagmaSalvoAngles)
        {
            auto* Shot=GetWorld()->SpawnActor<AGreyboxProjectile>(GetActorLocation(),
                FRotator(0,GetActorRotation().Yaw+Angle,0),Params);
            if (!IsValid(Shot))
            {
                for (auto* Existing : Salvo) Existing->Destroy();
                return false;
            }
            Salvo.Add(Shot);
        }
        if (!Actions->RequestAction(EActionSlot::Forward,FEffectContext{},true))
        {
            for (auto* Shot : Salvo) Shot->Destroy();
            return false;
        }
        for (auto* Shot : Salvo) Shot->Initialize(this,nullptr,EProjectileProfile::Salvo);
        return true;
    }
    EProjectileProfile Profile;
    if (!ResolveForwardProjectile(ActiveVehicleId,Profile) ||
        (Profile!=EProjectileProfile::Micro && Profile!=EProjectileProfile::Mire && Profile!=EProjectileProfile::Heavy)) return false;
    // Unguided plasma needs no additional target trace or lock evaluation.
    FVector Endpoint;
    auto* Target = AllowsProjectileGuidance(Profile)?FindPrototypeTarget(false,Endpoint):nullptr;
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    auto* Shot = GetWorld()->SpawnActor<AGreyboxProjectile>(GetActorLocation(),
        GetActorRotation(),Params);
    if (!IsValid(Shot)) return false;
    if (!Actions->RequestAction(EActionSlot::Forward,FEffectContext{},true))
    {
        Shot->Destroy();
        return false;
    }
    Shot->Initialize(this,IsValid(Target) && Target->CanBeGuidedTarget()?Target:nullptr,Profile);
    return true;
}

ARacerPawn* ARacerPawn::FindPrototypeTarget(bool bRear, FVector& OutEndpoint) const
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible || !GetWorld()) return nullptr;
    const FVector Start = GetActorLocation();
    // Detect approaching weapons over the same range in both directions.
    // Rear deployment remains limited by the individual driver's RearRange.
    const FVector End = Start + GetActorForwardVector()*(bRear ? -1800.0 : 1800.0);
    FCollisionQueryParams Query(SCENE_QUERY_STAT(PrototypeForward),false,this);
    FCollisionObjectQueryParams Objects;
    Objects.AddObjectTypesToQuery(ECC_WorldStatic);
    Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
    Objects.AddObjectTypesToQuery(ECC_Pawn);
    FHitResult Hit;
    const bool bHit = GetWorld()->LineTraceSingleByObjectType(Hit,Start,End,Objects,Query);
    OutEndpoint = bHit ? Hit.ImpactPoint : End;
    auto* Target = bHit ? Cast<ARacerPawn>(Hit.GetActor()) : nullptr;
    return IsValid(Target) && Target != this && Target->IsDriveEligible() ? Target : nullptr;
}

void ARacerPawn::ConsiderAISpecial(const RagingRacer::FArcadeDriveInput& Command, double ForwardClearance,
    bool bAllowAcceleration,double PlannedSpeedCap,bool bCompetingManeuver,
    const TArray<TWeakObjectPtr<AGreyboxHazard>>& StepHazards)
{
    using namespace RagingRacer;
    if (HasAuthority() && bDriveEligible && ActiveVehicleId==TEXT("V07"))
    {
        // Reactive cleansing remains available while stationary or frozen.
        // Do not waste a charge on spores alone while the track reapplies them.
        if(!IsEMPActive() && Actions->GetState().CanActivate(EActionSlot::Special) &&
            BuildSelfActionContext().bHasMovementImpairment)
        {
            const bool ContinuousSpores=GetLocalOrganicZone()==2 && FMath::IsFinite(Surface.SporeExposure) &&
                Surface.SporeExposure>0. && Surface.SporeExposure<=1.2;
            if(Impairments.HasRivalPurgeOpportunity(ContinuousSpores))RequestSelfAction(EActionSlot::Special);
        }
        return;
    }
    if (HasAuthority() && bDriveEligible && ActiveVehicleId==TEXT("V08"))
    {
        // Match the driving consumer: combine local gravity and the mine
        // impairment, then account for this chassis' gravity exposure.
        const double EffectiveGravity=Impairments.GravityImpairment.Gravity(GetLocalGravity(),false);
        const bool GravityDisturbed=ShouldUseRivalGravityAnchor(EffectiveGravity,Surface.GravityExposure);
        // Preserve charges while an existing gravity anchor is protecting us.
        // Reactive stabilization remains available even during braking.
        if(GravityDisturbed && !IsEMPActive() &&
            !Actions->GetEffects().HasEffect(EEffectKind::GravityStability) &&
            Actions->GetState().CanActivate(EActionSlot::Special))
            RequestSelfAction(EActionSlot::Special);
        return;
    }
    if (HasAuthority() && bDriveEligible && ActiveVehicleId==TEXT("V11"))
    {
        // Do not request another return while the current RCS descent is
        // already active. Invalid probe data must not trigger an emergency.
        const bool ObstacleAhead=FMath::IsFinite(ForwardClearance) &&
            ForwardClearance>=0. && ForwardClearance<900.;
        if (Jump.IsAirborne() && !bRCSReturn && !IsEMPActive() &&
            Actions->GetState().CanActivate(EActionSlot::Special) &&
            (ObstacleAhead || Jump.GetHeight()>180.) && GetWorld())
        {
            // A rapid return is not helpful if it descends directly into
            // another vehicle or an obstacle. Preview the actual current
            // flight state with RCS enabled, including existing descent speed.
            const double Gravity=GetLunarGravity();
            FVector PlanarVelocity=GetVelocity();
            PlanarVelocity.Z=0.;
            const FVector Start=GetActorLocation();
            FRivalJumpPlan Plan;
            const double Speed=PlanarVelocity.Size2D();
            FCollisionQueryParams Query(SCENE_QUERY_STAT(RivalRCSReturn),false,this);
            FCollisionObjectQueryParams Objects;
            Objects.AddObjectTypesToQuery(ECC_Pawn);
            Objects.AddObjectTypesToQuery(ECC_WorldStatic);
            Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
            const auto Hull=FCollisionShape::MakeSphere(110);
            const bool bClear=PlanRivalRCSReturn(Jump,Speed,Gravity,Plan)&&
                ClearRivalRCSRoute(Start,PlanarVelocity,GaleDeckZ,Plan,
                    [&](const FVector& A,const FVector& B,double Delay,double Duration)
                    {
                        const FHazardRouteLeg Leg(A,B,Delay,Duration);
                        for(const auto& Entry:StepHazards)
                            if(const auto* Hazard=Entry.Get();Hazard&&Hazard->BlocksRivalManeuver(this,Leg))return false;
                        FHitResult ReturnHit;
                        return !GetWorld()->SweepSingleByObjectType(ReturnHit,A,B,FQuat::Identity,Objects,Hull,Query);
                    });
            if(bClear)RequestSelfAction(EActionSlot::Special);
        }
        return;
    }
    if (HasAuthority() && bDriveEligible && ActiveVehicleId==TEXT("V10"))
    {
        if (Jump.IsAirborne())
        {
            if (!IsEMPActive() && Actions->GetState().CanActivate(EActionSlot::Defense))
                RequestSelfAction(EActionSlot::Defense);
        }
        // Do not initiate a voluntary jump while braking, frozen, reversing
        // or turning sharply. Airborne protection remains independent.
        else if (!IsFrozen() && !IsEMPActive() &&
            Actions->GetState().CanActivate(EActionSlot::Special) &&
            ShouldUseRivalGaleLift(Command,FVector::DotProduct(GetVelocity(),GetActorForwardVector()),
                ForwardClearance,bCompetingManeuver))
            RequestSelfAction(EActionSlot::Special);
        return;
    }
    if (HasAuthority() && bDriveEligible && ActiveVehicleId==TEXT("V03") &&
        !IsEMPActive() && Actions->GetState().CanActivate(EActionSlot::Defense) &&
        Command.Brake>0 && FMath::IsFinite(ForwardClearance) && ForwardClearance>=0. &&
        ForwardClearance<500 && FVector::DotProduct(GetVelocity(),GetActorForwardVector())>900)
        RequestSelfAction(EActionSlot::Defense);
    if (!HasAuthority() || !bDriveEligible || IsFrozen() || IsEMPActive() || Command.Throttle <= 0 ||
        Command.Brake > 0 || !Actions->GetState().CanActivate(EActionSlot::Special)) return;
    const double Lateral = FMath::Abs(FVector::DotProduct(GetVelocity(),GetActorRightVector()));
    const double ForwardSpeed=FVector::DotProduct(GetVelocity(),GetActorForwardVector());
    // Traction assistance should address actual forward-driving instability,
    // not consume a charge during reversing or a nearly stationary spin.
    if (ActiveVehicleId == TEXT("V02") &&
        ShouldUseRivalTractionAssist(Surface.Grip,Lateral,ForwardSpeed,ForwardClearance))
        RequestSelfAction(EActionSlot::Special);
    else if (ActiveVehicleId == TEXT("V03") &&
        ShouldUseRivalMudAssist(Command,Surface.bMud,ForwardSpeed,PlannedSpeedCap,ForwardClearance,bAllowAcceleration))
        RequestSelfAction(EActionSlot::Special);
    // Trigger lift by time to obstacle rather than a fixed distance window.
    // Keep the existing minimum clearance and conservative steering limit.
    else if (ActiveVehicleId==TEXT("V06") &&
        !Actions->GetEffects().HasEffect(EEffectKind::VerticalLift) &&
        ShouldUseRivalGaleLift(Command,ForwardSpeed,ForwardClearance,bCompetingManeuver))
        RequestSelfAction(EActionSlot::Special);
    else if (ActiveVehicleId == TEXT("V05") &&
        ShouldUseRivalHydroJet(Command,GetWaterDepth(),ForwardSpeed,PlannedSpeedCap,ForwardClearance,bAllowAcceleration))
        RequestSelfAction(EActionSlot::Special);
    else if (ShouldUseRivalLandBoost(ActiveVehicleId,Command,ForwardSpeed,PlannedSpeedCap,ForwardClearance,bAllowAcceleration))
        RequestSelfAction(EActionSlot::Special);
}

void ARacerPawn::UpdatePrototypeAICombat(bool bRecoveringRoute,bool bFinalLapChase)
{
    using namespace RagingRacer;
    // EMP blocks weapon and defensive actions; avoid target probes until recovery.
    if (!HasAuthority() || !bDriveEligible || IsEMPActive() || (ActiveVehicleId != TEXT("V01") && ActiveVehicleId != TEXT("V02") && ActiveVehicleId != TEXT("V03") && ActiveVehicleId != TEXT("V04") && ActiveVehicleId != TEXT("V05") && ActiveVehicleId != TEXT("V06") && ActiveVehicleId != TEXT("V07") && ActiveVehicleId != TEXT("V08") && ActiveVehicleId != TEXT("V09") && ActiveVehicleId != TEXT("V10") && ActiveVehicleId != TEXT("V11") && ActiveVehicleId != TEXT("V12"))) return;
    // Match actual effect activation: a running protection effect is not a new opportunity.
    const bool bDefenseReady=Actions->GetState().CanActivate(EActionSlot::Defense) &&
        Actions->GetEffects().CanStart(EActionSlot::Defense,BuildSelfActionContext());
    const auto* Guard=FindEffect(ActiveVehicleId,EActionSlot::Defense);
    // Share direction compatibility with the actual threat policy.
    const bool bRearGuardReady=bDefenseReady && Guard && CanProbeThreatDefense(Guard->Kind,EHitDirection::Rear);
    const bool bFrontGuardReady=bDefenseReady && Guard && CanProbeThreatDefense(Guard->Kind,EHitDirection::Front);
    const bool bSideGuardReady=bDefenseReady && Guard && CanProbeThreatDefense(Guard->Kind,EHitDirection::Side);
    const bool bProjectileGuardReady=bRearGuardReady||bFrontGuardReady||bSideGuardReady;
    const bool bHazardGuardReady=bDefenseReady&&CanProbeHazardDefense(ActiveVehicleId);
    const bool bCloakReady=ActiveVehicleId==TEXT("V09") && !IsCloaked() &&
        Actions->GetState().CanActivate(EActionSlot::Special)&&
        Actions->GetEffects().CanStart(EActionSlot::Special,BuildSelfActionContext());
    const auto Tactics=ResolveDriverTactics(ActiveDriverId);
    const double HealthFraction=GetMaxRaceHealth()>0?GetRaceHealth()/GetMaxRaceHealth():0;
    // Resolve offensive eligibility before tracing targets. Defenses stay
    // independent of attack preferences and rear placement constraints.
    const bool bForwardReady=Actions->GetState().CanActivate(EActionSlot::Forward) &&
        (ActiveVehicleId!=TEXT("V06") || !GaleBurst.IsActive()) &&
        ShouldAttackForward(Tactics,HealthFraction,GetActionCharges(EActionSlot::Forward));
    const bool bRearReady=Actions->GetState().CanActivate(EActionSlot::Rear) &&
        FMath::IsFinite(HealthFraction) && HealthFraction>0. && HealthFraction<=1. &&
        AllowRivalRearAction(bRecoveringRoute,FVector::DotProduct(GetVelocity(),GetActorForwardVector()),
            Jump.IsAirborne()||FMath::Abs(GetActorLocation().Z-GaleDeckZ)>80.,ActiveVehicleId!=TEXT("V06"));
    if (!bRearGuardReady && !bFrontGuardReady && !bSideGuardReady && !bCloakReady &&
        !bHazardGuardReady && !bForwardReady && !bRearReady) return;
    FVector Endpoint;
    // A queued rotary followup remains dangerous even when the attacker's
    // normal weapon charge is exhausted or its actions are EMP-disabled.
    const auto ConsiderProtection=[&](const ARacerPawn* Threat,EActionSlot Slot)
    {
        if(!IsValid(Threat)||Threat->IsCloaked()||!Threat->IsDriveEligible())return false;
        const FVector Toward=(GetActorLocation()-Threat->GetActorLocation()).GetSafeNormal2D();
        if(!ShouldCommitRivalThreatDefense(FVector::Dist2D(GetActorLocation(),Threat->GetActorLocation()),
            FVector::DotProduct(Threat->GetActorForwardVector(),Toward),
            Threat->GetActionCharges(EActionSlot::Forward),Threat->GetActionCooldown(EActionSlot::Forward),
            Threat->IsEMPActive(),GetActorLocation().Z-Threat->GetActorLocation().Z,
            GetActionCharges(Slot),Threat->GetVehicleId()==TEXT("V06")?&Threat->GaleBurst:nullptr))return false;
        // Instant weapons need an unobstructed ray to the defender now;
        // guided/projectile threats still use the existing anticipation policy.
        FForwardBeamProfile Beam;
        if(!ResolveForwardBeam(Threat->GetVehicleId(),Beam))return true;
        if(!GetWorld())return false;
        FCollisionQueryParams Query(SCENE_QUERY_STAT(RivalIncomingBeam),false,Threat);
        FCollisionObjectQueryParams Objects;
        Objects.AddObjectTypesToQuery(ECC_WorldStatic);
        Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
        Objects.AddObjectTypesToQuery(ECC_Pawn);
        for(int32 I=0;I<Beam.Count;++I)
        {
            FVector Start,End;
            if(!BuildForwardBeamRay(Beam,I,Threat->GetActorLocation(),Threat->GetActorForwardVector(),
                Threat->GetActorRightVector(),Start,End))continue;
            FHitResult Hit;
            if(GetWorld()->LineTraceSingleByObjectType(Hit,Start,End,Objects,Query)&&Hit.GetActor()==this)return true;
        }
        return false;
    };
    const auto ConsiderDefense=[&](const ARacerPawn* Threat,EHitDirection Direction)
    {
        return bDefenseReady&&!IsEMPActive()&&IsValid(Threat)&&
            ShouldUseThreatDefense(ActiveVehicleId,Threat->GetVehicleId(),Direction)&&ConsiderProtection(Threat,EActionSlot::Defense);
    };
    const auto ConsiderCloak=[&](const ARacerPawn* Threat)
    {
        return bCloakReady&&ConsiderProtection(Threat,EActionSlot::Special);
    };
    FForwardBeamProfile ForwardBeam;
    const bool bBeamWeapon=ResolveForwardBeam(ActiveVehicleId,ForwardBeam);
    // Finish threat collection and commit protection before offensive actions.
    auto* RearThreat=(bRearGuardReady || bCloakReady || bRearReady)
        ? FindPrototypeTarget(true,Endpoint) : nullptr;
    auto* FrontThreat=(bFrontGuardReady || bCloakReady || (bForwardReady&&!bBeamWeapon))
        ? FindPrototypeTarget(false,Endpoint) : nullptr;
    bool bCommitDefense=(bRearGuardReady && ConsiderDefense(RearThreat,EHitDirection::Rear)) ||
        (bFrontGuardReady && ConsiderDefense(FrontThreat,EHitDirection::Front));
    bool bCommitCloak=ConsiderCloak(RearThreat)||ConsiderCloak(FrontThreat);
    // Check side approaches for compatible guards and cloak. If protection
    // is already justified by a front/rear threat, avoid redundant side traces.
    if (((bSideGuardReady && !bCommitDefense) || (bCloakReady && !bCommitCloak)) && GetWorld())
    {
        FCollisionQueryParams Query(SCENE_QUERY_STAT(RivalSideThreat),false,this);
        FCollisionObjectQueryParams Objects;
        Objects.AddObjectTypesToQuery(ECC_Pawn);
        Objects.AddObjectTypesToQuery(ECC_WorldStatic);
        Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
        for (double Side:{-1.0,1.0})
        {
            FHitResult Hit;
            if (GetWorld()->LineTraceSingleByObjectType(Hit,GetActorLocation(),
                GetActorLocation()+GetActorRightVector()*Side*1800.,Objects,Query))
            {
                auto* Threat=Cast<ARacerPawn>(Hit.GetActor());
                if(bSideGuardReady && !bCommitDefense)
                    bCommitDefense=ConsiderDefense(Threat,EHitDirection::Side);
                if(bCloakReady && !bCommitCloak)bCommitCloak=ConsiderCloak(Threat);
            }
            if((!bSideGuardReady||bCommitDefense)&&(!bCloakReady||bCommitCloak))break;
        }
    }
    // The attacker itself may have moved away, or no longer have ammunition.
    // Already flying shots can still justify a compatible guard. Cloak only
    // helps against a projectile that is actively guided to this racer.
    if(((bProjectileGuardReady&&!bCommitDefense)||(bCloakReady&&!bCommitCloak))&&GetWorld())
    {
        for(TActorIterator<AGreyboxProjectile> It(GetWorld());It;++It)
        {
            if(!IsValid(*It))continue;
            const bool bLockedHere=It->IsGuidedTo(this);
            const bool bPotentialGuard=bProjectileGuardReady&&!bCommitDefense&&Guard&&
                CanCounterDamageThreat(Guard->Kind,It->GetImpactKind(),bLockedHere);
            const bool bPotentialCloak=bCloakReady&&!bCommitCloak&&bLockedHere;
            if(!bPotentialGuard&&!bPotentialCloak)continue;
            FIncomingProjectile Threat;
            if(!It->ConsiderThreatTo(this,Threat))continue;
            if(bPotentialGuard)bCommitDefense=ShouldUseDamageThreatDefense(ActiveVehicleId,Threat.Kind,Threat.Direction,Threat.Guided);
            if(bPotentialCloak)bCommitCloak=Threat.Guided;
            if((!bProjectileGuardReady||bCommitDefense)&&(!bCloakReady||bCommitCloak))break;
        }
    }
    if(bHazardGuardReady&&!bCommitDefense&&GetWorld())
    {
        for(TActorIterator<AGreyboxHazard> It(GetWorld());It;++It)
        {
            FDamageEvent Event{};
            if(IsValid(*It)&&It->PredictDamageThreatTo(this,Event)&&ShouldUseHazardDefense(ActiveVehicleId,Event))
            {
                bCommitDefense=true;
                break;
            }
        }
    }
    if(bCommitDefense)RequestSelfAction(EActionSlot::Defense);
    if(bCommitCloak && !IsCloaked() && !IsEMPActive())RequestSelfAction(EActionSlot::Special);
    if (bRearReady && Actions->GetState().CanActivate(EActionSlot::Rear) &&
        IsValid(RearThreat) && !RearThreat->IsCloaked() && RearThreat->IsDriveEligible())
    {
        const double Distance=FVector::Dist2D(GetActorLocation(),RearThreat->GetActorLocation());
        const FVector Toward=(GetActorLocation()-RearThreat->GetActorLocation()).GetSafeNormal2D();
        const bool Closing=FVector::DotProduct(RearThreat->GetVelocity()-GetVelocity(),Toward)>100;
        if (ShouldCommitRearShot(Tactics,HealthFraction,Distance,GetActionCharges(EActionSlot::Rear),Closing,bFinalLapChase))
            RequestRearWeapon();
    }
    if(bForwardReady&&Actions->GetState().CanActivate(EActionSlot::Forward))
    {
        const auto Contact=[&](const ARacerPawn* Target)
        {
            FRivalBeamContact C;
            if(!IsValid(Target)||Target==this||Target->IsCloaked()||!Target->IsDriveEligible())return C;
            C.Eligible=true;
            C.Distance=FVector::Dist2D(GetActorLocation(),Target->GetActorLocation());
            const FVector Toward=(Target->GetActorLocation()-GetActorLocation()).GetSafeNormal2D();
            C.Closing=FVector::DotProduct(GetVelocity()-Target->GetVelocity(),Toward);
            C.TargetHealth=Target->GetMaxRaceHealth()>0?
                FMath::Clamp(Target->GetRaceHealth()/Target->GetMaxRaceHealth(),0.,1.):0.;
            return C;
        };
        bool bCommitShot=false;
        if(bBeamWeapon&&GetWorld())
        {
            // Trace the actual beam pattern, not the defense sensor's center ray.
            // Side rays can hit even when the center ray is blocked or misses.
            FRivalBeamContact Contacts[3];
            FCollisionQueryParams Query(SCENE_QUERY_STAT(RivalForwardBeam),false,this);
            FCollisionObjectQueryParams Objects;
            Objects.AddObjectTypesToQuery(ECC_WorldStatic);
            Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
            Objects.AddObjectTypesToQuery(ECC_Pawn);
            for(int32 I=0;I<ForwardBeam.Count;++I)
            {
                FVector Start,End;
                if(!BuildForwardBeamRay(ForwardBeam,I,GetActorLocation(),GetActorForwardVector(),GetActorRightVector(),Start,End))continue;
                FHitResult Hit;
                if(GetWorld()->LineTraceSingleByObjectType(Hit,Start,End,Objects,Query))
                    Contacts[I]=Contact(Cast<ARacerPawn>(Hit.GetActor()));
            }
            bCommitShot=FindRivalBeamOpportunity(Tactics,HealthFraction,GetActionCharges(EActionSlot::Forward),
                Contacts,ForwardBeam.Count,bFinalLapChase&&!bRecoveringRoute)>=0;
        }
        else if(!bBeamWeapon)
        {
            const auto C=Contact(FrontThreat);
            bCommitShot=C.Eligible&&ShouldCommitForwardShot(Tactics,HealthFraction,GetActionCharges(EActionSlot::Forward),
                C.Distance,C.TargetHealth,C.Closing,bFinalLapChase&&!bRecoveringRoute);
        }
        if(bCommitShot)RequestForwardWeapon();
    }
}

bool ARacerPawn::RequestRearWeapon(bool* PlacementBlocked)
{
    using namespace RagingRacer;
    if(PlacementBlocked)*PlacementBlocked=false;
    if (!HasAuthority() || !bDriveEligible || (ActiveVehicleId != TEXT("V01") && ActiveVehicleId != TEXT("V02") && ActiveVehicleId != TEXT("V03") && ActiveVehicleId != TEXT("V04") && ActiveVehicleId != TEXT("V05") && ActiveVehicleId != TEXT("V06") && ActiveVehicleId != TEXT("V07") && ActiveVehicleId != TEXT("V08") && ActiveVehicleId != TEXT("V09") && ActiveVehicleId != TEXT("V10") && ActiveVehicleId != TEXT("V11") && ActiveVehicleId != TEXT("V12")) || !GetWorld() ||
        (Impairments.EMP.IsActive() || !Actions->GetState().CanActivate(EActionSlot::Rear))) return false;
    if (ActiveVehicleId==TEXT("V06"))
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        auto* Shot=GetWorld()->SpawnActor<AGreyboxProjectile>(GetActorLocation(),FRotator(0,GetActorRotation().Yaw+180,0),Params);
        if (!IsValid(Shot)) return false;
        if (!Actions->RequestAction(EActionSlot::Rear,FEffectContext{},true))
        {
            Shot->Destroy();
            return false;
        }
        Shot->Initialize(this,nullptr,EProjectileProfile::RearNail);
        return true;
    }
    EHazardProfile Profile;
    if (!ResolveRearHazard(ActiveVehicleId,Profile)) return false;
    FVector Position = GetActorLocation() - GetActorForwardVector()*RearHazardOffset;
    Position.Z=GaleDeckZ;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(RearHazard),false,this);
    FCollisionObjectQueryParams Objects;
    Objects.AddObjectTypesToQuery(ECC_WorldStatic);
    Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
    if (GetWorld()->OverlapAnyTestByObjectType(Position,FQuat::Identity,Objects,
        FCollisionShape::MakeSphere(60),Query))
    {
        if(PlacementBlocked)*PlacementBlocked=true;
        return false;
    }
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    auto* Hazard = GetWorld()->SpawnActor<AGreyboxHazard>(Position,FRotator::ZeroRotator,Params);
    if (!IsValid(Hazard)) return false;
    if (!Hazard->Initialize(this,Profile) || !Actions->RequestAction(EActionSlot::Rear,FEffectContext{},true))
    {
        Hazard->Destroy();
        return false;
    }
    return true;
}

bool ARacerPawn::ApplyRepairPickup()
{
    return HasAuthority() && bDriveEligible && Combat->Repair(35) > 0;
}

bool ARacerPawn::ApplyRechargePickup()
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible) return false;
    const int32 Front = Actions->RefillAction(EActionSlot::Forward,6);
    const int32 Rear = Actions->RefillAction(EActionSlot::Rear,3);
    return Front+Rear > 0;
}

double ARacerPawn::GetProjectileTargetRadius() const
{
    return IsValid(Hull.Get())?double(Hull->GetScaledSphereRadius()):0.;
}

double ARacerPawn::GetRaceHealth() const { return Combat->GetLife().GetHealth(); }
int32 ARacerPawn::GetActionCharges(RagingRacer::EActionSlot Slot) const { return Actions->GetState().GetCharges(Slot); }
double ARacerPawn::GetActionCooldown(RagingRacer::EActionSlot Slot) const { return Actions->GetState().GetRemaining(Slot); }
int32 ARacerPawn::GetActionCapacity(RagingRacer::EActionSlot Slot) const { return Actions->GetState().GetCapacity(Slot); }
double ARacerPawn::GetActionCooldownDuration(RagingRacer::EActionSlot Slot) const { return Actions->GetState().GetCooldownDuration(Slot); }
double ARacerPawn::GetActionEffectRemaining(RagingRacer::EActionSlot Slot) const
{
    return Actions?Actions->GetEffects().GetRemaining(Slot):0.;
}

RagingRacer::EActionAttemptNotice ARacerPawn::GetActionAttemptNotice(RagingRacer::EActionSlot Slot) const
{
    return GetWorld()&&bDriveEligible?ActionAttempts.Read(Slot,GetWorld()->GetTimeSeconds()):
        RagingRacer::EActionAttemptNotice::None;
}

void ARacerPawn::UpdateRespawnCollision()
{
    if (!bPawnCollisionDeferred || !GetWorld()) return;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(RespawnClearance),false,this);
    FCollisionObjectQueryParams Objects;
    Objects.AddObjectTypesToQuery(ECC_Pawn);
    // Object query is independent of our temporary response to Pawn.
    if (GetWorld()->OverlapAnyTestByObjectType(GetActorLocation(),FQuat::Identity,Objects,
        FCollisionShape::MakeSphere(Hull->GetScaledSphereRadius()+5),Query)) return;
    Hull->SetCollisionResponseToChannel(ECC_Pawn,ECR_Block);
    bPawnCollisionDeferred = false;
}

bool ARacerPawn::SetRaceDriver(const FString& DriverId)
{
    if (!HasAuthority() || bDriveEligible || !RagingRacer::FindDriver(DriverId)) return false;
    const auto* Profile=RagingRacer::FindDriver(DriverId);
    const double Capacity=RagingRacer::DriverHealthCapacity(BaseRaceHealth,Profile);
    if (!Combat->SetInitialCapacity(Capacity)) return false;
    if (!Actions->SetFireRate(RagingRacer::DriverMultiplier(Profile->Offense))) return false;
    MaxRaceHealth=Capacity;
    ActiveDriverId=DriverId;
    return true;
}

void ARacerPawn::SetRaceUpgrades(const RagingRacer::FVehicleUpgrades& Upgrades)
{
    if (HasAuthority() && !bDriveEligible) RaceUpgrades = Upgrades;
}

double ARacerPawn::GetOffenseMultiplier() const
{
    return RagingRacer::UpgradeMultiplier(RaceUpgrades,RagingRacer::EUpgradeCategory::Offense)*RagingRacer::DriverWeaponMultiplier(RagingRacer::FindDriver(ActiveDriverId));
}

void ARacerPawn::DiscardPendingCollisionDamage()
{
    PendingCollision = {};
    PendingLandingDamage=0;
}

void ARacerPawn::ResolvePendingCollisionDamage()
{
    const auto Event = PendingCollision;
    const double Landing=PendingLandingDamage;
    DiscardPendingCollisionDamage();
    if (!HasAuthority() || !bDriveEligible) return;
    if (CollisionCooldown<=0 && Event.Amount>0)
    {
        CollisionCooldown=0.35;
        if(IsPlayerControlled())PlayLocalRaceSound(RagingRacer::ERaceSound::Collision,FMath::Clamp(Event.Amount/20.,.25,1.));
        ReceiveRaceDamage(Event,nullptr);
    }
    if (bDriveEligible && Landing>0)
        ReceiveRaceDamage({Landing,RagingRacer::EDamageKind::Landing,RagingRacer::EHitDirection::Unknown},nullptr);
}

void ARacerPawn::ApplyEnvironmentalHeat(const RagingRacer::FGreyboxCourse& Course,double Seconds,
    bool bDefinedTrack,bool bInDefinedHeat)
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible) return;
    const double Amount=bDefinedTrack?HeatDamageInZone(bInDefinedHeat,Surface.HeatExposure,Seconds):
        HeatDamage(Course,GetActorLocation(),Surface.HeatExposure,Seconds);
    if (Amount>0)
        ReceiveRaceDamage({Amount,EDamageKind::Heat,EHitDirection::Unknown},nullptr);
}

bool ARacerPawn::CanBeGuidedTarget() const
{
    return bDriveEligible && RagingRacer::CanMaintainGuidance(Actions->GetEffects());
}

void ARacerPawn::SpawnGaleFollowup()
{
    if (!HasAuthority() || !bDriveEligible || ActiveVehicleId!=TEXT("V06") || !GetWorld()) return;
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    if (auto* Shot=GetWorld()->SpawnActor<AGreyboxProjectile>(GetActorLocation(),GetActorRotation(),Params); IsValid(Shot))
        Shot->Initialize(this,nullptr,RagingRacer::EProjectileProfile::Rotary);
}

void ARacerPawn::ApplyEnvironmentalCorrosion(double Seconds)
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible) return;
    const double Amount=bDefinedEnvironment?
        DefinedCorrosionDamage(EnvironmentDefinition,EnvironmentRoad,EnvironmentZones,
            GetActorLocation(),Surface.CorrosionExposure,Seconds):
        CorrosionDamage(RaceCourse,GetActorLocation(),Surface.CorrosionExposure,Seconds);
    if (Amount>0)
        ReceiveRaceDamage({Amount,EDamageKind::Corrosion,EHitDirection::Unknown},nullptr);
}

void ARacerPawn::ApplyRearImpairment(const RagingRacer::FRearHazardImpact& Impact,ARacerPawn* Source)
{
    if (!HasAuthority() || !bDriveEligible || Source==this) return;
    if (Impact.ApplyImpairment(Impairments,ActiveVehicleId,Surface.SporeExposure))
        AcidSource=Source;
}

bool ARacerPawn::ApplyAcid(double Seconds,double Rate,ARacerPawn* Source)
{
    if (!HasAuthority() || !bDriveEligible || Source==this) return false;
    if (!Impairments.Acid.Apply(Seconds,Rate)) return false;
    AcidSource=Source;
    return true;
}

void ARacerPawn::ResolveAcidDamage(double Seconds)
{
    if (!HasAuthority() || !bDriveEligible) return;
    const double Damage=Impairments.Acid.Advance(Seconds);
    auto* Source=AcidSource.Get();
    if (!Impairments.Acid.IsActive()) AcidSource.Reset();
    if (Damage>0) ReceiveRaceDamage({Damage,RagingRacer::EDamageKind::Corrosion,RagingRacer::EHitDirection::Unknown},Source);
}

void ARacerPawn::ApplyEnvironmentalSpores()
{
    if (!HasAuthority() || !bDriveEligible) return;
    if (GetLocalOrganicZone()==2)
        Impairments.Spores.Apply(1.5,Surface.SporeExposure);
}

bool ARacerPawn::IsCloaked() const
{
    return bDriveEligible && RagingRacer::IsCloaked(Actions->GetEffects());
}
