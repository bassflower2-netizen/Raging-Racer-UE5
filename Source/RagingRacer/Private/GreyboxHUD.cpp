#include "GreyboxHUD.h"
#include "GreyboxHUDLayout.h"
#include "DriverSelection.h"
#include "Engine/Texture2D.h"
#include "ImageUtils.h"
#include "Misc/Paths.h"
#include "CombatHUDReadout.h"
#include "RaceHUDPresentation.h"
#include "PrototypeCombatVisual.h"
#include "MenuChassisPreview.h"
#include "MenuLoadoutDetails.h"
#include "MenuCatalogStrip.h"
#include "MenuVehiclePerformance.h"
#include "MinimapProjection.h"
#include "ReplayMapLayout.h"
#include "GreyboxRaceMode.h"
#include "RacerPawn.h"
#include "GreyboxPickup.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

void AGreyboxHUD::DrawDriverPortrait(const FString& DriverId,float X,float Y,float Size,float Scale)
{
    const TCHAR* RelativePath=RagingRacer::DriverPortraitPath(DriverId);
    if(!RelativePath)return;
    // Keep the texture alive across menu switches, including GC. Never retry a missing file per frame.
    if(LoadedPortraitPath!=RelativePath)
    {
        LoadedPortraitPath=RelativePath;
        DriverPortrait=FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/LoadedPortraitPath);
        if(!DriverPortrait)
            UE_LOG(LogTemp,Warning,TEXT("Driver portrait unavailable: %s"),RelativePath);
    }
    if(!DriverPortrait)return;
    DrawRect(FLinearColor(1.f,.62f,.14f,1.f),(X-2)*Scale,(Y-2)*Scale,(Size+4)*Scale,(Size+4)*Scale);
    DrawTexture(DriverPortrait.Get(),X*Scale,Y*Scale,Size*Scale,Size*Scale,0.f,0.f,1.f,1.f);
}

void AGreyboxHUD::DrawIncomingVolley(const APlayerController* PC,const RagingRacer::FIncomingVolley& Volley,
    const FVector& Position,float Scale)
{
    if(!Volley.HasThreat())return;
    FVector2D Center;
    const FVector Anchor=Position+FVector(0,0,85);
    if(!PC->ProjectWorldLocationToScreen(Anchor,Center,true))return;
    const FVector Origin(Center.X,Center.Y,0.);
    int32 Indices[2];
    FVector Points[2];
    const int32 Count=Volley.Select(Origin,[&](const FVector& Side,FVector& Point)
    {
        FVector2D Source;
        if(!PC->ProjectWorldLocationToScreen(Anchor+Side*200.,Source,true))return false;
        Point=FVector(Source.X,Source.Y,0.);
        return true;
    },Indices,Points);
    for(int32 I=0;I<Count;++I)
    {
        const auto& Shot=Volley.Sectors[Indices[I]];
        RagingRacer::FIncomingMarker Marker;
        if(!RagingRacer::MakeIncomingMarker(Origin,Points[I],Scale,Shot.ContactSeconds,Marker))continue;
        const float Size=FMath::Max(.65f,Scale);
        const auto Mark=[&](const FVector& Offset,const FLinearColor& Color,float Width)
        {
            const FVector L=Marker.Left+Offset,T=Marker.Tip+Offset,R=Marker.Right+Offset;
            DrawLine(float(L.X),float(L.Y),float(T.X),float(T.Y),Color,Width);
            DrawLine(float(T.X),float(T.Y),float(R.X),float(R.Y),Color,Width);
        };
        const FLinearColor Ink(.02f,.01f,.04f,.95f);
        const FLinearColor Accent=Shot.Guided?FLinearColor(1.f,.23f,.65f):FLinearColor(1.f,.40f,.19f);
        Mark(FVector::ZeroVector,Ink,7.f*Size);
        if(Shot.Guided)Mark(Marker.LockOffset,Ink,7.f*Size);
        Mark(FVector::ZeroVector,Accent,3.5f*Size);
        if(Shot.Guided)Mark(Marker.LockOffset,Accent,3.5f*Size);
    }
}

void AGreyboxHUD::DrawHazardWarning(const APlayerController* PC,const RagingRacer::FPlayerHazardWarning& Warning,float Scale)
{
    if(!Warning.IsVisible())return;
    FVector2D Screen;
    if(!PC->ProjectWorldLocationToScreen(Warning.Position+FVector(0,0,20),Screen,true)||
        !FMath::IsFinite(Screen.X)||!FMath::IsFinite(Screen.Y))return;
    const float X=float(Screen.X),Y=float(Screen.Y);
    const bool bUrgent=Warning.IsUrgent();
    const float Size=FMath::Max(Scale,.65f);
    const float R=(bUrgent?17.f:14.f)*Size;
    if(X<R||X>Canvas->ClipX-R||Y<2.8f*R||Y>Canvas->ClipY)return;
    const FLinearColor Ink(.012f,.02f,.035f,.96f);
    const FLinearColor Accent=bUrgent?FLinearColor(1.f,.12f,.045f):FLinearColor(1.f,.66f,.04f);
    // Keep the trap itself visible. A second chevron conveys urgency even
    // when the two colors are difficult to distinguish.
    const auto Mark=[&](const FLinearColor& Color,float Width)
    {
        DrawLine(X-R,Y-.82f*R,X,Y-.24f*R,Color,Width);
        DrawLine(X,Y-.24f*R,X+R,Y-.82f*R,Color,Width);
        if(bUrgent)
        {
            DrawLine(X-R,Y-1.22f*R,X,Y-.64f*R,Color,Width);
            DrawLine(X,Y-.64f*R,X+R,Y-1.22f*R,Color,Width);
        }
        DrawLine(X,Y-2.5f*R,X,Y-1.7f*R,Color,Width+Size);
        DrawLine(X,Y-1.4f*R,X,Y-1.25f*R,Color,Width+Size);
    };
    Mark(Ink,6.f*Size);
    Mark(Accent,3.f*Size);
}

bool AGreyboxHUD::DrawMapReplay(const AGreyboxRaceMode* Mode,const ARacerPawn* Player,
    const RagingRacer::FGreyboxHUDLayout& Layout,UFont* Font)
{
    using namespace RagingRacer;
    const auto& Tape=Mode->GetMapReplay();
    const auto& Playback=Mode->GetReplayPlayer();
    FMapReplayFrame Frame;
    if(!Tape.Sample(Playback.Time(),Frame))return false;
    const auto& Nodes=Mode->GetTrackMapNodes();
    const auto& Road=Mode->GetTrackMapRoad();
    TArray<FVector> Extents=Nodes;
    if(Mode->HasDefinedTrackMap())
    {
        Extents.Append(Road.LeftEdge);
        Extents.Append(Road.RightEdge);
    }
    FMinimapProjection Map;
    if(!FMinimapProjection::Build(Extents,{320.,270.},{554.,350.},Map))return false;

    const float S=float(Layout.Scale),X=float(Layout.Width*.5-520.),Y0=float(Layout.Height*.5-305.);
    const FLinearColor Ink(.014f,.023f,.044f,.98f),Slate(.042f,.066f,.108f),Quiet(.59f,.69f,.8f);
    const FLinearColor Mint(.26f,.95f,.79f),Gold(1.f,.72f,.24f);
    const FLinearColor Colors[]={{.25f,.75f,1.f},{1.f,.35f,.2f},{1.f,.8f,.2f},{.35f,1.f,.45f}};
    const auto Rect=[&](float U,float V,float W,float H,const FLinearColor& Color)
    {DrawRect(Color,(X+U)*S,(Y0+V)*S,W*S,H*S);};
    const auto Label=[&](float U,float V,const FString& Text,const FLinearColor& Color,float Size=1.f)
    {DrawText(Text,Color,(X+U)*S,(Y0+V)*S,Font,Size*S,false);};
    const auto Segment=[&](const FVector& From,const FVector& To,const FLinearColor& Color,float Width)
    {
        FVector2D A,B;
        if(!Map.Project(From,A)||!Map.Project(To,B))return;
        DrawLine(float(X+A.X)*S,float(Y0+A.Y)*S,float(X+B.X)*S,float(Y0+B.Y)*S,Color,Width*S);
    };
    Rect(0,0,1040,610,Ink);
    Rect(0,0,1040,4,Mint);
    Label(24,18,TEXT("MAP REPLAY"),Mint,1.6f);
    Label(233,25,Mode->GetActiveWorld(),Quiet,1.05f);
    Label(644,22,FString::Printf(TEXT("%.1f / %.1f s"),Frame.Time,Tape.Duration()),FLinearColor::White,1.17f);
    Label(890,22,FString::Printf(TEXT("%s  %.1fx"),Playback.IsPaused()?TEXT("PAUSE"):TEXT("PLAY"),
        Playback.Speed()),Gold,1.05f);
    Rect(20,66,600,408,Slate);
    for(int32 I=0;I<Nodes.Num();++I)
        Segment(Nodes[I],Nodes[(I+1)%Nodes.Num()],FLinearColor(.19f,.28f,.38f),9.f);
    if(Mode->HasDefinedTrackMap())
    {
        for(const auto* Edge:{&Road.LeftEdge,&Road.RightEdge})
            for(int32 I=0;I<Edge->Num();++I)
                Segment((*Edge)[I],(*Edge)[(I+1)%Edge->Num()],Quiet,1.f);
    }
    const auto& Gates=Mode->GetRaceGates();
    for(int32 I=0;I<Gates.Num();++I)
    {
        const auto& G=Gates[I];
        const FVector Side=FVector::CrossProduct(FVector::UpVector,G.Forward)*G.HalfWidth;
        Segment(G.Center-Side,G.Center+Side,I==0?Mint:Quiet,I==0?4.f:1.f);
    }
    FReplayTrail::Draw(Tape,Frame,[&](const FReplayTrail::FStroke& Stroke)
    {
        auto Color=Colors[Stroke.Slot];
        Color.A=1.f-float(Stroke.Age)/FReplayTrail::Steps;
        Segment(Stroke.From,Stroke.To,Color,Stroke.Slot==0?4.f:2.5f);
    });
    const auto Plot=FReplayMapLayout::Build(Frame,Map);
    for(int32 I=0;I<4;++I)
    {
        const auto& Mark=Plot.Cars[I];
        if(!Mark.Offset)continue;
        DrawLine(float(X+Mark.Anchor.X)*S,float(Y0+Mark.Anchor.Y)*S,
            float(X+Mark.Label.X)*S,float(Y0+Mark.Label.Y)*S,Colors[I],2.f*S);
        Rect(float(Mark.Anchor.X)-3.f,float(Mark.Anchor.Y)-3.f,6,6,Colors[I]);
    }
    // Draw the player last. Numbers on the map match the order on the right.
    for(int32 I=3;I>=0;--I)
    {
        const auto& Car=Frame.Cars[I];
        const auto* Racer=I==0?Player:Mode->GetRivalAt(I-1);
        const float Top=66.f+103.f*(Car.Rank-1);
        const bool Finished=Car.State==EMapCarState::Finished;
        Rect(638,Top,382,95,Slate);
        Rect(638,Top,5,95,Colors[I]);
        Label(657,Top+21,FString::FromInt(Car.Rank),Colors[I],2.1f);
        const TCHAR* Name=IsValid(Racer)?HUDDriverShortName(Racer->GetDriverId()):TEXT("--");
        Label(710,Top+13,FString::Printf(TEXT("%s%s"),Name,I==0?TEXT("  /  YOU"):TEXT("")),Colors[I],1.2f);
        const TCHAR* Status=Finished?TEXT("FINISHED"):Car.State==EMapCarState::Offline?TEXT("RESPAWNING"):
            Car.State==EMapCarState::Hidden?TEXT("CLOAKED"):TEXT("RACING");
        Label(710,Top+53,FString::Printf(TEXT("LAP %d / 3    %s"),Car.Lap,Status),Finished?Mint:Quiet,.91f);
        if(!Plot.Cars[I].Visible)continue;
        const float U=float(Plot.Cars[I].Label.X),V=float(Plot.Cars[I].Label.Y);
        Rect(U-12,V-12,24,24,I==0?FLinearColor::White:Ink);
        Rect(U-10,V-10,20,20,Colors[I]);
        Label(U-5,V-9,FString::FromInt(Car.Rank),FLinearColor::Black,.94f);
    }
    Rect(24,507,992,6,Slate);
    const float Width=float(992.*Frame.Time/Tape.Duration());
    if(Width>0.f)Rect(24,507,Width,6,Mint);
    for(const auto& M:Tape.GetMoments())
    {
        const bool Major=M.Kind==EMapMoment::Lap||M.Kind==EMapMoment::Start||M.Kind==EMapMoment::Finish;
        const FLinearColor Color=Major?Gold:M.Kind==EMapMoment::Outage?Colors[1]:M.Kind==EMapMoment::Gain?Mint:Quiet;
        Rect(22+float(992.*M.Time/Tape.Duration()),Major?494.f:499.f,4,Major?19.f:9.f,Color);
    }
    Rect(21+Width,501,6,18,FLinearColor::White);
    if(const auto* M=Tape.AtOrBefore(Frame.Time))
    {
        FString Event;
        switch(M->Kind)
        {
        case EMapMoment::Start:Event=TEXT("GREEN LIGHT");break;
        case EMapMoment::Gain:Event=FString::Printf(TEXT("UP TO P%d"),M->Rank);break;
        case EMapMoment::Loss:Event=FString::Printf(TEXT("DOWN TO P%d"),M->Rank);break;
        case EMapMoment::Outage:Event=TEXT("KNOCKED OUT");break;
        case EMapMoment::Lap:Event=FString::Printf(TEXT("LAP %d"),M->Lap);break;
        case EMapMoment::Finish:Event=FString::Printf(TEXT("FINISH P%d"),M->Rank);break;
        }
        Label(329,26,FString::Printf(TEXT("AT %.1fs   %s"),M->Time,*Event),Gold,.93f);
    }
    Label(24,540,TEXT("TAB / X   RESULTS"),Mint,.95f);
    Label(270,540,Playback.Time()>=Tape.Duration()?TEXT("ENTER / A   REPLAY"):
        Playback.IsPaused()?TEXT("ENTER / A   PLAY"):TEXT("ENTER / A   PAUSE"),FLinearColor::White,.95f);
    Label(528,540,TEXT("LEFT / RIGHT   5 s"),FLinearColor::White,.95f);
    Label(811,540,TEXT("UP / DOWN   SPEED"),FLinearColor::White,.95f);
    Label(24,574,TEXT("Q / E   OR   LB / RB     JUMP TO MOMENT"),Gold,.85f);
    Label(528,574,TEXT("ARROWS / D-PAD     |     TAB / X TO RETURN"),Quiet,.82f);
    return true;
}

bool AGreyboxHUD::DrawTrialResult(const AGreyboxRaceMode* Mode,
    const RagingRacer::FGreyboxHUDLayout& Layout,UFont* Font)
{
    using namespace RagingRacer;
    const auto* Result=Mode->GetPlayerRaceProgress();
    if(!Result||Result->LapTimes.Num()!=3)return false;
    const auto& Ghost=Mode->GetTrialGhost();
    const float S=float(Layout.Scale),X=float(Layout.Width*.5-470.),Y0=float(Layout.Height*.5-252.);
    const FLinearColor Ink(.014f,.023f,.044f,.98f),Slate(.042f,.066f,.108f),Quiet(.59f,.69f,.8f);
    const FLinearColor Mint(.26f,.95f,.79f),Gold(1.f,.72f,.24f);
    const auto Rect=[&](float U,float V,float W,float H,const FLinearColor& Color)
    {DrawRect(Color,(X+U)*S,(Y0+V)*S,W*S,H*S);};
    const auto Label=[&](float U,float V,const FString& Text,const FLinearColor& Color,float Size=1.f)
    {DrawText(Text,Color,(X+U)*S,(Y0+V)*S,Font,Size*S,false);};
    const auto& Choice=Mode->GetDemoMenu();
    Rect(0,0,940,504,Ink);
    Rect(0,0,940,5,Mint);
    Label(32,28,TEXT("TIME TRIAL"),Mint,1.8f);
    Label(624,39,FString::Printf(TEXT("%s    /    %s    /    %s"),
        *Choice.WorldId(),*Choice.VehicleId(),*Choice.DriverId()),Quiet,1.05f);
    int32 Best=0;
    for(int32 I=1;I<3;++I)if(Result->LapTimes[I]<Result->LapTimes[Best])Best=I;
    const double Fastest=Result->LapTimes[Best];
    const bool HadBest=Ghost.BestAtStart()>0.;
    const bool Improved=Ghost.ImprovedOnLap()>0;
    Rect(32,98,440,280,Slate);
    Label(56,117,TEXT("FASTEST LAP"),Quiet,1.f);
    Label(56,149,FString::Printf(TEXT("%.3f s"),Fastest),FLinearColor::White,2.f);
    Label(56,211,Improved?(HadBest?TEXT("NEW SESSION BEST"):TEXT("FIRST GHOST RECORDED")):
        TEXT("SESSION BEST RETAINED"),Improved?Mint:Quiet,1.05f);
    Label(56,251,FString::Printf(TEXT("GHOST    %.3f s"),Ghost.ReferenceTime()),Mint,1.15f);
    Label(56,309,HadBest?FString::Printf(TEXT("VS STARTING GHOST    %+.3f s"),Fastest-Ghost.BestAtStart()):
        FString(TEXT("RETRY TO RACE YOUR GHOST")),Quiet,.95f);
    Label(504,104,TEXT("LAPS"),Quiet);
    Label(771,104,TEXT("VS FASTEST"),Quiet,.88f);
    for(int32 I=0;I<3;++I)
    {
        const float Top=143.f+64*I;
        const double Time=Result->LapTimes[I];
        const bool Tie=Time==Fastest;
        Rect(504,Top,404,54,Slate);
        if(Tie)Rect(504,Top,5,54,Gold);
        Label(522,Top+16,FString::Printf(TEXT("%02d"),I+1),Tie?Gold:Quiet);
        Label(588,Top+16,FString::Printf(TEXT("%.3f s"),Time),FLinearColor::White,1.03f);
        Label(771,Top+16,Tie?FString(TEXT("BEST")):FString::Printf(TEXT("+%.3f s"),Time-Fastest),Tie?Gold:Quiet,.88f);
    }
    Label(504,350,FString::Printf(TEXT("TOTAL WITH START    %.3f s"),Result->FinishTime),Quiet,.93f);
    Label(32,398,TEXT("Ghost stays for retries with the same planet, vehicle and driver. No career rewards."),Quiet,.88f);
    Rect(32,438,876,1,Slate);
    Label(32,455,TEXT("R / MENU     RETRY"),Mint,1.05f);
    Label(504,455,TEXT("ESC / VIEW     MAIN MENU"),FLinearColor::White,1.05f);
    return true;
}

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
    const auto FinishVisual=FinishCue.Sample(Mode->GetPresentationRaceId(),Race,Mode->GetPlayerRaceProgress(),GetWorld()->GetRealTimeSeconds());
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
    const auto RecordTime=[](int32 Ms)
    {
        return Ms>0 ? FString::Printf(TEXT("%.3f s"),double(Ms)/1000.) : FString(TEXT("--"));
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
    const auto DrawCircuit=[&](const FString& World,float X,float Y,float Size)
    {
        if(!CircuitPreview.Select(World))return;
        const FLinearColor Ink(.018f,.03f,.05f,1),Accent(1.f,.62f,.14f,1);
        Panel(Ink,X,Y,Size,Size+18);
        const auto LineOnMap=[&](const FVector2D& A,const FVector2D& B,const FLinearColor& Color,float Width)
        {
            DrawLine((X+float(A.X)*Size)*Scale,(Y+float(A.Y)*Size)*Scale,
                (X+float(B.X)*Size)*Scale,(Y+float(B.Y)*Size)*Scale,Color,Width*Scale);
        };
        const auto& Nodes=CircuitPreview.Outline;
        for(int32 I=0;I<Nodes.Num();++I)
            LineOnMap(Nodes[I],Nodes[(I+1)%Nodes.Num()],FLinearColor(.54f,.69f,.82f),3.f);
        for(const auto& Stroke:CircuitPreview.Strokes)LineOnMap(Stroke.A,Stroke.B,Accent,5.f);
        const auto& F=CircuitPreview.Forward;
        const auto& Start=CircuitPreview.Start;
        const FVector2D Across(-F.Y,F.X);
        const FVector2D Tip=Start+F*.055;
        for(float Width:{6.f,3.f})
            for(double Side:{-1.,1.})
                LineOnMap(Start-F*.05+Across*(Side*.05),Tip,Width>3.f?Ink:FLinearColor(.18f,1.f,.56f),Width);
        TextAt(FString::Printf(TEXT("%d m  |  %s"),CircuitPreview.LengthMeters,CircuitPreview.Terrain()),
            FLinearColor::White,X+6,Y+Size,Font,Size<120?.64f:.77f);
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
    const auto PerformancePanel=[&](const FString& World,const FString& Vehicle,const FString& Driver,
        const FVehicleUpgrades& Upgrades,int32 WorldIndex,int32 UpgradeRow,bool Owned,float PX,float PY)
    {
        FMenuVehiclePerformance Current,Compare;
        if(!ReadMenuVehiclePerformance(World,Vehicle,Driver,Upgrades,Current))return;
        FVehicleUpgrades Next;
        const bool Preview=Owned&&UpgradeRow>=1&&UpgradeRow<=4&&
            PreviewNextUpgrade(Upgrades,static_cast<EUpgradeCategory>(UpgradeRow-1),Next);
        const FString Reference=FString::Printf(TEXT("V%02d"),WorldIndex+1);
        if(!ReadMenuVehiclePerformance(World,Preview?Vehicle:Reference,Driver,Preview?Next:FVehicleUpgrades{},Compare))return;
        const FLinearColor Highlight(1.f,.7f,.22f),Quiet(.65f,.7f,.8f);
        Panel(FLinearColor(.07f,.10f,.15f,1),PX,PY,220,500);
        Panel(Highlight,PX,PY,220,5);
        TextAt(TEXT("PERFORMANCE"),Highlight,PX+12,PY+17,Font,1.05f);
        TextAt(FString::Printf(TEXT("%s | %s"),*World,*Driver),Quiet,PX+12,PY+46,Font,.80f);
        TextAt(Preview?TEXT("CURRENT / NEXT TIER"):TEXT("CURRENT / STOCK HOME"),Quiet,PX+12,PY+70,Font,.68f);
        TextAt(Preview?TEXT("Preview only - not purchased"):FString::Printf(TEXT("Reference: %s stock"),*Reference),Quiet,PX+12,PY+88,Font,.68f);
        const TCHAR* Labels[]={TEXT("SPEED CAP (km/h)"),TEXT("ACCEL (m/s2)"),TEXT("GRIP (1/s)"),
            TEXT("BRAKE (m/s2)"),TEXT("WEAPON SCALE (%)"),TEXT("INCOMING SCALE (%)")};
        for(int32 I=0;I<6;++I)
        {
            const float RowY=PY+118+I*54;
            const double A=MenuPerformanceValue(Current,I),B=MenuPerformanceValue(Compare,I);
            const double Range=FMath::Max(1.,FMath::Max(A,B));
            const FLinearColor Difference=FMath::IsNearlyEqual(A,B,.00001)?Quiet:
                (I==5?B<A:B>A)?FLinearColor(.32f,.85f,.48f):FLinearColor(1.f,.43f,.28f);
            TextAt(Labels[I],Quiet,PX+12,RowY,Font,.72f);
            TextAt(FString::Printf(TEXT("%.1f / %.1f"),A,B),Difference,PX+12,RowY+16,Font,.93f);
            Panel(FLinearColor(.2f,.25f,.31f,1),PX+12,RowY+37,196,5);
            Panel(Highlight,PX+12,RowY+37,float(196*A/Range),3);
            Panel(FLinearColor(.32f,.72f,1.f),PX+12,RowY+43,float(196*B/Range),3);
        }
        TextAt(TEXT("Base surface; no active effects"),Quiet,PX+12,PY+456,Font,.65f);
        TextAt(TEXT("Incoming: lower is better"),Quiet,PX+12,PY+475,Font,.65f);
    };
    const auto CatalogStrip=[&](EMenuCatalogKind Kind,int32 Selected,float X,float PosY)
    {
        TArray<FCareerOverviewRow> Rows;
        if(Kind!=EMenuCatalogKind::Free)
            for(int32 I=0;I<12;++I)Rows.Add(Mode->GetCareerOverviewRow(I));
        TArray<FMenuCatalogCell> Cells;
        if(!BuildMenuCatalogStrip(Rows,Kind,Selected,Cells))return;
        const FLinearColor Highlight(1.f,.7f,.22f),Quiet(.65f,.7f,.8f);
        TextAt(Kind==EMenuCatalogKind::World?TEXT("PLANET PROGRESS"):
            Kind==EMenuCatalogKind::Free?TEXT("DEVELOPMENT VEHICLES"):TEXT("CHASSIS COLLECTION"),Quiet,X,PosY,Font,.72f);
        for(const auto& Cell:Cells)
        {
            const float CellX=X+Cell.Index*46.f;
            const FLinearColor Color=Cell.State==EMenuCatalogState::Locked?FLinearColor(.46f,.49f,.55f):
                Cell.State==EMenuCatalogState::Owned||Cell.State==EMenuCatalogState::Qualified?FLinearColor(.32f,.85f,.48f):
                Cell.State==EMenuCatalogState::Available?FLinearColor(.32f,.72f,1.f):Quiet;
            Panel(Cell.Selected?FLinearColor(.22f,.13f,.06f,1):FLinearColor(.10f,.14f,.20f,1),CellX,PosY+17,42,37);
            Panel(Cell.Selected?Highlight:Color,CellX,PosY+17,42,3);
            TextAt(FString::Printf(TEXT("%02d"),Cell.Index+1),Cell.Selected?Highlight:FLinearColor::White,CellX+8,PosY+21,Font,.82f);
            TextAt(MenuCatalogStateText(Cell.State),Color,CellX+3,PosY+37,Font,.60f);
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
            const TCHAR* Rows[]={Menu.bPause?TEXT("RESUME RACE"):Mode->IsTimeTrial()?TEXT("START TIME TRIAL"):Mode->HasSportRivals()?TEXT("START RACE   /   SPORT AI"):TEXT("START RACE"),Menu.bPause?TEXT("RESTART RACE"):TEXT("CONTROLS"),TEXT("SETTINGS"),Menu.bPause?TEXT("MAIN MENU"):Menu.HasRaceSetup()?TEXT("RACE SETUP"):TEXT("QUIT GAME"),Menu.HasCareerEntry()?TEXT("CAREER"):TEXT("QUIT GAME"),TEXT("QUIT GAME")};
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
            const TCHAR* Names[]={TEXT("PLANET"),TEXT("VEHICLE"),TEXT("DRIVER"),TEXT("MODE   /   ENTER OR A TO START")};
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
                else TextAt(Menu.TimeTrial()?TEXT("<  TIME TRIAL  >    SOLO + GHOST"):
                    Menu.Sport()?TEXT("<  SPORT AI  >"):TEXT("<  STANDARD AI  >"),Accent,CX-250,RY+31,Font,.94f);
            }
            Panel(FLinearColor(.035f,.055f,.08f,1),CX+326,CY-270,220,540);
            WorldPreview(W,CX+474,CY-236,58);
            ChassisPreview(Menu.VehicleId(),CX+346,CY-250,120);
            ActionDetails(Menu.VehicleId(),CX+338,CY-112);
            DrawCircuit(Menu.WorldId(),CX+141,CY-122,108);
            DrawDriverPortrait(Menu.DriverId(),CX+135,CY+20,120,Scale);
            PerformancePanel(Menu.WorldId(),Menu.VehicleId(),Menu.DriverId(),{},W,0,false,CX-546,CY-250);
            TextAt(TEXT("BASE VALUES / BEFORE BONUSES"),FLinearColor::White,CX+338,CY+177,Font,.66f);
            CatalogStrip(EMenuCatalogKind::Free,V,CX-275,CY+151);
            TextAt(Menu.SetupRow==3?(Menu.TimeTrial()?TEXT("LEFT / RIGHT: MODE    |    3 LAPS    /    NO PICKUPS"):
                TEXT("LEFT / RIGHT: MODE   |   SPORT: FASTER STRAIGHTS")):
                TEXT("UP / DOWN: ROW   LEFT / RIGHT or A: CHANGE"),Accent,CX-265,CY+211,Font,.85f);
            TextAt(TEXT("ESC / B: BACK   |   No career rewards"),FLinearColor(.65f,.7f,.8f,1),CX-265,CY+235,Font,.80f);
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
        DrawDriverPortrait(P.Id,X+874,Y0+63,214,Scale);
        ChassisPreview(P.SignatureVehicle,X+574,Y0+144,150);
        WorldPreview(Selection.GetIndex(),X+742,Y0+153,112);
        TextAt(TEXT("SIGNATURE CHASSIS"),Muted,X+582,Y0+297,Font,.78f);
        TextAt(TEXT("HOME WORLD"),Muted,X+742,Y0+277,Font,.78f);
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
        PerformancePanel(Mode->GetCareerRaceSetup().WorldId(),Garage.VehicleId(),Mode->GetSelectedDriver(),
            Mode->GetPresentationUpgrades(Garage.VehicleId()),Mode->GetCareerRaceSetup().WorldIndex(),Garage.GetRow(),Mode->GarageVehicleOwned(),CX-546,CY-250);
        TextAt(TEXT("BASE VALUES / BEFORE BONUSES"),Muted,CX+338,CY+177,Font,.66f);
        TextAt(TEXT("CAREER | GARAGE"),Gold,CX-285,CY-245,Font,1.5f);
        const auto Portfolio=Mode->GetGarageUpgradePortfolio();
        TextAt(FString::Printf(TEXT("Credits: %lld | Upgrades: %d/%d"),static_cast<long long>(Mode->GetCareerBalance()),Portfolio.Installed,MaxChassisUpgradeTiers),Muted,CX-285,CY-205,Font);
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
                const int32 Level=Mode->GarageUpgradeLevel(Category);
                const int32 Cost=Mode->GarageUpgradePrice(Category);
                const FString Detail=!Mode->GarageVehicleOwned()?FString(TEXT("REQUIRES OWNERSHIP")):
                    Level>=MaxUpgradeLevel?FString(TEXT("MAX (+50%)")):
                    Cost>0?FString::Printf(TEXT("+%d%% -> +%d%% | %d cr"),Level*10,(Level+1)*10,Cost):
                    FString(TEXT("UNAVAILABLE"));
                Label=FString::Printf(TEXT("%s %d/%d | %s"),Names[I-1],Level,int32(MaxUpgradeLevel),*Detail);
            }
            if(I==0)TextAt(Label,Chosen?Gold:FLinearColor::White,CX-270,Y0+12,Font,1);
            else
            {
                const auto Category=static_cast<EUpgradeCategory>(I-1);
                const int32 Level=Mode->GarageUpgradeLevel(Category);
                const int32 Cost=Mode->GarageUpgradePrice(Category);
                const bool Affordable=Cost>0&&Cost<=Mode->GetCareerBalance();
                const FLinearColor StateColor=Level>=MaxUpgradeLevel?FLinearColor::Green:
                    Affordable?Gold:Muted;
                TextAt(Label,Chosen?Gold:FLinearColor::White,CX-270,Y0+4,Font,.9f);
                for(int32 Tier=0;Tier<MaxUpgradeLevel;++Tier)
                    Panel(Tier<Level?FLinearColor::Green:FLinearColor(.24f,.28f,.34f,1),
                        CX-270+Tier*42,Y0+30,38,7);
                const TCHAR* State=Level>=MaxUpgradeLevel?TEXT("FULLY UPGRADED"):
                    Cost<=0?TEXT("LOCKED"):Affordable?TEXT("READY TO BUY"):TEXT("NOT ENOUGH CREDITS");
                TextAt(State,StateColor,CX-42,Y0+28,Font,.75f);
            }
        }
        if(Mode->GarageVehicleOwned())
            TextAt(FString::Printf(TEXT("Installed value: %d cr | Remaining: %d cr"),Portfolio.Invested,Portfolio.Remaining),Muted,CX-285,CY+119,Font,.78f);
        TextAt(Mode->GetGarageFeedback(),Gold,CX-285,CY+139,Font,.85f);
        CatalogStrip(EMenuCatalogKind::Vehicle,Garage.VehicleIndex(),CX-275,CY+163);
        TextAt(TEXT("LEFT / RIGHT: browse | A / ENTER: buy | UP / DOWN: row"),Muted,CX-285,CY+221,Font,.77f);
        TextAt(TEXT("B / Backspace: race selection"),Muted,CX-285,CY+241,Font,.77f);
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
        if(Mode->IsCareerCombatOverview())
        {
            TextAt(TEXT("CAREER | COMBAT RECORDS"),Gold,X+24,Y0+18,Font,1.6f);
            const auto Totals=Mode->GetSavedCombatTotals();
            const FString Coverage=Totals.Valid?FString::Printf(TEXT("CAPTURED %lld / %lld SETTLED RACES | WORLDS %d / 12 | 2 / 2"),
                static_cast<long long>(Totals.Captured),static_cast<long long>(Totals.Settled),Totals.Worlds):
                FString(TEXT("STATISTICS UNAVAILABLE | 2 / 2"));
            TextAt(Coverage,Muted,X+24,Y0+57,Font,.92f);
            TextAt(TEXT("PLANET"),Muted,X+24,Y0+94,Font,.9f);
            TextAt(TEXT("RACES"),Muted,X+290,Y0+94,Font,.85f);
            TextAt(TEXT("KOs"),Muted,X+430,Y0+94,Font,.85f);
            TextAt(TEXT("KO CREDITS"),Muted,X+560,Y0+94,Font,.85f);
            TextAt(TEXT("PICKUPS"),Muted,X+780,Y0+94,Font,.85f);
            TextAt(TEXT("PICKUP CREDITS"),Muted,X+935,Y0+94,Font,.85f);
            for(int32 I=0;I<12;++I)
            {
                const auto Records=Mode->GetSavedCombatRecords(FString::Printf(TEXT("P%02d"),I+1));
                const bool Captured=Records.IsValid()&&Records.CapturedRaces>0;
                const float RowY=Y0+119+I*37;
                Panel(FLinearColor(.10f,.14f,.20f,1),X+15,RowY,1130,33);
                WorldPreview(I,X+24,RowY+4,25);
                TextAt(FString::Printf(TEXT("P%02d  %s"),I+1,Worlds[I]),Gold,X+58,RowY+5,Font,.95f);
                const auto Value=[&](int64 V,float Column)
                {
                    TextAt(Captured?FString::Printf(TEXT("%lld"),static_cast<long long>(V)):FString(TEXT("--")),
                        Captured?FLinearColor::White:Muted,X+Column,RowY+5,Font,.76f);
                };
                Value(Records.CapturedRaces,290);
                Value(Records.Destructions,430);
                Value(Records.DestructionCredits,560);
                Value(Records.Pickups,780);
                Value(Records.PickupCredits,935);
            }
            const FString TotalLine=Totals.HasHistory()?FString::Printf(TEXT("CAPTURED TOTAL | KO %lld | PICKUPS %lld | EARNED %lld CR"),
                static_cast<long long>(Totals.Destructions),static_cast<long long>(Totals.Pickups),static_cast<long long>(Totals.Credits)):
                FString(TEXT("NO CAPTURED COMBAT HISTORY"));
            TextAt(TotalLine,Totals.HasHistory()?Gold:Muted,X+24,Y0+565,Font,.85f);
            TextAt(TEXT("-- = not captured | older races not reconstructed"),Muted,X+650,Y0+583,Font,.65f);
            TextAt(TEXT("LEFT / RIGHT: progress page | A / ENTER or B / Backspace: return"),Muted,X+24,Y0+595,Font,.78f);
            return;
        }
        TextAt(TEXT("CAREER | GALACTIC PROGRESS"),Gold,X+24,Y0+18,Font,1.6f);
        int32 Owned=0,InstalledTiers=0;
        for(int32 I=0;I<12;++I)
        {
            const auto R=Mode->GetCareerOverviewRow(I);
            if(R.Owned)++Owned;
            InstalledTiers+=R.UpgradeTiers;
        }
        TextAt(FString::Printf(TEXT("Qualified: %d/12 | Vehicles: %d/12 | Upgrades: %d/%d | Credits: %lld"),
            Mode->GetQualifiedWorldCount(),Owned,InstalledTiers,12*MaxChassisUpgradeTiers,static_cast<long long>(Mode->GetCareerBalance())),Muted,X+24,Y0+57,Font,.92f);
        TextAt(TEXT("PLANET"),Muted,X+24,Y0+94,Font,.9f);
        TextAt(TEXT("POINTS"),Muted,X+255,Y0+94,Font,.9f);
        TextAt(TEXT("STATUS"),Muted,X+390,Y0+94,Font,.8f);
        TextAt(TEXT("HOME CHASSIS"),Muted,X+555,Y0+94,Font,.9f);
        TextAt(TEXT("BEST RACE"),Muted,X+790,Y0+94,Font,.8f);
        TextAt(TEXT("BEST LAP"),Muted,X+920,Y0+94,Font,.8f);
        TextAt(TEXT("FINISHES"),Muted,X+1045,Y0+94,Font,.8f);
        for(int32 I=0;I<12;++I)
        {
            const auto R=Mode->GetCareerOverviewRow(I);
            const float RowY=Y0+119+I*37;
            const bool Qualified=R.Status==EWorldProgressStatus::Qualified;
            const bool Locked=R.Status==EWorldProgressStatus::Locked;
            const FLinearColor Color=Qualified?FLinearColor::Green:Locked?Muted:Gold;
            Panel(FLinearColor(.10f,.14f,.20f,1),X+15,RowY,1130,33);
            WorldPreview(I,X+24,RowY+4,25);
            TextAt(FString::Printf(TEXT("P%02d  %s"),I+1,Worlds[I]),Color,X+58,RowY+5,Font,.95f);
            TextAt(FString::Printf(TEXT("%lld / %d"),static_cast<long long>(R.Points),QualificationThreshold),Color,X+255,RowY+1,Font,.78f);
            Panel(FLinearColor(.20f,.24f,.30f,1),X+255,RowY+24,110,4);
            if(R.Fraction>0)Panel(Color,X+255,RowY+24,110*float(R.Fraction),4);
            const auto Goal=ReadQualificationGoal(R.Points);
            const FString Status=Qualified?FString(TEXT("QUALIFIED")):Locked?FString(TEXT("LOCKED")):
                FString::Printf(TEXT("%d LEFT | %d WINS"),Goal.Remaining,Goal.Races[0]);
            TextAt(Status,Color,X+390,RowY+5,Font,.72f);
            TextAt(Vehicles[I],FLinearColor::White,X+555,RowY+1,Font,.82f);
            const FString UpgradeStatus=R.Owned?FString::Printf(TEXT("%d/%d UPGR"),R.UpgradeTiers,MaxChassisUpgradeTiers):FString(TEXT("NOT OWNED"));
            TextAt(UpgradeStatus,R.Owned?FLinearColor::Green:Muted,X+555,RowY+17,Font,.68f);
            const auto Records=Mode->GetSavedTrackRecords(FString::Printf(TEXT("P%02d"),I+1));
            TextAt(RecordTime(Records.BestRaceMs),Records.Finishes>0?FLinearColor::White:Muted,X+790,RowY+5,Font,.76f);
            TextAt(RecordTime(Records.BestLapMs),Records.Finishes>0?FLinearColor::White:Muted,X+920,RowY+5,Font,.76f);
            TextAt(Records.Finishes>0?FString::Printf(TEXT("%d"),Records.Finishes):FString(TEXT("--")),Muted,X+1045,RowY+5,Font,.76f);
        }
        const int32 Frontier=Mode->GetQualifiedWorldCount();
        if(Frontier>=0&&Frontier<12)
        {
            const auto Goal=ReadQualificationGoal(Mode->GetCareerOverviewRow(Frontier).Points);
            TextAt(FString::Printf(TEXT("NEXT GOAL: %s | %d points | %d wins / %d seconds / %d thirds"),
                Worlds[Frontier],Goal.Remaining,Goal.Races[0],Goal.Races[1],Goal.Races[2]),Gold,X+24,Y0+565,Font,.85f);
        }
        else if(Frontier==12)TextAt(TEXT("ALL 12 PLANETS QUALIFIED"),Gold,X+24,Y0+565,Font,.85f);
        TextAt(TEXT("LEFT / RIGHT: combat records | A / ENTER or B / Backspace: return | -- = no timing"),Muted,X+24,Y0+595,Font,.85f);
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
        PerformancePanel(Setup.WorldId(),Setup.VehicleId(),Mode->GetSelectedDriver(),Mode->GetPresentationUpgrades(Setup.VehicleId()),
            Setup.WorldIndex(),0,false,CX-546,CY-250);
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
        DrawCircuit(Setup.WorldId(),CX+100,CY-126,170);
        CatalogStrip(Setup.GetRow()==0?EMenuCatalogKind::World:EMenuCatalogKind::Vehicle,
            Setup.GetRow()==0?Setup.WorldIndex():Setup.VehicleIndex(),CX-275,CY+112);
        TextAt(TEXT("UP / DOWN: row   LEFT / RIGHT or A: change"),Gold,CX-285,CY+171,Font,.85f);
        TextAt(TEXT("B / Backspace: driver   ESC / VIEW: main menu"),Muted,CX-285,CY+195,Font,.83f);
        const auto Records=Mode->GetSavedTrackRecords(Setup.WorldId());
        const FString RecordSummary=Records.Finishes>0
            ? FString::Printf(TEXT("LAP PB %s | STORED SPLIT LAP %s"),*RecordTime(Records.BestLapMs),*RecordTime(Records.Split.LapMs()))
            : FString(TEXT("NO SAVED TRACK TIMING"));
        TextAt(RecordSummary,Records.Finishes>0?Gold:Muted,CX-285,CY+219,Font,.80f);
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
    // The race stops at the player's finish. Show confirmed finish times
    // only; remaining entrants have a position at closure, not a result time.
    if(Mode->CanWatchReplay()&&Mode->GetReplayPlayer().IsOpen()&&DrawMapReplay(Mode,Pawn,Layout,Font))return;
    const auto ResultLayout=FRaceResultLayout::Build(Layout);
    const auto DrawFinishHeader=[&](float X,float Y)
    {
        if(FinishVisual.Kind==EFinishPresentation::None)return;
        const bool Victory=FinishVisual.Kind==EFinishPresentation::Victory;
        const bool Podium=FinishVisual.Kind!=EFinishPresentation::Fourth;
        const FLinearColor Medal=Victory?FLinearColor(1.f,.72f,.20f):
            FinishVisual.Kind==EFinishPresentation::Second?FLinearColor(.74f,.85f,.95f):
            FinishVisual.Kind==EFinishPresentation::Third?FLinearColor(.90f,.53f,.29f):FLinearColor(.55f,.65f,.78f);
        const TCHAR* Label=Victory?TEXT("1ST | WINNER"):
            FinishVisual.Kind==EFinishPresentation::Second?TEXT("2ND | PODIUM"):
            FinishVisual.Kind==EFinishPresentation::Third?TEXT("3RD | PODIUM"):TEXT("4TH | FINISHED");
        const float Accent=float(FinishVisual.Accent);
        Panel(FLinearColor(.10f,.14f,.20f,1),X+435,Y+16,245,48);
        Panel(Medal,X+435,Y+16,5,48);
        // Original procedural checkered motif, revealed without hiding text.
        for(int32 I=0;I<10;++I)
            for(int32 J=0;J<2;++J)
                if((I+J)%2==0&&float(I)/10.f<FinishVisual.Reveal)
                    Panel(FLinearColor(Medal.R*Accent,Medal.G*Accent,Medal.B*Accent,.75f),
                        X+590+I*8,Y+24+J*8,8,8);
        TextAt(Label,Medal,X+448,Y+26,Font,.95f);
        Panel(FLinearColor(.22f,.26f,.31f,1),X+448,Y+51,216,3);
        if(FinishVisual.Reveal>0)
            Panel(Medal,X+448,Y+51,float(216*FinishVisual.Reveal),3);
        // Podium styling does not imply other racers finished.
        if(Podium)Panel(Medal,X+28,Y+65,160,2);
    };
    const auto DrawResultStandings=[&]()
    {
        TArray<FRaceStandingRow> Rows;
        if(!BuildHUDStandings(Race,Mode->GetPresentationRacerIds(),3,Rows))return;
        const float SX=float(ResultLayout.Standings.X),SY=float(ResultLayout.Standings.Y);
        const FLinearColor Accent(1.f,.7f,.22f),Quiet(.65f,.7f,.8f);
        Panel(FLinearColor(.07f,.10f,.15f,1),SX,SY,240,518);
        TextAt(TEXT("CONFIRMED PODIUM"),Accent,SX+10,SY+10,Font,.93f);
        TArray<FRacePodiumSlot> Podium;
        if(BuildConfirmedPodium(Race,Mode->GetPresentationRacerIds(),3,Podium))
        {
            for(int32 I=0;I<Podium.Num();++I)
            {
                const auto& Place=Podium[I];
                const float PX=SX+8+I*75;
                const float Height=Place.Rank==1?42.f:Place.Rank==2?32.f:24.f;
                const FLinearColor Medal=Place.Rank==1?Accent:Place.Rank==2?
                    FLinearColor(.74f,.85f,.95f):FLinearColor(.90f,.53f,.29f);
                const auto* Entrant=Place.Confirmed()?(Place.Slot==0?Pawn:Mode->GetRivalAt(Place.Slot-1)):nullptr;
                Panel(FLinearColor(.14f,.18f,.24f,1),PX,SY+87-Height,70,Height);
                if(Place.Confirmed())
                    Panel(Medal,PX,SY+87-Height,70,3);
                TextAt(FString::FromInt(Place.Rank),Place.Confirmed()?Medal:Quiet,PX+27,SY+87-Height+5,Font,.85f);
                TextAt(Place.Confirmed()?(IsValid(Entrant)?HUDDriverShortName(Entrant->GetDriverId()):TEXT("--")):TEXT("OPEN"),
                    Place.Confirmed()?Medal:Quiet,PX+3,SY+91,Font,.68f);
                if(Place.Confirmed()&&Place.Slot==0)Panel(Medal,PX+3,SY+108,64,2);
            }
        }
        TextAt(TEXT("ORDER AT RACE CLOSURE"),Quiet,SX+10,SY+125,Font,.76f);
        for(const auto& Row:Rows)
        {
            const float RowY=SY+151+(Row.Rank-1)*76;
            const auto* Entrant=Row.Slot==0?Pawn:Mode->GetRivalAt(Row.Slot-1);
            const FLinearColor RowColor=Row.Slot==0?Accent:FLinearColor::White;
            Panel(Row.Slot==0?FLinearColor(.20f,.15f,.07f,1):FLinearColor(.10f,.14f,.20f,1),SX+8,RowY,224,68);
            TextAt(FString::Printf(TEXT("%d"),Row.Rank),RowColor,SX+16,RowY+5,Font,1.3f);
            TextAt(IsValid(Entrant)?HUDDriverShortName(Entrant->GetDriverId()):TEXT("--"),RowColor,SX+52,RowY+5,Font,1.f);
            FString StatusText=Row.Finished?TEXT("FINISHED"):TEXT("NOT FINISHED");
            double Gap=0.;
            if(ReadWinnerGap(Rows[0],Row,Gap))
                StatusText=FString::Printf(TEXT("+%.3f s TO WINNER"),Gap);
            TextAt(StatusText,Quiet,SX+52,RowY+27,Font,.72f);
            if(Row.FinishTime>=0)
                TextAt(FString::Printf(TEXT("%.3f s"),Row.FinishTime),RowColor,SX+52,RowY+45,Font,.85f);
            else if(!Row.Finished)
                TextAt(FString::Printf(TEXT("LAP %d / 3 AT CLOSE"),Row.Lap),Quiet,SX+52,RowY+45,Font,.72f);
        }
        if(Mode->CanWatchReplay())
        {
            Panel(FLinearColor(.07f,.23f,.25f,1),SX+8,SY+454,224,29);
            TextAt(TEXT("TAB / X   MAP REPLAY"),FLinearColor(.34f,.95f,.89f),SX+20,SY+459,Font,.91f);
        }
        else TextAt(TEXT("OPEN = no confirmed finish"),Quiet,SX+12,SY+463,Font,.73f);
        TextAt(TEXT("Unfinished order is provisional."),Quiet,SX+12,SY+489,Font,.72f);
    };
    if(Mode->IsCareerFixture() && Race.GetPhase()==ERacePhase::Finished)
    {
        const auto* Result=Mode->GetPlayerRaceProgress();
        if(Result && Result->FinishRank>0)
        {
            const float X=float(ResultLayout.Frame.X),Y0=float(ResultLayout.Frame.Y);
            const FLinearColor Gold(1,.7f,.22f),Muted(.65f,.7f,.8f);
            Panel(FLinearColor(.025f,.035f,.055f,.94f),X,Y0,960,550);
            Panel(Gold,X,Y0,960,5);
            DrawResultStandings();
            TextAt(Result->FinishRank==1?TEXT("CAREER | VICTORY"):TEXT("CAREER | RACE COMPLETE"),Gold,X+28,Y0+24,Font,1.65f);
            DrawFinishHeader(X,Y0);
            TextAt(FString::Printf(TEXT("%s | POSITION %d / %d"),*Mode->GetActiveWorld(),Result->FinishRank,Mode->GetParticipantCount()),FLinearColor::White,X+28,Y0+76,Font,1.25f);
            TextAt(FString::Printf(TEXT("TOTAL TIME  %.3f s"),Result->FinishTime),FLinearColor::White,X+28,Y0+114,Font,1.05f);
            if(!Mode->IsCareerSaveBlocked())
            {
                const auto SavedRecords=Mode->GetSavedTrackRecords(Mode->GetActiveWorld());
                if(SavedRecords.Split.Matches(Mode->GetSplitLayoutRevision(),Race.GetGateCount()))
                    TextAt(FString::Printf(TEXT("SAVED SPLIT LAP: %s"),*RecordTime(SavedRecords.Split.LapMs())),Muted,X+350,Y0+147,Font,.82f);
            }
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
            const auto Rewards=Mode->GetRaceRewardSummary();
            if(Rewards.IsConsistent())
                TextAt(FString::Printf(TEXT("KO %lld: +%lld CR   |   PICKUPS %d: +%lld CR"),
                    static_cast<long long>(Rewards.Destructions),static_cast<long long>(Rewards.DestructionCredits),
                    Rewards.Pickups,static_cast<long long>(Rewards.PickupCredits)),Muted,X+32,Y0+274,Font,.80f);
            TextAt(FString::Printf(TEXT("WORLD POINTS: %lld / %d"),static_cast<long long>(Mode->GetCareerPoints()),QualificationThreshold),FLinearColor::White,X+32,Y0+295,Font);
            TextAt(FString::Printf(TEXT("BALANCE: %lld CR   |   QUALIFIED: %d / 12"),static_cast<long long>(Mode->GetCareerBalance()),Mode->GetQualifiedWorldCount()),Muted,X+32,Y0+322,Font);
            TextAt(Blocked?TEXT("SAVE NOT CONFIRMED - RETRY REQUIRED"):TEXT("RESULT SAVED"),Blocked?FLinearColor::Red:FLinearColor::Green,X+32,Y0+365,Font,1);
            if(!Blocked)
            {
                const auto Records=Mode->GetSavedTrackRecords(Mode->GetActiveWorld());
                const FString Summary=Records.Finishes>0
                    ? FString::Printf(TEXT("SAVED PB: %s / LAP %s | F %d / W %d / P %d"),
                        *RecordTime(Records.BestRaceMs),*RecordTime(Records.BestLapMs),
                        Records.Finishes,Records.Wins,Records.Podiums)
                    : FString(TEXT("NO SAVED TRACK TIMING"));
                TextAt(Summary,Muted,X+32,Y0+386,Font,.72f);
                FRecordedRaceTiming Recorded;
                if(MakeRecordedRaceTiming(Result->FinishRank,Result->FinishTime,Result->LapTimes,Recorded))
                {
                    MakeSavedLapSplits(Mode->GetSplitLayoutRevision(),Result->Splits.Best,Recorded.BestLapMs,Recorded.Split);
                    const auto Notice=ReadTrackRecordNotice(Mode->GetTrackRecordsAtStart(),Records,Recorded,true);
                    const TCHAR* Message=Notice.First?TEXT("FIRST SAVED RECORD"):
                        Notice.Race&&Notice.Lap?TEXT("NEW RACE & LAP PB"):
                        Notice.Race?TEXT("NEW RACE PB"):Notice.Lap?TEXT("NEW LAP PB"):TEXT("");
                    TextAt(Message,Gold,X+350,Y0+115,Font,.92f);
                }
            }
            const FString Unlocked=Mode->GetNewlyUnlockedWorld();
            if(!Blocked)
            {
                const auto Goal=ReadQualificationGoal(Mode->GetCareerPoints());
                Panel(FLinearColor(.20f,.24f,.30f,1),X+32,Y0+347,624,7);
                if(Goal.Fraction>0)Panel(Gold,X+32,Y0+347,float(624*Goal.Fraction),7);
                if(!Unlocked.IsEmpty())
                {
                    Panel(FLinearColor(.18f,.13f,.06f,1),X+20,Y0+410,660,47);
                    Panel(Gold,X+20,Y0+410,5,47);
                    TextAt(FString::Printf(TEXT("NEW PLANET UNLOCKED: %s"),*Unlocked),Gold,X+32,Y0+415,Font,1.1f);
                    TextAt(TEXT("Home chassis available for purchase"),Muted,X+32,Y0+438,Font,.75f);
                }
                else if(Mode->IsCareerComplete())TextAt(TEXT("GALACTIC CHAMPION - CAREER COMPLETE"),Gold,X+28,Y0+421,Font,1.1f);
                else if(Goal.Remaining>0)
                    TextAt(FString::Printf(TEXT("%d POINTS LEFT | %d wins / %d second / %d third"),Goal.Remaining,
                        Goal.Races[0],Goal.Races[1],Goal.Races[2]),Gold,X+28,Y0+421,Font,.93f);
                else TextAt(TEXT("PLANET QUALIFIED"),Gold,X+28,Y0+421,Font,1.1f);
            }
            TextAt(Blocked?TEXT("R / MENU: RETRY SAVE"):TEXT("R / MENU: NEXT RACE / GARAGE"),FLinearColor::White,X+28,Y0+470,Font,1.05f);
            if(!Mode->HasPendingCareerFinish())TextAt(TEXT("ESC / VIEW: MAIN MENU"),Muted,X+28,Y0+505,Font,.95f);
            return;
        }
    }
    if(Mode->IsTimeTrial() && Race.GetPhase()==ERacePhase::Finished)
    {
        if(!DrawTrialResult(Mode,Layout,Font))
            Line(TEXT("TIMING UNAVAILABLE   |   R / MENU TO RETRY"));
        return;
    }
    if(!Mode->IsCareerFixture() && Race.GetPhase()==ERacePhase::Finished)
    {
        const auto* Result=Mode->GetPlayerRaceProgress();
        if(Result && Result->FinishRank>0)
        {
            const auto Rewards=Mode->GetRaceRewardSummary();
            const float X=float(ResultLayout.Frame.X);
            const float Y0=float(ResultLayout.Frame.Y);
            const FLinearColor Gold(1,.7f,.22f),Muted(.65f,.7f,.8f);
            Panel(FLinearColor(.025f,.035f,.055f,.94f),X,Y0,960,550);
            Panel(Gold,X,Y0,960,5);
            DrawResultStandings();
            TextAt(Result->FinishRank==1?TEXT("VICTORY"):TEXT("RACE COMPLETE"),Gold,X+28,Y0+24,Font,1.8f);
            DrawFinishHeader(X,Y0);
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
            TextAt(FString::Printf(TEXT("ENEMY DESTRUCTIONS: %lld   +%lld CR"),static_cast<long long>(Rewards.Destructions),static_cast<long long>(Rewards.DestructionCredits)),FLinearColor::White,X+32,Y0+275,Font,1.f);
            TextAt(FString::Printf(TEXT("VALUE PICKUPS: %d   +%lld CR"),Rewards.Pickups,static_cast<long long>(Rewards.PickupCredits)),FLinearColor::White,X+32,Y0+308,Font,1.f);
            TextAt(FString::Printf(TEXT("TOTAL EARNED: %lld CR"),static_cast<long long>(Rewards.Total)),Gold,X+32,Y0+346,Font,1.3f);
            TextAt(Mode->HasSportRivals()?TEXT("SPORT AI   |   Free race only. No career rewards."):
                TEXT("Development credits only - no career settlement."),Muted,X+28,Y0+428,Font,.9f);
            TextAt(TEXT("R / MENU: RESTART"),FLinearColor::White,X+28,Y0+475,Font,1.05f);
            if(Mode->HasDemoMenu())TextAt(TEXT("ESC / VIEW: MAIN MENU"),FLinearColor::White,X+355,Y0+475,Font,1.05f);
            return;
        }
    }
    if (!Pawn) return;
    const auto& Trial=Mode->GetTrialGhost();
    const FLinearColor GhostTint(.26f,.95f,.79f,.84f);
    FVector GhostPoint;
    const bool ShowGhost=Mode->IsTimeTrial()&&Race.GetPhase()==ERacePhase::Running&&Trial.Project(Race.GetElapsed(),GhostPoint);
    if(Race.GetPhase()==ERacePhase::Running&&Pawn->IsDriveEligible()&&Pawn->GetCameraImpactFeedback()>0)
    {
        const FLinearColor ImpactColor(1.f,.32f,.16f,float(.45*Pawn->GetCameraImpactFeedback()));
        Panel(ImpactColor,0,0,Layout.Width,5);
        Panel(ImpactColor,0,Layout.Height-5,Layout.Width,5);
        Panel(ImpactColor,0,5,5,Layout.Height-10);
        Panel(ImpactColor,Layout.Width-5,5,5,Layout.Height-10);
    }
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
            const float X=static_cast<float>(P.X),CueY=static_cast<float>(P.Y);
            if(X<0||CueY<0||X>Canvas->ClipX||CueY>Canvas->ClipY)return;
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
                    DrawLine(X+R*FMath::Cos(A),CueY+R*FMath::Sin(A),X+R*FMath::Cos(B),CueY+R*FMath::Sin(B),Color,Thickness*Scale);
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
            if(Explosion)
            {
                // Project the delayed shockwaves from the confirmed world
                // position, not from a guessed target or screen-space hitbox.
                for(int32 WaveIndex=0;WaveIndex<DestructionWaveCount;++WaveIndex)
                {
                    FDestructionWave Wave;
                    if(!SampleDestructionWave(Progress,WaveIndex,Wave))continue;
                    const FLinearColor WaveColor=WaveIndex==0?FLinearColor(1.f,.63f,.20f,float(Wave.Alpha)):
                        FLinearColor(.95f,.86f,.55f,float(Wave.Alpha));
                    const FVector WaveOrigin=Cue.Position+FVector(0,0,20);
                    for(int32 SideIndex=0;SideIndex<DestructionWaveSides;++SideIndex)
                    {
                        const double AngleA=2*PI*SideIndex/DestructionWaveSides;
                        const double AngleB=2*PI*(SideIndex+1)/DestructionWaveSides;
                        const FVector WA=WaveOrigin+FVector(FMath::Cos(AngleA),FMath::Sin(AngleA),0)*Wave.Radius;
                        const FVector WB=WaveOrigin+FVector(FMath::Cos(AngleB),FMath::Sin(AngleB),0)*Wave.Radius;
                        FVector2D SA,SB;
                        if(PC->ProjectWorldLocationToScreen(WA,SA,true)&&PC->ProjectWorldLocationToScreen(WB,SB,true))
                            DrawLine(float(SA.X),float(SA.Y),float(SB.X),float(SB.Y),WaveColor,1.5f*Scale);
                    }
                }
                FLinearColor DebrisColor(1.f,.72f,.28f,float(1.-Progress));
                const FVector Origin=Cue.Position+FVector(0,0,45);
                for(int32 I=0;I<DestructionDebrisCount;++I)
                {
                    FVector A,B;
                    FVector2D SA,SB;
                    if(SampleDestructionDebris(Progress,I,A,B)&&
                        PC->ProjectWorldLocationToScreen(Origin+A,SA,true)&&
                        PC->ProjectWorldLocationToScreen(Origin+B,SB,true))
                        DrawLine(float(SA.X),float(SA.Y),float(SB.X),float(SB.Y),DebrisColor,3*Scale);
                }
            }
        };
        if(Race.GetPhase()==ERacePhase::Running&&Pawn->IsDriveEligible())
        {
            DrawHazardWarning(PC,Mode->GetPlayerHazardWarning(),Scale);
            DrawIncomingVolley(PC,Mode->GetIncomingVolley(),Pawn->GetActorLocation(),Scale);
        }
        DrawCombatCue(Pawn);
        for(int32 I=0;I<3;++I)DrawCombatCue(Mode->GetRivalAt(I));
    }
    const bool NavigationRunning=Race.GetPhase()==ERacePhase::Running;
    const bool NavigationEligible=(NavigationRunning||Race.GetPhase()==ERacePhase::Countdown)&&
        Pawn->IsDriveEligible()&&!Mode->IsCareerSaveBlocked()&&Mode->HasDefinedTrackMap()&&
        Race.GetGateCount()==Mode->GetPresentationTrackDefinition().GetGateCount();
    const auto Navigation=ReadTrackNavigationFrame(Mode->GetPresentationTrackDefinition(),Mode->GetTrackMapRoad(),
        Mode->GetPlayerRaceProgress(),Pawn->GetActorLocation(),Pawn->GetVelocity(),NavigationEligible,NavigationRunning);
    if(PC && (Race.GetPhase()==ERacePhase::Countdown || Race.GetPhase()==ERacePhase::Running))
    {
        // A projected outline follows the recorded lap. No actor, collision or input.
        if(ShowGhost&&Pawn->IsDriveEligible()&&FVector::Dist2D(GhostPoint,Pawn->GetActorLocation())>220.)
        {
            FVector Near;
            FVector Axis=FVector::ZeroVector;
            if(Trial.Project(Race.GetElapsed()+.08,Near))Axis=Near-GhostPoint;
            else if(Trial.Project(Race.GetElapsed()-.08,Near))Axis=GhostPoint-Near;
            Axis.Z=0.;
            const FVector Forward=Axis.SizeSquared()>1.?Axis.GetSafeNormal():FVector::ForwardVector;
            const FVector Right=FVector::CrossProduct(FVector::UpVector,Forward);
            const auto ToPixel=[&](double U,double V,double H,FVector2D& Screen)
            {
                return PC->ProjectWorldLocationToScreen(GhostPoint+Forward*U+Right*V+FVector(0,0,H),Screen,true)&&
                    Screen.X>0&&Screen.X<Canvas->ClipX&&Screen.Y>0&&Screen.Y<Canvas->ClipY;
            };
            const auto Wire=[&](double U,double V,double H,double EndU,double EndV,double EndH)
            {
                FVector2D A,B;
                if(ToPixel(U,V,H,A)&&ToPixel(EndU,EndV,EndH,B))
                    DrawLine(A.X,A.Y,B.X,B.Y,GhostTint,1.75f*Scale);
            };
            for(const double Side:{-1.,1.})
            {
                Wire(164,0,-12,96,79*Side,-12);
                Wire(96,79*Side,-12,-138,79*Side,-12);
                Wire(-138,79*Side,-12,-138,0,-12);
                Wire(96,79*Side,-12,33,48*Side,42);
                Wire(33,48*Side,42,-61,48*Side,42);
                Wire(-61,48*Side,42,-138,79*Side,-12);
                Wire(-15,0,48,-48,32*Side,48);
            }
            Wire(33,-48,42,33,48,42);
            Wire(-61,-48,42,-61,48,42);
        }
        const auto DrawRacerTag=[&](const ARacerPawn* Racer,const TCHAR* Tag,const FLinearColor& Color)
        {
            if(!IsValid(Racer) || !Racer->IsRaceBodyVisible())return;
            FVector2D Screen;
            if(!PC->ProjectWorldLocationToScreen(Racer->GetActorLocation()+FVector(0,0,85),Screen,true))return;
            const float X=static_cast<float>(Screen.X/Scale);
            const float TagY=static_cast<float>(Screen.Y/Scale)-45;
            if(X<34 || X>Layout.Width-34 || TagY<12 || TagY>Layout.Height-24)return;
            Panel(FLinearColor(0,0,0,.8f),X-28,TagY,56,20);
            Panel(Color,X-28,TagY,4,20);
            TextAt(Tag,Color,X-18,TagY+1,Font,.8f);
            const double Health=Racer->GetRaceHealth(),Maximum=Racer->GetMaxRaceHealth();
            const float Fraction=Maximum>0?float(FMath::Clamp(Health/Maximum,0.,1.)):0.f;
            const FLinearColor HealthColor=Fraction<=.25f?FLinearColor(.95f,.12f,.08f):
                Fraction<=.5f?FLinearColor(1.f,.65f,.15f):FLinearColor(.2f,.85f,.35f);
            Panel(FLinearColor(.10f,.12f,.15f,1),X-28,TagY+20,56,4);
            if(Fraction>0)Panel(HealthColor,X-28,TagY+20,56*Fraction,4);
        };
        DrawRacerTag(Pawn,TEXT("YOU"),FLinearColor(.25f,.75f,1));
        const FLinearColor RivalColors[]={FLinearColor(1,.35f,.2f),FLinearColor(1,.8f,.2f),FLinearColor(.35f,1,.45f)};
        const TCHAR* RivalTags[]={TEXT("AI 1"),TEXT("AI 2"),TEXT("AI 3")};
        for(int32 I=0;I<3;++I)DrawRacerTag(Mode->GetRivalAt(I),RivalTags[I],RivalColors[I]);

        // Display only available pickups in the local race.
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
        const auto RaceLayout=FRaceHUDPresentation::Build(Layout);
        const float MapX=float(RaceLayout.Map.X),MapY=float(RaceLayout.Map.Y);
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
            // Keep navigation cues in the existing map header, never over
            // the start/finish, respawn or recovery banners.
            const auto& Corner=Navigation.Corner;
            if(Corner.Kind!=ECornerCueKind::None)
            {
                const bool Sharp=Corner.Kind==ECornerCueKind::SharpLeft||Corner.Kind==ECornerCueKind::SharpRight;
                const bool Left=Corner.Kind==ECornerCueKind::Left||Corner.Kind==ECornerCueKind::SharpLeft;
                TextAt(FString::Printf(TEXT("%s%s %.0fm"),Sharp?TEXT("! "):TEXT(""),
                    Left?TEXT("LEFT"):TEXT("RIGHT"),Corner.DistanceCm/100.),
                    Sharp?FLinearColor(1.f,.48f,.12f):FLinearColor(.85f,.88f,.92f),
                    MapX+136,MapY+10,Font,.76f);
            }
            else TextAt(TEXT("+X"),FLinearColor(.6f,.6f,.6f),MapX+208,MapY+10,Font,.8f);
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
            const bool Recovering=Navigation.Recovering;
            const auto& Recovery=Navigation.Recovery;
            const auto& RouteLine=Navigation.RouteLine;
            if(RouteLine.Num()>1)
            {
                const FLinearColor RouteColor(.24f,.90f,.44f);
                for(int32 I=1;I<RouteLine.Num();++I)
                    Segment(RouteLine[I-1],RouteLine[I],RouteColor,3.5f);
            }
            if(Recovering)
            {
                FVector2D Target;
                if(Map.Project(Recovery.Approach,Target))
                {
                    const FLinearColor ReturnColor(1.f,.48f,.12f);
                    Panel(FLinearColor::Black,Target.X-6,Target.Y-6,12,12);
                    Panel(ReturnColor,Target.X-4,Target.Y-4,8,8);
                    TextAt(TEXT("RETURN"),ReturnColor,Target.X+7,Target.Y+5,Font,.68f);
                }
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
            FVector2D GhostMap;
            if(ShowGhost&&Map.Project(GhostPoint,GhostMap))
            {
                for(const double Side:{-1.,1.})
                {
                    DrawLine((GhostMap.X-8)*Scale,GhostMap.Y*Scale,GhostMap.X*Scale,(GhostMap.Y+8*Side)*Scale,GhostTint,2*Scale);
                    DrawLine((GhostMap.X+8)*Scale,GhostMap.Y*Scale,GhostMap.X*Scale,(GhostMap.Y+8*Side)*Scale,GhostTint,2*Scale);
                }
            }
            Dot(Pawn,FLinearColor(.25f,.75f,1),true);
            TextAt(TEXT("YOU"),FLinearColor(.25f,.75f,1),MapX+12,MapY+216,Font,.75f);
            TextAt(Mode->IsTimeTrial()?TEXT("GHOST"):TEXT("AI"),Mode->IsTimeTrial()?GhostTint:FLinearColor::White,MapX+78,MapY+216,Font,.75f);
            TextAt(Recovering?TEXT("RETURN"):RouteLine.Num()>1?TEXT("ROUTE / CP"):TEXT("NEXT CP"),
                Recovering?FLinearColor(1.f,.48f,.12f):RouteLine.Num()>1?FLinearColor(.24f,.90f,.44f):FLinearColor(1,.8f,.2f),
                MapX+138,MapY+216,Font,.75f);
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
            const FString Distance=Navigation.HasDistance?FString::Printf(TEXT("TRACK DISTANCE: %.0f m"),Navigation.DistanceCm/100.):
                FString::Printf(TEXT("DIRECT DISTANCE: %.0f m"),FVector::Dist2D(Pawn->GetActorLocation(),Gate.Center)/100.);
            TextAt(Distance,FLinearColor::White,InfoX+12,46,Font,.85f);
        }
    }
    const auto R=FRaceHUDPresentation::Build(Layout);
    const FLinearColor Dark(.025f,.035f,.055f,.92f),Muted(.65f,.7f,.8f),Gold(1,.7f,.22f),TrackColor(.2f,.23f,.27f);
    Panel(Dark,R.Race.X,R.Race.Y,R.Race.W,R.Race.H);
    Panel(Gold,R.Race.X,R.Race.Y,R.Race.W,3);
    TextAt(FString::Printf(TEXT("%s | %s | %s"),*Mode->GetActiveWorld(),*Pawn->GetVehicleId(),*Pawn->GetDriverId()),Muted,24,22,Font,.84f);
    TextAt(Mode->IsTimeTrial()?TEXT("SOLO"):TEXT("POSITION"),Muted,24,48,Font,.72f);
    const int32 PositionChange=RankCue.Sample(Mode->GetPresentationRaceId(),Mode->GetPlayerRank(),
        Mode->GetParticipantCount(),Race.GetElapsed(),Race.GetPhase()==ERacePhase::Running);
    if(Mode->IsTimeTrial())TextAt(TEXT("TRIAL"),GhostTint,24,63,Font,1.6f);
    else TextAt(FString::Printf(TEXT("%d / %d"),Mode->GetPlayerRank(),Mode->GetParticipantCount()),Gold,24,63,Font,1.8f);
    if(PositionChange!=0)
        TextAt(FString::Printf(TEXT("%+d"),PositionChange),PositionChange>0?FLinearColor(.28f,.9f,.42f):FLinearColor(1.f,.32f,.25f),135,70,Font,.95f);
    TextAt(TEXT("LAP"),Muted,193,48,Font,.72f);
    TextAt(FString::Printf(TEXT("%d / 3"),Mode->GetPlayerLap()),FLinearColor::White,193,63,Font,1.6f);
    TextAt(FString::Printf(TEXT("%.0f"),RaceHUDSpeedKmh(Pawn->GetVelocity().Size2D())),FLinearColor::White,24,101,Font,1.7f);
    TextAt(TEXT("km/h"),Muted,115,113,Font,.8f);
    TextAt(FString::Printf(TEXT("%.2f s"),Race.GetElapsed()),Muted,193,110,Font,.95f);
    const double Health=FCombatHUDReadout::Fraction(Pawn->GetRaceHealth(),Pawn->GetMaxRaceHealth());
    const auto Band=HUDHealthBand(Pawn->GetRaceHealth(),Pawn->GetMaxRaceHealth());
    const FLinearColor HealthColor=Band==EHUDHealthBand::Critical?FLinearColor(1,.22f,.18f):Band==EHUDHealthBand::Warning?Gold:FLinearColor(.28f,.9f,.42f);
    TextAt(FString::Printf(TEXT("HULL  %.0f / %.0f"),Pawn->GetRaceHealth(),Pawn->GetMaxRaceHealth()),HealthColor,24,146,Font,.88f);
    Panel(TrackColor,24,168,296,12);
    if(Health>0)Panel(HealthColor,24,168,296*Health,12);

    const auto LapTiming=ReadLapHUDTiming(Mode->GetPlayerRaceProgress(),Race.GetElapsed());
    const float TimingY=float(R.Timing.Y);
    Panel(Dark,R.Timing.X,R.Timing.Y,R.Timing.W,R.Timing.H);
    Panel(Gold,R.Timing.X,R.Timing.Y,R.Timing.W,3);
    const auto TimingText=[](double Seconds)
    {return Seconds>=0?FString::Printf(TEXT("%.3f s"),Seconds):FString(TEXT("--"));};
    TextAt(TEXT("CURRENT LAP"),Muted,24,TimingY+7,Font,.8f);
    TextAt(TimingText(LapTiming.Current),FLinearColor::White,172,TimingY+7,Font,.95f);
    TextAt(TEXT("LAST LAP"),Muted,24,TimingY+27,Font,.8f);
    TextAt(TimingText(LapTiming.Last),FLinearColor::White,172,TimingY+27,Font,.9f);
    TextAt(TEXT("BEST LAP"),Muted,24,TimingY+47,Font,.8f);
    TextAt(TimingText(LapTiming.Best),Gold,172,TimingY+47,Font,.9f);
    const auto& StartRecords=Mode->GetTrackRecordsAtStart();
    int32 PersonalDelta=0;
    if(Mode->IsCareerFixture()&&StartRecords.IsValid()&&StartRecords.Finishes>0)
    {
        if(SavedLapDeltaMs(StartRecords,LapTiming.Last,PersonalDelta))
            TextAt(FString::Printf(TEXT("LAST VS SAVED PB  %+.3f s"),double(PersonalDelta)/1000.),
                PersonalDelta<0?FLinearColor(.28f,.9f,.42f):PersonalDelta>0?FLinearColor(1.f,.42f,.25f):Muted,
                24,TimingY+67,Font,.8f);
        else TextAt(FString::Printf(TEXT("SAVED LAP PB  %.3f s"),double(StartRecords.BestLapMs)/1000.),Muted,24,TimingY+67,Font,.8f);
    }
    else if(LapTiming.HasDelta)
        TextAt(FString::Printf(TEXT("VS PREVIOUS BEST  %+.3f s"),LapTiming.Delta),
            LapTiming.Delta<0?FLinearColor(.28f,.9f,.42f):LapTiming.Delta>0?FLinearColor(1.f,.42f,.25f):Muted,
            24,TimingY+67,Font,.8f);

    if(const auto* Progress=Mode->GetPlayerRaceProgress())
    {
        const auto& Split=Progress->Splits;
        if(Split.LastGate!=INDEX_NONE)
        {
            const FString Label=Split.LastGate==0?FString(TEXT("LAP END")):
                FString::Printf(TEXT("CP %d"),Split.LastGate+1);
            int32 SavedDelta=0;
            const bool Saved=Mode->IsCareerFixture()&&ReadSavedSplitDelta(StartRecords.Split,Mode->GetSplitLayoutRevision(),
                Race.GetGateCount(),Split.LastGate,Split.LastTime,SavedDelta);
            double Delta=Saved?double(SavedDelta)/1000.:Split.Delta;
            const bool Compared=Mode->IsTimeTrial()&&Trial.GetLastDelta(Delta);
            const FString Value=Compared?FString::Printf(TEXT("%s VS GHOST  %+.3f s"),*Label,Delta):
                Saved?FString::Printf(TEXT("%s VS SAVED SPLIT  %+.3f s"),*Label,Delta):
                Split.HasDelta?FString::Printf(TEXT("%s VS LAP  %+.3f s"),*Label,Delta):
                FString::Printf(TEXT("%s SPLIT  %.3f s"),*Label,Split.LastTime);
            const auto Color=!(Saved||Compared||Split.HasDelta)?Muted:Delta<0?FLinearColor(.28f,.9f,.42f):
                Delta>0?FLinearColor(1.f,.42f,.25f):Muted;
            TextAt(Value,Color,24,TimingY+87,Font,.8f);
        }
    }

    // All four cards read the live resource state; same layout in career and free race.
    const FLinearColor SlotColors[]={FLinearColor(.25f,.65f,1),FLinearColor(1,.32f,.25f),FLinearColor(1,.78f,.2f),FLinearColor(.3f,.9f,.42f)};
    bool bPurgeReady=false;
    const bool bActive=Race.GetPhase()==ERacePhase::Running&&Pawn->IsDriveEligible();
    for(int32 I=0;I<4;++I)
    {
        const auto Slot=static_cast<EActionSlot>(I);
        const auto& Rect=R.Actions[I];
        const float X=float(Rect.X),Y0=float(Rect.Y),W=float(Rect.W);
        FMenuActionDetail Detail;
        const bool Known=ResolveMenuActionDetail(Pawn->GetVehicleId(),Slot,Detail);
        const int32 Charges=Pawn->GetActionCharges(Slot),Capacity=Pawn->GetActionCapacity(Slot);
        const double Cooldown=Pawn->GetActionCooldown(Slot);
        const double Remaining=FCombatHUDReadout::Fraction(Cooldown,Pawn->GetActionCooldownDuration(Slot));
        const double Ammo=FCombatHUDReadout::Fraction(Charges,Capacity);
        const double EffectTime=Pawn->GetActionEffectRemaining(Slot);
        const auto* EffectProfile=FindEffect(Pawn->GetVehicleId(),Slot);
        const TCHAR* ContextHint=Pawn->GetSelfActionContextHint(Slot);
        const auto State=FCombatHUDReadout::Status(bActive,Pawn->IsEMPActive(),Charges,Cooldown,EffectTime,!ContextHint);
        if(Slot==EActionSlot::Special && EffectProfile && EffectProfile->Kind==EEffectKind::ClearSlow)
            bPurgeReady=State==EActionHUDStatus::Available;
        const TCHAR* Label=TEXT("AVAILABLE");
        FLinearColor Color=FLinearColor(.32f,.85f,.48f);
        switch(State)
        {
            case EActionHUDStatus::Inactive:Label=TEXT("INACTIVE");Color=Muted;break;
            case EActionHUDStatus::Disabled:Label=TEXT("EMP DISABLED");Color=Gold;break;
            case EActionHUDStatus::Empty:Label=TEXT("EMPTY");Color=FLinearColor(1,.3f,.25f);break;
            case EActionHUDStatus::Cooling:Label=TEXT("COOLDOWN");Color=Gold;break;
            case EActionHUDStatus::EffectActive:Label=TEXT("ACTIVE");Color=FLinearColor(.35f,.95f,.6f);break;
            case EActionHUDStatus::ContextBlocked:Label=ContextHint?ContextHint:TEXT("CONTEXT");Color=Gold;break;
            case EActionHUDStatus::Available:break;
        }
        Panel(Dark,X,Y0,W,88);
        Panel(SlotColors[I],X,Y0,W,3);
        TextAt(Known?FString::Printf(TEXT("%s / %d  %s"),Detail.Button,I+1,Detail.Name):TEXT("UNKNOWN"),SlotColors[I],X+8,Y0+9,Font,.82f);
        TextAt(FString::Printf(TEXT("%d / %d"),Charges,Capacity),FLinearColor::White,X+8,Y0+29,Font,.95f);
        const FString StateText=State==EActionHUDStatus::EffectActive?FString::Printf(TEXT("ON %.1f s"),EffectTime):
            State==EActionHUDStatus::Cooling?FString::Printf(TEXT("%.1f s"),Cooldown):FString(Label);
        TextAt(StateText,Color,X+W*.38f,Y0+29,Font,State==EActionHUDStatus::ContextBlocked?.66f:.78f);
        Panel(TrackColor,X+8,Y0+51,W-16,9);
        if(Ammo>0)Panel(SlotColors[I],X+8,Y0+51,(W-16)*Ammo,9);
        Panel(TrackColor,X+8,Y0+69,W-16,5);
        if(State==EActionHUDStatus::EffectActive&&EffectProfile)
            Panel(Color,X+8,Y0+69,(W-16)*FCombatHUDReadout::Fraction(EffectTime,EffectProfile->DurationSeconds),5);
        else if(bActive&&State!=EActionHUDStatus::Disabled&&State!=EActionHUDStatus::Empty&&State!=EActionHUDStatus::ContextBlocked)
            Panel(Color,X+8,Y0+69,(W-16)*(1-Remaining),5);
        const auto Attempt=bActive?Pawn->GetActionAttemptNotice(Slot):EActionAttemptNotice::None;
        const TCHAR* Feedback=nullptr;
        switch(Attempt)
        {
            case EActionAttemptNotice::Accepted:Feedback=TEXT("ACTIVATED");break;
            case EActionAttemptNotice::EMP:Feedback=TEXT("BLOCKED: EMP");break;
            case EActionAttemptNotice::Empty:Feedback=TEXT("NO CHARGES");break;
            case EActionAttemptNotice::Cooling:Feedback=TEXT("STILL COOLING");break;
            case EActionAttemptNotice::Active:Feedback=TEXT("ALREADY ACTIVE");break;
            case EActionAttemptNotice::Context:Feedback=TEXT("REQUIREMENT NOT MET");break;
            case EActionAttemptNotice::Placement:Feedback=TEXT("PLACEMENT BLOCKED");break;
            case EActionAttemptNotice::Rejected:Feedback=TEXT("ACTION REJECTED");break;
            default:break;
        }
        if(Feedback)
        {
            const FLinearColor Flash=Attempt==EActionAttemptNotice::Accepted?
                FLinearColor(.35f,.95f,.6f):FLinearColor(1.f,.43f,.2f);
            Panel(Flash,X,Y0,3,88);
            TextAt(Feedback,Flash,X+8,Y0+75,Font,.62f);
        }
    }

    // Consolidated conditions, prioritized by impairment. Bound the text area.
    float CY=float(R.Conditions.Y)+8;
    const auto Condition=[&](const FString& S,const FLinearColor& Color)
    {
        if(CY+20>R.Conditions.Y+R.Conditions.H)return;
        Panel(Dark,12,CY-3,320,20);
        TextAt(S,Color,24,CY,Font,.82f);CY+=22;
    };
    // Use the simulation timers so pausing, cleansing and respawning never
    // leave a separate HUD countdown running.
    const auto& Impairments=Pawn->GetImpairments();
    const auto TimedCondition=[&](const TCHAR* Label,double Remaining)
    {
        const int32 Tenths=FCombatHUDReadout::RemainingTenths(Remaining);
        if(Tenths<=0||CY+20>R.Conditions.Y+R.Conditions.H)return;
        const float Top=CY;
        Condition(Label,Gold);
        TextAt(FString::Printf(TEXT("%d.%d s"),Tenths/10,Tenths%10),Gold,268,Top,Font,.82f);
    };
    TimedCondition(TEXT("EMP - ACTIONS DISABLED"),Impairments.EMP.GetRemaining());
    TimedCondition(TEXT("CORROSION - SPEED LOSS"),Impairments.Acid.GetRemaining());
    TimedCondition(TEXT("GRAVITY MINE"),Impairments.GravityImpairment.GetRemaining());
    TimedCondition(TEXT("SPORES - GRIP LOSS"),Impairments.Spores.GetRemaining());
    TimedCondition(TEXT("MAGNETIC ADHESION"),Impairments.Adhesion.GetRemaining());
    TimedCondition(TEXT("FROZEN - SPEED LOSS"),Impairments.Freeze.GetRemaining());
    TimedCondition(TEXT("OIL - GRIP LOSS"),Impairments.OilSlip.GetRemaining());
    if(bPurgeReady)
        Condition(TEXT("Y / 3  PURGE READY"),FLinearColor(.35f,.95f,.6f));
    if(Pawn->IsCloaked())Condition(TEXT("CLOAK ACTIVE"),FLinearColor(.25f,.75f,1));
    if(Mode->GetActiveWorld()==TEXT("P05"))Condition(Pawn->GetWaterDepth()==2?TEXT("DEEP WATER"):Pawn->GetWaterDepth()==1?TEXT("SHALLOW WATER"):TEXT("LAND"),Muted);
    if(Mode->GetActiveWorld()==TEXT("P08"))Condition(FString::Printf(TEXT("ZONE GRAVITY: %.2f g"),Pawn->GetLocalGravity()),Muted);
    if(Mode->GetActiveWorld()==TEXT("P11"))Condition(FString::Printf(TEXT("LUNAR GRAVITY: %.2f g"),Pawn->GetLunarGravity()),Muted);
    if(Mode->GetActiveWorld()==TEXT("P12"))Condition(Pawn->GetUrbanZone()==1?TEXT("EXPRESSWAY"):Pawn->GetUrbanZone()==2?TEXT("SLICK INDUSTRIAL SURFACE"):TEXT("CITY ROAD"),Muted);
    if(Pawn->GetVehicleId()==TEXT("V06")||Pawn->GetVehicleId()==TEXT("V10")||Pawn->GetVehicleId()==TEXT("V11"))
        Condition(FString::Printf(TEXT("%s | %.2f m"),Pawn->IsReturningToDeck()?TEXT("RCS RETURN"):Pawn->IsJumping()?TEXT("AIRBORNE"):TEXT("LIFT"),FMath::Max(0.,Pawn->GetActorLocation().Z-GaleDeckZ)/100.),Muted);

    const float RX=float(R.Credits.X);
    if(Mode->IsTimeTrial())
    {
        Panel(Dark,RX,R.Credits.Y,R.Credits.W,R.Credits.H);
        Panel(GhostTint,RX,R.Credits.Y,R.Credits.W,3);
        TextAt(TEXT("SESSION GHOST"),GhostTint,RX+12,350,Font,.9f);
        TextAt(Trial.ReferenceTime()>0.?TimingText(Trial.ReferenceTime()):FString(TEXT("SET A LAP")),FLinearColor::White,RX+12,374,Font,1.22f);
        TextAt(Trial.ReferenceTime()<=0.?TEXT("FIRST LAP RECORDS"):
            Trial.ImprovedOnLap()>0?TEXT("NEW BEST RECORDED"):TEXT("PREVIOUS RUN"),Muted,RX+12,410,Font,.78f);
        if(const auto* Progress=Mode->GetPlayerRaceProgress())
        {
            const float Top=float(R.Standings.Y);
            Panel(Dark,RX,Top,R.Standings.W,R.Standings.H);
            TextAt(TEXT("THIS RUN"),Muted,RX+12,Top+10,Font,.82f);
            for(int32 I=0;I<3;++I)
            {
                const bool Done=Progress->LapTimes.IsValidIndex(I);
                const bool Now=!Done&&I==Progress->LapTimes.Num();
                const float Row=Top+40+I*32;
                const auto Tint=Trial.ImprovedOnLap()==I+1?GhostTint:Now?Gold:Muted;
                TextAt(FString::Printf(TEXT("LAP %d"),I+1),Tint,RX+12,Row,Font,.87f);
                TextAt(TimingText(Done?Progress->LapTimes[I]:Now?LapTiming.Current:-1.),Tint,RX+93,Row,Font,.9f);
            }
        }
    }
    else
    {
        const auto RewardFeed=Mode->GetRewardNotice();
        const auto RaceRewards=Mode->GetRaceRewardSummary();
        Panel(Dark,RX,R.Credits.Y,R.Credits.W,Mode->IsCareerFixture()?R.Credits.H:RewardFeed.Visible()?88:66);
        TextAt(FString::Printf(TEXT("%s CR  +%lld"),Mode->IsCareerFixture()?TEXT("RACE"):TEXT("TEST"),static_cast<long long>(Mode->GetTestCredits())),Gold,RX+12,350,Font,.95f);
        if(RaceRewards.IsConsistent())
            TextAt(FString::Printf(TEXT("KO %lld  |  VALUE %d"),static_cast<long long>(RaceRewards.Destructions),RaceRewards.Pickups),
                Muted,RX+12,370,Font,.78f);
        if(Mode->IsCareerFixture())
        {
            TextAt(FString::Printf(TEXT("BALANCE  %lld"),static_cast<long long>(Mode->GetCareerBalance())),Muted,RX+12,388,Font,.78f);
            TextAt(FString::Printf(TEXT("WORLD POINTS  %lld / %d"),static_cast<long long>(Mode->GetCareerPoints()),QualificationThreshold),Muted,RX+12,404,Font,.78f);
        }
        if(RewardFeed.Visible())
        {
            FString Earned;
            if(RewardFeed.Destruction>0)Earned=FString::Printf(TEXT("KO +%lld"),static_cast<long long>(RewardFeed.Destruction));
            if(RewardFeed.Pickup>0)
            {
                if(!Earned.IsEmpty())Earned+=TEXT(" | ");
                Earned+=FString::Printf(TEXT("PICKUP +%lld"),static_cast<long long>(RewardFeed.Pickup));
            }
            const float NoticeY=Mode->IsCareerFixture()?420.f:396.f;
            TextAt(Earned,FLinearColor(.35f,.95f,.6f),RX+12,NoticeY,Font,.73f);
        }
        TArray<FRaceStandingRow> StandingRows;
        const auto StandingIds=Mode->GetPresentationRacerIds();
        if(BuildHUDStandings(Race,StandingIds,3,StandingRows))
        {
            const float StandingY=float(R.Standings.Y);
            Panel(Dark,R.Standings.X,R.Standings.Y,R.Standings.W,R.Standings.H);
            Panel(Gold,R.Standings.X,R.Standings.Y,R.Standings.W,3);
            TextAt(TEXT("STANDINGS"),Muted,RX+12,StandingY+9,Font,.80f);
            TextAt(TEXT("GAP s"),Muted,RX+139,StandingY+9,Font,.72f);
            TextAt(TEXT("LAP"),Muted,RX+198,StandingY+9,Font,.72f);
            for(const auto& Entry:StandingRows)
            {
                const float RowY=StandingY+34+(Entry.Rank-1)*26;
                const auto* Entrant=Entry.Slot==0?Pawn:Mode->GetRivalAt(Entry.Slot-1);
                const FLinearColor RowColor=Entry.Slot==0?Gold:FLinearColor::White;
                if(Entry.Slot==0)Panel(FLinearColor(.20f,.15f,.07f,.95f),RX+5,RowY-3,238,24);
                TextAt(FString::Printf(TEXT("%d"),Entry.Rank),RowColor,RX+12,RowY,Font,.9f);
                TextAt(IsValid(Entrant)?HUDDriverShortName(Entrant->GetDriverId()):TEXT("--"),RowColor,RX+35,RowY,Font,.80f);
                const FString Interval=Entry.Slot==0?FString(TEXT("YOU")):PlayerIntervalLabel(Race,StandingIds[Entry.Slot]);
                TextAt(Interval,RowColor,RX+139,RowY,Font,.72f);
                TextAt(Entry.Finished?FString(TEXT("FIN")):FString::Printf(TEXT("%d/3"),Entry.Lap),Muted,RX+198,RowY,Font,.76f);
            }
        }
    }
    TextAt(Pawn->IsHeadingCamera()?TEXT("CAM: HEADING UP | C / RS"):TEXT("CAM: NORTH UP | C / RS"),Muted,12,float(Layout.Height-17),Font,.72f);
    FString Status;
    const auto Signal=ReadRaceHUDSignal(Race,Mode->GetPlayerRaceProgress(),3);
    const bool DirectionEligible=NavigationRunning&&NavigationEligible;
    const auto Direction=Navigation.Direction;
    const auto& RecoveryHint=Navigation.Recovery;
    const bool ReturnToGate=Navigation.Recovering;
    // Deliberate backtracking to re-enter an expected sector must not
    // compete with the wrong-way banner.
    const bool WrongWay=WrongWayCue.Sample(Mode->GetPresentationRaceId(),Race.GetElapsed(),
        DirectionEligible&&!ReturnToGate,Direction);
    switch(Race.GetPhase())
    {
        case ERacePhase::Idle:Status=TEXT("PREPARING RACE");break;
        case ERacePhase::Countdown:Status=FString::FromInt(FMath::CeilToInt32(Race.GetCountdown()));break;
        case ERacePhase::Running:
            if(!Pawn->IsDriveEligible())Status=TEXT("RESPAWNING");
            else if(Signal==ERaceHUDSignal::Go)Status=TEXT("GO!");
            else if(ReturnToGate)Status=FString::Printf(TEXT("RETURN TO CHECKPOINT %d"),RecoveryHint.Gate+1);
            else if(WrongWay)Status=TEXT("WRONG WAY - TURN AROUND");
            else if(Signal==ERaceHUDSignal::FinalLap)Status=TEXT("FINAL LAP");
            break;
        case ERacePhase::Finished:Status=TEXT("RACE COMPLETE | R / MENU");break;
        case ERacePhase::Aborted:Status=TEXT("RACE ABORTED | R / MENU: RESTART");break;
    }
    EPickupKind CollectedKind=EPickupKind::Value;
    const bool PickupFeedback=Status.IsEmpty()&&Mode->GetPlayerPickupNotice(CollectedKind)&&!Mode->IsCareerSaveBlocked();
    if(PickupFeedback)Status=PickupNoticeText(CollectedKind);
    if(Mode->IsCareerSaveBlocked())Status=TEXT("CAREER SAVE BLOCKED - RETRY REQUIRED");
    if(!Status.IsEmpty())
    {
        const float BannerX=float(R.Banner.X);
        Panel(Dark,R.Banner.X,R.Banner.Y,R.Banner.W,R.Banner.H);
        const bool StartSignal=Signal==ERaceHUDSignal::Countdown||Signal==ERaceHUDSignal::Go;
        if(StartSignal&&!Mode->IsCareerSaveBlocked()&&(Signal==ERaceHUDSignal::Countdown||Pawn->IsDriveEligible()))
        {
            const auto Lights=ReadStartLights(Race);
            const FLinearColor SignalColor=Lights.Green?FLinearColor(.25f,.9f,.4f):FLinearColor(1.f,.22f,.18f);
            Panel(FLinearColor(.10f,.13f,.17f,1),BannerX+12,18,142,40);
            for(int32 I=0;I<3;++I)
            {
                const bool Lit=I<Lights.Lit;
                const float Bright=Lit?float((Lights.Green||I==Lights.Lit-1)?Lights.Accent:.8):0.f;
                const FLinearColor Color=Lit?FLinearColor(SignalColor.R*Bright,SignalColor.G*Bright,SignalColor.B*Bright,1):TrackColor;
                const float X=BannerX+24+I*42;
                for(int32 J=0;J<12;++J)
                {
                    const double T=2*(J+.5)/12.-1.;
                    const float W=32*float(FMath::Sqrt(FMath::Max(0.,1-T*T)));
                    Panel(Color,X+(32-W)*.5f,22+J*32.f/12,W,32.f/12+.2f);
                }
            }
            TextAt(Lights.Green?TEXT("GO!"):TEXT("GET READY"),Lights.Green?SignalColor:Muted,BannerX+172,18,Font,.94f);
            TextAt(Lights.Green?TEXT("RACE LIVE"):FString::FromInt(Lights.Number),Lights.Green?SignalColor:Gold,BannerX+340,18,Font,1.45f);
            Panel(TrackColor,BannerX+172,53,310,4);
            if(Lights.Progress>0)Panel(SignalColor,BannerX+172,53,float(310*Lights.Progress),4);
        }
        else if(ReturnToGate&&!Mode->IsCareerSaveBlocked())
        {
            const FLinearColor Warning(1.f,.48f,.12f);
            Panel(Warning,BannerX+5,18,5,45);
            TextAt(Status,Warning,BannerX+20,20,Font,1.3f);
            TextAt(TEXT("APPROACH FROM THE CORRECT SIDE"),Muted,BannerX+20,43,Font,.70f);
        }
        else if(WrongWay&&!Mode->IsCareerSaveBlocked())
        {
            const FLinearColor Warning(1.f,.26f,.15f);
            Panel(Warning,BannerX+5,18,5,45);
            TextAt(Status,Warning,BannerX+20,20,Font,1.3f);
            TextAt(TEXT("FOLLOW THE ACTIVE CHECKPOINT"),Muted,BannerX+20,43,Font,.70f);
        }
        else if(PickupFeedback)
        {
            const FVector PickupTint=PickupVisualColor(CollectedKind);
            TextAt(Status,FLinearColor(float(PickupTint.X),float(PickupTint.Y),float(PickupTint.Z)),BannerX+15,24,Font,1.15f);
        }
        else TextAt(Status,Gold,BannerX+15,24,Font,Signal==ERaceHUDSignal::FinalLap?1.5f:1.f);
    }
}
