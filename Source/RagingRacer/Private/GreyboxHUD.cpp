#include "GreyboxHUD.h"
#include "GreyboxHUDLayout.h"
#include "CombatHUDReadout.h"
#include "PrototypeCombatVisual.h"
#include "MenuChassisPreview.h"
#include "MenuLoadoutDetails.h"
#include "MinimapProjection.h"
#include "GreyboxRaceMode.h"
#include "RacerPawn.h"
#include "GreyboxPickup.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

void AGreyboxHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !GetWorld() || !GEngine) return;
    const auto* Mode = Cast<AGreyboxRaceMode>(GetWorld()->GetAuthGameMode());
    const auto* PC = GetOwningPlayerController();
    const auto* Pawn = PC ? Cast<ARacerPawn>(PC->GetPawn()) : nullptr;
    if (!Mode) return;
    using namespace RagingRacer;
    const auto& Race = Mode->GetRaceState();
    UFont* Font = GEngine->GetMediumFont();
    if (!Font) return;
    if (Canvas->ClipX<=0 || Canvas->ClipY<=0) return;
    const auto Layout=FGreyboxHUDLayout::Resolve(Canvas->ClipX,Canvas->ClipY,Mode->GetGarageSelection());
    const float Scale=static_cast<float>(Layout.Scale);
    const auto TextAt=[&](const FString& Text,const FLinearColor& Color,float X,float PosY,UFont* InFont,float Size=1.0f,bool bScalePosition=false)
    {
        DrawText(Text,Color,X*Scale,PosY*Scale,InFont,Size*Scale,false);
    };
    const auto Panel=[&](const FLinearColor& Color,float X,float PosY,float Width,float Height)
    {
        DrawRect(Color,X*Scale,PosY*Scale,Width*Scale,Height*Scale);
    };
    const auto RGB=[](const FVector& V){return FLinearColor(float(V.X),float(V.Y),float(V.Z),1);};
    const auto ChassisPreview=[&](const FString& Vehicle,float X,float Y,float Size)
    {
        Panel(FLinearColor(.035f,.055f,.08f,1),X,Y,Size,Size);
        for(int32 I=1;I<8;++I)
        {
            Panel(FLinearColor(.08f,.13f,.18f,1),X+Size*I/8,Y,1,Size);
            Panel(FLinearColor(.08f,.13f,.18f,1),X,Y+Size*I/8,Size,1);
        }
        TArray<FMenuChassisPart> Parts;
        if(!BuildMenuChassisPreview(Vehicle,Parts))return;
        for(const auto& P:Parts)
        {
            const float PX=X+float(P.X-P.W*.5)*Size,PY=Y+float(P.Y-P.H*.5)*Size;
            const float W=float(P.W)*Size,H=float(P.H)*Size;
            // Rasterized ellipse on the Canvas, original schematic, no textures.
            if(P.Round)
                for(int32 I=0;I<12;++I)
                {
                    const double T=2*(I+.5)/12.-1.;
                    const float Ratio=float(FMath::Sqrt(FMath::Max(0.,1-T*T)));
                    Panel(RGB(P.Color),PX+W*(1-Ratio)*.5f,PY+I*H/12,W*Ratio,H/12+.2f);
                }
            else Panel(RGB(P.Color),PX,PY,W,H);
        }
    };
    const auto WorldPreview=[&](int32 Index,float X,float Y,float Size)
    {
        const FVector V=MenuWorldColor(Index);
        // Sphere-like disc with three broad latitude bands.
        for(int32 I=0;I<24;++I)
        {
            const double T=2*(I+.5)/24.-1.;
            const float W=Size*float(FMath::Sqrt(FMath::Max(0.,1-T*T)));
            const double Light=(.60+.40*(1-FMath::Abs(T)))*(I%7<2?.83:1.);
            Panel(RGB(V*Light),X+(Size-W)*.5f,Y+I*Size/24,W,Size/24+.3f);
        }
    };
    const auto ActionDetails=[&](const FString& Vehicle,float X,float Y)
    {
        const FLinearColor SlotColors[]={FLinearColor(.26f,.62f,1),FLinearColor(1,.32f,.25f),FLinearColor(1,.78f,.24f),FLinearColor(.30f,.88f,.43f)};
        const TCHAR* Roles[]={TEXT("FORWARD"),TEXT("REAR"),TEXT("SPECIAL"),TEXT("DEFENSE")};
        TextAt(TEXT("BASE LOADOUT"),FLinearColor(.65f,.7f,.8f),X,Y,Font,.8f);
        for(int32 I=0;I<4;++I)
        {
            FMenuActionDetail D;
            if(!ResolveMenuActionDetail(Vehicle,static_cast<EActionSlot>(I),D))continue;
            const float RY=Y+23+I*62;
            Panel(FLinearColor(.10f,.14f,.20f,1),X,RY,196,58);
            Panel(SlotColors[I],X,RY,3,58);
            TextAt(FString::Printf(TEXT("%s  %s"),D.Button,Roles[I]),SlotColors[I],X+8,RY+3,Font,.74f);
            TextAt(D.Name,FLinearColor::White,X+8,RY+19,Font,.76f);
            TextAt(FString::Printf(TEXT("%d charges | %.1fs CD"),D.BaseCapacity,D.BaseCooldown),FLinearColor(.65f,.7f,.8f),X+8,RY+35,Font,.68f);
            if(D.EffectDuration>0)
                TextAt(FString::Printf(TEXT("%.1fs active"),D.EffectDuration),FLinearColor(.65f,.7f,.8f),X+118,RY+3,Font,.64f);
        }
    };
    float Y = 20;
    const auto Line = [&](const FString& Text, const FLinearColor& Color = FLinearColor::White)
    {
        TextAt(Text,Color,24,Y,Font,1.0f,false);
        Y += 24;
    };
    if(Mode->IsDemoMenuOpen())
    {
        const auto& Menu=Mode->GetDemoMenu();
        const float CX=static_cast<float>(Layout.Width)*.5f;
        const float CY=static_cast<float>(Layout.Height)*.5f;
        const FLinearColor Background(.025f,.035f,.055f,1);
        const FLinearColor Accent(1,.58f,.16f,1);
        Panel(Background,0,0,Layout.Width,Layout.Height);
        Panel(FLinearColor(.07f,.10f,.15f,1),CX-310,CY-270,620,540);
        Panel(Accent,CX-310,CY-270,620,5);
        TextAt(TEXT("RAGING RACER"),FLinearColor::White,CX-268,CY-235,Font,2.1f);
        TextAt(Menu.bPause?(Menu.bCareerPause?TEXT("CAREER | RACE PAUSED"):TEXT("RACE PAUSED")):TEXT("FIRST PLAYABLE | LOCAL MODES"),Accent,CX-265,CY-180,Font,1.05f);
        if(Menu.Page==EDemoMenuPage::Main)
        {
            // Decorative motorsport panel; does not change menu command order.
            Panel(FLinearColor(.035f,.055f,.08f,1),CX+326,CY-270,220,540);
            Panel(Accent,CX+326,CY-270,220,5);
            WorldPreview(Menu.WorldIndex,CX+376,CY-234,120);
            ChassisPreview(Menu.VehicleId(),CX+346,CY-80,180);
            TextAt(TEXT("12 WORLDS"),Accent,CX+346,CY+130,Font,1.05f);
            TextAt(TEXT("12 CHASSIS"),FLinearColor::White,CX+346,CY+161,Font,1.05f);
            TextAt(TEXT("12 DRIVERS"),FLinearColor::White,CX+346,CY+192,Font,1.05f);
            const TCHAR* Rows[]={Menu.bPause?TEXT("RESUME RACE"):TEXT("START RACE"),Menu.bPause?TEXT("RESTART RACE"):TEXT("CONTROLS"),TEXT("SETTINGS"),Menu.bPause?TEXT("MAIN MENU"):Menu.HasRaceSetup()?TEXT("RACE SETUP"):TEXT("QUIT GAME"),Menu.HasCareerEntry()?TEXT("CAREER"):TEXT("QUIT GAME"),TEXT("QUIT GAME")};
            for(int32 I=0;I<Menu.MainRowCount();++I)
            {
                const float RY=CY-110+I*(Menu.HasCareerEntry()?49:Menu.HasRaceSetup()?54:65);
                const bool Chosen=Menu.Selected==I;
                Panel(Chosen?FLinearColor(.22f,.13f,.06f,1):FLinearColor(.10f,.14f,.20f,1),CX-265,RY,530,Menu.HasCareerEntry()?45:51);
                if(Chosen)Panel(Accent,CX-265,RY,5,Menu.HasCareerEntry()?45:51);
                TextAt(Rows[I],Chosen?Accent:FLinearColor::White,CX-245,RY+13,Font,1.15f);
            }
            TextAt(TEXT("UP / DOWN or D-PAD     ENTER / A: SELECT"),FLinearColor(.65f,.7f,.8f,1),CX-265,CY+195,Font,.9f);
        }
        else if(Menu.Page==EDemoMenuPage::ConfirmAbort)
        {
            TextAt(Menu.PendingAbort==EDemoMenuCommand::Restart?TEXT("RESTART CAREER RACE?"):TEXT("LEAVE CAREER RACE?"),Accent,CX-265,CY-100,Font,1.35f);
            TextAt(TEXT("Current race points and credits will be discarded."),FLinearColor::White,CX-265,CY-43,Font,1);
            TextAt(TEXT("Previously saved progress remains unchanged."),FLinearColor::White,CX-265,CY-8,Font,1);
            TextAt(TEXT("A / ENTER: CONFIRM"),Accent,CX-265,CY+70,Font,1.1f);
            TextAt(TEXT("B / ESC / VIEW: CANCEL"),FLinearColor::White,CX-265,CY+112,Font,1.1f);
        }
        else if(Menu.Page==EDemoMenuPage::RaceSetup)
        {
            const TCHAR* Worlds[]={TEXT("DESERT-01"),TEXT("Glacies"),TEXT("Bog-Prime"),TEXT("Vulcanis"),
                TEXT("Pelagia"),TEXT("Aeolus"),TEXT("Corrosia"),TEXT("Baryon"),TEXT("Mycelia"),TEXT("Rubicon"),TEXT("Selene-V"),TEXT("Aethelgard")};
            const TCHAR* Vehicles[]={TEXT("Dune-Viper MK-IV"),TEXT("Cryo-Fang X7"),TEXT("Mire-Crusher 8x8"),TEXT("Magma-Breaker V12"),
                TEXT("Hydro-Dart S9"),TEXT("Gale-Phantom GT"),TEXT("Acid-Runner K2"),TEXT("Gravity-Titan"),TEXT("Spore-Stalker"),TEXT("Canyon-Wraith"),TEXT("Zero-G Striker"),TEXT("Neon-Bastion")};
            const int32 W=FMath::Clamp(Menu.WorldIndex,0,11),V=FMath::Clamp(Menu.VehicleIndex,0,11),D=FMath::Clamp(Menu.DriverIndex,0,11);
            const TCHAR* Names[]={TEXT("PLANET"),TEXT("VEHICLE"),TEXT("DRIVER"),TEXT("START TEST RACE")};
            const FString Values[]={FString::Printf(TEXT("%s  (%d/12)"),Worlds[W],W+1),
                FString::Printf(TEXT("%s  (%d/12)"),Vehicles[V],V+1),
                FString(DriverDisplay[D].Name),TEXT("")};
            for(int32 I=0;I<4;++I)
            {
                const float RY=CY-125+I*70;
                const bool Chosen=Menu.SetupRow==I;
                Panel(Chosen?FLinearColor(.22f,.13f,.06f,1):FLinearColor(.10f,.14f,.20f,1),CX-265,RY,530,61);
                TextAt(Names[I],Chosen?Accent:FLinearColor::White,CX-250,RY+6,Font,1.0f);
                if(I<3)TextAt(Values[I],Accent,CX-250,RY+30,Font,1.0f);
            }
            Panel(FLinearColor(.035f,.055f,.08f,1),CX+326,CY-270,220,540);
            WorldPreview(W,CX+474,CY-236,58);
            ChassisPreview(Menu.VehicleId(),CX+346,CY-250,120);
            ActionDetails(Menu.VehicleId(),CX+338,CY-112);
            TextAt(TEXT("BASE VALUES / BEFORE BONUSES"),FLinearColor::White,CX+338,CY+177,Font,.66f);
            TextAt(TEXT("UP / DOWN: ROW   LEFT / RIGHT or A: CHANGE"),Accent,CX-265,CY+170,Font,.9f);
            TextAt(TEXT("ESC / B: BACK   |   No career rewards"),FLinearColor(.65f,.7f,.8f,1),CX-265,CY+199,Font,.85f);
        }
        else if(Menu.Page==EDemoMenuPage::Controls)
        {
            const TCHAR* Rows[]={
                TEXT("W / S  or  RT / LT   -   Accelerate / reverse"),
                TEXT("A / D  or  Left stick   -   Steer"),
                TEXT("Space / RB   -   Brake"),
                TEXT("1 / X   -   Forward weapon"),
                TEXT("2 / B   -   Rear weapon"),
                TEXT("3 / Y   -   Special ability"),
                TEXT("4 / A   -   Active defense"),
                TEXT("Esc / View   -   Pause / return after finish")
            };
            for(int32 I=0;I<8;++I)TextAt(Rows[I],FLinearColor::White,CX-265,CY-112+I*34,Font,.95f);
            TextAt(TEXT("ENTER / A or ESC / B: BACK"),Accent,CX-265,CY+195,Font,.95f);
        }
        else if(Menu.Page==EDemoMenuPage::AudioMix)
        {
            TextAt(TEXT("AUDIO MIXER"),FLinearColor::White,CX-265,CY-126,Font,1.3f);
            const TCHAR* Names[]={TEXT("ENGINES"),TEXT("WEAPONS / EFFECTS"),TEXT("AMBIENCE"),TEXT("MUSIC")};
            for(int32 I=0;I<4;++I)
            {
                const float RY=CY-86+I*57;
                const bool Chosen=Menu.AudioRow==I;
                Panel(Chosen?FLinearColor(.22f,.13f,.06f,1):FLinearColor(.10f,.14f,.20f,1),CX-265,RY,530,48);
                TextAt(Names[I],FLinearColor::White,CX-250,RY+6,Font,.95f);
                const int32 V=Menu.AudioMix.Get(I);
                Panel(FLinearColor(.2f,.25f,.31f,1),CX-250,RY+31,400,7);
                Panel(Accent,CX-250,RY+31,400*V/100.f,7);
                TextAt(FString::Printf(TEXT("%d%%"),V),Accent,CX+195,RY+10,Font,.95f);
            }
            TextAt(TEXT("LEFT / RIGHT: 10%   |   UP / DOWN: CHANNEL"),Accent,CX-265,CY+170,Font,.9f);
            TextAt(TEXT("ESC / B: BACK   |   Local WAV files: Saved/Music"),FLinearColor(.65f,.7f,.8f,1),CX-265,CY+199,Font,.85f);
        }
        else
        {
            TextAt(TEXT("SETTINGS"),FLinearColor::White,CX-265,CY-126,Font,1.3f);
            const FIntPoint Res=Menu.ResolutionSize(Menu.Resolution);
            const TCHAR* Names[]={TEXT("RACE AUDIO"),TEXT("MASTER VOLUME"),TEXT("DEFAULT CAMERA"),TEXT("WINDOW SIZE"),TEXT("DISPLAY MODE"),TEXT("AUDIO MIXER")};
            const FString Values[]={Menu.bAudio?TEXT("ON"):TEXT("OFF"),FString::Printf(TEXT("%d%%"),Menu.Volume),
                Menu.bHeading?TEXT("HEADING UP"):TEXT("WORLD UP"),
                FString::Printf(TEXT("%d x %d"),Res.X,Res.Y),
                Menu.bBorderless?TEXT("BORDERLESS"):TEXT("WINDOWED"),TEXT("OPEN >")};
            for(int32 I=0;I<6;++I)
            {
                const float RY=CY-86+I*39;
                const bool Chosen=Menu.SettingsRow==I;
                Panel(Chosen?FLinearColor(.22f,.13f,.06f,1):FLinearColor(.10f,.14f,.20f,1),CX-265,RY,530,35);
                TextAt(Names[I],FLinearColor::White,CX-250,RY+10,Font,.95f);
                TextAt(Values[I],Accent,CX+40,RY+10,Font,.95f);
            }
            TextAt(TEXT("UP / DOWN: SELECT   ENTER / A: CHANGE"),Accent,CX-265,CY+170,Font,.9f);
            TextAt(TEXT("ESC / B: BACK   |   Saved separately from career"),FLinearColor(.65f,.7f,.8f,1),CX-265,CY+199,Font,.85f);
        }
        return;
    }
    if (Mode->IsCareerSaveBlocked() && Race.GetPhase() == ERacePhase::Idle)
    {
        Line(TEXT("CAREER PROFILE UNAVAILABLE"),FLinearColor::Yellow);
        Line(TEXT("Check save files before restarting the level."));
        Line(TEXT("ESC / VIEW: main menu (generated map)"));
        return;
    }
    if (Mode->IsSelectingDriver())
    {
        const auto& Selection=Mode->GetDriverSelection();
        const auto& P=Selection.GetProfile();
        const auto& D=Selection.GetDisplay();
        const float X=float(Layout.Width)*.5f-560,Y0=float(Layout.Height)*.5f-310;
        const FLinearColor Gold(1,.7f,.22f),Muted(.65f,.7f,.8f);
        Panel(FLinearColor(.025f,.035f,.055f,1),0,0,Layout.Width,Layout.Height);
        Panel(FLinearColor(.07f,.10f,.15f,1),X,Y0,1120,620);
        Panel(Gold,X,Y0,1120,5);
        TextAt(TEXT("CAREER | CHOOSE YOUR DRIVER"),Gold,X+24,Y0+20,Font,1.3f);
        TextAt(FString::Printf(TEXT("%02d / 12  |  %s"),Selection.GetIndex()+1,D.Name),FLinearColor::White,X+24,Y0+58,Font,1.55f);
        TextAt(FString::Printf(TEXT("Signature: %s  |  Home: %s"),P.SignatureVehicle,P.HomeWorld),Muted,X+24,Y0+100,Font,1);
        const TCHAR* Names[]={TEXT("ACCELERATION"),TEXT("TOP SPEED"),TEXT("HANDLING"),TEXT("OFFENSE"),TEXT("WEAPON STRENGTH"),TEXT("DEFENSE")};
        TextAt(TEXT("DRIVER MODIFIERS  |  -30% / +30%"),Muted,X+24,Y0+145,Font,.9f);
        for(int32 I=0;I<6;++I)
        {
            FDriverAttributeBar B;DriverAttributeAt(P,I,B);
            const float RY=Y0+180+I*47;
            Panel(FLinearColor(.10f,.14f,.20f,1),X+24,RY,520,42);
            TextAt(Names[I],FLinearColor::White,X+34,RY+10,Font,.82f);
            const FLinearColor Color=B.Percent<0?FLinearColor(1,.35f,.25f):B.Percent>0?FLinearColor(.32f,.85f,.48f):Muted;
            Panel(FLinearColor(.2f,.25f,.31f,1),X+233,RY+14,200,12);
            if(B.Width>0)Panel(Color,X+233+float(B.Start)*200,RY+14,float(B.Width)*200,12);
            Panel(FLinearColor::White,X+332,RY+12,2,16);
            TextAt(FString::Printf(TEXT("%+d%%"),B.Percent),Color,X+453,RY+10,Font,.95f);
        }
        ChassisPreview(P.SignatureVehicle,X+582,Y0+144,150);
        WorldPreview(Selection.GetIndex(),X+786,Y0+153,112);
        TextAt(TEXT("SIGNATURE CHASSIS"),Muted,X+582,Y0+297,Font,.78f);
        TextAt(TEXT("HOME WORLD"),Muted,X+786,Y0+277,Font,.78f);
        float TY=Y0+335;
        const auto Wrap=[&](const FString& Text)
        {
            FString Current;
            TArray<FString> Words;Text.ParseIntoArrayWS(Words);
            for(const auto& Word:Words)
            {
                if(Current.Len()+Word.Len()+1>64&&!Current.IsEmpty())
                {TextAt(Current,Muted,X+574,TY,Font,.78f);TY+=17;Current.Reset();}
                if(!Current.IsEmpty())Current+=TEXT(" ");
                Current+=Word;
            }
            if(!Current.IsEmpty()){TextAt(Current,Muted,X+574,TY,Font,.78f);TY+=17;}
        };
        TextAt(TEXT("STRENGTHS"),FLinearColor(.32f,.85f,.48f),X+574,TY,Font,.9f);TY+=21;Wrap(D.Strength);
        TY+=9;TextAt(TEXT("WEAKNESSES"),Gold,X+574,TY,Font,.9f);TY+=21;Wrap(D.Weakness);
        TextAt(TEXT("LEFT / RIGHT: choose driver   |   A / ENTER: confirm"),Gold,X+24,Y0+510,Font,1);
        TextAt(TEXT("All drivers can use any owned chassis. Signature is not a restriction."),Muted,X+24,Y0+550,Font,.9f);
        TextAt(TEXT("ESC / VIEW: main menu"),Muted,X+24,Y0+581,Font,.9f);
        return;
    }
    if(Mode->IsPreRaceGarage())
    {
        const auto& Garage=Mode->GetPreRaceGarage();
        const TCHAR* Vehicles[]={TEXT("Dune-Viper MK-IV"),TEXT("Cryo-Fang X7"),TEXT("Mire-Crusher 8x8"),TEXT("Magma-Breaker V12"),
            TEXT("Hydro-Dart S9"),TEXT("Gale-Phantom GT"),TEXT("Acid-Runner K2"),TEXT("Gravity-Titan"),TEXT("Spore-Stalker"),TEXT("Canyon-Wraith"),TEXT("Zero-G Striker"),TEXT("Neon-Bastion")};
        const float CX=float(Layout.Width)*.5f,CY=float(Layout.Height)*.5f;
        const FLinearColor Gold(1,.7f,.22f),Muted(.65f,.7f,.8f);
        Panel(FLinearColor(.025f,.035f,.055f,1),0,0,Layout.Width,Layout.Height);
        Panel(FLinearColor(.07f,.10f,.15f,1),CX-310,CY-270,620,540);
        Panel(FLinearColor(.07f,.10f,.15f,1),CX+326,CY-270,220,540);
        Panel(Gold,CX+326,CY-270,220,5);
        ChassisPreview(Garage.VehicleId(),CX+346,CY-250,120);
        WorldPreview(Garage.VehicleIndex(),CX+474,CY-236,58);
        ActionDetails(Garage.VehicleId(),CX+338,CY-112);
        TextAt(TEXT("BASE VALUES / BEFORE BONUSES"),Muted,CX+338,CY+177,Font,.66f);
        TextAt(TEXT("CAREER | GARAGE"),Gold,CX-285,CY-245,Font,1.5f);
        TextAt(FString::Printf(TEXT("Credits: %lld"),static_cast<long long>(Mode->GetCareerBalance())),Muted,CX-285,CY-205,Font);
        const FString VehicleStatus=Mode->GarageVehicleOwned()?TEXT("OWNED"):
            !Mode->GarageVehicleUnlocked()?TEXT("LOCKED"):
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GarageVehiclePrice()));
        const TCHAR* Names[]={TEXT("ENGINE"),TEXT("TRACTION"),TEXT("OFFENSE"),TEXT("DEFENSE")};
        for(int32 I=0;I<5;++I)
        {
            const float Y0=CY-165+I*56;
            const bool Chosen=Garage.GetRow()==I;
            Panel(Chosen?FLinearColor(.22f,.13f,.06f,1):FLinearColor(.10f,.14f,.20f,1),CX-285,Y0,570,49);
            FString Label;
            if(I==0)Label=FString::Printf(TEXT("%s  |  %s"),Vehicles[Garage.VehicleIndex()],*VehicleStatus);
            else
            {
                const auto Category=static_cast<EUpgradeCategory>(I-1);
                const FString Price=!Mode->GarageVehicleOwned()?TEXT("REQUIRES OWNERSHIP"):
                    Mode->GarageUpgradeInstalled(Category)?TEXT("INSTALLED"):
                    FString::Printf(TEXT("%d credits"),Mode->GarageUpgradePrice(Category));
                Label=FString::Printf(TEXT("%s  |  %s"),Names[I-1],*Price);
            }
            TextAt(Label,Chosen?Gold:FLinearColor::White,CX-270,Y0+12,Font,1);
        }
        TextAt(Mode->GetGarageFeedback(),Gold,CX-285,CY+128,Font,.95f);
        TextAt(TEXT("LEFT / RIGHT on vehicle: browse | A / ENTER: buy"),Muted,CX-285,CY+164,Font,.9f);
        TextAt(TEXT("UP / DOWN: row | B / Backspace: race selection"),Muted,CX-285,CY+190,Font,.9f);
        return;
    }
    if(Mode->IsCareerOverview())
    {
        const TCHAR* Worlds[]={TEXT("DESERT-01"),TEXT("Glacies"),TEXT("Bog-Prime"),TEXT("Vulcanis"),
            TEXT("Pelagia"),TEXT("Aeolus"),TEXT("Corrosia"),TEXT("Baryon"),TEXT("Mycelia"),TEXT("Rubicon"),TEXT("Selene-V"),TEXT("Aethelgard")};
        const TCHAR* Vehicles[]={TEXT("Dune-Viper MK-IV"),TEXT("Cryo-Fang X7"),TEXT("Mire-Crusher 8x8"),TEXT("Magma-Breaker V12"),
            TEXT("Hydro-Dart S9"),TEXT("Gale-Phantom GT"),TEXT("Acid-Runner K2"),TEXT("Gravity-Titan"),TEXT("Spore-Stalker"),TEXT("Canyon-Wraith"),TEXT("Zero-G Striker"),TEXT("Neon-Bastion")};
        const FLinearColor Gold(1,.7f,.22f),Muted(.65f,.7f,.8f);
        const float CX=float(Layout.Width)*.5f,CY=float(Layout.Height)*.5f;
        const float X=CX-580,Y0=CY-315;
        Panel(FLinearColor(.025f,.035f,.055f,1),0,0,Layout.Width,Layout.Height);
        Panel(FLinearColor(.07f,.10f,.15f,1),X,Y0,1160,630);
        TextAt(TEXT("CAREER | GALACTIC PROGRESS"),Gold,X+24,Y0+18,Font,1.6f);
        int32 Owned=0;
        for(int32 I=0;I<12;++I)if(Mode->GetCareerOverviewRow(I).Owned)++Owned;
        TextAt(FString::Printf(TEXT("Qualified: %d / 12  |  Vehicles: %d / 12  |  Credits: %lld"),
            Mode->GetQualifiedWorldCount(),Owned,static_cast<long long>(Mode->GetCareerBalance())),Muted,X+24,Y0+57,Font);
        TextAt(TEXT("PLANET"),Muted,X+24,Y0+94,Font,.9f);
        TextAt(TEXT("POINTS"),Muted,X+290,Y0+94,Font,.9f);
        TextAt(TEXT("STATUS"),Muted,X+535,Y0+94,Font,.9f);
        TextAt(TEXT("HOME CHASSIS"),Muted,X+730,Y0+94,Font,.9f);
        for(int32 I=0;I<12;++I)
        {
            const auto R=Mode->GetCareerOverviewRow(I);
            const float Y=Y0+119+I*37;
            const bool Qualified=R.Status==EWorldProgressStatus::Qualified;
            const bool Locked=R.Status==EWorldProgressStatus::Locked;
            const FLinearColor Color=Qualified?FLinearColor::Green:Locked?Muted:Gold;
            Panel(FLinearColor(.10f,.14f,.20f,1),X+15,Y,1130,33);
            WorldPreview(I,X+24,Y+4,25);
            TextAt(FString::Printf(TEXT("P%02d  %s"),I+1,Worlds[I]),Color,X+58,Y+5,Font,.95f);
            TextAt(FString::Printf(TEXT("%lld / %d"),static_cast<long long>(R.Points),QualificationThreshold),Color,X+290,Y+4,Font,.85f);
            Panel(FLinearColor(.20f,.24f,.30f,1),X+395,Y+13,115,8);
            if(R.Fraction>0)Panel(Color,X+395,Y+13,115*float(R.Fraction),8);
            TextAt(Qualified?TEXT("QUALIFIED"):Locked?TEXT("LOCKED"):TEXT("AVAILABLE"),Color,X+535,Y+5,Font,.9f);
            TextAt(Vehicles[I],FLinearColor::White,X+730,Y+5,Font,.9f);
            TextAt(R.Owned?TEXT("OWNED"):TEXT("NOT OWNED"),R.Owned?FLinearColor::Green:Muted,X+990,Y+5,Font,.85f);
        }
        TextAt(TEXT("A / ENTER or B / Backspace: return to race selection"),Muted,X+24,Y0+582,Font,1);
        return;
    }
    if(Mode->IsSelectingCareerRace())
    {
        const auto& Setup=Mode->GetCareerRaceSetup();
        const TCHAR* Worlds[]={TEXT("DESERT-01"),TEXT("Glacies"),TEXT("Bog-Prime"),TEXT("Vulcanis"),
            TEXT("Pelagia"),TEXT("Aeolus"),TEXT("Corrosia"),TEXT("Baryon"),TEXT("Mycelia"),TEXT("Rubicon"),TEXT("Selene-V"),TEXT("Aethelgard")};
        const TCHAR* Vehicles[]={TEXT("Dune-Viper MK-IV"),TEXT("Cryo-Fang X7"),TEXT("Mire-Crusher 8x8"),TEXT("Magma-Breaker V12"),
            TEXT("Hydro-Dart S9"),TEXT("Gale-Phantom GT"),TEXT("Acid-Runner K2"),TEXT("Gravity-Titan"),TEXT("Spore-Stalker"),TEXT("Canyon-Wraith"),TEXT("Zero-G Striker"),TEXT("Neon-Bastion")};
        const float CX=float(Layout.Width)*.5f,CY=float(Layout.Height)*.5f;
        const FLinearColor Gold(1,.7f,.22f),Muted(.65f,.7f,.8f);
        Panel(FLinearColor(.025f,.035f,.055f,1),0,0,Layout.Width,Layout.Height);
        Panel(FLinearColor(.07f,.10f,.15f,1),CX-310,CY-250,620,500);
        Panel(Gold,CX-310,CY-250,620,5);
        Panel(FLinearColor(.07f,.10f,.15f,1),CX+326,CY-250,220,500);
        Panel(Gold,CX+326,CY-250,220,5);
        WorldPreview(Setup.WorldIndex(),CX+474,CY-222,58);
        ChassisPreview(Setup.VehicleId(),CX+346,CY-233,120);
        ActionDetails(Setup.VehicleId(),CX+338,CY-102);
        TextAt(TEXT("BASE VALUES / BEFORE BONUSES"),Muted,CX+338,CY+187,Font,.66f);
        TextAt(TEXT("CAREER | RACE SELECTION"),Gold,CX-285,CY-225,Font,1.5f);
        TextAt(FString::Printf(TEXT("Credits: %lld   |   Qualified: %d / 12"),
            static_cast<long long>(Mode->GetCareerBalance()),Mode->GetQualifiedWorldCount()),Muted,CX-285,CY-180,Font,1);
        const TCHAR* Labels[]={TEXT("UNLOCKED PLANET"),TEXT("OWNED VEHICLE"),TEXT("START CAREER RACE"),TEXT("GARAGE / DEALER"),TEXT("GALACTIC PROGRESS")};
        const FString Values[]={FString::Printf(TEXT("%s | %lld / 50 points"),Worlds[Setup.WorldIndex()],static_cast<long long>(Mode->GetSetupWorldPoints())),
            FString(Vehicles[Setup.VehicleIndex()]),TEXT(""),TEXT(""),TEXT("")};
        for(int32 I=0;I<Setup.RowCount();++I)
        {
            const float Y0=CY-138+I*50;
            const bool Chosen=Setup.GetRow()==I;
            Panel(Chosen?FLinearColor(.22f,.13f,.06f,1):FLinearColor(.10f,.14f,.20f,1),CX-285,Y0,570,46);
            TextAt(Labels[I],Chosen?Gold:FLinearColor::White,CX-270,Y0+8,Font,1.05f);
            if(I<2)TextAt(Values[I],Muted,CX-270,Y0+24,Font,.95f);
        }
        TextAt(TEXT("UP / DOWN: row   LEFT / RIGHT or A: change"),Gold,CX-285,CY+125,Font,.95f);
        TextAt(TEXT("B / Backspace: driver   ESC / VIEW: main menu"),Muted,CX-285,CY+158,Font,.9f);
        TextAt(TEXT("Locked worlds and unowned chassis are skipped."),Muted,CX-285,CY+191,Font,.9f);
        return;
    }
    if (!Mode->GetFixtureStartError().IsEmpty())
    {
        Panel(FLinearColor(0,0,0,.9f),12,12,900,148);
        Line(TEXT("RACE INITIALIZATION FAILED"),FLinearColor::Red);
        Line(Mode->GetFixtureStartError(),FLinearColor::Yellow);
        Line(TEXT("See RAGING_RACER_FIXTURE_FAILED in the session log."));
        Line(TEXT("R / MENU: retry initialization. No automatic retries."));
        if(Mode->HasDemoMenu())Line(TEXT("ESC / VIEW: return to main menu."));
        return;
    }
    if(Mode->IsCareerFixture() && Race.GetPhase()==ERacePhase::Finished)
    {
        const auto* Result=Mode->GetPlayerRaceProgress();
        if(Result && Result->FinishRank>0)
        {
            const float X=float(Layout.Width)*.5f-350,Y0=float(Layout.Height)*.5f-275;
            const FLinearColor Gold(1,.7f,.22f),Muted(.65f,.7f,.8f);
            Panel(FLinearColor(.025f,.035f,.055f,.98f),X,Y0,700,550);
            Panel(Gold,X,Y0,700,5);
            TextAt(TEXT("CAREER | RACE COMPLETE"),Gold,X+28,Y0+24,Font,1.65f);
            TextAt(FString::Printf(TEXT("%s | POSITION %d / %d"),*Mode->GetActiveWorld(),Result->FinishRank,Mode->GetParticipantCount()),FLinearColor::White,X+28,Y0+76,Font,1.25f);
            TextAt(FString::Printf(TEXT("TOTAL TIME  %.3f s"),Result->FinishTime),FLinearColor::White,X+28,Y0+114,Font,1.05f);
            double Best=MAX_dbl;
            for(double Time:Result->LapTimes)Best=FMath::Min(Best,Time);
            for(int32 I=0;I<FMath::Min(3,Result->LapTimes.Num());++I)
            {
                const double Time=Result->LapTimes[I];
                const bool bBest=FMath::IsNearlyEqual(Time,Best,1.e-6);
                TextAt(FString::Printf(TEXT("LAP %d    %.3f s%s"),I+1,Time,bBest?TEXT("  BEST"):TEXT("")),bBest?Gold:Muted,X+28,Y0+147+I*26,Font,1);
            }
            const bool Blocked=Mode->IsCareerSaveBlocked();
            Panel(FLinearColor(.10f,.14f,.20f,1),X+20,Y0+240,660,164);
            TextAt(FString::Printf(TEXT("RACE POINTS: +%d   |   RACE CREDITS: +%lld"),PointsForRank(Result->FinishRank),static_cast<long long>(Mode->GetTestCredits())),Gold,X+32,Y0+252,Font,1.1f);
            TextAt(FString::Printf(TEXT("WORLD POINTS: %lld / %d"),static_cast<long long>(Mode->GetCareerPoints()),QualificationThreshold),FLinearColor::White,X+32,Y0+290,Font);
            TextAt(FString::Printf(TEXT("BALANCE: %lld CR   |   QUALIFIED: %d / 12"),static_cast<long long>(Mode->GetCareerBalance()),Mode->GetQualifiedWorldCount()),Muted,X+32,Y0+322,Font);
            TextAt(Blocked?TEXT("SAVE NOT CONFIRMED - RETRY REQUIRED"):TEXT("RESULT SAVED"),Blocked?FLinearColor::Red:FLinearColor::Green,X+32,Y0+365,Font,1);
            const FString Unlocked=Mode->GetNewlyUnlockedWorld();
            if(!Unlocked.IsEmpty())TextAt(FString::Printf(TEXT("NEW PLANET UNLOCKED: %s"),*Unlocked),Gold,X+28,Y0+421,Font,1.1f);
            else if(!Blocked&&Mode->IsCareerComplete())TextAt(TEXT("GALACTIC CHAMPION - CAREER COMPLETE"),Gold,X+28,Y0+421,Font,1.1f);
            TextAt(Blocked?TEXT("R / MENU: RETRY SAVE"):TEXT("R / MENU: NEXT RACE / GARAGE"),FLinearColor::White,X+28,Y0+470,Font,1.05f);
            if(!Mode->HasPendingCareerFinish())TextAt(TEXT("ESC / VIEW: MAIN MENU"),Muted,X+28,Y0+505,Font,.95f);
            return;
        }
    }
    if(!Mode->IsCareerFixture() && Race.GetPhase()==ERacePhase::Finished)
    {
        const auto* Result=Mode->GetPlayerRaceProgress();
        if(Result && Result->FinishRank>0)
        {
            const auto& Rewards=Mode->GetDevelopmentLedger();
            const float X=static_cast<float>(Layout.Width)*.5f-350;
            const float Y0=static_cast<float>(Layout.Height)*.5f-275;
            const FLinearColor Gold(1,.7f,.22f),Muted(.65f,.7f,.8f);
            Panel(FLinearColor(.025f,.035f,.055f,.97f),X,Y0,700,550);
            Panel(Gold,X,Y0,700,5);
            TextAt(TEXT("RACE COMPLETE"),Gold,X+28,Y0+24,Font,1.8f);
            TextAt(FString::Printf(TEXT("POSITION %d / %d"),Result->FinishRank,Mode->GetParticipantCount()),FLinearColor::White,X+28,Y0+80,Font,1.5f);
            TextAt(FString::Printf(TEXT("TOTAL TIME  %.3f s"),Result->FinishTime),FLinearColor::White,X+28,Y0+121,Font,1.1f);
            double Best=MAX_dbl;
            for(double Time:Result->LapTimes)Best=FMath::Min(Best,Time);
            for(int32 I=0;I<FMath::Min(3,Result->LapTimes.Num());++I)
            {
                const double Time=Result->LapTimes[I];
                const bool bBest=FMath::IsNearlyEqual(Time,Best,1.e-6);
                TextAt(FString::Printf(TEXT("LAP %d    %.3f s%s"),I+1,Time,bBest?TEXT("  BEST"):TEXT("")),bBest?Gold:Muted,X+28,Y0+160+I*28,Font,1.f);
            }
            Panel(FLinearColor(.10f,.14f,.20f,1),X+20,Y0+258,660,154);
            TextAt(FString::Printf(TEXT("ENEMY DESTRUCTIONS: %lld   +%lld CR"),static_cast<long long>(Rewards.GetConfirmedDestructions()),static_cast<long long>(Rewards.GetDestructionCredits())),FLinearColor::White,X+32,Y0+275,Font,1.f);
            TextAt(FString::Printf(TEXT("VALUE PICKUPS: %d   +%lld CR"),Rewards.GetValuePickupCount(),static_cast<long long>(Rewards.GetPickupCredits())),FLinearColor::White,X+32,Y0+308,Font,1.f);
            TextAt(FString::Printf(TEXT("TOTAL EARNED: %lld CR"),static_cast<long long>(Rewards.GetCredits())),Gold,X+32,Y0+346,Font,1.3f);
            TextAt(TEXT("Development credits only - no career settlement."),Muted,X+28,Y0+428,Font,.9f);
            TextAt(TEXT("R / MENU: RESTART"),FLinearColor::White,X+28,Y0+475,Font,1.05f);
            if(Mode->HasDemoMenu())TextAt(TEXT("ESC / VIEW: MAIN MENU"),FLinearColor::White,X+355,Y0+475,Font,1.05f);
            return;
        }
    }
    if (!Pawn) return;
    if(PC && (Race.GetPhase()==ERacePhase::Countdown || Race.GetPhase()==ERacePhase::Running))
    {
        // Presentation-only world-projected feedback from confirmed combat events.
        // No debug-drawing dependency, no gameplay collision and no hidden opponent cues.
        const auto DrawCombatCue=[&](const ARacerPawn* Racer)
        {
            if(!IsValid(Racer))return;
            const auto& Cue=Racer->GetCombatCue();
            double Progress=0;
            if(!Cue.Sample(GetWorld()->GetTimeSeconds(),Progress))return;
            if(Cue.Kind!=ECombatCue::Destruction && !Racer->IsRaceBodyVisible())return;
            FVector2D P;
            if(!PC->ProjectWorldLocationToScreen(Cue.Position+FVector(0,0,45),P,true))return;
            const float X=static_cast<float>(P.X),Y=static_cast<float>(P.Y);
            if(X<0||Y<0||X>Canvas->ClipX||Y>Canvas->ClipY)return;
            const bool Explosion=Cue.Kind==ECombatCue::Destruction;
            const bool Respawn=Cue.Kind==ECombatCue::Respawn;
            FLinearColor Color=Respawn?FLinearColor(.25f,.85f,1):Explosion?FLinearColor(1,.48f,.12f):FLinearColor(1,.8f,.3f);
            Color.A=static_cast<float>(1-Progress);
            const float Radius=static_cast<float>((Explosion?18+64*Progress:Respawn?10+35*Progress:8+24*Progress)*Scale);
            const auto Ring=[&](float R,int32 Sides,float Thickness)
            {
                for(int32 I=0;I<Sides;++I)
                {
                    const double A=2*PI*I/Sides,B=2*PI*(I+1)/Sides;
                    DrawLine(X+R*FMath::Cos(A),Y+R*FMath::Sin(A),X+R*FMath::Cos(B),Y+R*FMath::Sin(B),Color,Thickness*Scale);
                }
            };
            Ring(Radius,20,Explosion?3:2);
            if(Explosion||Respawn)Ring(Radius*.65f,16,1.5f);
            const auto Burst=CombatBurstProfile(Cue.Kind);
            for(int32 I=0;I<Burst.Rays;++I)
            {
                FVector A,B;
                if(!SampleCombatBurst(Cue.Kind,Progress,I,A,B))continue;
                FVector2D SA,SB;
                const FVector Origin=Cue.Position+FVector(0,0,45);
                if(PC->ProjectWorldLocationToScreen(Origin+A,SA,true)&&
                   PC->ProjectWorldLocationToScreen(Origin+B,SB,true))
                    DrawLine(float(SA.X),float(SA.Y),float(SB.X),float(SB.Y),Color,2*Scale);
            }
        };
        DrawCombatCue(Pawn);
        for(int32 I=0;I<3;++I)DrawCombatCue(Mode->GetRivalAt(I));
    }
    if(!Mode->IsCareerFixture() && PC &&
        (Race.GetPhase()==ERacePhase::Countdown || Race.GetPhase()==ERacePhase::Running))
    {
        const auto DrawRacerTag=[&](const ARacerPawn* Racer,const TCHAR* Tag,const FLinearColor& Color)
        {
            if(!IsValid(Racer) || !Racer->IsRaceBodyVisible())return;
            FVector2D Screen;
            if(!PC->ProjectWorldLocationToScreen(Racer->GetActorLocation()+FVector(0,0,85),Screen,true))return;
            const float X=static_cast<float>(Screen.X/Scale);
            const float TagY=static_cast<float>(Screen.Y/Scale)-45;
            if(X<34 || X>Layout.Width-34 || TagY<12 || TagY>Layout.Height-22)return;
            Panel(FLinearColor(0,0,0,.8f),X-28,TagY,56,20);
            Panel(Color,X-28,TagY,4,20);
            TextAt(Tag,Color,X-18,TagY+1,Font,.8f);
        };
        DrawRacerTag(Pawn,TEXT("YOU"),FLinearColor(.25f,.75f,1));
        const FLinearColor RivalColors[]={FLinearColor(1,.35f,.2f),FLinearColor(1,.8f,.2f),FLinearColor(.35f,1,.45f)};
        const TCHAR* RivalTags[]={TEXT("AI 1"),TEXT("AI 2"),TEXT("AI 3")};
        for(int32 I=0;I<3;++I)DrawRacerTag(Mode->GetRivalAt(I),RivalTags[I],RivalColors[I]);

        // Display only available pickups in the local development race.
        for(int32 I=0;I<Mode->GetPickupSlotCount();++I)
        {
            const auto* Pickup=Mode->GetPickupAt(I);
            if(!IsValid(Pickup) || !Pickup->IsAvailable())continue;
            FVector2D Screen;
            if(!PC->ProjectWorldLocationToScreen(Pickup->GetActorLocation()+FVector(0,0,45),Screen,true))continue;
            const float X=static_cast<float>(Screen.X/Scale);
            const float PY=static_cast<float>(Screen.Y/Scale);
            if(X<34 || X>Layout.Width-34 || PY<24 || PY>Layout.Height-22)continue;
            const bool Repair=Pickup->GetKind()==EPickupKind::Repair;
            const bool Ammo=Pickup->GetKind()==EPickupKind::Recharge;
            const FLinearColor Color=Repair?FLinearColor(.35f,1,.45f):Ammo?FLinearColor(.25f,.75f,1):FLinearColor(1,.8f,.2f);
            Panel(FLinearColor(0,0,0,.8f),X-27,PY-24,54,18);
            TextAt(Repair?TEXT("FIX"):Ammo?TEXT("AMMO"):TEXT("CR"),Color,X-21,PY-24,Font,.78f);
        }

        // Stable world-aligned minimap, independently of camera rotation.
        const auto& Nodes=Mode->GetTrackMapNodes();
        const auto& Road=Mode->GetTrackMapRoad();
        const float MapX=static_cast<float>(Layout.Width-260),MapY=92;
        const FVector2D MapCenter(MapX+124,MapY+125);
        FMinimapProjection Map;
        // Fit the outer road as well as the centreline; legacy tracks use nodes.
        TArray<FVector> Extents=Nodes;
        if(Mode->HasDefinedTrackMap())
        {
            Extents.Append(Road.LeftEdge);
            Extents.Append(Road.RightEdge);
        }
        if(FMinimapProjection::Build(Extents,MapCenter,FVector2D(210,176),Map))
        {
            Panel(FLinearColor(0,0,0,.82f),MapX,MapY,248,238);
            TextAt(TEXT("CIRCUIT MAP"),FLinearColor::White,MapX+12,MapY+10,Font,.9f);
            TextAt(TEXT("+X"),FLinearColor(.6f,.6f,.6f),MapX+208,MapY+10,Font,.8f);
            const auto Segment=[&](const FVector& A,const FVector& B,const FLinearColor& Color,float Width)
            {
                FVector2D P,Q;
                if(Map.Project(A,P)&&Map.Project(B,Q))
                    DrawLine(P.X*Scale,P.Y*Scale,Q.X*Scale,Q.Y*Scale,Color,Width*Scale);
            };
            const auto Loop=[&](const TArray<FVector>& Points,const FLinearColor& Color,float Width)
            {
                for(int32 I=0;I<Points.Num();++I)
                    Segment(Points[I],Points[(I+1)%Points.Num()],Color,Width);
            };
            Loop(Nodes,FLinearColor(.32f,.36f,.42f),5);
            if(Mode->HasDefinedTrackMap())
            {
                Loop(Road.LeftEdge,FLinearColor(.68f,.70f,.74f),1);
                Loop(Road.RightEdge,FLinearColor(.68f,.70f,.74f),1);
            }
            const auto& MapGates=Mode->GetRaceGates();
            for(int32 I=0;I<MapGates.Num();++I)
            {
                const auto& G=MapGates[I];
                const FVector Side=FVector::CrossProduct(FVector::UpVector,G.Forward)*G.HalfWidth;
                const bool bNext=I==Mode->GetNextPlayerGate();
                Segment(G.Center-Side,G.Center+Side,bNext?FLinearColor(1,.8f,.2f):FLinearColor(.6f,.6f,.6f),bNext?3:1);
                FVector2D P;
                if(bNext && Map.Project(G.Center,P))
                    TextAt(FString::Printf(TEXT("%d"),I+1),FLinearColor(1,.8f,.2f),P.X+5,P.Y-12,Font,.75f);
            }
            const auto Dot=[&](const ARacerPawn* Racer,const FLinearColor& Color,bool bPlayer)
            {
                if(!IsValid(Racer)||!Racer->IsRaceBodyVisible())return;
                FVector2D P;
                if(!Map.Project(Racer->GetActorLocation(),P))return;
                const float R=bPlayer?4.5f:3.5f;
                Panel(FLinearColor::Black,P.X-R-1,P.Y-R-1,2*R+2,2*R+2);
                Panel(Color,P.X-R,P.Y-R,2*R,2*R);
                if(bPlayer)
                {
                    const FVector F=Racer->GetActorForwardVector();
                    DrawLine(P.X*Scale,P.Y*Scale,(P.X+F.Y*10)*Scale,(P.Y-F.X*10)*Scale,Color,2*Scale);
                }
            };
            for(int32 I=0;I<3;++I)Dot(Mode->GetRivalAt(I),RivalColors[I],false);
            Dot(Pawn,FLinearColor(.25f,.75f,1),true);
            TextAt(TEXT("YOU"),FLinearColor(.25f,.75f,1),MapX+12,MapY+216,Font,.75f);
            TextAt(TEXT("AI"),FLinearColor::White,MapX+78,MapY+216,Font,.75f);
            TextAt(TEXT("NEXT CP"),FLinearColor(1,.8f,.2f),MapX+138,MapY+216,Font,.75f);
        }

        // Highlight the actual ordered checkpoint, not a decorative trigger.
        const int32 Next=Mode->GetNextPlayerGate();
        const auto& Gates=Mode->GetRaceGates();
        if(Gates.IsValidIndex(Next))
        {
            const auto& Gate=Gates[Next];
            const FVector Side=FVector::CrossProduct(FVector::UpVector,Gate.Forward)*Gate.HalfWidth;
            const FVector Lift(0,0,20);
            const FLinearColor Gold(1,.8f,.2f);
            FVector2D A,B,Center;
            const auto OnScreen=[&](const FVector2D& P)
            {
                return P.X>=0 && P.Y>=0 && P.X<=Canvas->ClipX && P.Y<=Canvas->ClipY;
            };
            if(PC->ProjectWorldLocationToScreen(Gate.Center-Side+Lift,A,true) &&
                PC->ProjectWorldLocationToScreen(Gate.Center+Side+Lift,B,true) && OnScreen(A) && OnScreen(B))
                DrawLine(A.X,A.Y,B.X,B.Y,Gold,3*Scale);
            if(PC->ProjectWorldLocationToScreen(Gate.Center+Lift,Center,true) && OnScreen(Center))
            {
                const float X=static_cast<float>(Center.X/Scale), PY=static_cast<float>(Center.Y/Scale);
                if(X>=42 && X<=Layout.Width-42 && PY>=30)
                {
                    Panel(FLinearColor(0,0,0,.85f),X-40,PY-28,80,22);
                    TextAt(FString::Printf(TEXT("CP %d"),Next+1),Gold,X-26,PY-26,Font,.9f);
                }
            }
            const float InfoX=static_cast<float>(Layout.Width-260);
            Panel(FLinearColor(0,0,0,.7f),InfoX,12,248,68);
            TextAt(FString::Printf(TEXT("NEXT CP %d / %d"),Next+1,Gates.Num()),Gold,InfoX+12,20,Font);
            TextAt(FString::Printf(TEXT("Direct distance: %.0f m"),FVector::Dist2D(Pawn->GetActorLocation(),Gate.Center)/100.0),
                FLinearColor::White,InfoX+12,46,Font,.85f);
        }
    }
    Panel(FLinearColor(0,0,0,0.65f),12,12,430,Mode->IsCareerFixture() ? 320 : 152);
    Line(FString::Printf(TEXT("RAGING RACER | %s | %s | %s"),Mode->IsCareerFixture() ? *Mode->GetActiveWorld() : TEXT("DEV"),*Pawn->GetVehicleId(),*Pawn->GetDriverId()));
    Line(FString::Printf(TEXT("Position %d / %d   Lap %d / 3"),
        Mode->GetPlayerRank(),Mode->GetParticipantCount(),Mode->GetPlayerLap()));
    Line(FString::Printf(TEXT("Time %.2f s   Speed %.0f km/h"),
        Race.GetElapsed(),Pawn->GetVelocity().Size()*0.036));
    Line(FString::Printf(TEXT("Health %.0f / %.0f"),Pawn->GetRaceHealth(),Pawn->GetMaxRaceHealth()));
    Line(FString::Printf(TEXT("%s credits %lld"),Mode->IsCareerFixture() ? TEXT("Race") : TEXT("Test"),static_cast<long long>(Mode->GetTestCredits())));
    if (Mode->IsCareerFixture())
    {
        Line(FString::Printf(TEXT("Saved balance: %lld"),static_cast<long long>(Mode->GetCareerBalance())));
        Line(FString::Printf(TEXT("%s points: %lld / %d"),*Mode->GetActiveWorld(),static_cast<long long>(Mode->GetCareerPoints()),QualificationThreshold));
        Line(Mode->IsCareerComplete() ? TEXT("GALACTIC CHAMPION - CAREER COMPLETE") : Mode->GetActiveWorld()==TEXT("P12") ? TEXT("FINAL WORLD - AETHELGARD") : Mode->GetActiveWorld()==TEXT("P11") ? (Mode->IsTwelfthWorldUnlocked() ? TEXT("P12 Aethelgard unlocked") : TEXT("P12 locked")) : Mode->GetActiveWorld()==TEXT("P10") ? (Mode->IsEleventhWorldUnlocked() ? TEXT("P11 Selene-V unlocked") : TEXT("P11 locked")) : Mode->GetActiveWorld()==TEXT("P09") ? (Mode->IsTenthWorldUnlocked() ? TEXT("P10 Rubicon unlocked") : TEXT("P10 locked")) : Mode->GetActiveWorld()==TEXT("P08") ? (Mode->IsNinthWorldUnlocked() ? TEXT("P09 Mycelia unlocked") : TEXT("P09 locked")) : Mode->GetActiveWorld()==TEXT("P07") ? (Mode->IsEighthWorldUnlocked() ? TEXT("P08 Baryon unlocked") : TEXT("P08 locked")) : Mode->GetActiveWorld()==TEXT("P06") ? (Mode->IsSeventhWorldUnlocked() ? TEXT("P07 Corrosia unlocked") : TEXT("P07 locked")) : Mode->GetActiveWorld()==TEXT("P05") ? (Mode->IsSixthWorldUnlocked() ? TEXT("P06 Aeolus unlocked") : TEXT("P06 locked")) : Mode->GetActiveWorld()==TEXT("P04") ? (Mode->IsFifthWorldUnlocked() ? TEXT("P05 Pelagia unlocked") : TEXT("P05 locked")) : Mode->GetActiveWorld()==TEXT("P03") ? (Mode->IsFourthWorldUnlocked() ? TEXT("P04 Vulcanis unlocked") : TEXT("P04 locked")) : Mode->GetActiveWorld()==TEXT("P02") ?
            (Mode->IsThirdWorldUnlocked() ? TEXT("P03 Bog-Prime unlocked") : TEXT("P03 locked")) :
            (Mode->IsNextWorldUnlocked() ? TEXT("P02 Glacies unlocked") : TEXT("P02 locked")));
    }
    const EActionSlot Slots[] = {EActionSlot::Forward,EActionSlot::Rear,EActionSlot::Special,EActionSlot::Defense};
    const bool Cryo = Pawn->GetVehicleId() == TEXT("V02");
    const bool Mire = Pawn->GetVehicleId() == TEXT("V03");
    const bool Magma = Pawn->GetVehicleId() == TEXT("V04");
    const bool Hydro = Pawn->GetVehicleId() == TEXT("V05");
    const bool Gale = Pawn->GetVehicleId() == TEXT("V06");
    const bool Acid = Pawn->GetVehicleId() == TEXT("V07");
    const bool Titan = Pawn->GetVehicleId() == TEXT("V08");
    const bool Spore = Pawn->GetVehicleId() == TEXT("V09");
    const bool Canyon = Pawn->GetVehicleId() == TEXT("V10");
    const bool Lunar = Pawn->GetVehicleId() == TEXT("V11");
    const bool Neon = Pawn->GetVehicleId() == TEXT("V12");
    const TCHAR* Labels[] = {Neon ? TEXT("X / 1 PULSE BATTERY") : Lunar ? TEXT("X / 1 VACUUM PLASMA") : Canyon ? TEXT("X / 1 RAPID ROCKET") : Spore ? TEXT("X / 1 CUTTING LASER") : Titan ? TEXT("X / 1 HEAVY ROCKET") : Acid ? TEXT("X / 1 ACID PROJECTILE") : Gale ? TEXT("X / 1 ROTARY PLASMA") : Hydro ? TEXT("X / 1 TWIN PULSE") : Magma ? TEXT("X / 1 ROCKET SALVO") : Mire ? TEXT("X / 1 PLASMA") : Cryo ? TEXT("X / 1 CRYOPULSE") : TEXT("X / 1 ROCKET"),Neon ? TEXT("B / 2 FIRE OIL MINE") : Lunar ? TEXT("B / 2 MAGNETIC MINE") : Canyon ? TEXT("B / 2 DRIFT NAILS") : Spore ? TEXT("B / 2 SPORE OIL") : Titan ? TEXT("B / 2 GRAVITY MINE") : Acid ? TEXT("B / 2 ACID TRAP") : Gale ? TEXT("B / 2 KINETIC NAIL") : Hydro ? TEXT("B / 2 EMP MINE") : Magma ? TEXT("B / 2 MAGNETIC MINE") : Mire ? TEXT("B / 2 OIL SPRAY") : Cryo ? TEXT("B / 2 NITROGEN") : TEXT("B / 2 CALTROPS"),Neon ? TEXT("Y / 3 URBAN DASH") : Lunar ? TEXT("Y / 3 RCS RETURN") : Canyon ? TEXT("Y / 3 SUSPENSION JUMP") : Spore ? TEXT("Y / 3 SPORE CLOAK") : Titan ? TEXT("Y / 3 GRAVITY ANCHOR") : Acid ? TEXT("Y / 3 PURGE DRIVE") : Gale ? TEXT("Y / 3 HOVERLIFT") : Hydro ? TEXT("Y / 3 HYDROJET") : Magma ? TEXT("Y / 3 THERMAL OVERDRIVE") : Mire ? TEXT("Y / 3 MUD SURGE") : Cryo ? TEXT("Y / 3 ICE ANCHOR") : TEXT("Y / 3 BOOST"),Neon ? TEXT("A / 4 RAM PLATES") : Lunar ? TEXT("A / 4 METEOR SHIELD") : Canyon ? TEXT("A / 4 ROLL CAGE BRACE") : Spore ? TEXT("A / 4 VINE GUARD") : Titan ? TEXT("A / 4 REACTIVE TILES") : Acid ? TEXT("A / 4 SACRIFICIAL ARMOR") : Gale ? TEXT("A / 4 WING SHIELD") : Hydro ? TEXT("A / 4 WATER CURTAIN") : Magma ? TEXT("A / 4 CERAMIC BARRIER") : Mire ? TEXT("A / 4 SPLITTER GUARD") : Cryo ? TEXT("A / 4 REACTIVE") : TEXT("A / 4 GUARD")};
    if(Mode->IsCareerFixture())
    {
        for(int32 I=0;I<4;++I)
        {
            const double Cooldown=Pawn->GetActionCooldown(Slots[I]);
            Line(FString::Printf(TEXT("%s: %d | %.1f s"),Labels[I],Pawn->GetActionCharges(Slots[I]),Cooldown),
                Cooldown>0?FLinearColor(.7f,.7f,.7f):FLinearColor::White);
        }
    }
    else
    {
        const FLinearColor Dark(.025f,.035f,.045f,.92f),TrackColor(.2f,.23f,.27f);
        const double Health=FCombatHUDReadout::Fraction(Pawn->GetRaceHealth(),Pawn->GetMaxRaceHealth());
        const FLinearColor HealthColor=Health<=.25?FLinearColor(1,.22f,.18f):Health<=.5?FLinearColor(1,.7f,.2f):FLinearColor(.28f,.9f,.42f);
        Panel(TrackColor,24,142,398,8);
        Panel(HealthColor,24,142,398*Health,8);
        const float CardY=static_cast<float>(Layout.Height-122);
        const float CardWidth=static_cast<float>((Layout.Width-60)/4);
        const FLinearColor SlotColors[]={FLinearColor(.25f,.65f,1),FLinearColor(1,.32f,.25f),FLinearColor(1,.78f,.2f),FLinearColor(.3f,.9f,.42f)};
        const bool bActive=Race.GetPhase()==ERacePhase::Running && Pawn->IsDriveEligible();
        for(int32 I=0;I<4;++I)
        {
            const float X=12+I*(CardWidth+12);
            const int32 Charges=Pawn->GetActionCharges(Slots[I]),Capacity=Pawn->GetActionCapacity(Slots[I]);
            const double Cooldown=Pawn->GetActionCooldown(Slots[I]);
            const double Remaining=FCombatHUDReadout::Fraction(Cooldown,Pawn->GetActionCooldownDuration(Slots[I]));
            const double Ammo=FCombatHUDReadout::Fraction(Charges,Capacity);
            const auto State=FCombatHUDReadout::Status(bActive,Pawn->IsEMPActive(),Charges,Cooldown);
            const TCHAR* StatusLabel=TEXT("AVAILABLE");
            FLinearColor StateColor=FLinearColor::White;
            switch(State)
            {
                case EActionHUDStatus::Inactive: StatusLabel=TEXT("INACTIVE");StateColor=FLinearColor(.6f,.6f,.6f);break;
                case EActionHUDStatus::Disabled: StatusLabel=TEXT("EMP DISABLED");StateColor=FLinearColor::Yellow;break;
                case EActionHUDStatus::Empty: StatusLabel=TEXT("EMPTY");StateColor=FLinearColor(.95f,.3f,.25f);break;
                case EActionHUDStatus::Cooling: StatusLabel=TEXT("COOLDOWN");StateColor=FLinearColor(1,.75f,.2f);break;
                case EActionHUDStatus::Available: break;
            }
            Panel(Dark,X,CardY,CardWidth,88);
            Panel(SlotColors[I],X,CardY,CardWidth,3);
            TextAt(Labels[I],SlotColors[I],X+8,CardY+9,Font,.84f);
            TextAt(FString::Printf(TEXT("%d / %d"),Charges,Capacity),FLinearColor::White,X+8,CardY+29,Font,.9f);
            TextAt(State==EActionHUDStatus::Cooling?FString::Printf(TEXT("%.1f s"),Cooldown):FString(StatusLabel),
                StateColor,X+CardWidth*.45f,CardY+29,Font,.76f);
            Panel(TrackColor,X+8,CardY+51,CardWidth-16,9);
            Panel(SlotColors[I],X+8,CardY+51,(CardWidth-16)*Ammo,9);
            Panel(TrackColor,X+8,CardY+68,CardWidth-16,5);
            Panel(StateColor,X+8,CardY+68,(CardWidth-16)*(1-Remaining),5);
        }
    }
    if (Mode->GetActiveWorld()==TEXT("P05"))
        TextAt(Pawn->GetWaterDepth()==2 ? TEXT("DEEP WATER") : Pawn->GetWaterDepth()==1 ? TEXT("SHALLOW WATER") : TEXT("LAND"),FLinearColor(0.0f, 1.0f, 1.0f, 1.0f),470,24,Font);
    if (Gale) TextAt(FString::Printf(TEXT("LIFT: %.2f m"),FMath::Max(0.0,Pawn->GetActorLocation().Z-GaleDeckZ)/100.0),FLinearColor(0.0f, 1.0f, 1.0f, 1.0f),470,72,Font);
    if (Pawn->IsEMPActive()) TextAt(TEXT("EMP - ACTIONS DISABLED"),FLinearColor::Yellow,470,48,Font);
    if (Pawn->IsCorroding()) TextAt(TEXT("CORROSION - SPEED REDUCED"),FLinearColor::Yellow,470,96,Font);
    if (Mode->GetActiveWorld()==TEXT("P08")) TextAt(FString::Printf(TEXT("ZONE GRAVITY: %.2f g"),Pawn->GetLocalGravity()),FLinearColor(0.0f, 1.0f, 1.0f, 1.0f),470,24,Font);
    if (Pawn->IsGravityImpaired()) TextAt(TEXT("GRAVITY MINE EFFECT"),FLinearColor::Yellow,470,120,Font);
    if (Pawn->IsSporeAffected()) TextAt(TEXT("SPORES - TRACTION REDUCED"),FLinearColor::Yellow,470,144,Font);
    if (Pawn->IsCloaked()) TextAt(TEXT("CLOAK ACTIVE"),FLinearColor(0.0f, 1.0f, 1.0f, 1.0f),470,168,Font);
    if (Canyon) TextAt(FString::Printf(TEXT("JUMP: %s | %.2f m"),Pawn->IsJumping()?TEXT("AIRBORNE"):TEXT("GROUNDED"),FMath::Max(0.0,Pawn->GetActorLocation().Z-GaleDeckZ)/100.0),FLinearColor(0.0f, 1.0f, 1.0f, 1.0f),470,192,Font);
    if (Mode->GetActiveWorld()==TEXT("P11")) TextAt(FString::Printf(TEXT("LUNAR GRAVITY: %.2f g"),Pawn->GetLunarGravity()),FLinearColor(0.0f, 1.0f, 1.0f, 1.0f),470,24,Font);
    if (Lunar) TextAt(FString::Printf(TEXT("FLIGHT: %s | %.2f m"),Pawn->IsReturningToDeck()?TEXT("RCS RETURN"):Pawn->IsJumping()?TEXT("AIRBORNE"):TEXT("GROUNDED"),FMath::Max(0.0,Pawn->GetActorLocation().Z-GaleDeckZ)/100.0),FLinearColor(0.0f, 1.0f, 1.0f, 1.0f),470,192,Font);
    if (Pawn->IsMagneticallySlowed()) TextAt(TEXT("MAGNETIC ADHESION"),FLinearColor::Yellow,470,216,Font);
    if (Mode->GetActiveWorld()==TEXT("P12")) TextAt(Pawn->GetUrbanZone()==1?TEXT("EXPRESSWAY"):Pawn->GetUrbanZone()==2?TEXT("SLICK INDUSTRIAL SURFACE"):TEXT("CITY ROAD"),FLinearColor(0.0f, 1.0f, 1.0f, 1.0f),470,24,Font);
    if (Mode->IsCareerFixture()) TextAt(FString::Printf(TEXT("QUALIFIED WORLDS: %d / %d"),Mode->GetQualifiedWorldCount(),CareerWorldCount),FLinearColor::White,470,240,Font);
    FString Status;
    switch (Race.GetPhase())
    {
        case ERacePhase::Idle: Status = TEXT("Preparing race"); break;
        case ERacePhase::Countdown: Status = FString::FromInt(FMath::CeilToInt32(Race.GetCountdown())); break;
        case ERacePhase::Finished: Status = FString::Printf(TEXT("FINISH - POSITION %d | R / MENU: RESTART"),Mode->GetPlayerRank()); break;
        case ERacePhase::Aborted: Status = TEXT("RACE ABORTED | R / MENU: RESTART"); break;
        case ERacePhase::Running: if (!Pawn->IsDriveEligible()) Status = TEXT("RESPAWNING"); break;
    }
    if (Mode->IsCareerSaveBlocked()) Status = TEXT("CAREER SAVE BLOCKED - CHECK PROFILE / R TO RETRY FINISH");
    if (Race.GetPhase() == ERacePhase::Finished && Mode->IsCareerFixture() && !Mode->IsCareerSaveBlocked())
        Status = FString::Printf(TEXT("FINISH - P%d | +%d career points | R / MENU"),
            Mode->GetPlayerRank(),PointsForRank(Mode->GetPlayerRank()));
    if (Mode->IsCareerComplete() && Race.GetPhase()==ERacePhase::Finished)
        Status += TEXT(" | CHAMPION");
    if (Mode->IsCareerFixture() && Race.GetPhase() == ERacePhase::Finished && !Mode->IsCareerSaveBlocked())
    {
        const TCHAR* Names[] = {TEXT("Engine"),TEXT("Traction"),TEXT("Offense"),TEXT("Defense")};
        Y = 335;
        Panel(FLinearColor(0,0,0,0.65f),12,327,780,24*(Layout.VisibleRows+4)+16);
        Line(FString::Printf(TEXT("%s GARAGE | PROTOTYPE"),*Mode->GetSelectedVehicle()));
        Line(TEXT("D-pad / arrows: select | A / Enter: buy"));
        int32 Row=0;
        const auto GarageLine=[&](const FString& Text,const FLinearColor& Color)
        {
            if(Layout.Shows(Row)) Line(Text,Color);
            ++Row;
        };
        for (int32 I=0; I<4; ++I)
        {
            const auto Category = static_cast<EUpgradeCategory>(I);
            const FString Price = Mode->HasUpgrade(Category) ? TEXT("INSTALLED") :
                FString::Printf(TEXT("%d credits"),Mode->GetUpgradePrice(Category));
            const bool Selected = Mode->GetGarageSelection() == I;
            GarageLine(FString::Printf(TEXT("%s F%d %s: %s"),Selected ? TEXT(">") : TEXT(" "),I+1,Names[I],*Price),
                Selected ? FLinearColor::Yellow : FLinearColor::White);
        }
        const FString VehicleStatus = Mode->OwnsNextVehicle() ? TEXT("OWNED") :
            !Mode->IsNextWorldUnlocked() ? TEXT("LOCKED / qualify P02") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetNextVehiclePrice()));
        const bool VehicleSelected = Mode->GetGarageSelection() == 4;
        GarageLine(FString::Printf(TEXT("%s V02 Cryo-Fang X7: %s"),VehicleSelected ? TEXT(">") : TEXT(" "),*VehicleStatus),
            VehicleSelected ? FLinearColor::Yellow : FLinearColor::White);
        GarageLine(FString::Printf(TEXT("%s Switch next vehicle (selected %s)"),Mode->GetGarageSelection()==5 ? TEXT(">") : TEXT(" "),*Mode->GetSelectedVehicle()),Mode->GetGarageSelection()==5 ? FLinearColor::Yellow : FLinearColor::White);
        GarageLine(FString::Printf(TEXT("%s Switch world (next %s)"),Mode->GetGarageSelection()==6 ? TEXT(">") : TEXT(" "),*Mode->GetSelectedWorld()),Mode->GetGarageSelection()==6 ? FLinearColor::Yellow : FLinearColor::White);
        const FString MireStatus = Mode->OwnsThirdVehicle() ? TEXT("OWNED") :
            !Mode->IsThirdWorldUnlocked() ? TEXT("LOCKED / qualify P03") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetThirdVehiclePrice()));
        GarageLine(FString::Printf(TEXT("%s V03 Mire-Crusher 8x8: %s"),Mode->GetGarageSelection()==7 ? TEXT(">") : TEXT(" "),*MireStatus),
            Mode->GetGarageSelection()==7 ? FLinearColor::Yellow : FLinearColor::White);
        const FString MagmaStatus = Mode->OwnsFourthVehicle() ? TEXT("OWNED") :
            !Mode->IsFourthWorldUnlocked() ? TEXT("LOCKED / qualify P04") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetFourthVehiclePrice()));
        GarageLine(FString::Printf(TEXT("%s V04 Magma-Breaker V12: %s"),Mode->GetGarageSelection()==8 ? TEXT(">") : TEXT(" "),*MagmaStatus),
            Mode->GetGarageSelection()==8 ? FLinearColor::Yellow : FLinearColor::White);
        const FString HydroStatus = Mode->OwnsFifthVehicle() ? TEXT("OWNED") :
            !Mode->IsFifthWorldUnlocked() ? TEXT("LOCKED / qualify P05") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetFifthVehiclePrice()));
        GarageLine(FString::Printf(TEXT("%s V05 Hydro-Dart S9: %s"),Mode->GetGarageSelection()==9 ? TEXT(">") : TEXT(" "),*HydroStatus),
            Mode->GetGarageSelection()==9 ? FLinearColor::Yellow : FLinearColor::White);
        const FString GaleStatus = Mode->OwnsSixthVehicle() ? TEXT("OWNED") :
            !Mode->IsSixthWorldUnlocked() ? TEXT("LOCKED / qualify P06") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetSixthVehiclePrice()));
        GarageLine(FString::Printf(TEXT("%s V06 Gale-Phantom GT: %s"),Mode->GetGarageSelection()==10 ? TEXT(">") : TEXT(" "),*GaleStatus),
            Mode->GetGarageSelection()==10 ? FLinearColor::Yellow : FLinearColor::White);
        const FString AcidStatus = Mode->OwnsSeventhVehicle() ? TEXT("OWNED") :
            !Mode->IsSeventhWorldUnlocked() ? TEXT("LOCKED / qualify P07") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetSeventhVehiclePrice()));
        GarageLine(FString::Printf(TEXT("%s V07 Acid-Runner K2: %s"),Mode->GetGarageSelection()==11 ? TEXT(">") : TEXT(" "),*AcidStatus),
            Mode->GetGarageSelection()==11 ? FLinearColor::Yellow : FLinearColor::White);
        const FString TitanStatus = Mode->OwnsEighthVehicle() ? TEXT("OWNED") :
            !Mode->IsEighthWorldUnlocked() ? TEXT("LOCKED / qualify P08") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetEighthVehiclePrice()));
        GarageLine(FString::Printf(TEXT("%s V08 Gravity-Titan: %s"),Mode->GetGarageSelection()==12 ? TEXT(">") : TEXT(" "),*TitanStatus),
            Mode->GetGarageSelection()==12 ? FLinearColor::Yellow : FLinearColor::White);
        const FString SporeStatus = Mode->OwnsNinthVehicle() ? TEXT("OWNED") :
            !Mode->IsNinthWorldUnlocked() ? TEXT("LOCKED / qualify P09") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetNinthVehiclePrice()));
        GarageLine(FString::Printf(TEXT("%s V09 Spore-Stalker: %s"),Mode->GetGarageSelection()==13 ? TEXT(">") : TEXT(" "),*SporeStatus),
            Mode->GetGarageSelection()==13 ? FLinearColor::Yellow : FLinearColor::White);
        const FString CanyonStatus = Mode->OwnsTenthVehicle() ? TEXT("OWNED") :
            !Mode->IsTenthWorldUnlocked() ? TEXT("LOCKED / qualify P10") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetTenthVehiclePrice()));
        GarageLine(FString::Printf(TEXT("%s V10 Canyon-Wraith: %s"),Mode->GetGarageSelection()==14 ? TEXT(">") : TEXT(" "),*CanyonStatus),
            Mode->GetGarageSelection()==14 ? FLinearColor::Yellow : FLinearColor::White);
        const FString LunarStatus = Mode->OwnsEleventhVehicle() ? TEXT("OWNED") :
            !Mode->IsEleventhWorldUnlocked() ? TEXT("LOCKED / qualify P11") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetEleventhVehiclePrice()));
        GarageLine(FString::Printf(TEXT("%s V11 Zero-G Striker: %s"),Mode->GetGarageSelection()==15 ? TEXT(">") : TEXT(" "),*LunarStatus),
            Mode->GetGarageSelection()==15 ? FLinearColor::Yellow : FLinearColor::White);
        const FString NeonStatus = Mode->OwnsTwelfthVehicle() ? TEXT("OWNED") :
            !Mode->IsTwelfthWorldUnlocked() ? TEXT("LOCKED / qualify P12") :
            FString::Printf(TEXT("%lld credits"),static_cast<long long>(Mode->GetTwelfthVehiclePrice()));
        GarageLine(FString::Printf(TEXT("%s V12 Neon-Bastion: %s"),Mode->GetGarageSelection()==16 ? TEXT(">") : TEXT(" "),*NeonStatus),
            Mode->GetGarageSelection()==16 ? FLinearColor::Yellow : FLinearColor::White);
        GarageLine(FString::Printf(TEXT("%s Switch driver (next %s)"),Mode->GetGarageSelection()==17 ? TEXT(">") : TEXT(" "),*Mode->GetSelectedDriver()),
            Mode->GetGarageSelection()==17 ? FLinearColor::Yellow : FLinearColor::White);
        Line(FString::Printf(TEXT("Rows %d-%d / %d | selected %d"),Layout.FirstRow+1,Layout.FirstRow+Layout.VisibleRows,GarageRowCount,Mode->GetGarageSelection()+1));
        Line(Mode->GetGarageFeedback());
        Line(TEXT("ESC / VIEW: main menu (generated map)"));
    }
    if(!Mode->IsCareerFixture())
        TextAt(Pawn->IsHeadingCamera()?TEXT("CAM: HEADING UP | C / RS"):TEXT("CAM: NORTH UP | C / RS"),
            FLinearColor::White,24,static_cast<float>(Layout.Height-28),Font,.85f);
    if (!Status.IsEmpty())
        TextAt(Status,FLinearColor::Yellow,24,(Mode->IsCareerFixture() && Race.GetPhase()==ERacePhase::Finished && !Mode->IsCareerSaveBlocked()) ? static_cast<float>(Layout.Height-44) : static_cast<float>(Mode->IsCareerFixture()?Layout.Height*.80:Layout.Height-170),Font,1.3f,false);
}
