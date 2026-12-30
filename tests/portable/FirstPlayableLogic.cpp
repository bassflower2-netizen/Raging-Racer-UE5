#include "RaceRewardNotice.h"
// Compile the actual production headers, not a second implementation.
#include "DemoMenuState.h"
#include "CareerRaceSetup.h"
#include "CareerOverview.h"
#include "CareerTrackRecords.h"
#include "CareerCombatRecords.h"
#include "CareerAdvanceNotice.h"
#include "CareerGarageMenu.h"
#include "VehicleActionState.h"
#include "PrototypeChassisVisual.h"
#include "MenuChassisPreview.h"
#include "MenuCircuitPreview.h"
#include "MenuLoadoutDetails.h"
#include "MenuCatalogStrip.h"
#include "MenuVehiclePerformance.h"
#include "PrototypeDriveVisual.h"
#include "PrototypeActionVisual.h"
#include "PrototypeCombatVisual.h"
#include "PrototypeHazardVisual.h"
#include "PrototypeGroundVisual.h"
#include "PrototypeVehicleAudio.h"
#include "PrototypeWorldAudio.h"
#include "PrototypeSpatialAudio.h"
#include "LocalMusicPlaylist.h"
#include "PrototypeWorldScenery.h"
#include "PrototypeSceneryMotion.h"
#include "PrototypeTrackGuidance.h"
#include "PrototypeTrackFinish.h"
#include "PrototypeWorldLighting.h"
#include "PrototypeWeather.h"
#include "CombatHUDReadout.h"
#include "VehicleImpairments.h"
#include "RearHazardRules.h"
#include "DriverSelection.h"
#include "RaceHUDPresentation.h"
#include "RaceAnnouncementState.h"
#include "PrototypeDrivingAudio.h"
#include "RaceCheckpointState.h"
#include "RaceDirectorState.h"
#include "RaceLedger.h"
#include "VehicleLifeState.h"
#include "VehicleDamageRules.h"
#include "ArcadeDriveState.h"
#include "PrototypeCameraState.h"
#include "LocalDriveInput.h"
#include "DefinedWorldCatalog.h"
#include "LocalSurfaceComposition.h"
#include "AeolusWindRules.h"
#include "VolcanicHeatRules.h"
#include "CorrosiaRules.h"
#include "GaleCombatRules.h"
#include "ZeroGCombatRules.h"
#include "HydroCombatRules.h"
#include "NeonCombatRules.h"
#include "SporeCombatRules.h"
#include "DefinedStartGrid.h"
#include "GreyboxRivalBrain.h"
#include "RivalCombatPolicy.h"
#include "RivalRoster.h"
#include "DefinedRouteRecovery.h"
#include "DefinedTrackTactics.h"
#include "RaceMotionBatch.h"
#include "PickupContact.h"
#include "PrototypePickupVisual.h"
#include "PrototypeCombatGeometry.h"
#include "PlayerHazardWarning.h"
#include "IncomingProjectile.h"
#include "MagmaCombatRules.h"
#include "MireCombatRules.h"
#include "AcidCombatRules.h"
#include "TitanCombatRules.h"
#include "CanyonCombatRules.h"
#include <iostream>
#include <charconv>
#include <string_view>
#include <set>
#include <limits>
using namespace RagingRacer;
int Checks=0;
#define CHECK(Expr) do { ++Checks; if(!(Expr)) { std::cerr << __FILE__ << ':' << __LINE__ << ": " << #Expr << '\n'; std::exit(1); } } while(false)

void CheckPrototypeWeather()
{
    for(int32 I=0;I<12;++I)
    {
        FWeatherProfile P;CHECK(ResolvePrototypeWeather(FString::Printf(TEXT("P%02d"),I+1),P));
        CHECK(P.Count>=0&&P.Count<=WeatherLimit);
        CHECK((P.Count==0)==(I==10));
        CHECK(P.Size.X>0&&P.Size.Y>0&&P.Size.Z>0);
        for(int32 J=0;J<P.Count;++J)
            for(double Time:{0.,.05,10.,1234.,100000.})
            {
                const FVector Focus{-12345,67890,120};
                FVector A,B;
                CHECK(SampleWeatherParticle(P,J,Time,Focus,A));
                CHECK(SampleWeatherParticle(P,J,Time,Focus,B));
                CHECK(FMath::Abs(A.X-Focus.X)<=WeatherSpan*.5&&FMath::Abs(A.Y-Focus.Y)<=WeatherSpan*.5);
                CHECK(A.Z>=160&&A.Z<160+WeatherHeight);
                CHECK(A.X==B.X&&A.Y==B.Y&&A.Z==B.Z);
                FWeatherParticlePose Pose,Again;
                CHECK(SampleWeatherPose(P,J,Time,Focus,Pose)&&SampleWeatherPose(P,J,Time,Focus,Again));
                CHECK((Pose.Position-A).SizeSquared()==0&&(Pose.Size-Again.Size).SizeSquared()==0);
                CHECK(!Pose.Direction.ContainsNaN()&&!Pose.Size.ContainsNaN());
                CHECK(Pose.Size.X>0&&Pose.Size.Y>0&&Pose.Size.Z>0&&Pose.Size.X<=55&&Pose.Size.Y<=15&&Pose.Size.Z<=25);
                if(P.Kind==EWeatherKind::Rain)CHECK(Pose.Direction.Z<0&&Pose.Size.X>Pose.Size.Y*10);
                if(P.Kind==EWeatherKind::Embers)CHECK(Pose.Direction.Z>0);
            }
        FWeatherParticlePose Invalid;
        CHECK(!SampleWeatherPose(P,P.Count,0,FVector::ZeroVector,Invalid));
        FVector A{1,2,3};
        CHECK(!SampleWeatherParticle(P,P.Count,0,FVector::ZeroVector,A));
        CHECK(!SampleWeatherParticle(P,0,-1,FVector::ZeroVector,A));
        CHECK(A.X==1&&A.Y==2&&A.Z==3);
        CHECK(!ResolvePrototypeWeather(TEXT("P13"),P));
    }
}
void CheckWorldLighting()
{
    FRaceDirectorState SignalRace;
    const auto Player=FGuid::NewGuid();
    CHECK(ReadStartZoneLight(SignalRace).State==EStartZoneLight::Off);
    CHECK(SignalRace.Begin({Player},Player,2,1,3.));
    CHECK(ReadStartZoneLight(SignalRace).State==EStartZoneLight::Red);
    SignalRace.Advance(3.);
    CHECK(ReadStartZoneLight(SignalRace).State==EStartZoneLight::Green);
    SignalRace.Advance(1.25);
    CHECK(ReadStartZoneLight(SignalRace).State==EStartZoneLight::Neutral);
    CHECK(SignalRace.Cross(Player,0,true,true));SignalRace.Advance(1.);
    CHECK(SignalRace.Cross(Player,1,true,true));SignalRace.Advance(1.);
    CHECK(SignalRace.Cross(Player,0,true,true));
    CHECK(ReadStartZoneLight(SignalRace).State==EStartZoneLight::Finish);
    CHECK(SignalRace.Begin({Player},Player,2,1,3.));SignalRace.Abort();
    CHECK(ReadStartZoneLight(SignalRace).State==EStartZoneLight::Off);
    for(int32 I=0;I<12;++I)
    {
        const auto W=FString::Printf(TEXT("P%02d"),I+1);
        FWorldLightProfile L;CHECK(ResolveWorldLighting(W,L));
        FWorldLightAccent A;CHECK(ResolveWorldLightAccent(W,A));
        CHECK(A.Mix>=0&&A.Mix<=.40&&A.Amplitude>=0&&A.Amplitude<=.08&&A.Period>=12);
        CHECK((A.Amplitude==0)==(I==10));
        for(int32 J=0;J<WorldFillCount;++J)
        {
            const auto Tint=WorldFillTint(L,A,J);
            CHECK(!Tint.ContainsNaN()&&Tint.X>=0&&Tint.X<=1&&Tint.Y>=0&&Tint.Y<=1&&Tint.Z>=0&&Tint.Z<=1);
            if(J%2==0||I==10)CHECK((Tint-L.Fill).SizeSquared()==0);
            for(double T:{0.,1.,5.,12.,30.,120.,10000.})
            {
                const double Intensity=WorldFillIntensity(L,A,J,T);
                CHECK(Intensity>=L.FillIntensity*.92-.00001&&Intensity<=L.FillIntensity*1.08+.00001);
                CHECK(FMath::IsNearlyEqual(Intensity,WorldFillIntensity(L,A,J,T+A.Period),.00001));
                if(I==10)CHECK(Intensity==L.FillIntensity);
            }
        }
        CHECK(WorldFillIntensity(L,A,0,-1)==L.FillIntensity);
        CHECK(!ResolveWorldLightAccent(TEXT("P13"),A));
        CHECK(L.SunIntensity>=3.4&&L.SunIntensity<=4.8);
        CHECK(L.Pitch<=-40&&L.Pitch>=-75);
        CHECK(L.FillIntensity>=3900&&L.FillIntensity<=4900);
        CHECK(L.FogDensity>=0&&L.FogDensity<=.012);
        CHECK(L.FogOpacity>=0&&L.FogOpacity<=.12);
        CHECK((L.FogDensity==0)==(I==10));
        for(const auto& C:{L.Sun,L.Fill,L.Fog})
            CHECK(!C.ContainsNaN()&&C.X>=0&&C.X<=1&&C.Y>=0&&C.Y<=1&&C.Z>=0&&C.Z<=1);
        FTrackDefinition D;CHECK(ResolveDefinedWorld(W,D));
        FTrackRoadPlan Road;CHECK(BuildTrackRoadPlan(D,Road));
        TArray<FWorldFillPlacement> P;
        CHECK(BuildWorldFillPlan(D,P)&&P.Num()==WorldFillCount);
        TArray<FWorldFillPlacement> StartLights;
        CHECK(BuildStartZoneLightPlan(D,StartLights)&&StartLights.Num()==2);
        for(const auto& Light:StartLights)
        {
            CHECK(IsInsideRoad(Road,Light.Center,0));
            CHECK(Light.Radius>=850.&&Light.Radius<=2400.);
            CHECK(!Light.Center.ContainsNaN());
        }
        CHECK(FVector::Dist2D(StartLights[0].Center,StartLights[1].Center)>0.);
        CHECK(!BuildStartZoneLightPlan(FTrackDefinition{},StartLights)&&StartLights.Num()==2);
        for(const auto& Fill:P)
        {
            CHECK(IsInsideRoad(Road,Fill.Center,0));
            CHECK(Fill.Radius>=4000&&Fill.Radius<=12000);
            CHECK(!Fill.Center.ContainsNaN());
        }
        const auto Previous=L.SunIntensity;
        CHECK(!ResolveWorldLighting(TEXT("P13"),L)&&L.SunIntensity==Previous);
    }
}
void CheckTrackFinish()
{
    for(int32 I=1;I<=12;++I)
    {
        const auto World=FString::Printf(TEXT("P%02d"),I);
        FTrackFinishProfile Finish;
        CHECK(ResolveTrackFinish(World,Finish));
        CHECK(Finish.Roughness>=0&&Finish.Roughness<=1&&Finish.Metallic>=0&&Finish.Metallic<=1);
        for(const auto& Tint:{Finish.EdgeTint,Finish.CenterTint,Finish.SurfaceAccent})
            CHECK(!Tint.ContainsNaN()&&Tint.X>=0&&Tint.X<=1&&Tint.Y>=0&&Tint.Y<=1&&Tint.Z>=0&&Tint.Z<=1);
        FTrackDefinition D;CHECK(ResolveDefinedWorld(World,D));
        FTrackRoadPlan Road;CHECK(BuildTrackRoadPlan(D,Road));
        const auto Zones=DefinedWorldZones(World);
        TArray<FSurfaceAccent> Accents,Again;
        CHECK(BuildSurfaceAccents(D,Road,Zones,Finish,Accents));
        CHECK(BuildSurfaceAccents(D,Road,Zones,Finish,Again));
        CHECK(Accents.Num()>0&&Accents.Num()<=SurfaceAccentLimit&&Accents.Num()==Again.Num());
        for(int32 K=0;K<Accents.Num();++K)
        {
            const auto& A=Accents[K];
            CHECK(!A.Center.ContainsNaN()&&A.Size.Z==1.);
            CHECK((A.Center-Again[K].Center).SizeSquared()==0);
            const auto R=FVector::CrossProduct(FVector::UpVector,A.Forward);
            for(double X:{-1.,1.})for(double Y:{-1.,1.})
                CHECK(IsInsideRoad(Road,A.Center+A.Forward*(X*A.Size.X*.5)+R*(Y*A.Size.Y*.5),70.));
        }
    }
    FTrackFinishProfile Sand,City;
    CHECK(ResolveTrackFinish(TEXT("P01"),Sand)&&ResolveTrackFinish(TEXT("P12"),City));
    CHECK(Sand.Roughness>City.Roughness&&!ResolveTrackFinish(TEXT("P13"),City));
    TArray<FSurfaceAccent> Marks;
    CHECK(!BuildSurfaceAccents(FTrackDefinition{},FTrackRoadPlan{}, {},Sand,Marks));
}
void CheckTrackGuidance()
{
    FRaceDirectorState GuideRace;
    const auto Player=FGuid::NewGuid(),Rival=FGuid::NewGuid();
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==INDEX_NONE);
    CHECK(GuideRace.Begin({Player,Rival},Player,3,1,3.));
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==0);
    CHECK(ReadHighlightedGate(GuideRace,Player,2)==INDEX_NONE);
    CHECK(ReadHighlightedGate(GuideRace,FGuid::NewGuid(),3)==INDEX_NONE);
    GuideRace.Advance(3.);
    CHECK(GuideRace.Cross(Rival,0,true,true));
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==0);
    CHECK(!GuideRace.Cross(Player,1,true,true));
    CHECK(!GuideRace.Cross(Player,0,false,true));
    CHECK(!GuideRace.Cross(Player,0,true,false));
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==0);
    CHECK(GuideRace.Cross(Player,0,true,true));
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==1);
    CHECK(!GuideRace.Cross(Player,2,true,true));
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==1);
    CHECK(GuideRace.Cross(Player,1,true,true));
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==2);
    CHECK(GuideRace.Cross(Player,2,true,true));
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==0);
    CHECK(GuideRace.Cross(Player,0,true,true));
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==INDEX_NONE);
    CHECK(GuideRace.Begin({Player},Player,3,1,3.));
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==0);
    GuideRace.Abort();
    CHECK(ReadHighlightedGate(GuideRace,Player,3)==INDEX_NONE);
    // Deterministic clockwise and counterclockwise square circuits.
    for(double Sign:{-1.,1.})
    {
        FTrackDefinition CornerTrack;
        CHECK(CornerTrack.Initialize({FVector(0,0,0),FVector(8000,0,0),FVector(8000,Sign*8000,0),FVector(0,Sign*8000,0)},
            {600.,600.,600.,600.},{2000.,10000.,18000.,26000.}));
        FTrackRoadPlan CornerRoad;CHECK(BuildTrackRoadPlan(CornerTrack,CornerRoad));
        const auto Expected=Sign>0?ECornerCueKind::SharpRight:ECornerCueKind::SharpLeft;
        const FVector P(6000,0,0);
        auto C=ReadTrackCornerCue(CornerTrack,CornerRoad,P,FVector(1500,0,0));
        CHECK(C.Kind==Expected&&FMath::IsNearlyEqual(C.DistanceCm,2000.,.001));
        CHECK(ReadTrackCornerCue(CornerTrack,CornerRoad,P,FVector(300,0,0)).Kind==ECornerCueKind::None);
        CHECK(ReadTrackCornerCue(CornerTrack,CornerRoad,P,FVector(-1500,0,0)).Kind==ECornerCueKind::None);
        CHECK(ReadTrackCornerCue(CornerTrack,CornerRoad,P,FVector::ZeroVector).Kind==ECornerCueKind::None);
        CHECK(ReadTrackCornerCue(CornerTrack,CornerRoad,FVector(4000,Sign*4000,0),FVector(1500,0,0)).Kind==ECornerCueKind::None);
        C=ReadTrackCornerCue(CornerTrack,CornerRoad,FVector(0,Sign*2000,0),FVector(0,-Sign*1500,0));
        CHECK(C.Kind==Expected&&FMath::IsNearlyEqual(C.DistanceCm,2000.,.001));
    }
    FWrongWayCue Wrong;
    const auto Reverse=ETrackTravelDirection::Reverse,Forward=ETrackTravelDirection::Forward;
    CHECK(!Wrong.Sample(Player,0.,true,Reverse));
    for(double T:{.25,.5,.75,1.})CHECK(!Wrong.Sample(Player,T,true,Reverse));
    CHECK(Wrong.Sample(Player,1.25,true,Reverse));
    CHECK(Wrong.Sample(Player,1.25,true,Reverse));
    CHECK(!Wrong.Sample(Player,1.5,true,Forward));
    CHECK(!Wrong.Sample(Player,1.75,true,Reverse));
    CHECK(!Wrong.Sample(Player,2.,false,Reverse));
    CHECK(!Wrong.Sample(Player,2.25,true,Reverse));
    CHECK(!Wrong.Sample(Rival,2.5,true,Reverse));
    CHECK(!Wrong.Sample(Rival,5.,true,Reverse));
    for(int32 I=1;I<=12;++I)
    {
        FTrackDefinition D;
        CHECK(ResolveDefinedWorld(FString::Printf(TEXT("P%02d"),I),D));
        FTrackRoadPlan Road;CHECK(BuildTrackRoadPlan(D,Road));
        TArray<FTrackGuideMark> Marks,Again;
        CHECK(BuildPrototypeTrackGuidance(D,Road,Marks));
        CHECK(BuildPrototypeTrackGuidance(D,Road,Again));
        CHECK(Marks.Num()==Again.Num()&&Marks.Num()<=TrackGuideLimit);
        int32 Edges=0,Corners=0,Grid=0;
        for(int32 K=0;K<Marks.Num();++K)
        {
            const auto& M=Marks[K];
            CHECK(!M.Center.ContainsNaN()&&!M.Forward.ContainsNaN()&&!M.Size.ContainsNaN());
            CHECK(M.Size.X>0&&M.Size.Y>0&&M.Size.Z>0);
            CHECK(FMath::IsNearlyEqual(M.Forward.Size2D(),1.,.000001));
            CHECK(M.Kind==Again[K].Kind&&(M.Center-Again[K].Center).SizeSquared()==0);
            if(M.Kind==ETrackGuideKind::Grid)
            {
                ++Grid;
                const auto R=FVector::CrossProduct(FVector::UpVector,M.Forward);
                for(double A:{-1.,1.})for(double B:{-1.,1.})
                    CHECK(IsInsideRoad(Road,M.Center+M.Forward*(A*M.Size.X*.5)+R*(B*M.Size.Y*.5),50.));
            }
            else
            {
                Edges+=M.Kind==ETrackGuideKind::Edge;
                Corners+=M.Kind==ETrackGuideKind::Corner;
                CHECK(M.Size.Y<=100&&M.Size.Z==10);
            }
        }
        CHECK(Edges==2*D.GetNodes().Num());
        CHECK(Corners==4*D.GetNodes().Num());
        CHECK(Grid>0&&Grid<=8);
        // Sample an actual segment midpoint rather than a sharp vertex.
        const auto Nodes=D.GetNodes();
        const FVector Mid=(Nodes[0]+Nodes[1])*.5;
        const FVector Along=(Nodes[1]-Nodes[0]).GetSafeNormal2D();
        CHECK(ReadTrackTravelDirection(D,Road,Mid,Along*1000.)==ETrackTravelDirection::Forward);
        CHECK(ReadTrackTravelDirection(D,Road,Mid,Along*(-1000.))==ETrackTravelDirection::Reverse);
        CHECK(ReadTrackTravelDirection(D,Road,Mid,FVector::ZeroVector)==ETrackTravelDirection::Unknown);
        const auto Corner=ReadTrackCornerCue(D,Road,Mid,Along*3500.);
        if(Corner.Kind!=ECornerCueKind::None)CHECK(Corner.DistanceCm>=100.&&Corner.DistanceCm<=6500.);
        CHECK(ReadTrackTravelDirection(D,Road,Mid+FVector(10000000,0,0),Along*(-1000.))==ETrackTravelDirection::Unknown);
        const auto& Distances=D.GetGateDistances();
        FRaceCheckpointState Progress;
        CHECK(Progress.Initialize(D.GetGateCount(),1));
        double Route=-1,W=0;
        FVector Position,Tangent;
        CHECK(D.Sample(Distances[0]*.5,Position,Tangent,W));
        CHECK(ReadCheckpointRouteDistance(D,Road,Progress,Position,Route));
        CHECK(FMath::IsNearlyEqual(Route,Distances[0]*.5,.001));
        TArray<FVector> RouteLine;
        const auto CheckRouteLine=[&](double Expected)
        {
            CHECK(BuildCheckpointRouteLine(D,Road,Progress,Position,RouteLine));
            CHECK(RouteLine.Num()>=2&&RouteLine.Num()<=D.GetNodes().Num()+2);
            double Sum=0;
            for(int32 J=1;J<RouteLine.Num();++J)
                Sum+=FVector::Dist2D(RouteLine[J-1],RouteLine[J]);
            CHECK(FMath::IsNearlyEqual(Sum,Expected,.01));
            CHECK(FVector::Dist2D(RouteLine[0],Position)<.01);
            CHECK(FVector::Dist2D(RouteLine.Last(),D.Gates()[Progress.GetNextGate()].Center)<.01);
        };
        CheckRouteLine(Route);
        FRacerProgress NavPlayer;
        CHECK(NavPlayer.Checkpoints.Initialize(D.GetGateCount(),1));
        auto Nav=ReadTrackNavigationFrame(D,Road,&NavPlayer,Position,Tangent*1500.,true,true);
        CHECK(Nav.HasDistance&&!Nav.Recovering&&Nav.RouteLine.Num()==RouteLine.Num());
        CHECK(FMath::IsNearlyEqual(Nav.DistanceCm,Route,.001));
        auto CountdownNav=ReadTrackNavigationFrame(D,Road,&NavPlayer,Position,Tangent*1500.,true,false);
        CHECK(CountdownNav.HasDistance&&CountdownNav.RouteLine.IsEmpty()&&!CountdownNav.Recovering);
        CHECK(!ReadTrackNavigationFrame(D,Road,&NavPlayer,Position,Tangent*1500.,false,true).HasDistance);
        CHECK(!ReadTrackNavigationFrame(D,Road,nullptr,Position,Tangent*1500.,true,true).HasDistance);
        FCheckpointRecoveryHint Hint;
        CHECK(!ReadCheckpointRecovery(D,Road,Progress,Position,Hint));
        // A point well beyond the still-required start gate.
        const double Beyond=Distances[0]+(Distances[1]-Distances[0])*.5;
        CHECK(D.Sample(Beyond,Position,Tangent,W));
        CHECK(ReadCheckpointRecovery(D,Road,Progress,Position,Hint));
        Nav=ReadTrackNavigationFrame(D,Road,&NavPlayer,Position,Tangent*1500.,true,true);
        CHECK(Nav.Recovering&&!Nav.HasDistance&&Nav.RouteLine.IsEmpty());
        CHECK(Nav.Corner.Kind==ECornerCueKind::None&&Nav.Direction==ETrackTravelDirection::Unknown);
        CHECK(!BuildCheckpointRouteLine(D,Road,Progress,Position,RouteLine));
        CHECK(Hint.Gate==0&&IsInsideRoad(Road,Hint.Approach,50.));
        const auto StartGate=D.Gates()[0];
        CHECK(FVector::DotProduct(Hint.Approach-StartGate.Center,StartGate.Forward)<-25.);
        CHECK(!ReadCheckpointRecovery(D,Road,Progress,Position+FVector(10000000,0,0),Hint));
        CHECK(Progress.Cross(0,true,true));
        CHECK(!ReadCheckpointRecovery(D,Road,Progress,Position,Hint));
        for(int32 Gate=1;Gate<D.GetGateCount();++Gate)
        {
            const double MidS=(Distances[Gate-1]+Distances[Gate])*.5;
            CHECK(D.Sample(MidS,Position,Tangent,W));
            CHECK(ReadCheckpointRouteDistance(D,Road,Progress,Position,Route));
            CHECK(FMath::IsNearlyEqual(Route,Distances[Gate]-MidS,.001));
            CheckRouteLine(Route);
            CHECK(Progress.Cross(Gate,true,true));
        }
        const double End=D.GetLength()+Distances[0];
        // Last accepted gate: tolerate a small backward projection at its
        // plane rather than mistakenly wrapping nearly a full lap.
        CHECK(D.Sample(Distances.Last()-50.,Position,Tangent,W));
        CHECK(!ReadCheckpointRecovery(D,Road,Progress,Position,Hint));
        CHECK(!ReadCheckpointRouteDistance(D,Road,Progress,Position,Route));
        CHECK(D.Sample(Distances.Last()-.5,Position,Tangent,W));
        CHECK(ReadCheckpointRouteDistance(D,Road,Progress,Position,Route));
        CHECK(FMath::IsNearlyEqual(Route,End-Distances.Last(),.01));
        CHECK(D.Sample(Distances.Last()-200.,Position,Tangent,W));
        CHECK(ReadCheckpointRecovery(D,Road,Progress,Position,Hint));
        CHECK(D.Sample(Distances[0]+50.,Position,Tangent,W));
        CHECK(!ReadCheckpointRecovery(D,Road,Progress,Position,Hint));
        CHECK(D.Sample(Distances[0]+200.,Position,Tangent,W));
        CHECK(ReadCheckpointRecovery(D,Road,Progress,Position,Hint));
        FRaceCheckpointState Initial;
        CHECK(Initial.Initialize(D.GetGateCount(),1));
        FTrackNavigationProjection NearSeam{D.GetLength()-50.,FVector::ZeroVector,true};
        double S0=0,E0=0,Projected=0;
        CHECK(ResolveNavigationSector(D,Initial,NearSeam,S0,E0,Projected));
        CHECK(FMath::IsNearlyEqual(Projected,-50.,.001));
        CHECK(!ReadCheckpointRecovery(D,Road,Initial,NearSeam,Hint));
        NearSeam.S=std::numeric_limits<double>::quiet_NaN();
        CHECK(!ResolveNavigationSector(D,Initial,NearSeam,S0,E0,Projected));
        const double MidS=(Distances.Last()+End)*.5;
        CHECK(D.Sample(MidS,Position,Tangent,W));
        CHECK(ReadCheckpointRouteDistance(D,Road,Progress,Position,Route));
        CHECK(FMath::IsNearlyEqual(Route,End-MidS,.001));
        CheckRouteLine(Route);
        const double LastRoute=Route;
        CHECK(!ReadCheckpointRouteDistance(D,Road,Progress,Position+FVector(10000000,0,0),Route)&&Route==LastRoute);
        CHECK(Progress.Cross(0,true,true));
        CHECK(!ReadCheckpointRouteDistance(D,Road,Progress,Position,Route));
        CHECK(!ReadCheckpointRecovery(D,Road,Progress,Position,Hint));
        CHECK(!BuildCheckpointRouteLine(D,Road,Progress,Position,RouteLine));
        TArray<FGateAccent> Accents,Repeat;
        CHECK(BuildGateAccents(D,Road,Accents)&&BuildGateAccents(D,Road,Repeat));
        CHECK(Accents.Num()==Repeat.Num()&&Accents.Num()<=GateAccentLimit);
        const auto Gates=D.Gates();
        int32 Counts[64]={};
        for(int32 K=0;K<Accents.Num();++K)
        {
            const auto& M=Accents[K];
            CHECK(M.GateIndex>=0&&M.GateIndex<Gates.Num());
            ++Counts[M.GateIndex];
            const auto& G=Gates[M.GateIndex];
            CHECK(M.GateIndex==Repeat[K].GateIndex&&(M.Center-Repeat[K].Center).SizeSquared()==0);
            CHECK(M.Size.X==50.&&M.Size.Y>0&&M.Size.Y<=85.&&M.Size.Z==2.);
            CHECK((M.Forward-G.Forward).SizeSquared()==0.);
            const auto Side=FVector::CrossProduct(FVector::UpVector,M.Forward);
            for(double X:{-1.,1.})for(double Y:{-1.,1.})
                CHECK(IsInsideRoad(Road,M.Center+M.Forward*(X*M.Size.X*.5)+Side*(Y*M.Size.Y*.5),30.));
        }
        for(int32 K=0;K<Gates.Num();++K)CHECK(Counts[K]>=1&&Counts[K]<=4);
    }
    TArray<FGateAccent> BadAccents;
    CHECK(!BuildGateAccents(FTrackDefinition{},FTrackRoadPlan{},BadAccents));
    TArray<FTrackGuideMark> Marks;
    CHECK(!BuildPrototypeTrackGuidance(FTrackDefinition{},FTrackRoadPlan{},Marks));
}
void CheckPickupVisuals()
{
    for(auto Kind:{EPickupKind::Value,EPickupKind::Repair,EPickupKind::Recharge})
        for(double T:{0.,.05,1.,2.,6.,1000.})
        {
            FPickupVisualPose A,B;
            CHECK(SamplePickupVisual(Kind,T,A)&&SamplePickupVisual(Kind,T,B));
            CHECK((A.MarkerPosition-B.MarkerPosition).SizeSquared()==0);
            CHECK(A.MarkerPosition.Z>=2.-.00001&&A.MarkerPosition.Z<=18.+.00001);
            CHECK(A.MarkerScale.X>0&&A.MarkerScale.Y>0&&A.MarkerScale.Z>0);
            CHECK(A.AccentScale.X>0&&A.AccentScale.Y>0&&A.AccentScale.Z>0);
            CHECK(A.Yaw>=0&&A.Yaw<360);
            if(Kind==EPickupKind::Repair)CHECK(A.MarkerScale.X>A.MarkerScale.Y&&A.AccentScale.Y>A.AccentScale.X);
            if(Kind==EPickupKind::Recharge)CHECK(A.MarkerPosition.Y==-29&&A.AccentPosition.Y==29);
            if(Kind==EPickupKind::Value)CHECK(A.MarkerScale.X==A.MarkerScale.Y&&A.AccentPosition.Z>A.MarkerPosition.Z);
        }
    FPickupVisualPose Bad;
    CHECK(!SamplePickupVisual(EPickupKind::Value,-1,Bad));
    CHECK(!SamplePickupVisual(static_cast<EPickupKind>(99),0,Bad));
    FPickupNotice Notice;EPickupKind K=EPickupKind::Value;
    CHECK(!Notice.Read(0,K));
    Notice.Record(EPickupKind::Repair,5);
    CHECK(Notice.Read(5,K)&&K==EPickupKind::Repair);
    CHECK(Notice.Read(6.99,K)&&!Notice.Read(7,K)&&!Notice.Read(4,K));
    Notice.Record(EPickupKind::Recharge,6);
    CHECK(Notice.Read(7,K)&&K==EPickupKind::Recharge);
    Notice.Reset();CHECK(!Notice.Read(7,K));
}
void CheckPrototypeScenery()
{
    for(int32 I=0;I<12;++I)
    {
        const auto W=FString::Printf(TEXT("P%02d"),I+1);
        FTrackDefinition D;CHECK(ResolveDefinedWorld(W,D));
        FTrackRoadPlan Road;CHECK(BuildTrackRoadPlan(D,Road));
        FWorldScenery A,B;
        CHECK(BuildPrototypeWorldScenery(W,D,Road,A));
        CHECK(BuildPrototypeWorldScenery(W,D,Road,B));
        CHECK(static_cast<int32>(A.Theme)==I);
        CHECK(A.Parts.Num()>=16&&A.Parts.Num()<=SceneryPartLimit&&A.Parts.Num()==B.Parts.Num());
        int32 Landmarks=0;
        for(int32 K=0;K<A.Parts.Num();++K)
        {
            const auto& P=A.Parts[K];
            if(P.Landmark)++Landmarks;
            CHECK(ClearsSceneryRoad(Road,P));
            CHECK(P.Tint>=0&&P.Tint<3);
            CHECK(P.Size.Z<=(P.Landmark?1300:490));
            CHECK(FVector::DistSquared2D(P.Center,B.Parts[K].Center)==0);
            CHECK(P.Center.Z==B.Parts[K].Center.Z&&P.Shape==B.Parts[K].Shape);
            CHECK(P.Landmark==B.Parts[K].Landmark);
        }
        CHECK(Landmarks>0&&Landmarks<=LandmarkPartLimit);
        TArray<FSceneryMotion> Motion,Again;
        CHECK(BuildSceneryMotionPlan(A,Motion)&&BuildSceneryMotionPlan(B,Again));
        CHECK(Motion.Num()<=SceneryMotionLimit&&Motion.Num()==Again.Num());
        const bool Animated=I==2||I==3||I==4||I==6||I==8;
        CHECK((Motion.Num()>0)==Animated);
        int32 PreviousIndex=-1;
        for(int32 J=0;J<Motion.Num();++J)
        {
            const auto& M=Motion[J];
            CHECK(M.PartIndex>PreviousIndex&&M.PartIndex<A.Parts.Num()&&M.PartIndex==Again[J].PartIndex);
            PreviousIndex=M.PartIndex;
            for(double Time:{0.,1.,3.,5.,12.,1000.})
            {
                FSceneryPart Pose,Repeat;
                CHECK(SampleSceneryMotion(M,Time,Pose)&&SampleSceneryMotion(M,Time,Repeat));
                CHECK(ClearsSceneryRoad(Road,Pose));
                CHECK(Pose.Size.X==M.Base.Size.X&&Pose.Size.Y==M.Base.Size.Y);
                CHECK(Pose.Center.X==M.Base.Center.X&&Pose.Center.Y==M.Base.Center.Y&&Pose.Yaw==M.Base.Yaw);
                CHECK(Pose.Size.Z>=M.Base.Size.Z*.84-.00001&&Pose.Size.Z<=M.Base.Size.Z*1.16+.00001);
                CHECK(FMath::IsNearlyEqual(Pose.Center.Z-Pose.Size.Z*.5,M.Base.Center.Z-M.Base.Size.Z*.5,.000001));
                CHECK((Pose.Center-Repeat.Center).SizeSquared()==0);
            }
            FSceneryPart Bad;
            CHECK(!SampleSceneryMotion(M,-1,Bad));
        }
        FVector Center,Forward;double Width;
        CHECK(D.Sample(1000,Center,Forward,Width));
        CHECK(!ClearsSceneryRoad(Road,{ESceneryShape::Box,0,Center,{50,50,50},0}));
        CHECK(!BuildPrototypeWorldScenery(TEXT("P13"),D,Road,A));
        CHECK(A.Parts.Num()==B.Parts.Num());
        std::cout << "Scenery " << *W << " parts=" << A.Parts.Num() << std::endl;
    }
}
void CheckMusicPlaylist()
{
    // Original generated silence only, not a song or licensed asset.
    const auto Build=[](int32 Rate,int32 Channels)
    {
        TArray<uint8> W;
        const auto Tag=[&](const char* S){for(int32 I=0;I<4;++I)W.Add(uint8(S[I]));};
        const auto LE=[&](int64 V,int32 N){for(int32 I=0;I<N;++I)W.Add(uint8((V>>(8*I))&255));};
        const int32 Data=Rate*Channels*2/5;
        Tag("RIFF");LE(36+Data,4);Tag("WAVE");Tag("fmt ");LE(16,4);
        LE(1,2);LE(Channels,2);LE(Rate,4);LE(Rate*Channels*2,4);LE(Channels*2,2);LE(16,2);
        Tag("data");LE(Data,4);for(int32 I=0;I<Data;++I)W.Add(0);
        return W;
    };
    for(int32 Rate:{22050,24000,44100,48000})for(int32 Channels:{1,2})
    {
        const auto W=Build(Rate,Channels);
        FMusicWaveInfo F;CHECK(ParseLocalMusicWave(W,F));
        CHECK(F.SampleRate==Rate&&F.Channels==Channels&&F.DataOffset==44);
        CHECK(F.DataBytes==Rate*Channels*2/5);
        CHECK(FMath::IsNearlyEqual(F.Duration(),.2,.000001));
        for(int32 Offset:{0,8,12,20,22,24,28,32,34,36,40})
        {
            auto Bad=W;Bad[Offset]=255;
            FMusicWaveInfo Old=F;CHECK(!ParseLocalMusicWave(Bad,Old));
            CHECK(Old.DataBytes==F.DataBytes&&Old.SampleRate==F.SampleRate);
        }
        auto Short=W;Short.pop_back();CHECK(!ParseLocalMusicWave(Short,F));
    }
    FMusicWaveInfo Info;
    CHECK(!ParseLocalMusicWave({},Info));
    for(int32 Count=1;Count<=MusicTrackLimit;++Count)
        for(int32 I=0;I<Count;++I)CHECK(NextLocalMusicIndex(I,Count)==(I+1)%Count);
    CHECK(NextLocalMusicIndex(-1,4)==INDEX_NONE);
    CHECK(NextLocalMusicIndex(4,4)==INDEX_NONE);
    CHECK(NextLocalMusicIndex(0,0)==INDEX_NONE);
    CHECK(NextLocalMusicIndex(0,MusicTrackLimit+1)==INDEX_NONE);
}
void CheckSpatialAudio()
{
    CHECK(RivalAudioGain(0,true)==1);
    CHECK(RivalAudioGain(300,true)==1);
    CHECK(RivalAudioGain(1900,true)==.25);
    CHECK(RivalAudioGain(RivalAudioRange,true)==0);
    CHECK(RivalAudioGain(0,false)==0);
    CHECK(RivalAudioGain(-1,true)==0);
    CHECK(RivalAudioGain(std::numeric_limits<double>::quiet_NaN(),true)==0);
    double Last=1;
    for(int32 I=0;I<=4000;++I)
    {
        const double Gain=RivalAudioGain(I,true);
        CHECK(Gain>=0&&Gain<=Last);
        Last=Gain;
    }
    CHECK(RaceOneShotLimit==4);
}
void CheckWorldAudio()
{
    std::set<int32> Seeds;
    for(int32 I=1;I<=12;++I)
    {
        const auto W=FString::Printf(TEXT("P%02d"),I);
        FWorldAudioProfile P;CHECK(ResolveWorldAudio(W,P));
        CHECK(Seeds.insert(P.Seed).second);
        CHECK(P.Filter>0&&P.Filter<=1&&P.NoiseMix>=0&&P.NoiseMix<=1);
        CHECK(P.Gain>=0&&P.Gain<=1);
        TArray<int16> A,B;
        CHECK(MakeWorldAmbientSound(W,A));CHECK(MakeWorldAmbientSound(W,B));
        CHECK(A==B);
        if(I==11){CHECK(P.Gain==0&&A.IsEmpty());continue;}
        CHECK(A.Num()==WorldAudioSamples&&A[0]==0&&A.Last()==0);
        int32 Peak=0;double Energy=0;
        for(const auto X:A){Peak=FMath::Max(Peak,int32(FMath::Abs(X)));Energy+=double(X)*X;}
        CHECK(Peak>100&&Peak<=7865);
        CHECK(Energy/A.Num()>100);
    }
    TArray<int16> A;A.Add(42);
    CHECK(!MakeWorldAmbientSound(TEXT("P13"),A));CHECK(A.Num()==1&&A[0]==42);
    CHECK(MakeWorldAmbientSound(TEXT("P11"),A)&&A.IsEmpty());
}
void CheckVehicleAudio()
{
    std::set<double> Frequencies;
    for(const auto& V:VehicleLoadouts)
    {
        FVehicleAudioProfile E;CHECK(ResolveVehicleAudio(V.VehicleId,E));
        CHECK(Frequencies.insert(E.BaseHz).second);
        TArray<int16> A,B;
        CHECK(MakeVehicleEngineSound(V.VehicleId,A));
        CHECK(MakeVehicleEngineSound(V.VehicleId,B));
        CHECK(A.Num()==RaceAudioSampleRate/2&&A==B&&A[0]==0);
        int32 Peak=0;
        for(auto X:A)Peak=FMath::Max(Peak,int32(FMath::Abs(X)));
        CHECK(Peak>1000&&Peak<16000);
        for(int32 I=0;I<4;++I)
        {
            const auto Slot=static_cast<EActionSlot>(I);
            FActionAudioProfile P;CHECK(ResolveActionAudio(V.VehicleId,Slot,P));
            CHECK(P.Hz>0&&P.Duration>0&&P.Duration<=.32&&P.Noise>=0&&P.Noise<=1);
            CHECK(MakeVehicleActionSound(V.VehicleId,Slot,A));
            CHECK(MakeVehicleActionSound(V.VehicleId,Slot,B));
            CHECK(A.Num()==FMath::RoundToInt(P.Duration*RaceAudioSampleRate)&&A==B&&A[0]==0);
            CHECK(FMath::Abs(A.Last())<=1);
            Peak=0;for(auto X:A)Peak=FMath::Max(Peak,int32(FMath::Abs(X)));
            CHECK(Peak>1000&&Peak<16000);
        }
    }
    TArray<int16> A;
    CHECK(!MakeVehicleEngineSound(TEXT("V13"),A));
    CHECK(!MakeVehicleActionSound(TEXT("V01"),EActionSlot::Count,A));
}
void CheckGroundVisual()
{
    using K=EGroundVisualKind;
    for(int32 I=1;I<=12;++I)
    {
        const auto W=FString::Printf(TEXT("P%02d"),I);
        CHECK(GroundVisualProfile(W,TEXT("V01"),false,false,0,true,900,true).Kind==K::Skid);
        CHECK(GroundVisualProfile(W,TEXT("V01"),true,false,0,true,900,true).Kind==K::Snow);
        CHECK(GroundVisualProfile(W,TEXT("V01"),false,true,0,true,900,true).Kind==K::Mud);
        CHECK(GroundVisualProfile(W,TEXT("V05"),false,false,2,true,900,true).Kind==K::Spray);
        CHECK(GroundVisualProfile(W,TEXT("V06"),false,false,0,true,900,true).Kind==K::None);
        CHECK(GroundVisualProfile(W,TEXT("V01"),false,false,0,true,0,true).Kind==K::None);
        CHECK(GroundVisualProfile(W,TEXT("V10"),false,false,0,true,900,false).Kind==K::None);
    }
    FGroundVisualState S;
    const auto P=GroundVisualProfile(TEXT("P01"),TEXT("V01"),false,false,0,false,900,true);
    CHECK(P.Kind==K::Dust);
    for(int32 I=0;I<GroundVisualLimit*2;++I)
        CHECK(S.Emit(P,{double(I),0,20},0)==I%GroundVisualLimit);
    const auto* M=S.Get(0);
    CHECK(M&&M->Position.X==GroundVisualLimit);
    S.Advance(.3);
    FVector Pos,Size;
    CHECK(SampleGroundVisual(*S.Get(0),Pos,Size));
    CHECK(Pos.Z>20&&Size.X>22);
    S.Advance(.4);
    for(int32 I=0;I<GroundVisualLimit;++I)CHECK(!S.Get(I));
    CHECK(S.Emit(P,{0,0,20},0)==0);
    S.Clear();CHECK(!S.Get(0));
    CHECK(S.Emit({},FVector::ZeroVector,0)==INDEX_NONE);
    CHECK(DamageVisualBand(100,100)==0&&DamageVisualBand(51,100)==0);
    CHECK(DamageVisualBand(50,100)==1&&DamageVisualBand(26,100)==1);
    CHECK(DamageVisualBand(25,100)==2&&DamageVisualBand(1,100)==2);
    CHECK(DamageVisualBand(0,100)==0&&DamageVisualBand(25,0)==0);
    CHECK(DamageVisualBand(100,200)==1&&DamageVisualBand(50,200)==2);
    CHECK(DamageVisualBand(std::numeric_limits<double>::quiet_NaN(),100)==0);
    const FVector BaseColor{.8,.4,.2};
    CHECK(DamageLiveryColor(BaseColor,0).X==BaseColor.X);
    CHECK(DamageLiveryColor(BaseColor,2).X<DamageLiveryColor(BaseColor,1).X);
    CHECK(DamageSmokeProfile(0).Kind==K::None);
    for(int32 Band:{1,2})
    {
        S.Clear();
        const auto Smoke=DamageSmokeProfile(Band);
        CHECK(Smoke.Kind==K::DamageSmoke&&Smoke.Rising);
        CHECK(S.Emit(Smoke,{5,6,150},0)==0);
        S.Advance(Smoke.Lifetime*.5);
        CHECK(SampleGroundVisual(*S.Get(0),Pos,Size));
        CHECK(Pos.X==5&&Pos.Y==6&&Pos.Z>150&&Size.X>18&&Size.Z>22);
        S.Advance(Smoke.Lifetime);
        CHECK(!S.Get(0));
    }
}
void CheckRivalHydroJet()
{
    const FArcadeDriveInput Command{.22,0.,0.};
    // Same 660 cm/s target at two speed caps, with a 240 cm/s deficit.
    CHECK(ShouldUseRivalHydroJet(Command,1,420.,3000.,2100.,true));
    CHECK(ShouldUseRivalHydroJet({.44,0.,0.},2,420.,1500.,2100.,true));
    CHECK(!ShouldUseRivalHydroJet(Command,0,420.,3000.,2100.,true));
    CHECK(!ShouldUseRivalHydroJet(Command,3,420.,3000.,2100.,true));
    CHECK(!ShouldUseRivalHydroJet(Command,2,420.,3000.,2100.,false));
    CHECK(!ShouldUseRivalHydroJet(Command,2,420.,3000.,1800.,true));
    CHECK(!ShouldUseRivalHydroJet(Command,2,100.,3000.,2100.,true));
    CHECK(!ShouldUseRivalHydroJet(Command,2,-300.,3000.,2100.,true));
    CHECK(!ShouldUseRivalHydroJet({.22,.15,0.},2,420.,3000.,2100.,true));
    CHECK(!ShouldUseRivalHydroJet({.22,0.,.01},2,420.,3000.,2100.,true));
    CHECK(ShouldUseRivalHydroJet(Command,2,510.,3000.,2100.,true));
    CHECK(!ShouldUseRivalHydroJet(Command,2,511.,3000.,2100.,true));
    CHECK(!ShouldUseRivalHydroJet({.6,0.,0.},2,1800.,3000.,2100.,true));
    const double Bad=std::numeric_limits<double>::quiet_NaN();
    CHECK(!ShouldUseRivalHydroJet({Bad,0.,0.},2,420.,3000.,2100.,true));
    CHECK(!ShouldUseRivalHydroJet(Command,2,420.,Bad,2100.,true));
    CHECK(!ShouldUseRivalHydroJet(Command,2,420.,3000.,Bad,true));
    CHECK(!ShouldUseRivalHydroJet(Command,2,Bad,3000.,2100.,true));
    // The first wet step accelerates faster with the normal effect active.
    FArcadeDriveState Normal;
    FArcadeDriveTuning Base;
    for(int I=0;I<12;++I)CHECK(Normal.Step(Command,Base,.02));
    auto Boosted=Normal;
    CHECK(ShouldUseRivalHydroJet(Command,2,Normal.GetVelocity().X,Base.MaxSpeed,2100.,true));
    CHECK(Normal.Step(Command,Base,.02));
    CHECK(Boosted.Step(Command,ApplyHydroJet(Base,2,true),.02));
    CHECK(Boosted.GetVelocity().X>Normal.GetVelocity().X);
    // Compare the same short steering target with and without a validated
    // wet straight. Traffic and actual bend advice must still win.
    const auto Plan=[&](bool Straight,double Bend,double Clearance)
    {
        FGreyboxRivalBrain Brain;
        Brain.Initialize(0.,.7);
        Brain.SetDefinedRouteTarget(FVector(450.,0.,120.),false);
        const auto Tuning=ApplyHydroJet(Base,2,true);
        const auto Input=Brain.Update({0.,0.,120.},0.,450.,.02,Clearance,3000.,3000.,3000.,
            Tuning,0.,nullptr,nullptr,{},nullptr,true,Bend,RivalStraightBoost(TEXT("V05"),Straight,true,2));
        return Input.Throttle*Tuning.MaxSpeed;
    };
    const double NormalTarget=Plan(false,0.,3000.);
    CHECK(FMath::IsNearlyEqual(Plan(true,0.,3000.),NormalTarget*HydroJetSpeedMultiplier));
    CHECK(FMath::IsNearlyEqual(Plan(true,0.,1800.),NormalTarget));
    CHECK(FMath::IsNearlyEqual(Plan(true,550.,3000.),550.));
}

void CheckRivalStraightPace()
{
    using B=ERivalStraightBoost;
    CHECK(RivalStraightBoost(TEXT("V05"),true,true,1)==B::HydroJet);
    CHECK(RivalStraightBoost(TEXT("V05"),true,true,0)==B::None);
    CHECK(RivalStraightBoost(TEXT("V05"),true,true,3)==B::None);
    CHECK(RivalStraightBoost(TEXT("V12"),true,true,0)==B::None);
    CHECK(RivalStraightBoost(TEXT("V06"),true,true,2)==B::None);
    CHECK(RivalStraightMultiplier(static_cast<B>(255))==1.);
    for(const FString& Vehicle:{FString(TEXT("V01")),FString(TEXT("V04"))})
    {
        const FArcadeDriveTuning Base;
        const auto Tuning=ApplyAccelerationAbility(Base,Vehicle==TEXT("V04"));
        const B Active=RivalStraightBoost(Vehicle,true,true,0);
        CHECK(Active==(Vehicle==TEXT("V04")?B::ThermalOverdrive:B::DuneBoost));
        CHECK(RivalStraightBoost(Vehicle,false,true,0)==B::None);
        CHECK(RivalStraightBoost(Vehicle,true,false,0)==B::None);
        CHECK(FMath::IsNearlyEqual(Base.MaxSpeed*RivalStraightMultiplier(Active),Tuning.MaxSpeed));
        const FVector Diversion(600.,0.,120.);
        const auto Plan=[&](B Boost,double Bend,double Clearance,double Yaw,bool Recovery,
            const FVector* Pass=nullptr,const FVector* Hazard=nullptr)
        {
            FGreyboxRivalBrain Brain;
            Brain.Initialize(0.,.7);
            Brain.SetDefinedRouteTarget(FVector(450.,0.,120.),Recovery);
            return Brain.Update({0.,0.,120.},Yaw,450.,.02,Clearance,3000.,3000.,3000.,
                Tuning,0.,nullptr,Pass,{},nullptr,true,Bend,Boost,Hazard).Throttle*Tuning.MaxSpeed;
        };
        const double Target=Plan(B::None,0.,3000.,0.,false);
        CHECK(FMath::IsNearlyEqual(Plan(Active,0.,3000.,0.,false),Target*Tuning.MaxSpeed/Base.MaxSpeed));
        CHECK(FMath::IsNearlyEqual(Plan(Active,0.,1800.,0.,false),Target));
        CHECK(FMath::IsNearlyEqual(Plan(Active,550.,3000.,0.,false),550.));
        CHECK(Plan(Active,0.,3000.,5.,false)==Plan(B::None,0.,3000.,5.,false));
        CHECK(Plan(Active,0.,3000.,0.,true)==Plan(B::None,0.,3000.,0.,true));
        CHECK(Plan(Active,0.,3000.,0.,false,&Diversion)==Plan(B::None,0.,3000.,0.,false,&Diversion));
        CHECK(Plan(Active,0.,3000.,0.,false,nullptr,&Diversion)==Plan(B::None,0.,3000.,0.,false,nullptr,&Diversion));
    }
}

void CheckIncomingVolley()
{
    const FVector Origin=FVector::ZeroVector,East(1.,0.,0.),Center(640.,360.,0.);
    const auto Project=[&](const FVector& Side,FVector& Screen){Screen=Center+Side*100.;return true;};
    FIncomingVolley Volley;
    int32 Indices[2];
    FVector Points[2];
    int Sweeps=0;
    const auto Add=[&](double Degrees,double Time,bool Guided,bool Blocked)
    {
        FProjectileThreatPath Path{};
        Path.Count=1;
        Path.ImpactForward=FRotator(0.,Degrees,0.).Vector();
        Path.Points[0]=Origin-Path.ImpactForward*100.;
        Path.Points[1]=Origin;
        Path.ContactSeconds=Time;
        return Volley.Consider(Path,East,EDamageKind::Projectile,Guided,
            [&](const FVector&,const FVector&){++Sweeps;return !Blocked;});
    };
    CHECK(!Volley.HasThreat()&&Volley.Select(Center,Project,Indices,Points)==0);
    CHECK(Add(0.,.20,false,false)&&Volley.HasThreat());
    CHECK(!Add(5.,.25,true,false)&&Sweeps==1);
    CHECK(!Add(180.,.05,true,true)&&Sweeps==2);
    CHECK(Volley.Select(Center,Project,Indices,Points)==1&&!Volley.Sectors[Indices[0]].Guided);
    CHECK(Add(180.,.12,true,false)&&Add(90.,.24,false,false));
    CHECK(Volley.Select(Center,Project,Indices,Points)==2);
    CHECK(Volley.Sectors[Indices[0]].Guided&&Points[0].X>Center.X&&Points[1].X<Center.X);
    CHECK(Add(90.,.10,false,false));
    CHECK(Volley.Select(Center,Project,Indices,Points)==2);
    CHECK(Points[0].Y<Center.Y&&Volley.Sectors[Indices[1]].Guided);
    // A foreshortened view merges the two closest markers. Use the other side.
    CHECK(Volley.Select(Center,[&](const FVector& Side,FVector& Screen)
        {Screen=Center+FVector(Side.X-Side.Y,Side.Y*.2,0.)*100.;return true;},Indices,Points)==2);
    CHECK(Points[0].X>Center.X&&Points[1].X<Center.X);
    CHECK(Volley.Select(Center,[&](const FVector& Side,FVector& Screen)
        {Screen=Center+Side*100.;return Side.X<-.9;},Indices,Points)==1);
    CHECK(Points[0].X<Center.X);
    CHECK(Volley.Select(Center,[&](const FVector&,FVector& Screen){Screen=Center;return true;},Indices,Points)==0);
    for(int Degrees=0;Degrees<360;Degrees+=5)
    {
        Volley.Reset();
        CHECK(Add(Degrees,.1,false,false)&&Add(Degrees+180.,.1,true,false));
        CHECK(Volley.Select(Center,Project,Indices,Points)==2);
        CHECK((Points[0]-Center).Equals(Center-Points[1]));
        CHECK(Volley.Sectors[Indices[0]].Guided!=Volley.Sectors[Indices[1]].Guided);
    }
    Volley.Reset();
    CHECK(Add(21.,.1,false,false)&&Add(24.,.15,true,false));
    CHECK(Volley.Select(Center,Project,Indices,Points)==1&&!Volley.Sectors[Indices[0]].Guided);
    Volley.Reset();
    CHECK(!Volley.HasThreat());
}

void CheckIncomingProjectile()
{
    const FVector Origin=FVector::ZeroVector,East(1.,0.,0.),North(0.,1.,0.);
    const auto Clear=[](const FVector&,const FVector&){return true;};
    FIncomingProjectile First;
    FProjectileThreatPath Path{};
    FProjectileForecastInput Shot{Origin,East,0.,4000.,FVector(1000.,0.,0.),Origin,120.,2.,false,Origin,Origin};
    CHECK(!First.IsVisible());
    CHECK(PredictProjectileThreatPath(Shot,Path));
    CHECK(First.Consider(Path,East,EDamageKind::Projectile,false,Clear));
    CHECK(First.IsVisible()&&First.Direction==EHitDirection::Rear&&!First.Guided);
    CHECK(First.IncomingSide.Equals(East*-1.)&&FMath::IsNearlyEqual(First.ContactSeconds,.22));
    int Sweeps=0;
    const auto Count=[&](const FVector&,const FVector&){++Sweeps;return true;};
    CHECK(!First.Consider(Path,North,EDamageKind::Corrosion,true,Count)&&Sweeps==0);
    Shot.TargetPosition=FVector(800.,250.,0.);
    Shot.Guided=true;
    Shot.GuidePosition=Shot.TargetPosition;
    CHECK(PredictProjectileThreatPath(Shot,Path)&&Path.Count>=2&&Path.ContactSeconds<First.ContactSeconds);
    const auto Obstructed=[&](const FVector&,const FVector&){return ++Sweeps<Path.Count;};
    CHECK(!First.Consider(Path,North,EDamageKind::Energy,true,Obstructed));
    CHECK(Sweeps==Path.Count&&!First.Guided&&First.Kind==EDamageKind::Projectile);
    CHECK(First.Consider(Path,North,EDamageKind::Energy,true,Clear));
    CHECK(First.Guided&&First.Kind==EDamageKind::Energy&&First.Direction==EHitDirection::Side);
    CHECK(First.IncomingSide.Y<0.&&First.IncomingSide.Equals(Path.ImpactForward*-1.));
    const auto GuidedTime=First.ContactSeconds;
    Shot.Guided=false;Shot.TargetPosition=FVector(400.,0.,0.);
    CHECK(PredictProjectileThreatPath(Shot,Path)&&Path.ContactSeconds<GuidedTime);
    CHECK(First.Consider(Path,East*-1.,EDamageKind::Corrosion,false,Clear));
    CHECK(!First.Guided&&First.Direction==EHitDirection::Front&&First.Kind==EDamageKind::Corrosion);
    First={};
    CHECK(!First.IsVisible());
    Path.Count=GuidedForecastSteps+1;
    CHECK(!First.Consider(Path,East,EDamageKind::Energy,false,Clear));
    Path.Count=1;Path.ContactSeconds=IncomingProjectileHorizon+.01;
    CHECK(!First.Consider(Path,East,EDamageKind::Energy,false,Clear));
    Path.ContactSeconds=.1;Path.ImpactForward=Origin;
    CHECK(!First.Consider(Path,East,EDamageKind::Energy,false,Clear));
    Path.ImpactForward=East;Path.Points[1].X=std::numeric_limits<double>::quiet_NaN();
    CHECK(!First.Consider(Path,East,EDamageKind::Energy,false,Clear));
    CHECK(!First.IsVisible());
    FIncomingMarker Marker;
    const FVector Center(800.,450.,0.);
    CHECK(!MakeIncomingMarker(Center,Center,1.,.1,Marker));
    CHECK(!MakeIncomingMarker(Center,Center+East,0.,.1,Marker));
    CHECK(!MakeIncomingMarker(Center,Center+East,1.,-.1,Marker));
    CHECK(!MakeIncomingMarker(Center,Center+East,1.,std::numeric_limits<double>::quiet_NaN(),Marker));
    for(const double Scale:{.5,1.,1.5})
    for(int Degrees=0;Degrees<360;Degrees+=15)
    {
        const auto Axis=FRotator(0.,Degrees,0.).Vector();
        CHECK(MakeIncomingMarker(Center,Center+Axis*75.,Scale,.30,Marker));
        CHECK((Marker.Tip-Center).GetSafeNormal2D().Equals(Axis));
        CHECK(Marker.LockOffset.GetSafeNormal2D().Equals(Axis));
        const double Early=FVector::Dist2D(Center,Marker.Tip);
        CHECK(MakeIncomingMarker(Center,Center+Axis*75.,Scale,.02,Marker));
        CHECK(FVector::Dist2D(Center,Marker.Tip)<Early);
        CHECK(FVector::DotProduct(Marker.Left-Marker.Tip,Axis)>0.);
        CHECK(FVector::DotProduct(Marker.Right-Marker.Tip,Axis)>0.);
        CHECK(FMath::IsNearlyEqual(FVector::Dist2D(Marker.Left,Marker.Tip),FVector::Dist2D(Marker.Right,Marker.Tip)));
    }
}

void CheckPlayerHazardWarning()
{
    const FVector Origin(0.,0.,GaleDeckZ),Speed(1000.,0.,0.);
    const auto Clear=[](const FVector&){return true;};
    const auto At=[&](double X){return Origin+FVector(X,0.,0.);};
    FPlayerHazardWarning Warning;
    CHECK(!Warning.IsVisible()&&!Warning.IsUrgent());
    double Contact=-1.;
    CHECK(!PredictHazardContact(At(1100.),Origin,Speed,100.,1.,Contact));
    CHECK(!PredictProjectileContact(At(1100.),FVector::ZeroVector,Origin,Speed,100.,2.,Contact));
    CHECK(!PredictHazardContactWithin(At(700.),Origin,Speed,100.,1.,std::numeric_limits<double>::infinity(),Contact));
    CHECK(!PredictHazardContactWithin(At(700.),Origin,Speed,100.,1.,0.,Contact));
    CHECK(!Warning.Consider(At(1100.1),100.,1.,Origin,Speed,Clear));
    CHECK(Warning.Consider(At(1100.),100.,1.,Origin,Speed,Clear));
    CHECK(Warning.IsVisible()&&!Warning.IsUrgent()&&FMath::IsNearlyEqual(Warning.ContactSeconds,1.));
    CHECK(Warning.Consider(At(700.),100.,1.,Origin,Speed,Clear));
    int Traces=0;
    CHECK(!Warning.Consider(At(850.),100.,1.,Origin,Speed,[&](const FVector&){++Traces;return true;}));
    CHECK(Traces==0);
    CHECK(!Warning.Consider(At(500.),100.,1.,Origin,Speed,[&](const FVector&){++Traces;return false;}));
    CHECK(Traces==1);
    CHECK(!Warning.Consider(At(500.),100.,1.,Origin,Speed,[&](const FVector& Point){++Traces;return Point.Equals(Origin);}));
    CHECK(Traces==3&&Warning.Position.Equals(At(700.)));
    CHECK(Warning.Consider(At(450.),100.,1.,Origin,Speed,Clear)&&Warning.IsUrgent());
    CHECK(Warning.Consider(At(200.),100.,0.,Origin,Speed,Clear));
    CHECK(FMath::IsNearlyEqual(Warning.ContactSeconds,HazardArmSeconds));
    CHECK(!Warning.Consider(At(50.),100.,0.,Origin,Speed,Clear));
    Warning={};
    CHECK(!Warning.IsVisible());
    CHECK(!Warning.Consider(At(600.),100.,HazardLifetime-.5,Origin,Speed,Clear));
    CHECK(!Warning.Consider(At(500.),100.,1.,Origin,FVector::ZeroVector,Clear));
    CHECK(!Warning.Consider(At(-500.),100.,1.,Origin,Speed,Clear));
    CHECK(!Warning.Consider(At(500.)+FVector(0.,100.1,0.),100.,1.,Origin,Speed,Clear));
    CHECK(!Warning.Consider(At(500.),100.,1.,Origin+FVector(0.,0.,161.),Speed,Clear));
    CHECK(!Warning.Consider(At(500.),100.,-1.,Origin,Speed,Clear));
    CHECK(!Warning.Consider(At(500.),0.,1.,Origin,Speed,Clear));
    CHECK(!Warning.Consider(At(500.),100.,1.,Origin,FVector(std::numeric_limits<double>::quiet_NaN(),0.,0.),Clear));
    CHECK(!Warning.IsVisible());
    // Stationary inside an unarmed trap, including a tie on the arm time.
    CHECK(Warning.Consider(At(90.),100.,0.,Origin,FVector::ZeroVector,Clear));
    CHECK(Warning.Consider(At(50.),100.,0.,Origin,FVector::ZeroVector,Clear));
    CHECK(!Warning.Consider(At(90.),100.,0.,Origin,FVector::ZeroVector,Clear));
    CHECK(Warning.Position.Equals(At(50.))&&Warning.IsUrgent());
    for(const auto Profile:{EHazardProfile::Oil,EHazardProfile::EMP,EHazardProfile::Proximity})
    {
        FRearHazardImpact Impact;
        CHECK(ResolveRearHazardImpact(Profile,1.,Impact));
        Warning={};
        CHECK(Warning.Consider(At(900.),Impact.Radius,1.,Origin,Speed,Clear));
        CHECK(FMath::IsNearlyEqual(Warning.ContactSeconds,(900.-Impact.Radius)/1000.));
        CHECK(!Warning.IsUrgent());
    }
}

void CheckRearHazardImpacts()
{
    using H=EHazardProfile;
    using K=EDamageKind;
    struct FExpected { H Profile; double Radius,Damage,Duration; K Kind; };
    const FExpected Expected[]={
        {H::Caltrops,170,25,0,K::Obstacle}, {H::Freeze,170,0,2,K::Obstacle},
        {H::Oil,220,0,2.5,K::Obstacle}, {H::Proximity,300,40,0,K::Blast},
        {H::EMP,240,0,2.5,K::Blast}, {H::Acid,220,0,3,K::Corrosion},
        {H::Gravity,280,20,3,K::Blast}, {H::Spore,260,0,2.5,K::Obstacle},
        {H::Drift,210,16,2,K::Obstacle}, {H::Adhesion,250,12,2.5,K::Blast},
        {H::FireOil,250,18,2.5,K::Heat}
    };
    FRearHazardImpact Impact;
    for(const auto& E:Expected)
    {
        CHECK(ResolveRearHazardImpact(E.Profile,1.25,Impact));
        CHECK(Impact.Profile==E.Profile&&Impact.Radius==E.Radius);
        CHECK(Impact.Damage==E.Damage*1.25&&Impact.Kind==E.Kind&&Impact.Duration==E.Duration);
        CHECK(HazardInRange({E.Radius,0,160},Impact.Radius));
        CHECK(!HazardInRange({E.Radius+.01,0,0},Impact.Radius));
        CHECK(!HazardInRange({0,0,160.01},Impact.Radius));
        FVehicleImpairments State;
        CHECK(Impact.ApplyImpairment(State,TEXT("V01"),1.)==(E.Profile==H::Acid));
        CHECK(State.EMP.IsActive()==(E.Profile==H::EMP));
        CHECK(State.Freeze.IsActive()==(E.Profile==H::Freeze));
        CHECK(State.GravityImpairment.IsActive()==(E.Profile==H::Gravity));
        CHECK(State.Adhesion.IsActive()==(E.Profile==H::Adhesion));
        CHECK(State.Spores.IsActive()==(E.Profile==H::Spore));
        CHECK(State.Acid.IsActive()==(E.Profile==H::Acid));
        CHECK((State.OilSlip.GetRemaining()>0.)==(E.Profile==H::Oil||E.Profile==H::Drift||E.Profile==H::FireOil));
        double Corrosion=0;
        for(int Step=0;Step<150;++Step)
        {
            State.Advance(.02);
            Corrosion+=State.Acid.Advance(.02);
        }
        CHECK(FMath::IsNearlyEqual(Corrosion,E.Profile==H::Acid?30.:0.));
        CHECK(!State.HasMovementImpairment()&&!State.EMP.IsActive());
    }
    CHECK(ResolveRearHazardImpact(H::Spore,1.,Impact));
    FVehicleImpairments Specialist;
    Impact.ApplyImpairment(Specialist,TEXT("V09"),1.);
    CHECK(FMath::IsNearlyEqual(Specialist.Spores.GripMultiplier(),.93));
    CHECK(!ResolveRearHazardImpact(static_cast<H>(255),1.,Impact));
    CHECK(!ResolveRearHazardImpact(H::Gravity,0.,Impact));
    CHECK(!ResolveRearHazardImpact(H::Acid,std::numeric_limits<double>::quiet_NaN(),Impact));
    CHECK(Impact.Profile==H::Spore);
    H Unused;
    CHECK(!ResolveRearHazard(TEXT("V06"),Unused));
    using P=EProjectileProfile;
    const P ExpectedProjectile[]={P::Micro,P::RearNail,P::Mire,P::Salvo,P::RearNail,P::Rotary,
        P::Acid,P::Heavy,P::RearNail,P::Rapid,P::Vacuum,P::RearNail};
    using DamageType=EDamageKind;
    const DamageType ExpectedForwardDamage[]={DamageType::Projectile,DamageType::Energy,DamageType::Energy,
        DamageType::Projectile,DamageType::Energy,DamageType::Energy,DamageType::Corrosion,DamageType::Blast,
        DamageType::Energy,DamageType::Projectile,DamageType::Energy,DamageType::Energy};
    for(int32 I=0;I<12;++I)
    {
        const auto Vehicle=FString::Printf(TEXT("V%02d"),I+1);
        P Profile=P::RearNail;
        const bool Projectile=ExpectedProjectile[I]!=P::RearNail;
        CHECK(ResolveForwardProjectile(Vehicle,Profile)==Projectile);
        CHECK(Profile==ExpectedProjectile[I]);
        CHECK(AllowsProjectileGuidance(Profile)==(I==0||I==7));
        DamageType Kind=DamageType::Collision;
        CHECK(ResolveForwardDamageKind(Vehicle,Kind)&&Kind==ExpectedForwardDamage[I]);
        DamageType Threat=DamageType::Collision;
        CHECK(ForwardThreatDamage(Vehicle,Threat)&&Threat==Kind);
        if(Projectile)
        {
            DamageType Impact=DamageType::Collision;
            CHECK(ResolveProjectileDamageKind(Profile,Impact)&&Impact==Kind);
        }
    }
    // Independent canonical expectations catch accidental balance changes.
    const P BallisticTypes[]={P::Micro,P::Mire,P::Salvo,P::Rotary,P::RearNail,P::Acid,P::Heavy,P::Rapid,P::Vacuum};
    const FProjectileBallistics ExpectedBallistics[]={
        {4000.,35.,18.,2.},{2600.,45.,35.,2.5},{4000.,18.,18.,2.},
        {5200.,9.,12.,2.},{4600.,16.,10.,2.},{3200.,18.,18.,2.},
        {2800.,48.,30.,2.},{4600.,15.,18.,2.},{4800.,32.,18.,2.}};
    FProjectileBallistics Ballistic;
    for(int32 I=0;I<9;++I)
    {
        CHECK(ResolveProjectileBallistics(BallisticTypes[I],Ballistic));
        const auto& B=ExpectedBallistics[I];
        CHECK(Ballistic.Speed==B.Speed&&Ballistic.Damage==B.Damage&&
            Ballistic.Radius==B.Radius&&Ballistic.Lifetime==B.Lifetime);
    }
    CHECK(!ResolveProjectileBallistics(static_cast<P>(255),Ballistic)&&Ballistic.Speed==4800.);
    for(const P Profile:BallisticTypes)
    {
        CHECK(ResolveProjectileBallistics(Profile,Ballistic));
        const double End=Ballistic.Lifetime;
        const double Active=ActiveProjectileStep(End-.01,.05,End);
        CHECK(FMath::IsNearlyEqual(Active,.01));
        CHECK(FMath::IsNearlyEqual(Active*Ballistic.Speed,.01*Ballistic.Speed));
        CHECK(ActiveProjectileStep(End,.05,End)==0.);
        CHECK(ActiveProjectileStep(End+.01,.05,End)==0.);
        CHECK(ActiveProjectileStep(0.,.05,End)==.05);
    }
    CHECK(ActiveProjectileStep(-.1,.05,2.)==0.);
    CHECK(ActiveProjectileStep(0.,-.05,2.)==0.);
    CHECK(ActiveProjectileStep(0.,.05,std::numeric_limits<double>::quiet_NaN())==0.);
    double ContactTime=-1.;
    const FVector Origin(0.,0.,0.),Velocity(4000.,0.,0.),Stationary(0.,0.,0.);
    CHECK(PredictProjectileContact(Origin,Velocity,FVector(1000.,0.,0.),Stationary,120.,2.,ContactTime));
    CHECK(FMath::IsNearlyEqual(ContactTime,.22));
    CHECK(PredictProjectileContact(Origin,Velocity,FVector(1000.,0.,0.),FVector(-1000.,0.,0.),120.,2.,ContactTime));
    CHECK(FMath::IsNearlyEqual(ContactTime,.176));
    CHECK(!PredictProjectileContact(Origin,Velocity,FVector(1000.,0.,0.),FVector(2000.,0.,0.),120.,2.,ContactTime));
    CHECK(!PredictProjectileContact(Origin,Velocity,FVector(1000.,121.,0.),Stationary,120.,2.,ContactTime));
    CHECK(!PredictProjectileContact(Origin,Velocity,FVector(1000.,0.,121.),Stationary,120.,2.,ContactTime));
    CHECK(!PredictProjectileContact(Origin,Velocity,FVector(-1000.,0.,0.),Stationary,120.,2.,ContactTime));
    CHECK(!PredictProjectileContact(Origin,Velocity,FVector(1000.,0.,0.),Stationary,120.,.21,ContactTime));
    CHECK(!PredictProjectileContact(Origin,Velocity,FVector(1000.,0.,0.),Stationary,120.,0.,ContactTime));
    CHECK(PredictProjectileContact(Origin,Velocity,FVector(100.,0.,0.),Stationary,120.,.01,ContactTime)&&ContactTime==0.);
    FProjectileForecastInput Curve{Origin,FVector(1.,0.,0.),0.,4000.,FVector(800.,250.,0.),
        Stationary,120.,2.,false,FVector(800.,250.,0.),Stationary};
    FProjectileThreatPath ThreatPath;
    CHECK(!PredictProjectileThreatPath(Curve,ThreatPath)&&ThreatPath.Count==0);
    Curve.Guided=true;
    CHECK(PredictProjectileThreatPath(Curve,ThreatPath));
    CHECK(ThreatPath.Count>1&&ThreatPath.Count<=GuidedForecastSteps);
    CHECK(ThreatPath.ContactSeconds>0.&&ThreatPath.ContactSeconds<=IncomingProjectileHorizon);
    CHECK(ThreatPath.ImpactForward.Y>0.);
    CHECK(FVector::Dist2D(ThreatPath.Points[ThreatPath.Count],Curve.TargetPosition)<=120.+1.e-6);
    Curve.RemainingLifetime=.05;
    CHECK(!PredictProjectileThreatPath(Curve,ThreatPath)&&ThreatPath.Count==0);
    Curve.Guided=false;Curve.RemainingLifetime=2.;Curve.TargetPosition=FVector(1000.,0.,0.);
    CHECK(PredictProjectileThreatPath(Curve,ThreatPath)&&ThreatPath.Count==1);
    CHECK(FMath::IsNearlyEqual(ThreatPath.ContactSeconds,.22));
    Curve.TargetPosition=FVector(1320.,0.,0.);
    CHECK(MayProjectileReachTarget(Curve));
    Curve.TargetPosition=FVector(1320.01,0.,0.);
    CHECK(!MayProjectileReachTarget(Curve));
    Curve.TargetPosition=FVector(1500.,0.,0.);Curve.TargetVelocity=FVector(-1000.,0.,0.);
    CHECK(MayProjectileReachTarget(Curve));
    Curve.RemainingLifetime=.05;
    CHECK(!MayProjectileReachTarget(Curve));
    Curve.TargetPosition=FVector(100.,0.,0.);Curve.RemainingLifetime=0.;
    CHECK(!MayProjectileReachTarget(Curve));
    CHECK(PredictHazardContact(Origin,FVector(300.,0.,0.),FVector(-1000.,0.,0.),170.,1.,ContactTime));
    CHECK(FMath::IsNearlyEqual(ContactTime,.13));
    CHECK(PredictHazardContact(Origin,FVector(300.,0.,0.),FVector(-1000.,0.,0.),170.,0.,ContactTime));
    CHECK(FMath::IsNearlyEqual(ContactTime,HazardArmSeconds));
    CHECK(!PredictHazardContact(Origin,FVector(300.,0.,0.),FVector(-3000.,0.,0.),170.,0.,ContactTime));
    CHECK(!PredictHazardContact(Origin,FVector(300.,0.,0.),FVector(-1000.,0.,0.),170.,11.9,ContactTime));
    CHECK(!PredictHazardContact(Origin,FVector(100.,0.,161.),Stationary,170.,1.,ContactTime));
    CHECK(PredictHazardContact(Origin,FVector(100.,0.,200.),FVector(0.,0.,-200.),170.,1.,ContactTime));
    CHECK(FMath::IsNearlyEqual(ContactTime,.2));
    CHECK(!PredictHazardContact(Origin,FVector(300.,0.,0.),FVector(1000.,0.,0.),170.,1.,ContactTime));
    CHECK(!PredictHazardContact(Origin,FVector(100.,0.,0.),Stationary,170.,HazardLifetime,ContactTime));
    const FVector ChordEnd(1000.,0.,0.);
    CHECK(FMath::IsNearlyEqual(HazardRouteTravelSeconds(Origin,ChordEnd,1000.),1.));
    CHECK(HazardBlocksRouteChord(FVector(500.,0.,0.),Origin,ChordEnd,170.,1.,1.));
    CHECK(!HazardBlocksRouteChord(FVector(500.,171.,0.),Origin,ChordEnd,170.,1.,1.));
    CHECK(HazardBlocksRouteChord(FVector(500.,171.,0.),Origin,ChordEnd,170.+HazardRouteSafetyMargin,1.,1.));
    CHECK(!HazardBlocksRouteChord(FVector(500.,0.,161.),Origin,ChordEnd,170.,1.,1.));
    CHECK(!HazardBlocksRouteChord(FVector(500.,0.,0.),Origin,ChordEnd,170.,11.9,1.));
    CHECK(!HazardBlocksRouteChord(FVector(100.,0.,0.),Origin,ChordEnd,50.,0.,1.));
    CHECK(HazardBlocksRouteChord(FVector(500.,0.,0.),Origin,ChordEnd,170.,0.,1.));
    CHECK(!HazardBlocksRouteChord(FVector(500.,0.,0.),Origin,ChordEnd,170.,HazardLifetime,1.));
    CHECK(!HazardBlocksRouteChord(FVector(500.,0.,0.),Origin,ChordEnd,170.,1.,0.));
    FRivalHazardDetourPlan EscapePlan;
    const auto ClearDetour=[](const FVector& A,const FVector& B)
    {
        return !HazardBlocksRouteChord(FVector(1000.,0.,0.),A,B,220.,1.,1.);
    };
    CHECK(FindRivalHazardDetour(Origin,FVector(1.,0.,0.),3000.,2000.,2000.,ClearDetour,EscapePlan));
    CHECK(EscapePlan.Entry.Y==-450.&&EscapePlan.Exit.Y==-450.&&EscapePlan.Exit.X>EscapePlan.Entry.X);
    CHECK(FindRivalHazardDetour(Origin,FVector(1.,0.,0.),3000.,500.,2000.,ClearDetour,EscapePlan));
    CHECK(EscapePlan.Entry.Y==450.&&EscapePlan.Exit.Y==450.);
    CHECK(!FindRivalHazardDetour(Origin,FVector(1.,0.,0.),2399.,2000.,2000.,ClearDetour,EscapePlan));
    CHECK(!FindRivalHazardDetour(Origin,FVector(1.,0.,0.),3000.,2000.,2000.,
        [](const FVector&,const FVector&){return false;},EscapePlan));
    FRivalHazardDetourState EscapeState;
    EscapeState.Start(EscapePlan);
    CHECK(EscapeState.IsActive()&&!EscapeState.IsOnExit());
    EscapeState.Advance(EscapePlan.Entry,.02);
    CHECK(EscapeState.IsActive()&&EscapeState.IsOnExit());
    EscapeState.Advance(EscapePlan.Exit,.02);
    CHECK(!EscapeState.IsActive());
    EscapeState.Start(EscapePlan);
    for(int32 I=0;I<126;++I)EscapeState.Advance(Origin,.02);
    CHECK(!EscapeState.IsActive());
    // A mine near the entry of leg two arms while we approach the first
    // waypoint. Restarting its clock at leg two would miss this contact.
    const FVector East(1.,0.,0.),Entry(650.,-450.,0.),Exit(1700.,-450.,0.),Mine(950.,-450.,0.);
    const FHazardRouteLeg ExitLeg(Origin,Entry,Exit,2200.),Direct(Entry,Entry,Exit,2200.);
    CHECK(Direct.Delay==0.&&ExitLeg.Delay>.25&&ExitLeg.Travel==Direct.Travel);
    CHECK(ExitLeg.BlockedBy(Mine,170.,0.)&&!Direct.BlockedBy(Mine,170.,0.));
    CHECK(!ExitLeg.BlockedBy(Mine,170.,11.8)&&Direct.BlockedBy(Mine,170.,11.8));
    CHECK(!ExitLeg.BlockedBy(Mine,0.,1.)&&!ExitLeg.BlockedBy(Mine,170.,-.01));
    // The leg-local broad phase must agree with the exact timed chord, even
    // for a reverse segment, high flight, a tangent or a remote touchdown.
    for(const double Sign:{-1.,1.})
    for(const double Height:{0.,160.,380.})
    for(const double Age:{0.,.2,9.,11.9})
    {
        const FVector A(4100.*Sign,0.,Height),B(5100.*Sign,0.,0.);
        const FHazardRouteLeg FarLeg(Origin,A,B,2000.);
        for(const double Along:{-221.,-220.,0.,500.,1000.,1220.,1221.})
        for(const double Across:{-221.,-220.,0.,220.,221.})
        {
            const FVector Trap(A.X+Along*Sign,Across,0.);
            const bool Exact=HazardBlocksRouteChord(Trap,A,B,170.+HazardRouteSafetyMargin,
                Age+FarLeg.Delay,FarLeg.Travel);
            CHECK(FarLeg.BlockedBy(Trap,170.,Age)==Exact);
        }
    }
    const auto ClearOnArrival=[&](const FVector& A,const FVector& B)
    {
        return !FHazardRouteLeg(Origin,A,B,2200.).BlockedBy(Mine,170.,0.);
    };
    CHECK(EscapeState.Update(Origin,East,3000.,2000.,2000.,.02,true,true,ClearOnArrival));
    CHECK(EscapeState.Target().Y==450.); // both left offsets now unsafe
    int Chords=0;
    const auto ClearRoad=[&](const FVector&,const FVector&){++Chords;return true;};
    CHECK(EscapeState.Update(Origin,East,3000.,2000.,2000.,.02,true,false,ClearRoad)&&Chords==2);
    const auto ExitBlocked=[](const FVector& A,const FVector&){return A.X<600.;};
    CHECK(!EscapeState.Update(Origin,East,3000.,2000.,2000.,.02,true,false,ExitBlocked));
    CHECK(EscapeState.Update(Origin,East,3000.,2000.,2000.,.02,true,true,ClearRoad));
    CHECK(!EscapeState.Update(Origin,East,1650.,2000.,2000.,.02,true,true,ClearRoad));
    EscapeState.Start(EscapePlan);
    CHECK(!EscapeState.Update(Origin,East,3000.,2000.,2000.,.02,false,true,ClearRoad));
    EscapeState.Start(EscapePlan);
    CHECK(!EscapeState.Update(Origin,East,3000.,2000.,2000.,.1,true,true,ClearRoad));
    EscapeState.Start(EscapePlan);
    Chords=0;
    CHECK(EscapeState.Update(FVector(680.,450.,0.),East,2200.,2000.,2000.,.02,true,false,ClearRoad));
    CHECK(EscapeState.IsOnExit()&&Chords==1);
    for(int32 I=0;I<124;++I)EscapeState.Advance(FVector(680.,450.,0.),.02);
    CHECK(!EscapeState.IsActive()&&!EscapeState.IsOnExit());
    FGreyboxRivalBrain HazardBrain;
    HazardBrain.GetHazardDetourState().Start(EscapePlan);
    HazardBrain.SetDefinedRouteTarget(Entry,true);
    CHECK(!HazardBrain.GetHazardDetourState().IsActive());
    HazardBrain.Initialize(0.,.70);
    HazardBrain.SetDefinedRouteTarget(FVector(3000.,0.,0.));
    const auto NormalCommand=HazardBrain.Update(Origin,0.,1000.,.02,3000.,3000.,3000.,3000.,{},0.,nullptr,nullptr,{},nullptr,true);
    const auto EscapeCommand=HazardBrain.Update(Origin,0.,1000.,.02,3000.,3000.,3000.,3000.,{},0.,nullptr,nullptr,{},nullptr,true,0.,ERivalStraightBoost::None,&EscapePlan.Entry);
    CHECK(EscapeCommand.Steering>0.&&EscapeCommand.Throttle<NormalCommand.Throttle);
    const FString BeamVehicles[]={TEXT("V02"),TEXT("V05"),TEXT("V09"),TEXT("V12")};
    const FForwardBeamProfile ExpectedBeams[]={
        {1800.,30.,{0.,0.,0.},1},{2200.,14.,{-65.,65.,0.},2},
        {2400.,26.,{0.,0.,0.},1},{2000.,11.,{-75.,0.,75.},3}};
    FForwardBeamProfile BeamProfile;
    for(int32 I=0;I<4;++I)
    {
        CHECK(ResolveForwardBeam(BeamVehicles[I],BeamProfile));
        const auto& B=ExpectedBeams[I];
        CHECK(BeamProfile.Range==B.Range&&BeamProfile.Damage==B.Damage&&BeamProfile.Count==B.Count);
        for(int32 J=0;J<3;++J)CHECK(BeamProfile.Offsets[J]==B.Offsets[J]);
        for(int32 J=0;J<BeamProfile.Count;++J)
        {
            FVector A,Z;
            CHECK(BuildForwardBeamRay(BeamProfile,J,FVector(100.,200.,300.),FVector(1.,0.,0.),FVector(0.,1.,0.),A,Z));
            CHECK(A.X==100.&&A.Y==200.+B.Offsets[J]&&A.Z==300.);
            CHECK(Z.X==100.+B.Range&&Z.Y==A.Y&&Z.Z==A.Z);
            CHECK(BuildForwardBeamRay(BeamProfile,J,FVector(100.,200.,300.),FVector(0.,1.,0.),FVector(-1.,0.,0.),A,Z));
            CHECK(A.X==100.-B.Offsets[J]&&A.Y==200.&&Z.X==A.X&&Z.Y==200.+B.Range);
        }
        FVector A,Z;
        CHECK(!BuildForwardBeamRay(BeamProfile,-1,FVector::ZeroVector,FVector(1.,0.,0.),FVector(0.,1.,0.),A,Z));
        CHECK(!BuildForwardBeamRay(BeamProfile,BeamProfile.Count,FVector::ZeroVector,FVector(1.,0.,0.),FVector(0.,1.,0.),A,Z));
    }
    for(int32 I=0;I<12;++I)
    {
        const auto Vehicle=FString::Printf(TEXT("V%02d"),I+1);
        CHECK(ResolveForwardBeam(Vehicle,BeamProfile)==(ExpectedProjectile[I]==P::RearNail));
    }
    CHECK(!ResolveForwardBeam(TEXT("V99"),BeamProfile));
    P Invalid=P::Mire;
    CHECK(!ResolveForwardProjectile(TEXT("V99"),Invalid)&&Invalid==P::Mire);
    CHECK(!AllowsProjectileGuidance(static_cast<P>(255)));
    DamageType RearImpact=DamageType::Collision;
    CHECK(ResolveProjectileDamageKind(P::RearNail,RearImpact)&&RearImpact==DamageType::Projectile);
    CHECK(!ResolveProjectileDamageKind(static_cast<P>(255),RearImpact)&&RearImpact==DamageType::Projectile);
    CHECK(!ResolveForwardDamageKind(TEXT("V99"),RearImpact)&&RearImpact==DamageType::Projectile);
}

void CheckImpairmentTimers()
{
    using HUD=FCombatHUDReadout;
    CHECK(HUD::RemainingTenths(-.1)==0 && HUD::RemainingTenths(0)==0);
    CHECK(HUD::RemainingTenths(std::numeric_limits<double>::quiet_NaN())==0);
    CHECK(HUD::RemainingTenths(std::numeric_limits<double>::infinity())==0);
    CHECK(HUD::RemainingTenths(.0001)==1 && HUD::RemainingTenths(.11)==2);
    CHECK(HUD::RemainingTenths(.2+.1)==3);
    // Purge remains available to the player in a continuous spore zone,
    // but rivals should spend their charge when it can have lasting value.
    FVehicleImpairments Purge;
    CHECK(!Purge.HasRivalPurgeOpportunity(false)&&!Purge.HasRivalPurgeOpportunity(true));
    Purge.EMP.Apply(2.5);
    CHECK(!Purge.HasRivalPurgeOpportunity(false)&&!Purge.HasRivalPurgeOpportunity(true));
    Purge.Spores.Apply(1.5,1.);
    CHECK(Purge.HasMovementImpairment());
    CHECK(Purge.HasRivalPurgeOpportunity(false)&&!Purge.HasRivalPurgeOpportunity(true));
    // Other movement impairments still justify purging within a spore zone.
    for(int32 Case=0;Case<5;++Case)
    {
        FVehicleImpairments Mixed=Purge;
        switch(Case)
        {
            case 0:Mixed.Freeze.Apply(2.);break;
            case 1:Mixed.OilSlip.Apply(2.5);break;
            case 2:CHECK(Mixed.Acid.Apply(3.,8.));break;
            case 3:Mixed.GravityImpairment.Apply(3.);break;
            case 4:Mixed.Adhesion.Apply(2.5);break;
        }
        CHECK(Mixed.HasRivalPurgeOpportunity(true));
        Mixed.Spores.Clear();
        CHECK(Mixed.HasRivalPurgeOpportunity(false)&&Mixed.HasRivalPurgeOpportunity(true));
        Mixed.ClearMovement();
        CHECK(!Mixed.HasRivalPurgeOpportunity(true)&&Mixed.EMP.IsActive());
    }
    Purge.Spores.Advance(1.5);
    CHECK(!Purge.HasRivalPurgeOpportunity(false)&&!Purge.HasRivalPurgeOpportunity(true));
    FVehicleImpairments I;
    CHECK(!I.HasMovementImpairment());
    I.EMP.Apply(2.5);
    CHECK(!I.HasMovementImpairment());
    I.OilSlip.Apply(2.5);
    CHECK(I.HasMovementImpairment());
    I.OilSlip.Apply(1.);
    I.Freeze.Apply(2.);
    I.Spores.Apply(2.5,1.);
    I.GravityImpairment.Apply(3.);
    I.Adhesion.Apply(2.5);
    CHECK(I.Acid.Apply(3.,8.));
    I.Advance(0.);
    CHECK(I.OilSlip.GetRemaining()==2.5 && I.EMP.GetRemaining()==2.5);
    for(int N=0;N<50;++N)I.Advance(.02);
    CHECK(HUD::RemainingTenths(I.Acid.GetRemaining())==30);
    CHECK(HUD::RemainingTenths(I.EMP.GetRemaining())==15);
    CHECK(HUD::RemainingTenths(I.Spores.GetRemaining())==15);
    CHECK(HUD::RemainingTenths(I.Adhesion.GetRemaining())==15);
    CHECK(HUD::RemainingTenths(I.GravityImpairment.GetRemaining())==20);
    CHECK(HUD::RemainingTenths(I.OilSlip.GetRemaining())==15);
    CHECK(HUD::RemainingTenths(I.Freeze.GetRemaining())==10);
    FArcadeDriveTuning Tuned,Base;
    I.ApplyToDrive(Tuned);
    CHECK(FMath::IsNearlyEqual(Tuned.Grip,Base.Grip*.4*.65));
    CHECK(FMath::IsNearlyEqual(Tuned.MaxSpeed,Base.MaxSpeed*.55*.8*.6));
    CHECK(FMath::IsNearlyEqual(Tuned.Acceleration,Base.Acceleration*.55*.75*.8*.6));
    CHECK(FMath::IsNearlyEqual(I.Acid.Advance(.02),.16));
    I.ClearMovement();
    CHECK(!I.HasMovementImpairment() && I.EMP.IsActive() && I.Acid.Advance(.02)==0.);
    I.Clear();
    CHECK(!I.EMP.IsActive());
    I.OilSlip.Apply(2.5);
    for(int N=0;N<125;++N)I.Advance(.02);
    CHECK(I.OilSlip.GetRemaining()==0. && !I.HasMovementImpairment());
}

void CheckHazardVisual()
{
    for(int32 I=0;I<11;++I)
    {
        FHazardVisualProfile P;
        CHECK(ResolveHazardVisual(static_cast<EHazardProfile>(I),P));
        CHECK(!P.Size.ContainsNaN()&&!P.Color.ContainsNaN()&&!P.AccentColor.ContainsNaN());
        CHECK(P.Size.X>0&&P.Size.Y>0&&P.Size.Z>0&&P.AccentWidth>0);
        FHazardVisualPose Before,After;
        CHECK(SampleHazardVisual(P,0.,.5,Before)&&SampleHazardVisual(P,.5,.5,After));
        CHECK(Before.AccentSize.X<After.AccentSize.X);
        for(double Time:{0.,.25,.5,1.,2.,50.})
        {
            FHazardVisualPose A,B;
            CHECK(SampleHazardVisual(P,Time,.5,A)&&SampleHazardVisual(P,Time,.5,B));
            CHECK((A.AccentSize-B.AccentSize).SizeSquared()==0);
            CHECK(A.AccentSize.X>=P.AccentWidth*.55-.000001&&A.AccentSize.X<=P.AccentWidth*1.12+.000001);
            CHECK(A.AccentOffset.X==0&&A.AccentOffset.Y==0&&A.AccentOffset.Z>P.Size.Z*.5);
            CHECK(A.AccentYaw>=0&&A.AccentYaw<360);
        }
        CHECK(!SampleHazardVisual(P,-1.,.5,After));
    }
    FHazardVisualProfile P;
    CHECK(!ResolveHazardVisual(static_cast<EHazardProfile>(99),P));
}
void CheckCombatVisual()
{
    for(int32 I=0;I<9;++I)
    {
        FProjectileVisualProfile P;CHECK(ResolveProjectileVisual(static_cast<EProjectileProfile>(I),P));
        CHECK(P.Width>0&&P.Width<=22&&!P.Color.ContainsNaN());
        CHECK(P.Pulse>=0&&P.Pulse<=.18&&P.Period>=.15);
        for(double Time:{0.,.02,.1,.25,1.,10.})
        {
            const double Pulse=ProjectileVisualPulse(P,Time);
            CHECK(Pulse>=.82-.000001&&Pulse<=1.18+.000001);
            CHECK(FMath::IsNearlyEqual(Pulse,ProjectileVisualPulse(P,Time+P.Period),.000001));
            for(int32 J=0;J<ProjectileTrailSegments;++J)
            {
                const double Width=ProjectileTrailWidth(P,Time,J,P.Width);
                CHECK(Width>=P.Width*.97-.000001&&Width<=P.Width*1.03+.000001);
            }
        }
        CHECK(ProjectileVisualPulse(P,-1.)==1.);
        CHECK(ProjectileTrailWidth(P,0.,-1,P.Width)==0.);
        FProjectileTrailState T;T.Reset({0,0,0});
        FTrailSegment S;CHECK(!T.Segment(0,P.Width,S));
        for(int32 J=1;J<=8;++J)CHECK(T.Advance({double(J*30),double(J*J),0},.025));
        for(int32 J=0;J<ProjectileTrailSegments;++J)
        {
            CHECK(T.Segment(J,P.Width,S));
            CHECK(S.B.X==double((8-J)*30)&&S.A.X==double((7-J)*30));
            CHECK(S.Width>0&&S.Width<=P.Width);
        }
        CHECK(!T.Segment(ProjectileTrailSegments,P.Width,S));
        CHECK(T.Advance({10000,0,0},.025));CHECK(!T.Segment(0,P.Width,S));
        CHECK(!T.Advance({0,0,0},0));
    }
    for(auto Kind:{ECombatCue::Hit,ECombatCue::Destruction,ECombatCue::Respawn})
    {
        const auto P=CombatBurstProfile(Kind);
        for(double Progress:{0.,.25,.5,.99})
            for(int32 I=0;I<P.Rays;++I)
            {
                FVector A,B;CHECK(SampleCombatBurst(Kind,Progress,I,A,B));
                CHECK(!A.ContainsNaN()&&!B.ContainsNaN());
                CHECK(FMath::IsNearlyEqual(B.Size(),FMath::Lerp(P.StartRadius,P.EndRadius,Progress),.00001));
                CHECK(A.Size()<B.Size());
            }
        FVector A,B;CHECK(!SampleCombatBurst(Kind,1,0,A,B));
        CHECK(!SampleCombatBurst(Kind,0,P.Rays,A,B));
    }
    FDestructionWave Wave;
    CHECK(SampleDestructionWave(0.,0,Wave)&&Wave.Radius==35.&&Wave.Alpha==.72);
    CHECK(!SampleDestructionWave(.19,1,Wave));
    CHECK(SampleDestructionWave(.20,1,Wave)&&Wave.Radius==35.);
    for(int32 I=0;I<DestructionWaveCount;++I)
    {
        FDestructionWave A,B;
        CHECK(SampleDestructionWave(.3,I,A)&&SampleDestructionWave(.9,I,B));
        CHECK(A.Radius<B.Radius&&A.Alpha>B.Alpha&&B.Alpha>0&&B.Radius<345.);
        CHECK(!SampleDestructionWave(1.,I,Wave));
    }
    CHECK(!SampleDestructionWave(.5,DestructionWaveCount,Wave));
    for(int32 I=0;I<DestructionDebrisCount;++I)
    {
        FVector A,B;
        CHECK(SampleDestructionDebris(0,I,A,B)&&A.Z==0);
        CHECK(SampleDestructionDebris(.5,I,A,B)&&A.Z>=90&&A.Z<=122);
        CHECK(A.Size2D()>25&&!B.ContainsNaN());
        CHECK(SampleDestructionDebris(.99,I,A,B)&&A.Z<10);
        CHECK(!SampleDestructionDebris(1,I,A,B));
    }
    FVector A,B;
    CHECK(!SampleDestructionDebris(.5,DestructionDebrisCount,A,B));
    CHECK(!SampleDestructionDebris(-.1,0,A,B));
}
void CheckActionVisual()
{
    for(const auto& V:VehicleLoadouts)
        for(int32 I=0;I<4;++I)
        {
            const auto Slot=static_cast<EActionSlot>(I);
            FActionVisualProfile P;
            CHECK(ResolveActionVisual(V.VehicleId,Slot,P));
            CHECK(P.Seconds>0&&P.Seconds<=5);
            CHECK(P.FollowEffect==(FindEffect(V.VehicleId,Slot)->DurationSeconds>0));
            CHECK(!P.Location.ContainsNaN()&&!P.Size.ContainsNaN());
            CHECK(P.Size.X>0&&P.Size.Y>0&&P.Size.Z>0);
            FActionVisualState S;
            CHECK(!S.IsVisible(Slot,P,true,true));
            CHECK(S.Begin(Slot,P));
            CHECK(S.IsVisible(Slot,P,true,true));
            FActionVisualPose Initial;
            CHECK(SampleActionVisualPose(Slot,P,S.GetRemaining(Slot),Initial));
            for(double Fraction:{1.,.75,.5,.25,.01})
            {
                FActionVisualPose A,B;
                CHECK(SampleActionVisualPose(Slot,P,P.Seconds*Fraction,A));
                CHECK(SampleActionVisualPose(Slot,P,P.Seconds*Fraction,B));
                CHECK(!A.Size.ContainsNaN()&&!A.Location.ContainsNaN());
                CHECK((A.Size-B.Size).SizeSquared()==0);
                CHECK(A.Size.X>=P.Size.X*.40&&A.Size.X<=P.Size.X*1.16);
                CHECK(A.Size.Y>=P.Size.Y*.40&&A.Size.Y<=P.Size.Y*1.16);
                CHECK(A.Size.Z>=P.Size.Z*.40&&A.Size.Z<=P.Size.Z*1.16);
                CHECK((A.Location-P.Location).SizeSquared()<=900.);
                if(Slot==EActionSlot::Defense||Slot==EActionSlot::Special)
                    CHECK((A.Location-P.Location).SizeSquared()==0);
            }
            CHECK(!SampleActionVisualPose(Slot,P,0.,Initial));
            CHECK(!SampleActionVisualPose(Slot,P,P.Seconds+1.,Initial));
            CHECK(!S.IsVisible(Slot,P,true,false));
            CHECK(S.IsVisible(Slot,P,false,true)==!P.FollowEffect);
            S.Advance(P.Seconds*.5);
            CHECK(S.IsVisible(Slot,P,true,true));
            S.Advance(P.Seconds);
            CHECK(S.GetRemaining(Slot)==0);
            CHECK(!S.IsVisible(Slot,P,true,true));
            CHECK(S.Begin(Slot,P));S.Clear();
            CHECK(!S.IsVisible(Slot,P,true,true));
        }
    FActionVisualProfile P;
    CHECK(!ResolveActionVisual(TEXT("V13"),EActionSlot::Forward,P));
    CHECK(!ResolveActionVisual(TEXT("V01"),EActionSlot::Count,P));
}
void CheckDriveVisual()
{
    for(const auto& Loadout:VehicleLoadouts)
    {
        FPrototypeChassis P;CHECK(BuildPrototypeChassis(Loadout.VehicleId,P));
        FDriveVisualState S;
        CHECK(S.Advance(10,.02));CHECK(S.Travel==10);
        for(const auto& Part:P.Parts)
        {
            const bool Animated=Part.Steerable||Part.Role==EChassisRole::WheelStripe||Part.Role==EChassisRole::TrackStripe||Part.Role==EChassisRole::Thruster||Part.Role==EChassisRole::Taillamp;
            FDriveVisualPose A,B;
            CHECK(SampleDriveVisualPose(Part,S,A)==Animated);
            if(!Animated)continue;
            CHECK(!A.Location.ContainsNaN()&&!A.Size.ContainsNaN());
            if(Part.Role==EChassisRole::WheelStripe)
            {
                const auto V=Part.Location-Part.Pivot,U=A.Location-Part.Pivot;
                CHECK(FMath::IsNearlyEqual(V.SizeSquared(),U.SizeSquared(),.00001));
            }
            if(Part.Role==EChassisRole::TrackStripe)CHECK(FMath::Abs(A.Location.X-Part.Pivot.X)<=Part.TravelRadius);
            if(Part.Role==EChassisRole::Thruster)CHECK(A.Size.Z>=Part.Size.Z&&A.Size.Z<=Part.Size.Z*1.2);
            FDriveVisualState Zero;
            CHECK(SampleDriveVisualPose(Part,Zero,B));
            CHECK(FMath::IsNearlyEqual(B.Location.X,Part.Location.X,.00001));
            CHECK(FMath::IsNearlyEqual(B.Location.Z,Part.Location.Z,.00001));
        }
        CHECK(S.Advance(-10,.02)&&S.Travel==0);
        CHECK(S.Advance(0,.02)&&S.Travel==0&&S.SpeedFraction==0);
        CHECK(!S.Advance(1001,.02));CHECK(!S.Advance(0,0));
        CHECK(S.Travel==0);
        S.Reset();CHECK(S.Time==0&&S.Travel==0&&S.SpeedFraction==0&&S.Steering==0&&S.Braking==0);
        for(int32 I=0;I<10;++I)CHECK(S.Advance(0,.02,1,1));
        CHECK(S.Steering==1&&S.Braking==1);
        for(const auto& Part:P.Parts)
        {
            FDriveVisualPose Pose;
            if(Part.Steerable)
            {
                CHECK(SampleDriveVisualPose(Part,S,Pose));
                CHECK(FMath::IsNearlyEqual(Pose.Yaw,Part.Yaw+28.,.000001));
                CHECK(FMath::IsNearlyEqual((Pose.Location-Part.Pivot).SizeSquared(),(Part.Location-Part.Pivot).SizeSquared(),.00001));
            }
            if(Part.Role==EChassisRole::Taillamp)
            {
                CHECK(SampleDriveVisualPose(Part,S,Pose));
                CHECK(FMath::IsNearlyEqual(Pose.Size.Y,Part.Size.Y*1.45,.000001));
                CHECK(FMath::IsNearlyEqual(Pose.Size.Z,Part.Size.Z*1.30,.000001));
            }
        }
        for(int32 I=0;I<15;++I)CHECK(S.Advance(0,.02,-1,0));
        CHECK(S.Steering==-1&&S.Braking==0);
        CHECK(!S.Advance(0,.02,std::numeric_limits<double>::quiet_NaN(),0));
        CHECK(S.Steering==-1);
    }
}
void CheckDrivingAudio()
{
    FDriveAudioLoad Load;
    for(int32 I=0;I<10;++I)AdvanceDriveAudioLoad(Load,{1,0,0},.02);
    CHECK(Load.Throttle>.99&&Load.Brake==0);
    CHECK(DriveEnginePitch(.5,1.5,Load)>DriveEnginePitch(.5,1.5,{}));
    CHECK(DriveEngineVolume(.5,Load)>DriveEngineVolume(.5,{}));
    for(int32 I=0;I<10;++I)AdvanceDriveAudioLoad(Load,{0,0,1},.02);
    CHECK(Load.Throttle<.001&&Load.Brake>.99);
    CHECK(DriveEnginePitch(.5,1.5,Load)<DriveEnginePitch(.5,1.5,{}));
    ERaceSound Cue;double Strength=0;
    CHECK(SelectSurfaceSound(TEXT("P01"),TEXT("V01"),false,false,0,true,1200,0,0,Cue,Strength)&&Cue==ERaceSound::Gravel);
    CHECK(SelectSurfaceSound(TEXT("P12"),TEXT("V12"),false,false,0,true,1200,300,0,Cue,Strength)&&Cue==ERaceSound::TireSkid);
    CHECK(SelectSurfaceSound(TEXT("P02"),TEXT("V02"),true,false,0,true,1200,0,0,Cue,Strength)&&Cue==ERaceSound::Ice);
    CHECK(SelectSurfaceSound(TEXT("P03"),TEXT("V03"),false,true,0,true,1200,0,0,Cue,Strength)&&Cue==ERaceSound::Mud);
    CHECK(SelectSurfaceSound(TEXT("P05"),TEXT("V05"),false,false,2,true,1200,0,0,Cue,Strength)&&Cue==ERaceSound::Water);
    CHECK(SelectSurfaceSound(TEXT("P04"),TEXT("V04"),false,false,0,true,1200,300,0,Cue,Strength)&&Cue==ERaceSound::TrackRattle);
    CHECK(!SelectSurfaceSound(TEXT("P11"),TEXT("V11"),false,false,0,true,1200,300,1,Cue,Strength));
    CHECK(!SelectSurfaceSound(TEXT("P01"),TEXT("V06"),false,false,0,true,1200,300,1,Cue,Strength));
    CHECK(!SelectSurfaceSound(TEXT("P01"),TEXT("V01"),false,false,0,false,1200,300,1,Cue,Strength));
    FSurfaceAudioCadence Cadence;
    CHECK(Cadence.Ready(.02));Cadence.MarkPlayed();
    for(int32 I=0;I<20;++I)CHECK(!Cadence.Ready(.02));
    CHECK(!Cadence.Ready(.02));CHECK(!Cadence.Ready(.02));CHECK(Cadence.Ready(.02));
    Cadence.Reset();CHECK(Cadence.Ready(.02));
}
void CheckRaceAnnouncements()
{
    TArray<int16> PCM,Again;
    for(int32 I=0;I<RaceSoundCount;++I)
    {
        const auto Sound=static_cast<ERaceSound>(I);
        CHECK(MakeRaceSound(Sound,PCM)&&MakeRaceSound(Sound,Again));
        CHECK(PCM==Again&&PCM.Num()>0&&PCM.Num()<=RaceAudioSampleRate);
        int32 Peak=0;for(int16 Value:PCM)Peak=FMath::Max(Peak,int32(FMath::Abs(int32(Value))));
        CHECK(Peak>100&&Peak<16384);
    }
    FRaceDirectorState Race;
    const auto Player=FGuid::NewGuid(),Rival=FGuid::NewGuid();
    FRaceAnnouncementState Announce;
    ERaceSound Cue=ERaceSound::Engine;
    CHECK(Race.Begin({Player,Rival},Player,2,3,3));
    CHECK(!Announce.Sample(Race,Player,2,3,Cue));
    Race.Advance(3);CHECK(!Announce.Sample(Race,Player,2,3,Cue));
    Race.Advance(2);CHECK(Race.Cross(Rival,0,true,true));
    CHECK(!Announce.Sample(Race,Player,2,3,Cue));
    Race.Advance(.4);
    CHECK(Announce.Sample(Race,Player,2,3,Cue)&&Cue==ERaceSound::PositionLoss);
    CHECK(!Announce.Sample(Race,Player,2,3,Cue));
    CHECK(Race.Cross(Player,0,true,true));CHECK(Race.Cross(Player,1,true,true));
    Race.Advance(2);
    CHECK(!Announce.Sample(Race,Player,2,3,Cue));
    Race.Advance(.4);
    CHECK(Announce.Sample(Race,Player,2,3,Cue)&&Cue==ERaceSound::PositionGain);
    CHECK(Race.Cross(Player,0,true,true));
    Race.Advance(1);CHECK(Race.Cross(Player,1,true,true));
    Race.Advance(1);CHECK(Race.Cross(Player,0,true,true));
    CHECK(Announce.Sample(Race,Player,2,3,Cue)&&Cue==ERaceSound::FinalLap);
    CHECK(!Announce.Sample(Race,Player,2,3,Cue));
    CHECK(!ReadFinishAnnouncement(Race,Player,Cue));
    Race.Advance(1);CHECK(Race.Cross(Player,1,true,true));
    Race.Advance(1);CHECK(Race.Cross(Player,0,true,true));
    CHECK(ReadFinishAnnouncement(Race,Player,Cue)&&Cue==ERaceSound::Victory);
    CHECK(!Announce.Sample(Race,Player,2,3,Cue));
    Announce.Reset();
    CHECK(Race.Begin({Player,Rival},Player,2,3,0));
    CHECK(!Announce.Sample(Race,Player,2,3,Cue));
    Race.Abort();CHECK(!ReadFinishAnnouncement(Race,Player,Cue));
}
void CheckRaceIntervals()
{
    const FGuid P=FGuid::NewGuid(),R=FGuid::NewGuid(),Other=FGuid::NewGuid();
    FRaceDirectorState Race;
    double Seconds=123.;int32 LapGap=99;
    CHECK(Race.Begin({P,R},P,3,3,1.));
    CHECK(!Race.ReadPlayerInterval(R,Seconds)&&Seconds==123.);
    CHECK(!Race.ReadPlayerLapGap(R,LapGap)&&LapGap==99);
    Race.Advance(2.);
    CHECK(Race.Cross(R,0,true,true));
    CHECK(PlayerIntervalLabel(Race,R)==TEXT("--"));
    Race.Advance(.25);
    CHECK(Race.Cross(P,0,true,true));
    CHECK(!Race.ReadPlayerInterval(P,Seconds)&&!Race.ReadPlayerInterval(Other,Seconds));
    CHECK(PlayerIntervalLabel(Race,R)==TEXT("-0.25"));
    Race.Advance(1.);
    CHECK(Race.Cross(P,1,true,true));
    CHECK(!Race.Cross(R,1,false,true)&&!Race.Cross(R,1,true,false)&&!Race.Cross(R,2,true,true));
    CHECK(PlayerIntervalLabel(Race,R)==TEXT("-0.25"));
    Race.Advance(.5);
    CHECK(Race.Cross(R,1,true,true)&&PlayerIntervalLabel(Race,R)==TEXT("+0.50"));
    Race.Advance(1.);
    CHECK(Race.Cross(R,2,true,true)&&Race.Cross(P,2,true,true));
    CHECK(PlayerIntervalLabel(Race,R)==TEXT("0.00"));
    for(int Gate:{0,1,2}){Race.Advance(1.);CHECK(Race.Cross(R,Gate,true,true));}
    CHECK(!Race.ReadPlayerInterval(R,Seconds));
    CHECK(Race.ReadPlayerLapGap(R,LapGap)&&LapGap==-1&&PlayerIntervalLabel(Race,R)==TEXT("-1L"));
    CHECK(!Race.ReadPlayerLapGap(P,LapGap)&&!Race.ReadPlayerLapGap(Other,LapGap)&&LapGap==-1);
    Race.Advance(.5);
    CHECK(Race.Cross(P,0,true,true)&&PlayerIntervalLabel(Race,R)==TEXT("-2.50"));
    CHECK(!Race.ReadPlayerLapGap(R,LapGap)&&LapGap==-1);
    CHECK(Race.Find(R)->GateClock.Num()==3);
    Race.Abort();
    CHECK(!Race.ReadPlayerInterval(R,Seconds));
    CHECK(Race.Begin({P,R},P,2,1,0.)&&Race.Find(P)->GateClock.IsEmpty());
    for(int Gate:{0,1,0})
    {
        Race.Advance(1.);CHECK(Race.Cross(R,Gate,true,true));
        Race.Advance(.1);CHECK(Race.Cross(P,Gate,true,true));
    }
    CHECK(!Race.ReadPlayerInterval(R,Seconds));
    CHECK(Race.Begin({P,R},P,65,1,0.)&&Race.Cross(P,0,true,true)&&Race.Cross(R,0,true,true));
    CHECK(!Race.ReadPlayerInterval(R,Seconds)&&Race.Find(R)->GateClock.IsEmpty());
    Race.Abort();
    CHECK(Race.Begin({P,R},P,3,3,0.));
    for(int Gate:{0,1,2,0})CHECK(Race.Cross(P,Gate,true,true));
    CHECK(!Race.ReadPlayerLapGap(R,LapGap)&&PlayerIntervalLabel(Race,R)==TEXT("--"));
    CHECK(Race.Cross(R,0,true,true));
    CHECK(Race.ReadPlayerLapGap(R,LapGap)&&LapGap==1&&PlayerIntervalLabel(Race,R)==TEXT("+1L"));
    for(int Gate:{1,2,0})CHECK(Race.Cross(P,Gate,true,true));
    CHECK(Race.ReadPlayerLapGap(R,LapGap)&&LapGap==2&&PlayerIntervalLabel(Race,R)==TEXT("+2L"));
    CHECK(!Race.Cross(R,1,false,true)&&PlayerIntervalLabel(Race,R)==TEXT("+2L"));
    CHECK(Race.Cross(R,1,true,true)&&PlayerIntervalLabel(Race,R)==TEXT("+1L"));
    for(int Gate:{2,0,1})CHECK(Race.Cross(R,Gate,true,true));
    CHECK(!Race.ReadPlayerLapGap(R,LapGap)&&PlayerIntervalLabel(Race,R)==TEXT("0.00"));
    Race.Abort();CHECK(!Race.ReadPlayerLapGap(R,LapGap)&&PlayerIntervalLabel(Race,R)==TEXT("--"));
    // Integer lap gap remains available even when a track exceeds split history capacity.
    CHECK(Race.Begin({P,R},P,65,2,0.)&&Race.Cross(P,0,true,true)&&Race.Cross(R,0,true,true));
    for(int Gate=1;Gate<65;++Gate)CHECK(Race.Cross(P,Gate,true,true));
    CHECK(Race.Cross(P,0,true,true)&&Race.ReadPlayerLapGap(R,LapGap)&&LapGap==1);
    CHECK(PlayerIntervalLabel(Race,R)==TEXT("+1L"));
    FRaceStandingRow Winner{1,1,3,true,128.125},Second{0,2,3,true,129.25};
    CHECK(ReadWinnerGap(Winner,Second,Seconds)&&Seconds==1.125);
    CHECK(!ReadWinnerGap(Winner,Winner,Seconds));
    Second.Finished=false;
    CHECK(!ReadWinnerGap(Winner,Second,Seconds));
    Second.Finished=true;Second.FinishTime=Winner.FinishTime-.1;
    CHECK(!ReadWinnerGap(Winner,Second,Seconds));
    Second.FinishTime=std::numeric_limits<double>::quiet_NaN();
    CHECK(!ReadWinnerGap(Winner,Second,Seconds));
}

void CheckLapGateProgress()
{
    const FGuid P=FGuid::NewGuid(),R=FGuid::NewGuid();
    FRaceDirectorState Race;
    CHECK(!ReadLapGateProgress(Race,nullptr).IsValid());
    for(int Gates:{2,3,5,8,12,16,65})
    {
        CHECK(Race.Begin({P,R},P,Gates,2,1.));
        const auto Sample=[&](int Expected)
        {
            const auto View=ReadLapGateProgress(Race,Race.Find(P));
            CHECK(View.IsValid()&&View.Completed==Expected&&View.Total==Gates);
            CHECK(FMath::IsNearlyEqual(View.Fraction(),double(Expected)/Gates));
        };
        Sample(0);
        CHECK(!Race.Cross(P,0,true,true));Sample(0);
        Race.Advance(1.);CHECK(Race.Cross(P,0,true,true));Sample(0);
        for(int Lap=0;Lap<2;++Lap)
        {
            for(int Gate=1;Gate<Gates;++Gate)
            {
                CHECK(!Race.Cross(P,Gate,false,true));Sample(Gate-1);
                CHECK(!Race.Cross(P,Gate,true,false));Sample(Gate-1);
                CHECK(Race.Cross(R,Race.Find(R)->Checkpoints.GetNextGate(),true,true));Sample(Gate-1);
                CHECK(Race.Cross(P,Gate,true,true));Sample(Gate);
            }
            CHECK(Race.Cross(P,0,true,true));Sample(Lap==0?0:Gates);
        }
        CHECK(Race.GetPhase()==ERacePhase::Finished);
    }
    CHECK(Race.Begin({P,R},P,5,1,0.));
    CHECK(ReadLapGateProgress(Race,Race.Find(P)).Completed==0);
    Race.Abort();CHECK(!ReadLapGateProgress(Race,Race.Find(P)).IsValid());
}
void CheckRaceHUDPresentation()
{
    for(const auto& Size:{FIntPoint(960,540),FIntPoint(1280,720),FIntPoint(1920,1080),FIntPoint(3440,1440),FIntPoint(1024,768),FIntPoint(3840,2160)})
    {
        const auto L=FGreyboxHUDLayout::Resolve(Size.X,Size.Y,0);
        const auto R=FRaceHUDPresentation::Build(L);
        const auto Result=FRaceResultLayout::Build(L);
        CHECK(Result.Frame.Fits(L.Width,L.Height)&&Result.Details.Fits(L.Width,L.Height)&&Result.Standings.Fits(L.Width,L.Height));
        CHECK(!Result.Details.Overlaps(Result.Standings));
        const FRaceHUDRect Rects[]={R.Race,R.Map,R.Checkpoint,R.Conditions,R.Timing,R.Standings,R.Credits,R.Banner,R.Actions[0],R.Actions[1],R.Actions[2],R.Actions[3]};
        for(int32 I=0;I<12;++I)
        {
            CHECK(Rects[I].Fits(L.Width,L.Height));
            for(int32 J=0;J<I;++J)CHECK(!Rects[I].Overlaps(Rects[J]));
        }
    }
    CHECK(FMath::IsNearlyEqual(RaceHUDSpeedKmh(1000),36.,.000001));
    CHECK(RaceHUDSpeedKmh(-10)==0);
    CHECK(RaceHUDSpeedKmh(std::numeric_limits<double>::quiet_NaN())==0);
    CHECK(HUDHealthBand(25,100)==EHUDHealthBand::Critical);
    CHECK(HUDHealthBand(26,100)==EHUDHealthBand::Warning);
    CHECK(HUDHealthBand(50,100)==EHUDHealthBand::Warning);
    CHECK(HUDHealthBand(51,100)==EHUDHealthBand::Healthy);
    CHECK(HUDHealthBand(100,0)==EHUDHealthBand::Critical);
    FRaceDirectorState Race;
    const auto Id=FGuid::NewGuid(),OtherRace=FGuid::NewGuid();
    CHECK(Race.Begin({Id},Id,2,3,0));
    CHECK(ReadLapHUDTiming(Race.Find(Id),0).Current<0);
    Race.Advance(2);CHECK(Race.Cross(Id,0,true,true));
    Race.Advance(4);CHECK(Race.Cross(Id,1,true,true));
    CHECK(ReadLapHUDTiming(Race.Find(Id),Race.GetElapsed()).Current==4);
    Race.Advance(6);CHECK(Race.Cross(Id,0,true,true));
    auto Timing=ReadLapHUDTiming(Race.Find(Id),Race.GetElapsed());
    CHECK(Timing.Current==0&&Timing.Last==10&&Timing.Best==10&&!Timing.HasDelta);
    Race.Advance(4);CHECK(Race.Cross(Id,1,true,true));
    Race.Advance(5);CHECK(Race.Cross(Id,0,true,true));
    Timing=ReadLapHUDTiming(Race.Find(Id),Race.GetElapsed());
    CHECK(Timing.Last==9&&Timing.Best==9&&Timing.HasDelta&&Timing.Delta==-1);
    Race.Advance(5);CHECK(Race.Cross(Id,1,true,true));
    Race.Advance(6);CHECK(Race.Cross(Id,0,true,true));
    Timing=ReadLapHUDTiming(Race.Find(Id),Race.GetElapsed());
    CHECK(Timing.Current<0&&Timing.Last==11&&Timing.Best==9&&Timing.Delta==2);
    CHECK(Race.Find(Id)->Splits.HasDelta&&Race.Find(Id)->Splits.Delta==2.);
    CHECK(Race.Find(Id)->Splits.Best.Last()==9.);
    FRaceDirectorState Splits;
    CHECK(Splits.Begin({Id},Id,3,3,0));
    Splits.Advance(3);CHECK(Splits.Cross(Id,0,true,true));
    CHECK(Splits.Find(Id)->Splits.LastGate==INDEX_NONE);
    Splits.Advance(4);CHECK(!Splits.Cross(Id,2,true,true));
    CHECK(!Splits.Cross(Id,1,false,true));
    CHECK(!Splits.Cross(Id,1,true,false));
    CHECK(Splits.Find(Id)->Splits.Current.IsEmpty());
    CHECK(Splits.Cross(Id,1,true,true));
    CHECK(Splits.Find(Id)->Splits.LastTime==4&&!Splits.Find(Id)->Splits.HasDelta);
    Splits.Advance(3);CHECK(Splits.Cross(Id,2,true,true));
    Splits.Advance(3);CHECK(Splits.Cross(Id,0,true,true));
    CHECK(Splits.Find(Id)->Splits.Best==TArray<double>({4.,7.,10.}));
    Splits.Advance(3);CHECK(Splits.Cross(Id,1,true,true));
    CHECK(Splits.Find(Id)->Splits.HasDelta&&Splits.Find(Id)->Splits.Delta==-1.);
    Splits.Advance(5);CHECK(Splits.Cross(Id,2,true,true));
    CHECK(Splits.Find(Id)->Splits.Delta==1.);
    Splits.Advance(1);CHECK(Splits.Cross(Id,0,true,true));
    CHECK(Splits.Find(Id)->Splits.Best==TArray<double>({3.,8.,9.}));
    Splits.Advance(4);CHECK(Splits.Cross(Id,1,true,true));
    CHECK(Splits.Find(Id)->Splits.Delta==1.);
    Splits.Abort();CHECK(Splits.Begin({Id},Id,3,3,0));
    CHECK(Splits.Find(Id)->Splits.Best.IsEmpty());
    FRaceSplitTiming Large;
    Large.Cross(1,65,1.);
    CHECK(Large.Current.IsEmpty()&&Large.LastGate==INDEX_NONE);
    FRaceHUDFinishCue FinishCue;
    auto Finish=FinishCue.Sample(Id,Race,Race.Find(Id),100.);
    CHECK(Finish.Kind==EFinishPresentation::Victory&&Finish.Reveal==0.&&Finish.Accent==1.);
    Finish=FinishCue.Sample(Id,Race,Race.Find(Id),100.3);
    CHECK(Finish.Reveal>0.&&Finish.Reveal<1.&&Finish.Accent<1.);
    Finish=FinishCue.Sample(Id,Race,Race.Find(Id),102.);
    CHECK(Finish.Reveal==1.&&Finish.Accent>=.6);
    CHECK(FinishCue.Sample(OtherRace,Race,Race.Find(Id),102.).Reveal==0.);
    CHECK(FinishCue.Sample(OtherRace,Race,Race.Find(Id),101.).Reveal==0.);
    CHECK(FinishCue.Sample(Id,Splits,Splits.Find(Id),103.).Kind==EFinishPresentation::None);
    CHECK(FinishCue.Sample(Id,Race,nullptr,103.).Kind==EFinishPresentation::None);
    for(int32 Rank=1;Rank<=4;++Rank)
    {
        FRaceDirectorState FinishRace;
        const TArray<FGuid> FinishGrid={Id,FGuid::NewGuid(),FGuid::NewGuid(),FGuid::NewGuid()};
        CHECK(FinishRace.Begin(FinishGrid,Id,2,1,0.));
        for(int32 I=1;I<Rank;++I)
        {
            CHECK(FinishRace.Cross(FinishGrid[I],0,true,true));
            FinishRace.Advance(1.);CHECK(FinishRace.Cross(FinishGrid[I],1,true,true));
            FinishRace.Advance(1.);CHECK(FinishRace.Cross(FinishGrid[I],0,true,true));
        }
        CHECK(FinishRace.Cross(Id,0,true,true));FinishRace.Advance(1.);
        CHECK(FinishRace.Cross(Id,1,true,true));FinishRace.Advance(1.);
        CHECK(FinishRace.Cross(Id,0,true,true));
        CHECK(FinishCue.Sample(Id,FinishRace,FinishRace.Find(Id),104.).Kind==static_cast<EFinishPresentation>(Rank));
        TArray<FRacePodiumSlot> Podium;
        CHECK(BuildConfirmedPodium(FinishRace,FinishGrid,1,Podium));
        CHECK(Podium.Num()==3&&Podium[0].Rank==2&&Podium[1].Rank==1&&Podium[2].Rank==3);
        int32 Confirmed=0,PlayerSlots=0;
        for(const auto& Place:Podium)
        {
            CHECK(Place.Confirmed()==(Place.Rank<=Rank));
            if(Place.Confirmed())
            {
                ++Confirmed;
                if(Place.Slot==0)++PlayerSlots;
                CHECK(Place.FinishTime==FinishRace.Find(FinishGrid[Place.Slot])->FinishTime);
            }
            else CHECK(Place.Slot==INDEX_NONE&&Place.FinishTime<0);
        }
        CHECK(Confirmed==FMath::Min(Rank,3)&&PlayerSlots==(Rank<=3?1:0));
        CHECK(!BuildConfirmedPodium(FinishRace,{Id,Id,FinishGrid[2],FinishGrid[3]},1,Podium));
        CHECK(Podium.Num()==3);
    }
    FRaceHUDRankCue Cue;
    CHECK(Cue.Sample(Id,4,4,1,true)==0);
    CHECK(Cue.Sample(Id,2,4,2,true)==2);
    CHECK(Cue.Sample(Id,2,4,3,true)==2);
    CHECK(Cue.Sample(Id,2,4,4,true)==0);
    CHECK(Cue.Sample(Id,3,4,5,true)==-1);
    CHECK(Cue.Sample(OtherRace,1,4,0,true)==0);
    CHECK(Cue.Sample(OtherRace,1,4,1,false)==0);
    CHECK(Cue.Sample(OtherRace,3,4,1,true)==0);
    FRaceDirectorState StandingsRace;
    const auto RivalA=FGuid::NewGuid(),RivalB=FGuid::NewGuid(),RivalC=FGuid::NewGuid();
    const TArray<FGuid> Grid={Id,RivalA,RivalB,RivalC};
    TArray<FRaceStandingRow> Rows;
    CHECK(StandingsRace.Begin(Grid,Id,2,3,3));
    CHECK(ReadRaceHUDSignal(StandingsRace,StandingsRace.Find(Id),3)==ERaceHUDSignal::Countdown);
    FRaceDirectorState StartRace;
    CHECK(!ReadStartLights(StartRace).Visible);
    CHECK(StartRace.Begin({Id},Id,2,3,3.));
    auto Lights=ReadStartLights(StartRace);
    CHECK(Lights.Visible&&!Lights.Green&&Lights.Number==3&&Lights.Lit==1&&Lights.Progress==0.);
    StartRace.Advance(.5);Lights=ReadStartLights(StartRace);
    CHECK(Lights.Lit==1&&Lights.Accent<1.&&Lights.Accent>=.6);
    StartRace.Advance(.5);Lights=ReadStartLights(StartRace);
    CHECK(Lights.Lit==2&&Lights.Number==2&&Lights.Accent==1.);
    StartRace.Advance(1.);Lights=ReadStartLights(StartRace);
    CHECK(Lights.Lit==3&&Lights.Number==1&&!Lights.Green);
    StartRace.Advance(1.);Lights=ReadStartLights(StartRace);
    CHECK(Lights.Green&&Lights.Visible&&Lights.Lit==3&&Lights.Progress==1.);
    StartRace.Advance(.5);Lights=ReadStartLights(StartRace);
    CHECK(Lights.Green&&Lights.Progress<1.&&Lights.Progress>0.);
    StartRace.Advance(.75);CHECK(!ReadStartLights(StartRace).Visible);
    StartRace.Abort();CHECK(!ReadStartLights(StartRace).Visible);
    CHECK(StartRace.Begin({Id},Id,2,3,3.));
    CHECK(ReadStartLights(StartRace).Lit==1);
    CHECK(BuildHUDStandings(StandingsRace,Grid,3,Rows));
    TArray<FRacePodiumSlot> EarlyPodium;
    CHECK(!BuildConfirmedPodium(StandingsRace,Grid,3,EarlyPodium)&&EarlyPodium.IsEmpty());
    CHECK(Rows.Num()==4&&Rows[0].Slot==0&&Rows[3].Rank==4);
    CHECK(!BuildHUDStandings(StandingsRace,{Id,Id,RivalB,RivalC},3,Rows));
    StandingsRace.Advance(3);
    CHECK(ReadRaceHUDSignal(StandingsRace,StandingsRace.Find(Id),3)==ERaceHUDSignal::Go);
    StandingsRace.Advance(2);
    CHECK(ReadRaceHUDSignal(StandingsRace,StandingsRace.Find(Id),3)==ERaceHUDSignal::None);
    CHECK(StandingsRace.Cross(RivalA,0,true,true));
    CHECK(BuildHUDStandings(StandingsRace,Grid,3,Rows));
    CHECK(Rows[0].Slot==1&&Rows[1].Slot==0);
    CHECK(StandingsRace.Cross(Id,0,true,true));
    for(int32 I=0;I<2;++I)
    {
        StandingsRace.Advance(3);CHECK(StandingsRace.Cross(Id,1,true,true));
        StandingsRace.Advance(3);CHECK(StandingsRace.Cross(Id,0,true,true));
    }
    CHECK(ReadRaceHUDSignal(StandingsRace,StandingsRace.Find(Id),3)==ERaceHUDSignal::FinalLap);
    StandingsRace.Advance(2.5);
    CHECK(ReadRaceHUDSignal(StandingsRace,StandingsRace.Find(Id),3)==ERaceHUDSignal::None);
    FDriverSelection PortraitSelection;
    PortraitSelection.Initialize(TEXT("D01"));
    CHECK(FString(PortraitSelection.GetDisplay().Name)==TEXT("Pippo „Sandfuchs“ Vance"));
    CHECK(FString(HUDDriverShortName(TEXT("D01")))==TEXT("Pippo"));
    CHECK(FString(DriverPortraitPath(PortraitSelection.GetProfile().Id))==TEXT("DriverPortraits/D01.jpg"));
    for(int32 I=1;I<12;++I) CHECK(!DriverPortraitPath(DriverProfiles[I].Id));
    CHECK(!DriverPortraitPath(TEXT("../D01")));
    CHECK(FString(HUDDriverShortName(TEXT("D04")))==TEXT("GameBlamer"));
    CHECK(FString(HUDDriverShortName(TEXT("D99")))==TEXT("--"));
    CHECK(BuildHUDStandings(StandingsRace,Grid,3,Rows));
    for(const auto& Row:Rows)CHECK(!Row.Finished&&Row.FinishTime<0);
    StandingsRace.Advance(3);CHECK(StandingsRace.Cross(Id,1,true,true));
    StandingsRace.Advance(3);CHECK(StandingsRace.Cross(Id,0,true,true));
    CHECK(StandingsRace.GetPhase()==ERacePhase::Finished);
    CHECK(BuildHUDStandings(StandingsRace,Grid,3,Rows));
    CHECK(Rows[0].Slot==0&&Rows[0].Finished&&Rows[0].FinishTime==StandingsRace.GetElapsed());
    for(int32 I=1;I<4;++I)CHECK(!Rows[I].Finished&&Rows[I].FinishTime<0);
    StandingsRace.Advance(100);
    CHECK(BuildHUDStandings(StandingsRace,Grid,3,Rows)&&Rows[0].FinishTime==StandingsRace.GetElapsed());
}
void CheckMenuVehiclePerformance()
{
    for(int32 W=1;W<=12;++W)for(int32 V=1;V<=12;++V)for(int32 D=1;D<=12;++D)
    {
        const auto World=FString::Printf(TEXT("P%02d"),W),Vehicle=FString::Printf(TEXT("V%02d"),V),Driver=FString::Printf(TEXT("D%02d"),D);
        FMenuVehiclePerformance Current,Next;
        FVehicleUpgrades U;
        CHECK(ReadMenuVehiclePerformance(World,Vehicle,Driver,U,Current));
        for(int32 I=0;I<6;++I)CHECK(MenuPerformanceValue(Current,I)>0);
        FWorldDriveProfile Surface;CHECK(ResolveWorldDrive(World,Vehicle,Surface));
        const auto T=ApplyDriverDrive(ComposeDriveTuning({},Surface,U),FindDriver(Driver));
        CHECK(FMath::IsNearlyEqual(Current.SpeedKmh,T.MaxSpeed*.036,.000001));
        CHECK(FMath::IsNearlyEqual(Current.Acceleration,T.Acceleration/100.,.000001));
        CHECK(Current.Grip==T.Grip&&Current.Brake==T.Brake/100.);
        for(int32 I=0;I<4;++I)
        {
            FVehicleUpgrades Preview;
            CHECK(PreviewNextUpgrade(U,static_cast<EUpgradeCategory>(I),Preview));
            CHECK(U.Levels[I]==0&&Preview.Levels[I]==1);
            CHECK(ReadMenuVehiclePerformance(World,Vehicle,Driver,Preview,Next));
            for(int32 J=0;J<6;++J)
            {
                const double Ratio=((I==0&&(J==0||J==1))||(I==1&&J==2)||(I==2&&J==4))?1.1:((I==3&&J==5)?1./1.1:1.);
                CHECK(FMath::IsNearlyEqual(MenuPerformanceValue(Next,J),MenuPerformanceValue(Current,J)*Ratio,.000001));
            }
        }
        U.Levels[3]=5;
        CHECK(ReadMenuVehiclePerformance(World,Vehicle,Driver,U,Next));
        CHECK(FMath::IsNearlyEqual(Next.IncomingPercent,100./1.5,.000001));
        FVehicleUpgrades Preview;
        CHECK(!PreviewNextUpgrade(U,EUpgradeCategory::Defense,Preview));
    }
    FMenuVehiclePerformance Invalid;
    CHECK(!ReadMenuVehiclePerformance(TEXT("P99"),TEXT("V01"),TEXT("D01"),{},Invalid));
    CHECK(!ReadMenuVehiclePerformance(TEXT("P01"),TEXT("V01"),TEXT("D99"),{},Invalid));
}
void CheckMenuCatalogStrip()
{
    TArray<FCareerOverviewRow> Rows;
    for(int32 I=0;I<12;++I)
        Rows.Add(MakeCareerOverviewRow(I==0?50:0,I<3,I<2));
    TArray<FMenuCatalogCell> Cells;
    for(int32 Selected=0;Selected<12;++Selected)
        for(auto Kind:{EMenuCatalogKind::Vehicle,EMenuCatalogKind::World,EMenuCatalogKind::Free})
        {
            CHECK(BuildMenuCatalogStrip(Rows,Kind,Selected,Cells)&&Cells.Num()==12);
            for(int32 I=0;I<12;++I)
            {
                CHECK(Cells[I].Index==I&&Cells[I].Selected==(I==Selected));
                const auto Expected=Kind==EMenuCatalogKind::Free?EMenuCatalogState::Free:
                    Kind==EMenuCatalogKind::Vehicle?(I<2?EMenuCatalogState::Owned:I==2?EMenuCatalogState::Available:EMenuCatalogState::Locked):
                    I==0?EMenuCatalogState::Qualified:I<3?EMenuCatalogState::Available:EMenuCatalogState::Locked;
                CHECK(Cells[I].State==Expected);
            }
        }
    CHECK(!BuildMenuCatalogStrip(Rows,EMenuCatalogKind::Vehicle,-1,Cells));
    CHECK(!BuildMenuCatalogStrip({},EMenuCatalogKind::World,0,Cells));
    CHECK(BuildMenuCatalogStrip({},EMenuCatalogKind::Free,0,Cells)&&Cells.Num()==12);
}
void CheckMenuLoadoutDetails()
{
    for(const auto& P:DriverProfiles)
    {
        const int32 Values[]={P.Acceleration,P.TopSpeed,P.Handling,P.Offense,P.WeaponStrength,P.Defense};
        for(int32 I=0;I<6;++I)
        {
            FDriverAttributeBar B;
            CHECK(DriverAttributeAt(P,I,B));
            CHECK(B.Percent==Values[I]);
            CHECK(B.Start>=0&&B.Start+B.Width<=1&&B.Width>=0);
            CHECK(FMath::IsNearlyEqual(B.Width,FMath::Abs(Values[I])/60.,.000001));
            CHECK(B.Percent<0?B.Start<.5:B.Start==.5);
        }
        FDriverAttributeBar B;CHECK(!DriverAttributeAt(P,6,B));
    }
    for(const auto& V:VehicleLoadouts)
    {
        FVehicleActionState S;CHECK(S.Initialize(V.VehicleId));
        const TCHAR* Buttons[]={TEXT("X"),TEXT("B"),TEXT("Y"),TEXT("A")};
        for(int32 I=0;I<4;++I)
        {
            const auto Slot=static_cast<EActionSlot>(I);
            FMenuActionDetail D;CHECK(ResolveMenuActionDetail(V.VehicleId,Slot,D));
            CHECK(FString(D.Name)==FString(ActionId(V,Slot)));
            CHECK(FString(D.Button)==FString(Buttons[I]));
            CHECK(D.BaseCapacity==S.GetCapacity(Slot));
            CHECK(D.BaseCooldown==S.GetCooldownDuration(Slot));
            CHECK(D.EffectDuration==FindEffect(V.VehicleId,Slot)->DurationSeconds);
        }
    }
    FMenuActionDetail D;
    CHECK(!ResolveMenuActionDetail(TEXT("V13"),EActionSlot::Forward,D));
    CHECK(!ResolveMenuActionDetail(TEXT("V01"),EActionSlot::Count,D));
}
void CheckMinimapPlayerMarker()
{
    FMinimapProjection Map;
    FVector2D Marker(7,8);
    bool Clamped=true;
    CHECK(!Map.ProjectPlayerMarker(FVector::ZeroVector,7.,Marker,Clamped));
    CHECK(Marker.X==7&&Marker.Y==8&&Clamped);
    for(int I=1;I<=12;++I)
    {
        const auto Id=FString::Printf(TEXT("P%02d"),I);
        FTrackDefinition D;FTrackRoadPlan Road;
        CHECK(ResolveDefinedWorld(Id,D)&&BuildTrackRoadPlan(D,Road));
        TArray<FVector> Extents=D.GetNodes();Extents.Append(Road.LeftEdge);Extents.Append(Road.RightEdge);
        CHECK(FMinimapProjection::Build(Extents,{124,125},{210,176},Map));
        for(const auto& P:Extents)
        {
            FVector2D Exact;
            CHECK(Map.Project(P,Exact)&&Map.ProjectPlayerMarker(P,7.,Marker,Clamped));
            CHECK(!Clamped&&Marker.X==Exact.X&&Marker.Y==Exact.Y);
        }
        // Sample 24 bearings well outside the map, including all cardinal
        // directions. The clipped marker stays on the correct center ray.
        for(int Angle=0;Angle<360;Angle+=15)
        {
            const auto Heading=FRotator(0,Angle,0).Vector();
            const double X=Heading.X,Y=Heading.Y;
            const FVector P(Map.WorldCenter.X+X*300./Map.Scale,Map.WorldCenter.Y+Y*300./Map.Scale,120.);
            CHECK(!Map.Project(P,Marker));
            CHECK(Map.ProjectPlayerMarker(P,7.,Marker,Clamped)&&Clamped);
            const auto Delta=Marker-Map.ScreenCenter;
            CHECK(FMath::Abs(Delta.X)<=Map.HalfExtent.X-7.+1.e-8&&FMath::Abs(Delta.Y)<=Map.HalfExtent.Y-7.+1.e-8);
            CHECK(FMath::IsNearlyEqual(FMath::Abs(Delta.X),Map.HalfExtent.X-7.,1.e-8)||
                FMath::IsNearlyEqual(FMath::Abs(Delta.Y),Map.HalfExtent.Y-7.,1.e-8));
            CHECK(FMath::IsNearlyEqual(Delta.X*X+Delta.Y*Y,0.,1.e-8));
            CHECK(Delta.X*Y-Delta.Y*X>0.);
        }
        const FVector Center(Map.WorldCenter.X,Map.WorldCenter.Y,120.);
        CHECK(Map.ProjectPlayerMarker(Center,7.,Marker,Clamped)&&!Clamped);
        CHECK(Marker.X==124&&Marker.Y==125);
        CHECK(!Map.ProjectPlayerMarker(Center,88.,Marker,Clamped));
        CHECK(!Map.ProjectPlayerMarker(FVector(std::numeric_limits<double>::quiet_NaN(),0,0),7.,Marker,Clamped));
        CHECK(Marker.X==124&&Marker.Y==125&&!Clamped);
    }
}
void CheckMenuCircuitPreview()
{
    FMenuCircuitPreview Preview;
    const auto Inside=[](const FVector2D& P)
    {return !P.ContainsNaN()&&P.X>=.09999&&P.Y>=.09999&&P.X<=.90001&&P.Y<=.90001;};
    const auto Distance=[](FVector2D A,FVector2D B){return std::hypot(A.X-B.X,A.Y-B.Y);};
    CHECK(!Preview.Select(TEXT("")));
    for(int I=1;I<=12;++I)
    {
        const auto Id=FString::Printf(TEXT("P%02d"),I);
        FTrackDefinition D;
        CHECK(ResolveDefinedWorld(Id,D)&&Preview.Select(Id));
        CHECK(Preview.Outline.Num()==D.GetNodes().Num()&&Preview.World==Id);
        CHECK(Preview.LengthMeters==FMath::RoundToInt(D.GetLength()/100.));
        CHECK(Inside(Preview.Start)&&Preview.Forward.Y<-.99);
        CHECK(FString(Preview.Terrain())!=TEXT("--"));
        // Compare against the actual collision plan, with the same outer-road
        // fit as in the race HUD. P09-P12 have fixed blockers; P01-P08 do not.
        const int32 Counts[]={0,0,0,0,0,0,0,0,2,3,4,4};
        FTrackRoadPlan Road;
        TArray<FDefinedTrackObstacle> Obstacles;
        CHECK(BuildTrackRoadPlan(D,Road));
        CHECK(BuildDefinedTrackObstacles(D,Road,DefinedWorldZones(Id),Obstacles));
        CHECK(Preview.Blockers.Num()==Counts[I-1]&&Preview.Blockers.Num()==Obstacles.Num());
        TArray<FVector> Extents=D.GetNodes();
        Extents.Append(Road.LeftEdge);Extents.Append(Road.RightEdge);
        FMinimapProjection Map;
        CHECK(FMinimapProjection::Build(Extents,{.5,.5},{.80,.80},Map));
        for(int32 J=0;J<Obstacles.Num();++J)
        {
            FVector2D Expected;
            CHECK(Map.Project(Obstacles[J].Center,Expected));
            CHECK(Inside(Preview.Blockers[J])&&Distance(Preview.Blockers[J],Expected)<1.e-9);
            for(int32 K=0;K<J;++K)CHECK(Distance(Preview.Blockers[J],Preview.Blockers[K])>1.e-5);
        }
        const auto* Cached=&Preview.Outline[0];
        const auto* CachedBlocker=Preview.Blockers.IsEmpty()?nullptr:&Preview.Blockers[0];
        CHECK(Preview.Select(Id)&&Cached==&Preview.Outline[0]);
        if(CachedBlocker)CHECK(CachedBlocker==&Preview.Blockers[0]);
        double Total=0.,Highlight=0.,ZoneLength=0.;
        for(int J=0;J<Preview.Outline.Num();++J)
        {
            CHECK(Inside(Preview.Outline[J]));
            Total+=Distance(Preview.Outline[J],Preview.Outline[(J+1)%Preview.Outline.Num()]);
        }
        for(const auto& Stroke:Preview.Strokes)
        {
            CHECK(Inside(Stroke.A)&&Inside(Stroke.B));
            Highlight+=Distance(Stroke.A,Stroke.B);
        }
        for(const auto& Zone:DefinedWorldZones(Id))ZoneLength+=Zone.End-Zone.Start;
        CHECK(FMath::IsNearlyEqual(Highlight/Total,ZoneLength/D.GetLength(),1.e-6));
        CHECK(FMath::IsNearlyEqual(Distance(Preview.Start,Preview.Outline[0])/Total,
            D.GetGateDistances()[0]/D.GetLength(),1.e-6));
    }
    CHECK(Preview.Select(TEXT("P01"))&&Preview.Strokes.IsEmpty()&&Preview.Blockers.IsEmpty());
    CHECK(Preview.Select(TEXT("P12"))&&Preview.Blockers.Num()==4);
    CHECK(!Preview.Select(TEXT("P99"))&&Preview.Outline.IsEmpty()&&Preview.Strokes.IsEmpty()&&Preview.Blockers.IsEmpty());
    CHECK(Preview.LengthMeters==0);
    CHECK(!Preview.Select(TEXT("P99"))&&Preview.Blockers.IsEmpty());
    CHECK(Preview.Select(TEXT("P01"))&&Preview.Strokes.IsEmpty()&&Preview.Blockers.IsEmpty());
}

void CheckMenuChassisPreview()
{
    for(int32 I=0;I<12;++I)
    {
        TArray<FMenuChassisPart> P;
        CHECK(BuildMenuChassisPreview(VehicleLoadouts[I].VehicleId,P));
        CHECK(P.Num()>0&&P.Num()<=PrototypeChassisPartLimit);
        double Z=-10000;
        for(const auto& Part:P)
        {
            CHECK(Part.W>0&&Part.H>0);
            CHECK(Part.X-Part.W*.5>=0&&Part.X+Part.W*.5<=1);
            CHECK(Part.Y-Part.H*.5>=0&&Part.Y+Part.H*.5<=1);
            CHECK(Part.Z>=Z);Z=Part.Z;
            CHECK(!Part.Color.ContainsNaN());
        }
        const auto Color=MenuWorldColor(I);
        CHECK(Color.X>=0&&Color.X<=1&&Color.Y>=0&&Color.Y<=1&&Color.Z>=0&&Color.Z<=1);
    }
    TArray<FMenuChassisPart> P;
    CHECK(!BuildMenuChassisPreview(TEXT("V13"),P));
}
void CheckPrototypeChassis()
{
    const int32 Wheels[]={4,2,8,0,4,0,6,0,4,4,4,4};
    const int32 Tracks[]={0,0,0,2,0,0,0,6,0,0,0,0};
    const int32 Thrusters[]={0,0,0,0,2,4,0,0,0,0,12,0};
    for(int32 I=0;I<12;++I)
    {
        FPrototypeChassis P;CHECK(BuildPrototypeChassis(VehicleLoadouts[I].VehicleId,P));
        FChassisFinishProfile Finish;
        CHECK(ResolveChassisFinishProfile(VehicleLoadouts[I].VehicleId,Finish));
        CHECK(P.Parts.Num()>6&&P.Parts.Num()<=PrototypeChassisPartLimit);
        int32 W=0,T=0,J=0,M=0,H=0,C=0,K=0,Hubs=0,Plates=0,Front=0,Rear=0;
        for(const auto& Part:P.Parts)
        {
            const auto Material=ChassisPartFinish(P,Finish,Part.Color);
            CHECK(!Material.Tint.ContainsNaN()&&Material.Tint.X>=0&&Material.Tint.X<=1&&Material.Tint.Y>=0&&Material.Tint.Y<=1&&Material.Tint.Z>=0&&Material.Tint.Z<=1);
            CHECK(Material.Roughness>=0&&Material.Roughness<=1&&Material.Metallic>=0&&Material.Metallic<=1);
            if(Part.Color==EChassisColor::Body)CHECK(FVector::DistSquared2D(Material.Tint,P.MainColor)==0&&Material.Tint.Z==P.MainColor.Z);
            CHECK(!Part.Location.ContainsNaN()&&!Part.Size.ContainsNaN());
            CHECK(Part.Size.X>0&&Part.Size.Y>0&&Part.Size.Z>0);
            CHECK(FMath::Abs(Part.Location.X)<=110&&FMath::Abs(Part.Location.Y)<=90);
            CHECK(FMath::Abs(Part.Location.Z)<=100);
            W+=Part.Role==EChassisRole::Wheel;T+=Part.Role==EChassisRole::Track;
            J+=Part.Role==EChassisRole::Thruster;M+=Part.Role==EChassisRole::Marker;
            H+=Part.Role==EChassisRole::Hull;C+=Part.Role==EChassisRole::Cabin;
            K+=Part.Role==EChassisRole::Skid;
            Hubs+=Part.Role==EChassisRole::WheelHub;Plates+=Part.Role==EChassisRole::TrackPlate;
            if(Part.Role==EChassisRole::Headlamp){++Front;CHECK(Part.Location.X>0&&Part.Color==EChassisColor::Headlamp);}
            if(Part.Role==EChassisRole::Taillamp){++Rear;CHECK(Part.Location.X<0&&Part.Color==EChassisColor::Taillamp);}
        }
        CHECK(W==Wheels[I]&&T==Tracks[I]&&J==Thrusters[I]);
        CHECK(Hubs==W&&Plates==T&&Front==2&&Rear==2);
        CHECK(M==1&&H>=1&&C==1&&K==(I==1?2:0));
        CHECK(P.MainColor.X>=0&&P.MainColor.X<=1&&P.AccentColor.Y>=0&&P.AccentColor.Y<=1);
    }
    FChassisFinishProfile Sand,Hover,Neon;
    CHECK(ResolveChassisFinishProfile(TEXT("V01"),Sand)&&ResolveChassisFinishProfile(TEXT("V06"),Hover)&&ResolveChassisFinishProfile(TEXT("V12"),Neon));
    CHECK(Sand.BodyRoughness>Neon.BodyRoughness&&Hover.BodyMetallic>Sand.BodyMetallic);
    CHECK(!ResolveChassisFinishProfile(TEXT("V99"),Sand));
    FPrototypeChassis P;CHECK(BuildPrototypeChassis(TEXT("V11"),P));
    const auto Count=P.Parts.Num();
    CHECK(!BuildPrototypeChassis(TEXT("V13"),P));CHECK(P.Parts.Num()==Count);
}
void CheckActions()
{
    std::set<std::string> Ids;
    for(const auto& Loadout:VehicleLoadouts)
    {
        FVehicleActionState A;
        CHECK(A.Initialize(Loadout.VehicleId));
        CHECK(A.SetFireRate(2));
        CHECK(!A.CanActivate(EActionSlot::Forward));
        A.SetActive(true);
        CHECK(!A.SetFireRate(1));
        for(int32 I=0;I<4;++I)
        {
            const auto Slot=static_cast<EActionSlot>(I);
            const int32 Capacity=A.GetCapacity(Slot);
            const double Duration=A.GetCooldownDuration(Slot);
            CHECK(Capacity>0 && Duration>0);
            CHECK(Ids.insert(ActionId(Loadout,Slot)).second);
            CHECK(A.GetCharges(Slot)==Capacity);
            for(int32 N=0;N<Capacity;++N)
            {
                CHECK(A.TryActivate(Slot)!=nullptr);
                CHECK(!A.CanActivate(Slot));
                CHECK(A.GetCharges(Slot)==Capacity-N-1);
                CHECK(A.GetRemaining(Slot)==Duration);
                A.Advance(Duration);
            }
            CHECK(!A.CanActivate(Slot));
            CHECK(A.Refill(Slot,999)==Capacity);
            CHECK(A.CanActivate(Slot));
        }
        CHECK(A.GetCapacity(EActionSlot::Count)==0);
        CHECK(A.TryActivate(EActionSlot::Count)==nullptr);
        A.SetActive(false);
        CHECK(A.Refill(EActionSlot::Forward,1)==0);
    }
    CHECK(Ids.size()==48);
    FVehicleActionState Invalid;
    CHECK(!Invalid.Initialize("unknown"));
    CHECK(Invalid.GetCapacity(EActionSlot::Forward)==0);
}
void CheckCheckpoints()
{
    for(int32 Gates=2;Gates<=12;++Gates)
        for(int32 Laps=1;Laps<=5;++Laps)
        {
            FRaceCheckpointState C;
            CHECK(C.Initialize(Gates,Laps));
            CHECK(!C.Cross(1,true,true));
            CHECK(!C.Cross(0,false,true));
            CHECK(!C.Cross(0,true,false));
            CHECK(C.Cross(0,true,true));
            CHECK(C.GetCompletedLaps()==0);
            for(int32 L=1;L<=Laps;++L)
            {
                for(int32 G=1;G<Gates;++G)
                {
                    CHECK(!C.Cross((G+1)%Gates,true,true));
                    CHECK(C.Cross(G,true,true));
                }
                CHECK(C.Cross(0,true,true));
                CHECK(C.GetCompletedLaps()==L);
                CHECK(C.IsFinished()==(L==Laps));
            }
            CHECK(!C.Cross(1,true,true));
            CHECK(C.GetProgress()==int64(Laps)*Gates+1);
        }
}
void CheckGarageMenu()
{
    FCareerGarageMenu G;G.Open(0);
    const auto Press=[&](bool U,bool D,bool L,bool R,bool A,bool B)
    {G.Update(false,false,false,false,false,false);return G.Update(U,D,L,R,A,B);};
    CHECK(G.Update(false,false,false,false,true,false)==EGarageMenuCommand::None);
    CHECK(Press(false,false,true,false,false,false)==EGarageMenuCommand::None);
    CHECK(G.VehicleId()==TEXT("V12")&&G.HomeWorldId()==TEXT("P12"));
    CHECK(Press(false,false,false,true,false,false)==EGarageMenuCommand::None);
    CHECK(G.VehicleId()==TEXT("V01"));
    CHECK(Press(false,false,false,false,true,false)==EGarageMenuCommand::BuyVehicle);
    CHECK(G.Update(false,false,false,false,true,false)==EGarageMenuCommand::None);
    for(int32 I=1;I<=4;++I)
    {
        Press(false,true,false,false,false,false);CHECK(G.GetRow()==I);
        CHECK(Press(false,false,false,false,true,false)==EGarageMenuCommand::BuyUpgrade);
        Press(false,false,false,true,false,false);CHECK(G.VehicleId()==TEXT("V01"));
    }
    CHECK(Press(false,false,false,false,false,true)==EGarageMenuCommand::Back);
    FCareerRaceSetup S;S.EnableGarage();
    const auto Allowed=[](const FString&,const FString&){return true;};
    CHECK(S.Initialize(Allowed));
    S.Update(false,false,false,false,false,false,Allowed);
    S.Update(true,false,false,false,false,false,Allowed);
    CHECK(S.GetRow()==3&&S.RowCount()==4);
    S.Update(false,false,false,false,false,false,Allowed);
    CHECK(S.Update(false,false,false,false,true,false,Allowed)==ECareerSetupCommand::Garage);
    S.RequireRelease();
    CHECK(S.Update(false,false,false,false,true,false,Allowed)==ECareerSetupCommand::None);
    CHECK(S.WorldId()==TEXT("P12")&&S.VehicleId()==TEXT("V01"));
    CHECK(S.Resume(TEXT("P04"),TEXT("V07"),Allowed));
    CHECK(S.WorldId()==TEXT("P04")&&S.VehicleId()==TEXT("V07")&&S.GetRow()==0);
    CHECK(S.Update(false,false,false,false,true,false,Allowed)==ECareerSetupCommand::None);
    const auto Limited=[](const FString& W,const FString& V)
    {return (W==TEXT("P01")||W==TEXT("P02"))&&V==TEXT("V01");};
    CHECK(S.Resume(TEXT("P04"),TEXT("V07"),Limited));
    CHECK(S.WorldId()==TEXT("P02")&&S.VehicleId()==TEXT("V01"));
    CHECK(S.RowCount()==4);
}
void CheckCareerTrackRecords()
{
    FCareerTrackRecords Records;
    CHECK(Records.IsValid()&&Records.Finishes==0);
    FRecordedRaceTiming Timing;
    CHECK(MakeRecordedRaceTiming(1,63.125,TArray<double>{20.125,21.,21.},Timing));
    CHECK(Timing.RaceMs==63125&&Timing.BestLapMs==20125);
    CHECK(Records.Record(Timing));
    CHECK(Records.Finishes==1&&Records.Wins==1&&Records.Podiums==1&&Records.TotalRaceMs==63125);
    CHECK(MakeRecordedRaceTiming(3,62.,TArray<double>{20.,20.,20.},Timing)&&Records.Record(Timing));
    CHECK(MakeRecordedRaceTiming(4,70.,TArray<double>{19.,25.,25.},Timing)&&Records.Record(Timing));
    CHECK(Records.Finishes==3&&Records.Wins==1&&Records.Podiums==2);
    CHECK(Records.BestRaceMs==62000&&Records.BestLapMs==19000&&Records.TotalRaceMs==195125);
    CHECK(!MakeRecordedRaceTiming(0,60.,TArray<double>{20.,20.,20.},Timing));
    CHECK(!MakeRecordedRaceTiming(5,60.,TArray<double>{20.,20.,20.},Timing));
    CHECK(!MakeRecordedRaceTiming(1,59.,TArray<double>{20.,20.,20.},Timing));
    CHECK(!MakeRecordedRaceTiming(1,60.,TArray<double>{20.,20.},Timing));
    CHECK(!MakeRecordedRaceTiming(1,60.,TArray<double>{20.,0.,20.},Timing));
    CHECK(!MakeRecordedRaceTiming(1,60.,TArray<double>{20.,std::numeric_limits<double>::quiet_NaN(),20.},Timing));
    CHECK(!MakeRecordedRaceTiming(1,std::numeric_limits<double>::infinity(),TArray<double>{20.,20.,20.},Timing));
    CHECK(!MakeRecordedRaceTiming(1,86401.,TArray<double>{20.,20.,20.},Timing));
    CHECK(!Records.Record({1,1,100})&&Records.Finishes==3);
    auto Bad=Records;Bad.Podiums=4;CHECK(!Bad.IsValid());
    Bad=Records;Bad.TotalRaceMs=1;CHECK(!Bad.IsValid());
    Bad=Records;Bad.BestLapMs=0;CHECK(!Bad.IsValid());
    FCareerTrackRecords Full;
    Full.Finishes=MaxRecordedRaces;Full.BestRaceMs=60000;Full.BestLapMs=20000;
    Full.TotalRaceMs=int64(Full.Finishes)*60000;
    CHECK(Full.IsValid()&&!Full.Record(Timing));
    CHECK(Full.Finishes==MaxRecordedRaces);
    FSavedLapSplits Split;
    CHECK(Split.IsValid()&&Split.LapMs()==0);
    CHECK(MakeSavedLapSplits(7,{4.,7.,10.},10000,Split));
    CHECK(Split.Matches(7,3)&&Split.LapMs()==10000);
    CHECK(!Split.Matches(8,3)&&!Split.Matches(7,4));
    int32 SplitDelta=123;
    CHECK(ReadSavedSplitDelta(Split,7,3,1,3.5,SplitDelta)&&SplitDelta==-500);
    CHECK(ReadSavedSplitDelta(Split,7,3,2,7.25,SplitDelta)&&SplitDelta==250);
    CHECK(ReadSavedSplitDelta(Split,7,3,0,10.,SplitDelta)&&SplitDelta==0);
    CHECK(!ReadSavedSplitDelta(Split,8,3,1,3.,SplitDelta)&&SplitDelta==0);
    CHECK(!ReadSavedSplitDelta(Split,7,3,3,3.,SplitDelta));
    CHECK(!MakeSavedLapSplits(7,{4.,3.,10.},10000,Split));
    CHECK(!MakeSavedLapSplits(7,{4.,7.,10.},9999,Split));
    CHECK(!MakeSavedLapSplits(7,{4.,std::numeric_limits<double>::quiet_NaN(),10.},10000,Split));
    CHECK(Split.LapMs()==10000);
    auto BadSplit=Split;BadSplit.CumulativeMs[3]=1;CHECK(!BadSplit.IsValid());
    BadSplit=Split;BadSplit.GateCount=65;CHECK(!BadSplit.IsValid());
    BadSplit=Split;BadSplit.LayoutRevision=0;CHECK(!BadSplit.IsValid());
    FRecordedRaceTiming WithSplit{1,63000,20000};
    CHECK(MakeSavedLapSplits(7,{7.,14.,20.},20000,WithSplit.Split));
    auto SplitRecords=Records;
    CHECK(SplitRecords.Record(WithSplit)&&SplitRecords.Split.Equals(WithSplit.Split));
    CHECK(SplitRecords.BestLapMs==19000&&SplitRecords.Split.LapMs()==20000);
    FRecordedRaceTiming Improved{1,61000,18000};
    CHECK(MakeSavedLapSplits(7,{6.,12.,18.},18000,Improved.Split));
    CHECK(SplitRecords.Record(Improved)&&SplitRecords.Split.Equals(Improved.Split));
    CHECK(SplitRecords.Record(WithSplit)&&SplitRecords.Split.Equals(Improved.Split));
    CHECK(MakeSavedLapSplits(8,{7.,14.,20.},20000,WithSplit.Split));
    CHECK(SplitRecords.Record(WithSplit)&&SplitRecords.Split.Equals(WithSplit.Split));
    const auto BeforeBad=SplitRecords;
    auto InvalidTiming=WithSplit;InvalidTiming.Split.CumulativeMs[2]=19999;
    CHECK(!SplitRecords.Record(InvalidTiming));
    CHECK(SplitRecords.Finishes==BeforeBad.Finishes&&SplitRecords.Split.Equals(BeforeBad.Split));
    CHECK(SplitRecords.Record({4,69000,17000}));
    CHECK(SplitRecords.BestLapMs==17000&&SplitRecords.Split.LapMs()==20000);
    CHECK(!ReadSavedSplitDelta(SplitRecords.Split,7,3,1,7.,SplitDelta));
    int32 Delta=123;
    CHECK(!SavedLapDeltaMs({},19.,Delta)&&Delta==123);
    CHECK(SavedLapDeltaMs(Records,18.999,Delta)&&Delta==-1);
    CHECK(SavedLapDeltaMs(Records,19.0004,Delta)&&Delta==0);
    CHECK(SavedLapDeltaMs(Records,20.,Delta)&&Delta==1000);
    CHECK(!SavedLapDeltaMs(Records,-1.,Delta)&&Delta==1000);
    const FRecordedRaceTiming Faster{1,61000,18000};
    auto Next=Records;CHECK(Next.Record(Faster));
    auto Notice=ReadTrackRecordNotice(Records,Next,Faster,true);
    CHECK(Notice.Race&&Notice.Lap&&!Notice.First);
    Notice=ReadTrackRecordNotice(Records,Next,Faster,false);
    CHECK(!Notice.Race&&!Notice.Lap&&!Notice.First);
    Notice=ReadTrackRecordNotice(Records,Records,Faster,true);
    CHECK(!Notice.Race&&!Notice.Lap&&!Notice.First);
    const FRecordedRaceTiming Tie{2,62000,19000};
    Next=Records;CHECK(Next.Record(Tie));
    Notice=ReadTrackRecordNotice(Records,Next,Tie,true);
    CHECK(!Notice.Race&&!Notice.Lap&&!Notice.First);
    const FRecordedRaceTiming LapOnly{4,70000,18000};
    Next=Records;CHECK(Next.Record(LapOnly));
    Notice=ReadTrackRecordNotice(Records,Next,LapOnly,true);
    CHECK(!Notice.Race&&Notice.Lap&&!Notice.First);
    const FRecordedRaceTiming RaceOnly{1,60000,19500};
    Next=Records;CHECK(Next.Record(RaceOnly));
    Notice=ReadTrackRecordNotice(Records,Next,RaceOnly,true);
    CHECK(Notice.Race&&!Notice.Lap&&!Notice.First);
    Next={};CHECK(Next.Record(Faster));
    Notice=ReadTrackRecordNotice({},Next,Faster,true);
    CHECK(Notice.First&&!Notice.Race&&!Notice.Lap);
    CHECK(Next.Record(Faster));
    Notice=ReadTrackRecordNotice({},Next,Faster,true);
    CHECK(!Notice.First&&!Notice.Race&&!Notice.Lap);
}
void CheckCareerOverview()
{
    for(int64 Points=-5;Points<=55;++Points)
    {
        const auto Goal=ReadQualificationGoal(Points);
        CHECK(Goal.Remaining==50-FMath::Clamp(Points,int64(0),int64(50)));
        CHECK(FMath::IsNearlyEqual(Goal.Fraction,1.-Goal.Remaining/50.,.000001));
        for(int32 I=0;I<3;++I)
        {
            const int32 Reward=PointsForRank(I+1);
            CHECK(Goal.Races[I]*Reward>=Goal.Remaining);
            CHECK(Goal.Races[I]==0||(Goal.Races[I]-1)*Reward<Goal.Remaining);
        }
    }
    const auto Start=ReadQualificationGoal(0);
    CHECK(Start.Races[0]==5&&Start.Races[1]==6&&Start.Races[2]==7);
    CHECK(ReadQualificationGoal(MAX_int64).Remaining==0);
    for(int32 I=0;I<=12;++I)
        for(int32 W=0;W<12;++W)
            for(bool Owned:{false,true})
            {
                const bool Unlocked=W<=I;
                const int64 Points=W<I?55:W==I?24:0;
                const auto R=MakeCareerOverviewRow(Points,Unlocked,Owned);
                CHECK(R.Points==Points&&R.Owned==Owned);
                CHECK(R.Fraction>=0&&R.Fraction<=1);
                CHECK(R.Status==(W<I?EWorldProgressStatus::Qualified:Unlocked?EWorldProgressStatus::Available:EWorldProgressStatus::Locked));
            }
    CHECK(MakeCareerOverviewRow(-5,false,false).Points==0);
    CHECK(MakeCareerOverviewRow(MAX_int64,true,true).Fraction==1);
    FCareerRaceSetup S;S.EnableOverview();
    const auto Allowed=[](const FString&,const FString&){return true;};
    CHECK(S.Resume(TEXT("P03"),TEXT("V02"),Allowed));
    S.Update(false,false,false,false,false,false,Allowed);
    S.Update(true,false,false,false,false,false,Allowed);
    CHECK(S.RowCount()==5&&S.GetRow()==4);
    S.Update(false,false,false,false,false,false,Allowed);
    CHECK(S.Update(false,false,false,false,true,false,Allowed)==ECareerSetupCommand::Overview);
    FCareerOverviewMenu M;M.Open();
    CHECK(!M.Update(true,false));CHECK(!M.Update(false,false));
    CHECK(!M.Update(true,true));CHECK(!M.Update(false,false));CHECK(M.Update(false,true));
    S.RequireRelease();
    CHECK(S.Update(false,false,false,false,true,false,Allowed)==ECareerSetupCommand::None);
    CHECK(S.WorldId()==TEXT("P03")&&S.VehicleId()==TEXT("V02"));
}
void CheckCareerAdvance()
{
    for(int32 Before=0;Before<=12;++Before)
        for(int32 After=0;After<=12;++After)
        {
            CHECK(NewlyUnlockedWorld(Before,After,false).IsEmpty());
            const auto World=NewlyUnlockedWorld(Before,After,true);
            if(Before<11&&After==Before+1)
                CHECK(World==FString::Printf(TEXT("P%02d"),After+1));
            else CHECK(World.IsEmpty());
            CHECK(!NewlyCompletedCareer(Before,After,false));
            CHECK(NewlyCompletedCareer(Before,After,true)==(Before==11&&After==12));
        }
}
void CheckCareerSetup()
{
    // Selection logic is portable; the native test below the game source
    // separately supplies actual FCareerProgress authorization.
    for(int32 Count=1;Count<=12;++Count)
    {
        const auto Allowed=[&](const FString& W,const FString& V)
        {
            bool WOk=false,VOk=false;
            for(int32 I=1;I<=Count;++I)
            {
                WOk= WOk || W==FString::Printf(TEXT("P%02d"),I);
                VOk= VOk || ((I==1||I%2==0)&&V==FString::Printf(TEXT("V%02d"),I));
            }
            return WOk&&VOk;
        };
        FCareerRaceSetup S;CHECK(S.Initialize(Allowed));
        CHECK(S.WorldIndex()==Count-1&&S.VehicleIndex()==0);
        const auto Press=[&](bool U,bool D,bool L,bool R,bool A,bool B)
        {S.Update(false,false,false,false,false,false,Allowed);return S.Update(U,D,L,R,A,B,Allowed);};
        CHECK(S.Update(false,false,false,false,true,false,Allowed)==ECareerSetupCommand::None);
        for(int32 I=0;I<Count;++I){Press(false,false,false,true,false,false);CHECK(Allowed(S.WorldId(),S.VehicleId()));}
        CHECK(S.WorldIndex()==Count-1);
        Press(false,true,false,false,false,false);
        for(int32 I=0;I<1+Count/2;++I){Press(false,false,true,false,false,false);CHECK(Allowed(S.WorldId(),S.VehicleId()));}
        CHECK(S.VehicleIndex()==0);
        Press(false,true,false,false,false,false);
        CHECK(Press(false,false,false,false,true,false)==ECareerSetupCommand::Start);
        CHECK(Press(false,false,false,false,false,true)==ECareerSetupCommand::Back);
        const auto Deny=[](const FString&,const FString&){return false;};
        S.Update(false,false,false,false,false,false,Deny);
        CHECK(S.Update(false,false,false,false,true,false,Deny)==ECareerSetupCommand::None);
    }
}
void CheckCareerPause()
{
    FDemoMenuState M;
    M.bRaceSetupEnabled=true;M.bCareerEntryEnabled=true;
    const auto Press=[&](bool U,bool D,bool A,bool B)
    {M.Update(false,false,false,false);return M.Update(U,D,A,B);};
    M.Open(true,true);
    CHECK(M.bCareerPause&&M.MainRowCount()==4);
    CHECK(M.Update(false,false,false,true)==EDemoMenuCommand::None);
    CHECK(Press(false,false,false,true)==EDemoMenuCommand::Resume);
    M.Open(true,true);
    Press(false,true,false,false);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::None);
    CHECK(M.Page==EDemoMenuPage::ConfirmAbort&&M.PendingAbort==EDemoMenuCommand::Restart);
    CHECK(M.Update(false,false,true,false)==EDemoMenuCommand::None);
    CHECK(Press(false,false,false,true)==EDemoMenuCommand::None);
    CHECK(M.Page==EDemoMenuPage::Main&&M.PendingAbort==EDemoMenuCommand::None);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::None);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::Restart);
    M.Open(true,true);Press(true,false,false,false);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::None);
    CHECK(M.Page==EDemoMenuPage::ConfirmAbort&&M.PendingAbort==EDemoMenuCommand::MainMenu);
    CHECK(Press(false,false,true,true)==EDemoMenuCommand::None);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::MainMenu);
    M.Open(true);Press(false,true,false,false);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::Restart);
    CHECK(!M.bCareerPause);
    M.Open();CHECK(M.MainRowCount()==6);
}
void CheckAudioMix()
{
    FDemoMenuState M;
    M.AudioMix.Set(0,20);M.AudioMix.Set(1,40);M.AudioMix.Set(2,60);M.AudioMix.Set(3,80);
    FDemoMenuState N;CHECK(N.DecodeSettings(M.EncodeSettings()));
    CHECK(N.EncodeSettings()==M.EncodeSettings());
    const auto Before=N.EncodeSettings();
    for(const char* Bad:{"2,1,100,0,1,0,101,40,60,80","2,1,100,0,1,0,20,-1,60,80","2,1,100,0,1,0,20,40,60","3,1,100,0,1,0,20,40,60,80"})
    {CHECK(!N.DecodeSettings(Bad));CHECK(N.EncodeSettings()==Before);}
    CHECK(N.DecodeSettings(TEXT("1,1,60,0,1,0")));
    CHECK(N.Volume==60);
    for(int32 I=0;I<4;++I)CHECK(N.AudioMix.Get(I)==100);
    M.Page=EDemoMenuPage::Settings;M.SettingsRow=5;
    const auto Press=[&](bool U,bool D,bool A,bool B,bool L=false,bool R=false)
    {M.Update(false,false,false,false);M.Update(U,D,A,B,L,R);};
    Press(false,false,true,false);CHECK(M.Page==EDemoMenuPage::AudioMix);
    CHECK(M.Update(false,false,true,false)==EDemoMenuCommand::None&&M.AudioMix.Get(0)==20);
    Press(false,false,false,false,true);CHECK(M.AudioMix.Get(0)==10);
    Press(false,true,false,false);Press(false,false,false,false,false,true);CHECK(M.AudioMix.Get(1)==50);
    Press(true,false,false,false);Press(true,false,false,false);CHECK(M.AudioRow==3);
    Press(false,false,false,true);CHECK(M.Page==EDemoMenuPage::Settings&&M.SettingsRow==5);
    for(int32 C=0;C<4;++C)for(int32 V=0;V<=100;V+=10)
    {
        CHECK(M.AudioMix.Set(C,V));
        const auto Channel=static_cast<EAudioChannel>(C);
        CHECK(FMath::IsNearlyEqual(MixedRaceAudioGain(.5,.25,M.AudioMix,Channel),.125*V/100.,.000001));
        CHECK(MixedRaceAudioGain(0,1,M.AudioMix,Channel)==0);
    }
    CHECK(!M.AudioMix.Set(4,20));CHECK(!M.AudioMix.Set(0,-1));
}
void CheckMenu()
{
    FDemoMenuState M;
    const auto Press=[&](bool U,bool D,bool A,bool B) {
        M.Update(false,false,false,false);return M.Update(U,D,A,B);
    };
    M.Open();
    CHECK(M.Update(false,false,true,false)==EDemoMenuCommand::None);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::StartRace);
    M.Open(true);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::Resume);
    M.Open(true);Press(false,true,false,false);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::Restart);
    M.Open(true);Press(false,true,false,false);Press(false,true,false,false);
    Press(false,false,true,false);
    CHECK(M.Page==EDemoMenuPage::Settings);
    Press(false,false,true,false);
    CHECK(!M.bAudio);
    Press(false,true,false,false);Press(false,false,true,false);
    CHECK(M.Volume==0);
    Press(false,false,false,true);
    CHECK(M.Page==EDemoMenuPage::Main && M.bPause);
    FDemoMenuState Setup;
    Setup.bRaceSetupEnabled=true;Setup.Open();
    const auto Select=[&](bool U,bool D,bool A,bool B,bool L=false,bool R=false)
    {Setup.Update(false,false,false,false);return Setup.Update(U,D,A,B,L,R);};
    CHECK(Setup.MainRowCount()==5);
    for(int32 I=0;I<3;++I)Select(false,true,false,false);
    Select(false,false,true,false);
    CHECK(Setup.Page==EDemoMenuPage::RaceSetup);
    for(int32 I=0;I<12;++I)
    {
        FTrackDefinition D;
        CHECK(ResolveDefinedWorld(Setup.WorldId(),D));
        CHECK(Setup.IsValidRaceSetup());
        Select(false,false,false,false,false,true);
    }
    CHECK(Setup.WorldId()==TEXT("P01"));
    Select(false,false,false,false,true);
    CHECK(Setup.WorldId()==TEXT("P12"));
    CHECK(Setup.Update(false,false,false,false,true)==EDemoMenuCommand::None);
    CHECK(Setup.WorldId()==TEXT("P12"));
    Select(false,true,false,false);
    Select(false,false,false,false,false,true);
    CHECK(Setup.VehicleId()==TEXT("V02"));
    Select(false,true,false,false);
    Select(false,false,false,false,true);
    CHECK(Setup.DriverId()==TEXT("D12"));
    Select(false,true,false,false);
    CHECK(Select(false,false,true,false)==EDemoMenuCommand::StartRace);
    Setup.Open(true);
    CHECK(Setup.MainRowCount()==4);
    Setup.Open();
    CHECK(Setup.WorldId()==TEXT("P12") && Setup.VehicleId()==TEXT("V02") && Setup.DriverId()==TEXT("D12"));
    CHECK(Setup.EncodeSettings()==FDemoMenuState{}.EncodeSettings());
    Setup.bCareerEntryEnabled=true;Setup.Open();
    CHECK(Setup.MainRowCount()==6);
    for(int32 I=0;I<4;++I)Select(false,true,false,false);
    CHECK(Select(false,false,true,false)==EDemoMenuCommand::StartCareer);
    CHECK(Setup.Update(false,false,true,false)==EDemoMenuCommand::None);
    Select(false,true,false,false);
    CHECK(Select(false,false,true,false)==EDemoMenuCommand::Quit);
    Setup.Open(true);CHECK(Setup.MainRowCount()==4);
    Setup.Open();CHECK(Setup.WorldId()==TEXT("P12")&&Setup.VehicleId()==TEXT("V02"));
    CHECK(Setup.EncodeSettings()==FDemoMenuState{}.EncodeSettings());
    for(int32 A=0;A<2;++A)for(int32 V=0;V<=100;V+=20)
    for(int32 H=0;H<2;++H)for(int32 R=0;R<3;++R)for(int32 B=0;B<2;++B)
    {
        M.bAudio=A;M.Volume=V;M.bHeading=H;M.Resolution=R;M.bBorderless=B;
        FDemoMenuState Other;
        CHECK(Other.DecodeSettings(M.EncodeSettings()));
        CHECK(Other.EncodeSettings()==M.EncodeSettings());
        for(const char* Bad:{"2,1,100,0,1,0","1,1,101,0,1,0","1,1,,0,1,0","1,1,-1,0,1,0","1,1,0,0,3,0","1,1,0,0,1,2"})
        {
            CHECK(!Other.DecodeSettings(Bad));
            CHECK(Other.EncodeSettings()==M.EncodeSettings());
        }
    }
}
void CheckDamage()
{
    const FEffectContext Context;
    for(const auto& Loadout:VehicleLoadouts)
    {
        FVehicleEffectState E;
        CHECK(E.Initialize(Loadout.VehicleId));
        CHECK(E.Start(EActionSlot::Defense,Context));
        const auto* Profile=FindEffect(Loadout.VehicleId,EActionSlot::Defense);
        CHECK(Profile!=nullptr);
        for(int32 K=0;K<9;++K)for(int32 D=0;D<4;++D)
        {
            CHECK(E.Initialize(Loadout.VehicleId));
            CHECK(E.Start(EActionSlot::Defense,Context));
            const auto Kind=static_cast<EDamageKind>(K);
            const auto Direction=static_cast<EHitDirection>(D);
            const bool Projectile=Kind==EDamageKind::Projectile||Kind==EDamageKind::Energy;
            const bool Weapon=Projectile||Kind==EDamageKind::Blast;
            const bool Collision=Kind==EDamageKind::Collision;
            double Expected=20;
            switch(Profile->Kind)
            {
                case EEffectKind::RearGuard: if(Direction==EHitDirection::Rear)Expected=10;break;
                case EEffectKind::SingleHitGuard: if(Weapon)Expected=0;break;
                case EEffectKind::CollisionGuard: if(Collision||Kind==EDamageKind::Debris)Expected=10;break;
                case EEffectKind::ThermalGuard: if(Kind==EDamageKind::Heat||Kind==EDamageKind::Energy)Expected=10;break;
                case EEffectKind::LateralShield: if(Weapon&&Direction==EHitDirection::Side)Expected=10;break;
                case EEffectKind::CorrosionGuard: if(Kind==EDamageKind::Corrosion||Projectile)Expected=10;break;
                case EEffectKind::BlastGuard: if(Kind==EDamageKind::Blast)Expected=10;break;
                case EEffectKind::ObstacleGuard: if(Kind==EDamageKind::Obstacle)Expected=10;break;
                case EEffectKind::LandingGuard: if(Kind==EDamageKind::Landing||(Collision&&Direction==EHitDirection::Side))Expected=10;break;
                case EEffectKind::FrontalShield: if(Projectile&&Direction==EHitDirection::Front)Expected=10;break;
                case EEffectKind::SideGuard: if(Collision&&Direction==EHitDirection::Side)Expected=10;break;
                default:break;
            }
            CHECK(ResolveVehicleDamage(E,{-1,Kind,Direction})==0);
            CHECK(ResolveVehicleDamage(E,{20,Kind,Direction})==Expected);
            if(Expected==0)CHECK(ResolveVehicleDamage(E,{20,Kind,Direction})==20);
            E.Advance(Profile->DurationSeconds+1);
            CHECK(ResolveVehicleDamage(E,{20,Kind,Direction})==20);
        }
    }
}
void CheckLifecycle()
{
    const FTransform At{123,456,789,42};
    for(int Steps:{1,2,10,20,30,60,100,120})
    {
        FVehicleLifeState L;
        FTransform Spawn;
        CHECK(!L.Initialize(0));
        CHECK(L.Initialize(100));
        for(uint64 Life=1;Life<=3;++Life)
        {
            CHECK(L.GetLifeId()==Life);
            CHECK(L.ApplyDamage(25,At)==EHealthChange::Damaged);
            CHECK(L.GetHealth()==75);
            CHECK(L.Repair(50)==25);
            CHECK(L.ApplyDamage(100,At)==EHealthChange::Destroyed);
            CHECK(L.ApplyDamage(50,FTransform::Identity)==EHealthChange::Ignored);
            CHECK(L.Repair(10)==0);
            CHECK(!L.Advance(0,Spawn));
            for(int I=1;I<Steps;++I)CHECK(!L.Advance(1.0/Steps,Spawn));
            CHECK(L.Advance(1.0/Steps,Spawn));
            CHECK(Spawn==At);
            CHECK(L.GetHealth()==100);
            CHECK(!L.Advance(1,Spawn));
        }
        L.ApplyDamage(100,At);
        L.EndRace();
        CHECK(!L.Advance(2,Spawn));
    }
}
void CheckRaceAndLedger()
{
    const auto Player=FGuid::NewGuid(),Rival=FGuid::NewGuid(),Race=FGuid::NewGuid(),Pickup=FGuid::NewGuid();
    FRaceDirectorState D;
    CHECK(D.Begin({Player,Rival},Player,2,3,3));
    CHECK(!D.Cross(Player,0,true,true));
    D.Advance(3);D.Advance(2);
    CHECK(D.Cross(Player,0,true,true));
    CHECK(D.Cross(Rival,0,true,true));
    CHECK(D.UpdateSectorFraction(Rival,.5,true,true));
    CHECK(D.GetRank(Player)==2);
    CHECK(D.GetRank(Rival)==1);
    CHECK(!D.UpdateSectorFraction(Player,1,true,true));
    for(double Lap:{10.,12.,9.})
    {
        D.Advance(Lap*.5);
        CHECK(D.Cross(Rival,1,true,true));
        CHECK(D.Cross(Player,1,true,true));
        D.Advance(Lap*.5);
        CHECK(D.Cross(Rival,0,true,true));
        CHECK(D.Cross(Player,0,true,true));
    }
    const auto* P=D.Find(Player);
    CHECK(P&&P->FinishRank==2);
    CHECK(P->LapTimes==TArray<double>({10.,12.,9.}));
    CHECK(P->FinishTime==33);
    CHECK(D.GetPhase()==ERacePhase::Finished);
    D.Advance(100);
    CHECK(D.GetElapsed()==33);
    CHECK(!D.Cross(Player,1,true,true));
    CHECK(D.Begin({Player,Rival},Player,2,3,0));
    CHECK(D.Find(Player)->LapTimes.IsEmpty());
    D.Abort();
    CHECK(D.GetPhase()==ERacePhase::Aborted);
    for(auto Mode:{ERaceMode::Career,ERaceMode::Development,ERaceMode::Network})
        for(int Rank=1;Rank<=4;++Rank)
        {
            FRaceLedger L;
            CHECK(L.Begin(Race,Player,Mode));
            CHECK(!L.RecordDestruction(Race,Player,Player,1,20));
            CHECK(!L.RecordDestruction(Race,Rival,Player,1,20));
            CHECK(!L.RecordDestruction(Race,Player,Rival,0,20));
            CHECK(L.RecordDestruction(Race,Player,Rival,1,20));
            CHECK(!L.RecordDestruction(Race,Player,Rival,1,20));
            CHECK(L.RecordDestruction(Race,Player,Rival,2,20));
            CHECK(L.RecordValuePickup(Race,Player,Pickup,15));
            CHECK(!L.RecordValuePickup(Race,Player,Pickup,15));
            CHECK(!L.RecordValuePickup(Race,Rival,FGuid::NewGuid(),15));
            CHECK(L.GetCredits()==55);
            CHECK(L.GetConfirmedDestructions()==2);
            CHECK(L.GetValuePickupCount()==1);
            CHECK(L.GetDestructionCredits()==40);
            CHECK(L.GetPickupCredits()==15);
            FRaceReward Reward;
            CHECK(L.Finish(Race,Rank,Reward));
            CHECK(Reward.Credits==(Mode==ERaceMode::Career?55:0));
            const int Points[]={10,9,8,0};
            CHECK(Reward.CareerPoints==(Mode==ERaceMode::Career?Points[Rank-1]:0));
            CHECK(!L.RecordDestruction(Race,Player,Rival,3,20));
            CHECK(!L.Finish(Race,Rank,Reward));
            CHECK(!L.Begin(Race,Player,Mode));
        }
    CHECK(!IsQualified(49));
    CHECK(IsQualified(50));
}

void CheckDrive()
{
    const FArcadeDriveTuning T;
    for(double Dt:{.01,.02,.025,.05})
    {
        FArcadeDriveState D;
        const int N=static_cast<int>(2/Dt+.5);
        for(int I=0;I<N;++I)
        {
            CHECK(D.Step({1,0,0},T,Dt));
            CHECK(D.GetVelocity().Size()<=T.MaxSpeed+1.e-6);
        }
        CHECK(FMath::IsNearlyEqual(D.GetVelocity().X,T.MaxSpeed,1.e-6));
        double Distance=0;
        for(int I=0;I<N;++I)
        {
            CHECK(D.Step({0,0,1},T,Dt));
            Distance+=D.GetVelocity().Size()*Dt;
        }
        CHECK(D.GetVelocity().IsNearlyZero());
        CHECK(Distance>1200&&Distance<1450);
        for(int I=0;I<N;++I)CHECK(D.Step({-1,0,0},T,Dt));
        CHECK(FMath::IsNearlyEqual(D.GetVelocity().X,-T.ReverseSpeed));
        CHECK(D.Step({-1,1,0},T,Dt));
        CHECK(D.GetYaw()<0);
        D.Reset();
        for(int I=0;I<N;++I)CHECK(D.Step({1,.5,0},T,Dt));
        CHECK(D.GetYaw()>0);
        CHECK(D.GetVelocity().Z==0);
        const auto Before=D.GetVelocity();
        CHECK(!D.Step({1,0,0},T,.051));
        CHECK(D.GetVelocity().Equals(Before));
        D.Reset();
        CHECK(D.Step({1,0,0},T,Dt));
        D.ResolveWall(FVector(-1,0,0));
        CHECK(D.GetVelocity().IsNearlyZero());
    }
}
void CheckTracks()
{
    for(const char* World:{"P01","P02","P03","P04","P05","P06","P07","P08","P09","P10","P11","P12"})
    {
        std::cout << "Track: " << World << std::endl;
        FTrackDefinition D;
        CHECK(ResolveDefinedWorld(World,D));
        const int32 Revision=D.SplitLayoutRevision();
        CHECK(Revision>0);
        FTrackDefinition Again;
        CHECK(ResolveDefinedWorld(World,Again)&&Again.SplitLayoutRevision()==Revision);
        auto Widths=D.GetHalfWidths();Widths[0]+=1.;
        FTrackDefinition Changed;
        CHECK(Changed.Initialize(D.GetNodes(),Widths,D.GetGateDistances()));
        CHECK(Changed.SplitLayoutRevision()!=Revision);
        FTrackRoadPlan Road;
        CHECK(BuildTrackRoadPlan(D,Road));
        CHECK(Road.Vertices.Num()==4*D.GetNodes().Num());
        CHECK(Road.Triangles.Num()==6*D.GetNodes().Num());
        TArray<FVector> Grid;
        CHECK(BuildDefinedStartGrid(D,Road,Grid));
        CHECK(Grid.Num()==4);
        for(int32 I=0;I<Grid.Num();++I)
        {
            CHECK(IsInsideRoad(Road,Grid[I],200));
            for(int32 J=0;J<I;++J)CHECK(FVector::Dist2D(Grid[I],Grid[J])>=260);
        }
        const auto Gates=D.Gates();
        CHECK(Gates.Num()==D.GetGateCount());
        for(const auto& G:Gates)
        {
            double Alpha=0;
            CHECK(G.Sweep(G.Center-G.Forward*100,G.Center+G.Forward*100,true,Alpha));
            CHECK(FMath::IsNearlyEqual(Alpha,.5));
            CHECK(!G.Sweep(G.Center+G.Forward*100,G.Center-G.Forward*100,true,Alpha));
            CHECK(!G.Sweep(G.Center-G.Forward*100,G.Center+G.Forward*100,false,Alpha));
            CHECK(!G.Sweep(G.Center-G.Forward*100+FVector(0,0,400),G.Center+G.Forward*100+FVector(0,0,400),true,Alpha));
        }
        for(int32 I=0;I<128;++I)
        {
            FVector P,F;double W=0,Distance=0,Offset=0;
            const double S=(I+.5)*D.GetLength()/128;
            CHECK(D.Sample(S,P,F,W));
            CHECK(IsInsideRoad(Road,P,0));
            CHECK(D.ProjectNearest(P,Distance,Offset));
            CHECK(Offset<1.e-6);
            CHECK(FMath::Abs(Distance-S)<1.e-6);
        }
        const auto Zones=DefinedWorldZones(World);
        TArray<FDefinedTrackObstacle> Obstacles;
        CHECK(BuildDefinedTrackObstacles(D,Road,Zones,Obstacles));
        CHECK(Obstacles.Num()==(FString(World)==TEXT("P09")?2:FString(World)==TEXT("P10")?3:FString(World)==TEXT("P11")?4:FString(World)==TEXT("P12")?4:0));
        CHECK(ValidateDefinedZones(D,Zones));
        for(const auto& Zone:Zones)
        {
            FVector P,F;double W=0;
            CHECK(D.Sample((Zone.Start+Zone.End)*.5,P,F,W));
            const auto* Hit=FindDefinedZone(D,Road,Zones,P);
            CHECK(Hit && Hit->Kind==Zone.Kind);
            if(Zone.Kind==EDefinedZoneKind::Lunar || Zone.Kind==EDefinedZoneKind::ZeroGravity)
            {
                const double G=Zone.Kind==EDefinedZoneKind::Lunar?.16:0.0;
                CHECK(DefinedLunarGravityAt(D,Road,Zones,P)==G);
                CHECK(DefinedLunarGravityAt(D,Road,Zones,P+FVector(0,0,200))==G);
                CHECK(DefinedLunarGravityAt(D,Road,Zones,FVector(1600,0,120))==.35);
            }
            if(Zone.Kind==EDefinedZoneKind::Urban || Zone.Kind==EDefinedZoneKind::SlickPavement)
            {
                CHECK(DefinedUrbanZoneAt(D,Road,Zones,P)==(Zone.Kind==EDefinedZoneKind::Urban?1:2));
                CHECK(DefinedUrbanZoneAt(D,Road,Zones,P+FVector(0,0,200))==0);
                CHECK(DefinedUrbanZoneAt(D,Road,Zones,FVector(1600,0,120))==0);
            }
            if(Zone.Kind==EDefinedZoneKind::Gravel)
            {
                CHECK(IsDefinedGravel(D,Road,Zones,P));
                CHECK(!IsDefinedGravel(D,Road,Zones,P+FVector(0,0,200)));
            }
        }
        for(int32 Seed=0;Seed<64;++Seed)
        {
            const auto Slots=MakeDefinedPickupLayout(D,Seed,Zones);
            CHECK(Slots.Num()==12);
            int32 Counts[3]={};
            for(int32 I=0;I<Slots.Num();++I)
            {
                ++Counts[static_cast<int32>(Slots[I].Kind)];
                CHECK(IsInsideRoad(Road,Slots[I].Position,240));
                CHECK(ClearsDefinedObstacles(Obstacles,Slots[I].Position));
                for(int32 J=0;J<I;++J)CHECK(FVector::Dist2D(Slots[I].Position,Slots[J].Position)>=500);
            }
            for(int32 Count:Counts)CHECK(Count==4);
        }
    }
}

void CheckLocalSurfaceMatrix()
{
    int Samples=0;
    for(int32 W=1;W<=12;++W)
    {
        const auto World=FString::Printf(TEXT("P%02d"),W);
        FTrackDefinition D;FTrackRoadPlan Road;
        CHECK(ResolveDefinedWorld(World,D));CHECK(BuildTrackRoadPlan(D,Road));
        const auto Zones=DefinedWorldZones(World);
        TArray<FVector> Points={FVector(1600,0,120)};
        for(const auto& Z:Zones)
        {
            FVector P,F;double Width;
            CHECK(D.Sample((Z.Start+Z.End)*.5,P,F,Width));
            Points.Add(P);
        }
        for(const auto& Vehicle:VehicleLoadouts)
        {
            FWorldDriveProfile Surface;
            CHECK(ResolveWorldDrive(World,Vehicle.VehicleId,Surface));
            for(const auto& P:Points)
            {
                const auto Context=SampleDefinedLocalSurface(D,Road,Zones,World,P);
                const auto Local=ComposeLocalSurface(Surface,Vehicle.VehicleId,Context);
                for(const auto& Driver:DriverProfiles)
                {
                    const auto T=ApplyDriverDrive(ComposeDriveTuning({},Local,{}),&Driver);
                    for(double V:{T.Grip,T.Brake,T.Acceleration,T.MaxSpeed,T.ReverseSpeed,T.Coast,T.TurnDegrees})
                        CHECK(FMath::IsFinite(V)&&V>0);
                    FArcadeDriveState Drive;
                    CHECK(Drive.Step({.6,.1,0},T,.02));
                    CHECK(!Drive.GetVelocity().ContainsNaN());
                    ++Samples;
                }
                // Repeated evaluation may not mutate or accumulate the base.
                const auto Again=ComposeLocalSurface(Surface,Vehicle.VehicleId,Context);
                CHECK(Again.Grip==Local.Grip&&Again.Acceleration==Local.Acceleration&&Again.MaxSpeed==Local.MaxSpeed);
            }
        }
        if(W==2||W==3||W==5||W==9||W==10||W==12)
        {
            const auto Vehicle=FString::Printf(TEXT("V%02d"),W);
            FWorldDriveProfile Native,Foreign;
            CHECK(ResolveWorldDrive(World,Vehicle,Native));CHECK(ResolveWorldDrive(World,TEXT("V01"),Foreign));
            // Compare proportional losses, not unrelated absolute base grip.
            const auto C=SampleDefinedLocalSurface(D,Road,Zones,World,Points.Last());
            const auto A=ComposeLocalSurface(Native,Vehicle,C);
            const auto B=ComposeLocalSurface(Foreign,TEXT("V01"),C);
            if(W!=9)CHECK(A.Grip/Native.Grip>B.Grip/Foreign.Grip);
        }
    }
    std::cout << "Local surface vehicle-driver-position samples=" << Samples << std::endl;
}
void CheckEnvironmentalDamage()
{
    constexpr double Dt=.02;
    for(const char* World:{"P04","P07"})
    {
        const bool Heat=FString(World)==TEXT("P04");
        const auto Kind=Heat?EDamageKind::Heat:EDamageKind::Corrosion;
        FTrackDefinition D;FTrackRoadPlan Road;
        CHECK(ResolveDefinedWorld(World,D));CHECK(BuildTrackRoadPlan(D,Road));
        const auto Zones=DefinedWorldZones(World);
        for(const auto& V:VehicleLoadouts)
        {
            FWorldDriveProfile Surface;
            CHECK(ResolveWorldDrive(World,V.VehicleId,Surface));
            const bool Native=FString(V.VehicleId)==(Heat?TEXT("V04"):TEXT("V07"));
            FVehicleEffectState Effects;CHECK(Effects.Initialize(V.VehicleId));
            FVehicleActionState Actions;CHECK(Actions.Initialize(V.VehicleId));Actions.SetActive(true);
            const auto DamageAt=[&](const FVector& P,double Seconds)
            {
                return Heat?HeatDamageInZone(IsDefinedHeat(D,Road,Zones,P),Surface.HeatExposure,Seconds):
                    DefinedCorrosionDamage(D,Road,Zones,P,Surface.CorrosionExposure,Seconds);
            };
            CHECK(DamageAt(FVector(1600,0,120),Dt)==0);
            for(const auto& Z:Zones)
            {
                FVector P,F;double Width;
                CHECK(D.Sample((Z.Start+Z.End)*.5,P,F,Width));
                const double Raw=DamageAt(P,Dt);
                CHECK(Raw>0);
                CHECK(DamageAt(P+FVector(0,0,500),Dt)==0);
                CHECK(DamageAt(P,0)==0&&DamageAt(P,.06)==0);
                CHECK(FMath::IsNearlyEqual(Raw,(Heat?12*Surface.HeatExposure:
                    (Z.Kind==EDefinedZoneKind::Corrosion?16:6)*Surface.CorrosionExposure)*Dt));
                if(Native)
                {
                    CHECK(Effects.CanStart(EActionSlot::Defense,{}));
                    CHECK(Actions.TryActivate(EActionSlot::Defense)!=nullptr);
                    CHECK(Effects.Start(EActionSlot::Defense,{}));
                    CHECK(FMath::IsNearlyEqual(ResolveVehicleDamage(Effects,{Raw,Kind,EHitDirection::Unknown}),Raw*.5));
                    Effects.Advance(6.1);Actions.Advance(6.1);
                    CHECK(ResolveVehicleDamage(Effects,{Raw,Kind,EHitDirection::Unknown})==Raw);
                    // Each sampled zone is an independent guard trial, not a free in-race refill.
                    CHECK(Actions.Initialize(V.VehicleId));Actions.SetActive(true);
                }
                else CHECK(ResolveVehicleDamage(Effects,{Raw,Kind,EHitDirection::Unknown})==Raw);
            }
            // Stationary lethal exposure: no fictional opponent source,
            // no destruction credit, exact one-second respawn at the impact pose.
            FVector P,F;double Width;
            CHECK(D.Sample((Zones[0].Start+Zones[0].End)*.5,P,F,Width));
            FVehicleLifeState Life;CHECK(Life.Initialize(100));
            const FTransform At{P.X,P.Y,P.Z,42};
            for(int I=0;I<12000&&Life.GetPhase()==ELifePhase::Alive;++I)
                Life.ApplyDamage(DamageAt(P,Dt),At);
            CHECK(Life.GetPhase()==ELifePhase::Destroyed);
            FRaceLedger Ledger;const auto Race=FGuid::NewGuid(),Id=FGuid::NewGuid();
            CHECK(Ledger.Begin(Race,Id,ERaceMode::Career));
            CHECK(!Ledger.RecordDestruction(Race,FGuid{},Id,Life.GetLifeId(),20));
            CHECK(Ledger.GetCredits()==0);
            FTransform Respawn;
            for(int I=0;I<49;++I)CHECK(!Life.Advance(Dt,Respawn));
            CHECK(Life.Advance(Dt,Respawn));CHECK(Respawn==At);CHECK(Life.GetHealth()==100);
        }
        std::cout << "Environmental exposure " << World << " all 12 chassis verified" << std::endl;
    }
}
void CheckSpecialConsumers()
{
    constexpr double Dt=.02;
    // Controlled scenarios, not a full mixed combat race or swept 3D flight.
    for(const auto& V:VehicleLoadouts)
    {
        FVehicleActionState A;FVehicleEffectState E;
        CHECK(A.Initialize(V.VehicleId));CHECK(E.Initialize(V.VehicleId));A.SetActive(true);
        const auto Slot=EActionSlot::Special;
        const auto* Profile=FindEffect(V.VehicleId,Slot);CHECK(Profile!=nullptr);
        FEffectContext C;
        if(Profile->Kind==EEffectKind::WaterPropulsion||Profile->Kind==EEffectKind::AirborneReturn||Profile->Kind==EEffectKind::ClearSlow)
        {
            CHECK(!E.CanStart(Slot,C));CHECK(A.GetCharges(Slot)==A.GetCapacity(Slot));
        }
        C.bInWater=true;C.bHasMovementImpairment=true;C.bGrounded=Profile->Kind!=EEffectKind::AirborneReturn;
        CHECK(E.CanStart(Slot,C));CHECK(A.TryActivate(Slot)!=nullptr);CHECK(E.Start(Slot,C));
        CHECK(A.GetCharges(Slot)==A.GetCapacity(Slot)-1);CHECK(!A.CanActivate(Slot));
        CHECK(A.GetCharges(EActionSlot::Defense)==A.GetCapacity(EActionSlot::Defense));
        const FArcadeDriveTuning Base;
        switch(Profile->Kind)
        {
            case EEffectKind::Acceleration:
            {
                const auto T=FString(V.VehicleId)==TEXT("V12")?ApplyUrbanDash(Base):ApplyAccelerationAbility(Base,FString(V.VehicleId)==TEXT("V04"));
                CHECK(T.Acceleration>Base.Acceleration&&T.MaxSpeed>Base.MaxSpeed);break;
            }
            case EEffectKind::GripBoost:CHECK(E.HasEffect(EEffectKind::GripBoost));break;
            case EEffectKind::MudResistance:
            {
                FWorldDriveProfile S;CHECK(ResolveWorldDrive(TEXT("P03"),V.VehicleId,S));
                FLocalSurfaceContext L;L.Mud=true;
                const auto Normal=ComposeLocalSurface(S,V.VehicleId,L);L.MudResistance=true;
                CHECK(ComposeLocalSurface(S,V.VehicleId,L).Grip>Normal.Grip);break;
            }
            case EEffectKind::WaterPropulsion:
                CHECK(ApplyHydroJet(Base,2,E.HasEffect(Profile->Kind)).Acceleration>Base.Acceleration);
                CHECK(ApplyHydroJet(Base,0,true).Acceleration==Base.Acceleration);break;
            case EEffectKind::VerticalLift:
            {
                double Z=GaleDeckZ;
                for(int I=0;I<50;++I){Z+=GaleVerticalDelta(Z,true,Dt);CHECK(Z<=GaleDeckZ+GaleLiftHeight);}
                CHECK(Z==GaleDeckZ+GaleLiftHeight);
                for(int I=0;I<50;++I)Z+=GaleVerticalDelta(Z,false,Dt);
                CHECK(Z==GaleDeckZ);break;
            }
            case EEffectKind::ClearSlow:
            {
                FSporeStatus S;S.Apply(1.5,1);CHECK(S.IsActive());S.Clear();CHECK(!S.IsActive());break;
            }
            case EEffectKind::GravityStability:
            {
                FWorldDriveProfile S;CHECK(ResolveWorldDrive(TEXT("P08"),V.VehicleId,S));
                FLocalSurfaceContext L;L.Gravity=2.5;L.Anchor=true;
                CHECK(FMath::IsNearlyEqual(ComposeLocalSurface(S,V.VehicleId,L).Grip,S.Grip));break;
            }
            case EEffectKind::TargetCloak:CHECK(IsCloaked(E));CHECK(!CanMaintainGuidance(E));break;
            case EEffectKind::GroundedJump:
            case EEffectKind::AirborneReturn:
            {
                const bool Lunar=Profile->Kind==EEffectKind::AirborneReturn;
                FArcadeJump J;
                if(Lunar)CHECK(CanLunarLaunch(.16,800,false));
                CHECK(J.Start(Lunar?350:650));CHECK(!J.Start());
                double Speed=0,Peak=0;
                for(int I=0;I<400&&J.IsAirborne();++I)
                {
                    J.Advance(Dt,Speed,Lunar?.16:1,Lunar&&I>=25);
                    Peak=FMath::Max(Peak,J.GetHeight());CHECK(J.GetHeight()>=0&&J.GetHeight()<=250);
                }
                CHECK(Peak>0&&!J.IsAirborne());CHECK(Speed>0);
                CHECK(LandingDamage(Speed,.4)>=0);break;
            }
            default:CHECK(false);break;
        }
        E.Advance(10);A.Advance(10);
        CHECK(!E.IsActive(Slot));CHECK(A.CanActivate(Slot));
    }
    std::cout << "Special action controlled scenarios: 12 chassis" << std::endl;
}
void CheckRivalRoster()
{
    int Cases=0;
    for(int32 W=0;W<12;++W)
    {
        const auto World=FString::Printf(TEXT("P%02d"),W+1);
        const auto Home=FString::Printf(TEXT("V%02d"),W+1);
        for(const auto& V:VehicleLoadouts)
            for(const auto& D:DriverProfiles)
            {
                TArray<FRivalRosterEntry> Roster;
                CHECK(BuildRivalRoster(World,V.VehicleId,D.Id,Roster));
                CHECK(Roster.Num()==3);
                bool HomePresent=false;
                for(int32 I=0;I<3;++I)
                {
                    CHECK(FindLoadout(Roster[I].Vehicle)&&FindDriver(Roster[I].Driver));
                    CHECK(Roster[I].Vehicle!=V.VehicleId&&Roster[I].Driver!=D.Id);
                    HomePresent=HomePresent||Roster[I].Vehicle==Home;
                    for(int32 J=0;J<I;++J)
                    {
                        CHECK(Roster[I].Vehicle!=Roster[J].Vehicle);
                        CHECK(Roster[I].Driver!=Roster[J].Driver);
                    }
                }
                CHECK(HomePresent==(Home!=V.VehicleId));
                if(Home!=V.VehicleId)CHECK(Roster[2].Vehicle==Home);
                ++Cases;
            }
    }
    TArray<FRivalRosterEntry> R;
    CHECK(BuildRivalRoster(TEXT("P01"),TEXT("V01"),TEXT("D01"),R));
    const auto First=R[0].Vehicle;
    CHECK(!BuildRivalRoster(TEXT("P13"),TEXT("V01"),TEXT("D01"),R));
    CHECK(!BuildRivalRoster(TEXT("P01"),TEXT("V13"),TEXT("D01"),R));
    CHECK(!BuildRivalRoster(TEXT("P01"),TEXT("V01"),TEXT("D00"),R));
    CHECK(R.Num()==3&&R[0].Vehicle==First);
    std::cout << "Rival roster cases=" << Cases << std::endl;
}
void CheckRivalCombatPolicy()
{
    const auto Careful=ResolveDriverTactics(TEXT("D06")),Heavy=ResolveDriverTactics(TEXT("D08"));
    CHECK(CanCounterDamageThreat(EEffectKind::LockDisruption,EDamageKind::Projectile,true));
    CHECK(!CanCounterDamageThreat(EEffectKind::LockDisruption,EDamageKind::Projectile,false));
    CHECK(CanCounterDamageThreat(EEffectKind::ThermalGuard,EDamageKind::Energy,false));
    CHECK(!CanCounterDamageThreat(EEffectKind::ThermalGuard,EDamageKind::Projectile,false));
    CHECK(!CanCounterDamageThreat(EEffectKind::ObstacleGuard,EDamageKind::Energy,true));
    CHECK(!CanCounterDamageThreat(EEffectKind::CollisionGuard,EDamageKind::Blast,true));
    CHECK(!CanCounterDamageThreat(EEffectKind::LandingGuard,EDamageKind::Projectile,true));
    CHECK(CanProbeHazardDefense(TEXT("V08"))&&CanProbeHazardDefense(TEXT("V09")));
    CHECK(!CanProbeHazardDefense(TEXT("V05"))&&!CanProbeHazardDefense(TEXT("V03")));
    CHECK(ShouldUseHazardDefense(TEXT("V08"),{25.,EDamageKind::Blast,EHitDirection::Front}));
    CHECK(!ShouldUseHazardDefense(TEXT("V08"),{0.,EDamageKind::Blast,EHitDirection::Front}));
    CHECK(ShouldUseHazardDefense(TEXT("V09"),{25.,EDamageKind::Obstacle,EHitDirection::Front}));
    CHECK(!ShouldUseHazardDefense(TEXT("V09"),{25.,EDamageKind::Blast,EHitDirection::Front}));
    CHECK(ShouldUseHazardDefense(TEXT("V04"),{25.,EDamageKind::Heat,EHitDirection::Rear}));
    CHECK(!ShouldUseHazardDefense(TEXT("V04"),{25.,EDamageKind::Blast,EHitDirection::Rear}));
    CHECK(!ShouldCommitForwardShot(Careful,1,2,1000,1,0));
    CHECK(ShouldCommitForwardShot(Careful,1,2,650,1,0));
    CHECK(ShouldCommitForwardShot(Careful,1,2,1000,.25,0));
    CHECK(ShouldCommitForwardShot(Careful,1,2,1000,1,180));
    CHECK(ShouldCommitForwardShot(Heavy,1,2,1000,1,0));
    CHECK(!ShouldCommitForwardShot(Careful,.1,12,100,1,300));
    CHECK(!ShouldCommitForwardShot(Heavy,1,0,100,.2,300));
    CHECK(!ShouldCommitForwardShot(Heavy,1,12,1801,.2,300));
    FRivalBeamContact Rays[3]={{false,200.,.1,300.},{true,1000.,1.,0.},{true,650.,1.,0.}};
    CHECK(FindRivalBeamOpportunity(Careful,1,2,Rays,3,false)==2);
    CHECK(FindRivalBeamOpportunity(Careful,1,2,Rays,2,false)==-1);
    CHECK(FindRivalBeamOpportunity(Heavy,1,2,Rays,3,false)==1);
    CHECK(FindRivalBeamOpportunity(Heavy,1,0,Rays,3,false)==-1);
    Rays[1].Distance=1801.;Rays[2].Distance=1801.;
    CHECK(FindRivalBeamOpportunity(Heavy,1,12,Rays,3,true)==-1);
    Rays[1].Distance=1800.;Rays[2].Eligible=false;
    CHECK(FindRivalBeamOpportunity(Heavy,1,12,Rays,3,true)==1);
    Rays[1].Eligible=false;
    CHECK(FindRivalBeamOpportunity(Heavy,1,12,Rays,3,true)==-1);
    CHECK(FindRivalBeamOpportunity(Heavy,1,12,nullptr,3,true)==-1);
    CHECK(FindRivalBeamOpportunity(Heavy,1,12,Rays,4,true)==-1);
    for(const auto& Driver:DriverProfiles)
    {
        const auto T=ResolveDriverTactics(Driver.Id);
        for(double Health:{.40,.40001,1.})
            for(int Charges:{0,1,2,3})
            {
                const bool Expected=Charges>((T.RearReserve>0&&Health<=.40)?2:1);
                CHECK(ShouldCommitForwardShot(T,Health,Charges,1000,1,0,true)==Expected);
                CHECK(ShouldCommitForwardShot(T,Health,Charges,1000,1,0,false)==
                    (Charges>(T.RearReserve>0?2:1)));
                CHECK(!ShouldCommitForwardShot(T,Health,Charges,1801,.2,300,true));
                CHECK(!ShouldCommitForwardShot(T,Health,Charges,1000,0,300,true));
                for(double Distance:{0.,450.,450.01,700.,1001.})
                    for(bool Closing:{false,true})
                        for(bool Final:{false,true})
                        {
                            const bool ExpectedRear=Charges>0&&Distance<=T.RearRange&&
                                (Charges>T.RearReserve||Closing||(Final&&Health>.40&&Distance<=450.));
                            CHECK(ShouldCommitRearShot(T,Health,Distance,Charges,Closing,Final)==ExpectedRear);
                        }
                CHECK(!ShouldCommitRearShot(T,0.,100.,Charges,true,true));
                CHECK(!ShouldCommitRearShot(T,1.01,100.,Charges,true,true));
                CHECK(!ShouldCommitRearShot(T,Health,-1.,Charges,true,true));
            }
    }
    CHECK(AllowRivalRearAction(false,500.,false,true));
    // Hazard contact already uses a vertical tolerance in production.
    // Verify that lifting over a trap changes contact without changing
    // horizontal distance, and that landing restores contact.
    for(double X:{0.,85.,170.,170.01})
        for(double Z:{-200.,-160.,0.,160.,160.01,200.})
            CHECK(HazardInRange(FVector(X,0,Z),CaltropRadius)==
                (X<=CaltropRadius&&FMath::Abs(Z)<=160.));
    double LiftZ=GaleDeckZ;
    for(int I=0;I<50;++I)LiftZ+=GaleVerticalDelta(LiftZ,true,.02);
    CHECK(!HazardInRange(FVector(0,0,GaleDeckZ-LiftZ),CaltropRadius));
    for(int I=0;I<50;++I)LiftZ+=GaleVerticalDelta(LiftZ,false,.02);
    CHECK(HazardInRange(FVector(0,0,GaleDeckZ-LiftZ),CaltropRadius));
    CHECK(!AllowRivalRearAction(true,500.,false,true));
    CHECK(!AllowRivalRearAction(false,-300.,false,true));
    CHECK(!AllowRivalRearAction(false,99.,false,true));
    CHECK(!AllowRivalRearAction(false,500.,true,true));
    CHECK(AllowRivalRearAction(false,500.,true,false));
    CHECK(!AllowRivalRearAction(false,std::numeric_limits<double>::quiet_NaN(),false,true));
    CHECK(AllowRivalAcceleration(1200.,2500.,2500.,false));
    CHECK(!AllowRivalAcceleration(1200.,2500.,1000.,false));
    CHECK(!AllowRivalAcceleration(1200.,1000.,2500.,false));
    CHECK(!AllowRivalAcceleration(1200.,2500.,2500.,true));
    CHECK(!AllowRivalAcceleration(2300.,3000.,2500.,false));
    CHECK(AllowRivalAcceleration(2300.,3000.,2800.,false));
    // Above the former 2800 cm cap, both clearance and straight horizon
    // must continue increasing with speed.
    CHECK(!AllowRivalAcceleration(3000.,3000.,4000.,false));
    CHECK(!AllowRivalAcceleration(3000.,4000.,3000.,false));
    CHECK(AllowRivalAcceleration(3000.,3350.,3350.,false));
    {
        const FVector Start(0.,0.,GaleDeckZ),Mine(2300.,0.,GaleDeckZ);
        int ExtendedScans=0;
        double Age=.4;
        const auto Blocked=[&](double Distance)
        {
            ++ExtendedScans;
            return FHazardRouteLeg(Start,Start,Start+FVector(Distance,0.,0.),2100.).BlockedBy(Mine,170.,Age);
        };
        CHECK(!Blocked(RivalDetourHorizon));
        CHECK(!ClearRivalAccelerationRoute(2100.,3000.,3000.,false,false,Blocked));
        CHECK(ExtendedScans==2&&RequiredRivalStraight(2100.)==2540.);
        Age=11.8; // This mine expires before arrival.
        CHECK(ClearRivalAccelerationRoute(2100.,3000.,3000.,false,false,Blocked));
        CHECK(!ClearRivalAccelerationRoute(2100.,3000.,3000.,false,true,Blocked));
        CHECK(!ClearRivalAccelerationRoute(2100.,3000.,3000.,true,false,Blocked));
        CHECK(!ClearRivalAccelerationRoute(2100.,2400.,3000.,false,false,Blocked));
        CHECK(!ClearRivalAccelerationRoute(2100.,3000.,2400.,false,false,Blocked));
        CHECK(ClearRivalAccelerationRoute(800.,3000.,3000.,false,false,Blocked));
        CHECK(ExtendedScans==3);
    }
    CHECK(!AllowRivalAcceleration(3000.,3349.9,3350.,false));
    CHECK(!AllowRivalAcceleration(3000.,3350.,3349.9,false));
    CHECK(!AllowRivalAcceleration(3000.,4000.,4000.,true));
    CHECK(!AllowRivalAcceleration(-1.,4000.,4000.,false));
    CHECK(!AllowRivalAcceleration(3000.,std::numeric_limits<double>::infinity(),4000.,false));
    CHECK(!AllowRivalAcceleration(std::numeric_limits<double>::quiet_NaN(),3000.,3000.,false));
    for(const char* Vehicle:{"V01","V04","V12"})
    {
        CHECK(ShouldUseRivalLandBoost(Vehicle,{.24,0.,0.},500.,3000.,2600.,true));
        CHECK(ShouldUseRivalLandBoost(Vehicle,{.48,0.,0.},500.,1500.,2600.,true));
        CHECK(ShouldUseRivalLandBoost(Vehicle,{.24,0.,0.},570.,3000.,2600.,true));
        CHECK(!ShouldUseRivalLandBoost(Vehicle,{.24,0.,0.},571.,3000.,2600.,true));
        CHECK(!ShouldUseRivalLandBoost(Vehicle,{.6,0.,0.},1800.,3000.,2600.,true));
        CHECK(!ShouldUseRivalLandBoost(Vehicle,{.24,0.,0.},-500.,3000.,2600.,true));
        CHECK(!ShouldUseRivalLandBoost(Vehicle,{.24,.10,0.},500.,3000.,2600.,true));
        CHECK(!ShouldUseRivalLandBoost(Vehicle,{.24,0.,.01},500.,3000.,2600.,true));
        CHECK(!ShouldUseRivalLandBoost(Vehicle,{.24,0.,0.},500.,3000.,2600.,false));
        CHECK(!ShouldUseRivalLandBoost(Vehicle,{.24,0.,0.},500.,3000.,2200.,true));
        CHECK(!ShouldUseRivalLandBoost(Vehicle,{.24,0.,0.},500.,std::numeric_limits<double>::infinity(),2600.,true));
        CHECK(!ShouldUseRivalLandBoost(Vehicle,{std::numeric_limits<double>::quiet_NaN(),0.,0.},500.,3000.,2600.,true));
    }
    CHECK(ShouldUseRivalLandBoost(TEXT("V01"),{.24,0.,0.},500.,3000.,2300.,true));
    CHECK(!ShouldUseRivalLandBoost(TEXT("V12"),{.24,0.,0.},500.,3000.,2300.,true));
    CHECK(!ShouldUseRivalLandBoost(TEXT("V05"),{.24,0.,0.},500.,3000.,2600.,true));
    CHECK(ShouldUseRivalMudAssist({.8,0.,0.},true,600.,1500.,2000.,true));
    CHECK(!ShouldUseRivalMudAssist({.8,0.,0.},false,600.,1500.,2000.,true));
    CHECK(!ShouldUseRivalMudAssist({.8,0.,0.},true,1150.,1500.,2000.,true));
    CHECK(!ShouldUseRivalMudAssist({.8,0.,0.},true,600.,1500.,2000.,false));
    CHECK(!ShouldUseRivalMudAssist({.8,0.,0.},true,600.,1500.,1500.,true));
    CHECK(ShouldUseRivalTractionAssist(.7,350.,1000.,800.));
    CHECK(!ShouldUseRivalTractionAssist(.7,250.,2000.,800.));
    CHECK(!ShouldUseRivalTractionAssist(1.,350.,1000.,800.));
    CHECK(!ShouldUseRivalTractionAssist(.7,350.,-1000.,800.));
    CHECK(!ShouldUseRivalTractionAssist(.7,350.,1000.,500.));
    CHECK(!ShouldUseRivalTractionAssist(.7,200.,1000.,800.));
    CHECK(AllowRivalAccelerationCharge(2,0,3));
    CHECK(!AllowRivalAccelerationCharge(1,0,3));
    CHECK(!AllowRivalAccelerationCharge(1,1,3));
    CHECK(AllowRivalAccelerationCharge(1,1,3,4,4,.8));
    CHECK(!AllowRivalAccelerationCharge(1,0,3,4,4,.8));
    CHECK(!AllowRivalAccelerationCharge(1,1,3,2,4,.8));
    CHECK(!AllowRivalAccelerationCharge(1,1,3,4,4,.4));
    CHECK(!AllowRivalAccelerationCharge(1,1,3,5,4,.8));
    CHECK(AllowRivalAccelerationCharge(1,2,3));
    CHECK(!AllowRivalAccelerationCharge(0,2,3));
    CHECK(!AllowRivalAccelerationCharge(2,3,3));
    CHECK(!AllowRivalAccelerationCharge(2,-1,3));
    CHECK(!AllowRivalAccelerationCharge(2,0,0));
    FRivalJumpPlan JumpPlan;
    for(double Gravity:{0.,.16,1.,3.})
    {
        CHECK(PlanRivalSuspensionJump(900.,Gravity,100.,10000.,JumpPlan));
        CHECK(JumpPlan.Count>1&&JumpPlan.Count<=FRivalJumpPlan::MaxSamples);
        if(JumpPlan.Count<=1||JumpPlan.Count>FRivalJumpPlan::MaxSamples)continue;
        FArcadeJump Actual;
        CHECK(Actual.Start());
        for(int32 I=0;I<JumpPlan.Count;++I)
        {
            double LandingSpeed=0.;
            Actual.Advance(FRivalJumpPlan::StepSeconds,LandingSpeed,Gravity);
            const auto& Sample=JumpPlan.Samples[I];
            CHECK(FMath::IsNearlyEqual(Sample.Distance,900.*FRivalJumpPlan::StepSeconds*(I+1),.001));
            CHECK(FMath::IsNearlyEqual(Sample.Height,Actual.GetHeight(),.001));
            CHECK(Sample.Height>=0.&&Sample.Height<=250.);
        }
        CHECK(!Actual.IsAirborne());
        CHECK(JumpPlan.Samples[JumpPlan.Count-1].Height==0.);
        CHECK(JumpPlan.Samples[JumpPlan.Count-1].Distance>100.);
    }
    CHECK(PlanRivalSuspensionJump(900.,1.,600.,3000.,JumpPlan));
    const FVector JumpStart(0.,0.,GaleDeckZ),JumpForward(1.,0.,0.);
    int JumpSweeps=0;
    CHECK(ClearRivalJumpRoute(JumpStart,JumpForward,GaleDeckZ,JumpPlan,
        [&](const FVector&,const FVector&){++JumpSweeps;return true;}));
    CHECK(JumpSweeps==JumpPlan.Count);
    CHECK(!ClearRivalJumpRoute(JumpStart,JumpForward,GaleDeckZ,JumpPlan,
        [&](const FVector& A,const FVector& B)
        {return !FHazardRouteLeg(JumpStart,A,B,900.).BlockedBy(FVector(1100.,0.,GaleDeckZ),170.,1.);}));
    CHECK(!ClearRivalJumpRoute(JumpStart,JumpForward,GaleDeckZ,FRivalJumpPlan{},
        [](const FVector&,const FVector&){return true;}));
    CHECK(!PlanRivalSuspensionJump(900.,1.,600.,700.,JumpPlan)); // straight ends mid-flight
    CHECK(JumpPlan.Count==0);
    CHECK(!PlanRivalSuspensionJump(900.,1.,3000.,5000.,JumpPlan)); // lands before obstruction
    CHECK(!PlanRivalSuspensionJump(900.,1.,600.,600.,JumpPlan));
    CHECK(!PlanRivalSuspensionJump(0.,1.,600.,3000.,JumpPlan));
    CHECK(!PlanRivalSuspensionJump(-900.,1.,600.,3000.,JumpPlan));
    CHECK(!PlanRivalSuspensionJump(900.,-1.,600.,3000.,JumpPlan));
    CHECK(!PlanRivalSuspensionJump(900.,3.1,600.,3000.,JumpPlan));
    CHECK(!PlanRivalSuspensionJump(900.,1.,0.,3000.,JumpPlan));
    CHECK(!PlanRivalSuspensionJump(900.,1.,600.,std::numeric_limits<double>::infinity(),JumpPlan));
    CHECK(!PlanRivalSuspensionJump(900.,std::numeric_limits<double>::quiet_NaN(),600.,3000.,JumpPlan));
    CHECK(JumpPlan.Count==0);
    FRivalJumpPlan ReturnPlan;
    FArcadeJump CurrentFlight;
    CHECK(!PlanRivalRCSReturn(CurrentFlight,900.,.16,ReturnPlan));
    CHECK(ReturnPlan.Count==0);
    for(double Height:{1.,80.,180.,250.})
    {
        CurrentFlight.RestoreAtHeight(Height);
        for(double Speed:{0.,900.,1800.})
        {
            CHECK(PlanRivalRCSReturn(CurrentFlight,Speed,.16,ReturnPlan));
            CHECK(CurrentFlight.IsAirborne()&&CurrentFlight.GetHeight()==Height);
            CHECK(ReturnPlan.Count>0&&ReturnPlan.Count<=FRivalJumpPlan::MaxSamples);
            if(ReturnPlan.Count<=0||ReturnPlan.Count>FRivalJumpPlan::MaxSamples)continue;
            FArcadeJump ActualReturn=CurrentFlight;
            double PreviousHeight=Height;
            for(int32 I=0;I<ReturnPlan.Count;++I)
            {
                double LandingSpeed=0.;
                ActualReturn.Advance(FRivalJumpPlan::StepSeconds,LandingSpeed,.16,true);
                const auto& Sample=ReturnPlan.Samples[I];
                CHECK(FMath::IsNearlyEqual(Sample.Height,ActualReturn.GetHeight(),.001));
                CHECK(FMath::IsNearlyEqual(Sample.Distance,Speed*FRivalJumpPlan::StepSeconds*(I+1),.001));
                CHECK(Sample.Height>=0.&&Sample.Height<=PreviousHeight);
                PreviousHeight=Sample.Height;
            }
            CHECK(!ActualReturn.IsAirborne()&&ReturnPlan.Samples[ReturnPlan.Count-1].Height==0.);
        }
    }
    CurrentFlight.Clear();
    CHECK(CurrentFlight.Start(350.));
    double InitialLandingSpeed=0.;
    CurrentFlight.Advance(.05,InitialLandingSpeed,.16);
    const double OriginalHeight=CurrentFlight.GetHeight();
    CHECK(PlanRivalRCSReturn(CurrentFlight,900.,.16,ReturnPlan));
    CHECK(CurrentFlight.IsAirborne()&&CurrentFlight.GetHeight()==OriginalHeight);
    CHECK(!PlanRivalRCSReturn(CurrentFlight,-1.,.16,ReturnPlan));
    CHECK(!PlanRivalRCSReturn(CurrentFlight,900.,-1.,ReturnPlan));
    CHECK(!PlanRivalRCSReturn(CurrentFlight,900.,3.1,ReturnPlan));
    CHECK(!PlanRivalRCSReturn(CurrentFlight,std::numeric_limits<double>::infinity(),.16,ReturnPlan));
    CHECK(!PlanRivalRCSReturn(CurrentFlight,900.,std::numeric_limits<double>::quiet_NaN(),ReturnPlan));
    CHECK(ReturnPlan.Count==0);
    // RCS spends must account for timed nonblocking ground traps even when
    // the racer is stationary. A distance-derived chord would have zero time.
    for(const double Speed:{0.,120.,900.})
    {
        CurrentFlight.RestoreAtHeight(250.);
        CHECK(PlanRivalRCSReturn(CurrentFlight,Speed,.16,ReturnPlan));
        const FVector Start(0.,0.,GaleDeckZ+250.),Velocity(Speed,0.,0.);
        int32 Queries=0;
        CHECK(ClearRivalRCSRoute(Start,Velocity,GaleDeckZ,ReturnPlan,
            [&](const FVector& A,const FVector& B,double Delay,double Duration)
            {
                CHECK(FMath::IsNearlyEqual(Delay,Queries*FRivalJumpPlan::StepSeconds));
                CHECK(Duration==FRivalJumpPlan::StepSeconds);
                CHECK(FMath::IsNearlyEqual(B.X-A.X,Speed*Duration,.001));
                CHECK(B.Z<=A.Z);++Queries;return true;
            }));
        CHECK(Queries==ReturnPlan.Count);
        const FVector Mine(ReturnPlan.Samples[ReturnPlan.Count-1].Distance,0.,GaleDeckZ);
        const auto ClearOfMine=[&](const FVector& Position,double Age)
        {
            return ClearRivalRCSRoute(Start,Velocity,GaleDeckZ,ReturnPlan,
                [&](const FVector& A,const FVector& B,double Delay,double Duration)
                {return !FHazardRouteLeg(A,B,Delay,Duration).BlockedBy(Position,170.,Age);});
        };
        CHECK(!ClearOfMine(Mine,0.)); // arms before descent enters the trigger band
        CHECK(!ClearOfMine(Mine,1.));
        CHECK(ClearOfMine(Mine,11.95)); // expired before the trigger band
        CHECK(ClearOfMine(Mine+FVector(0.,221.,0.),1.));
        Queries=0;
        CHECK(!ClearRivalRCSRoute(Start,Velocity,GaleDeckZ,ReturnPlan,
            [&](const FVector&,const FVector&,double,double){return ++Queries<2;}));
        CHECK(Queries==2);
        auto Invalid=ReturnPlan;
        Invalid.Samples[Invalid.Count-1].Height=1.;Queries=0;
        CHECK(!ClearRivalRCSRoute(Start,Velocity,GaleDeckZ,Invalid,
            [&](const FVector&,const FVector&,double,double){++Queries;return true;}));
        CHECK(Queries==0);
    }
    CurrentFlight.RestoreAtHeight(1.);
    CHECK(PlanRivalRCSReturn(CurrentFlight,0.,.16,ReturnPlan));
    const auto LowReturnClear=[&](double Age)
    {
        return ClearRivalRCSRoute(FVector(0.,0.,GaleDeckZ+1.),FVector::ZeroVector,GaleDeckZ,ReturnPlan,
            [&](const FVector& A,const FVector& B,double Delay,double Duration)
            {return !FHazardRouteLeg(A,B,Delay,Duration).BlockedBy(FVector(0.,0.,GaleDeckZ),170.,Age);});
    };
    CHECK(LowReturnClear(0.)&&!LowReturnClear(1.));
    // Anchor selection is based on the same effective surface factor used
    // by movement, including gravity mine exposure and invalid fields.
    for(double Gravity:{.25,.5,1.,2.5,3.})
        for(double Exposure:{0.,.25,1.,2.})
        {
            FWorldDriveProfile Surface;
            Surface.GravityExposure=Exposure;
            const auto Normal=ApplyGravitySurface(Surface,Gravity,false);
            const auto Anchored=ApplyGravitySurface(Surface,Gravity,true);
            CHECK(ShouldUseRivalGravityAnchor(Gravity,Exposure)==(Gravity!=1.&&Exposure>0.));
            CHECK(FMath::IsNearlyEqual(Anchored.Grip,Surface.Grip));
            CHECK(FMath::IsNearlyEqual(Anchored.MaxSpeed,Surface.MaxSpeed));
            CHECK(ShouldUseRivalGravityAnchor(Gravity,Exposure)==
                !FMath::IsNearlyEqual(Normal.Grip,Anchored.Grip));
        }
    CHECK(!ShouldUseRivalGravityAnchor(0.,1.));
    CHECK(!ShouldUseRivalGravityAnchor(3.1,1.));
    CHECK(!ShouldUseRivalGravityAnchor(2.5,-1.));
    CHECK(!ShouldUseRivalGravityAnchor(2.5,2.1));
    CHECK(!ShouldUseRivalGravityAnchor(std::numeric_limits<double>::quiet_NaN(),1.));
    CHECK(!ShouldUseRivalGravityAnchor(2.5,std::numeric_limits<double>::infinity()));
    FGravityImpairment MineGravity;
    MineGravity.Apply(3.);
    CHECK(ShouldUseRivalGravityAnchor(MineGravity.Gravity(1.,false),1.));
    CHECK(!ShouldUseRivalGravityAnchor(MineGravity.Gravity(1.,false),0.));
    MineGravity.Advance(3.);
    CHECK(!ShouldUseRivalGravityAnchor(MineGravity.Gravity(1.,false),1.));
    // A clear ascent is insufficient if descent or the exit segment overlaps
    // a trap, or if the required checkpoint interrupts the flight corridor.
    const FVector LiftStart(0.,0.,GaleDeckZ),LiftDirection(1.,0.,0.);
    int Sweeps=0;
    const auto ClearFlight=[&](const FVector&,const FVector&){++Sweeps;return true;};
    CHECK(!ClearRivalGaleRoute(LiftStart,LiftDirection,900.,600.,1.,1199.,ClearFlight));
    CHECK(!ClearRivalGaleRoute(LiftStart,LiftDirection,900.,760.,1.,1259.,ClearFlight));
    CHECK(!ClearRivalGaleRoute(LiftStart,FVector(1.,0.,1.),900.,600.,1.,2500.,ClearFlight));
    CHECK(!ClearRivalGaleRoute(LiftStart,LiftDirection,900.,600.,1.,std::numeric_limits<double>::quiet_NaN(),ClearFlight));
    CHECK(Sweeps==0);
    CHECK(ClearRivalGaleRoute(LiftStart,LiftDirection,900.,600.,1.,1200.,ClearFlight)&&Sweeps==3);
    for(int FailAt=1;FailAt<=4;++FailAt)
    {
        Sweeps=0;
        CHECK(!ClearRivalGaleRoute(LiftStart,LiftDirection,900.,760.,1.,1260.,
            [&](const FVector&,const FVector&){return ++Sweeps!=FailAt;}));
        CHECK(Sweeps==FailAt);
    }
    const auto LiftPast=[&](double X,double Age)
    {
        return ClearRivalGaleRoute(LiftStart,LiftDirection,900.,600.,1.,1600.,
            [&](const FVector& A,const FVector& B)
            {return !FHazardRouteLeg(LiftStart,A,B,900.).BlockedBy(FVector(X,0.,GaleDeckZ),170.,Age);});
    };
    CHECK(!LiftPast(150.,1.)&&LiftPast(600.,1.)&&!LiftPast(1100.,1.));
    CHECK(LiftPast(1100.,11.25)); // expires in flight
    FGaleLiftPlan LiftPlan;
    CHECK(PlanGaleLift(GaleDeckZ,900.,600.,1.,LiftPlan));
    CHECK(FMath::IsNearlyEqual(LiftPlan.RiseDistance,300.));
    CHECK(FMath::IsNearlyEqual(LiftPlan.HoldEndDistance,900.));
    CHECK(FMath::IsNearlyEqual(LiftPlan.LandingDistance,1200.));
    CHECK(PlanGaleLift(GaleDeckZ+100.,1800.,600.,1.,LiftPlan));
    CHECK(FMath::IsNearlyEqual(LiftPlan.RiseDistance,300.));
    CHECK(FMath::IsNearlyEqual(LiftPlan.LandingDistance,2400.));
    CHECK(PlanGaleLift(GaleDeckZ,900.,300.,1.,LiftPlan)); // exact rise boundary
    CHECK(!PlanGaleLift(GaleDeckZ,900.,299.,1.,LiftPlan));
    CHECK(LiftPlan.RiseDistance==0.&&LiftPlan.HoldEndDistance==0.&&LiftPlan.LandingDistance==0.);
    CHECK(!PlanGaleLift(GaleDeckZ,900.,900.,1.,LiftPlan)); // expires at encounter
    CHECK(!PlanGaleLift(GaleDeckZ,900.,600.,.5,LiftPlan)); // expires too early
    CHECK(!PlanGaleLift(GaleDeckZ,0.,600.,1.,LiftPlan));
    CHECK(!PlanGaleLift(GaleDeckZ,-900.,600.,1.,LiftPlan));
    CHECK(!PlanGaleLift(GaleDeckZ,900.,0.,1.,LiftPlan));
    CHECK(!PlanGaleLift(GaleDeckZ,900.,600.,0.,LiftPlan));
    CHECK(!PlanGaleLift(std::numeric_limits<double>::quiet_NaN(),900.,600.,1.,LiftPlan));
    CHECK(!PlanGaleLift(GaleDeckZ,std::numeric_limits<double>::infinity(),600.,1.,LiftPlan));
    CHECK(!PlanGaleLift(GaleDeckZ,900.,std::numeric_limits<double>::infinity(),1.,LiftPlan));
    CHECK(!PlanGaleLift(GaleDeckZ,900.,600.,std::numeric_limits<double>::quiet_NaN(),LiftPlan));
    CHECK(ShouldUseRivalGaleLift({.5,0.,0.},900.,600.));
    CHECK(!ShouldUseRivalGaleLift({.5,0.,0.},900.,600.,true));
    CHECK(ShouldUseRivalGaleLift({.5,0.,0.},1800.,1200.));
    CHECK(!ShouldUseRivalGaleLift({.5,0.,0.},900.,1200.));
    CHECK(!ShouldUseRivalGaleLift({.5,0.,0.},1800.,400.));
    CHECK(!ShouldUseRivalGaleLift({.5,.3,0.},900.,600.));
    CHECK(!ShouldUseRivalGaleLift({.5,0.,.1},900.,600.));
    CHECK(!ShouldUseRivalGaleLift({.5,0.,0.},700.,600.));
    CHECK(!ShouldUseRivalGaleLift({.5,0.,0.},900.,std::numeric_limits<double>::quiet_NaN()));
    CHECK(IsCredibleWeaponThreat(900,.8,1,.3));
    CHECK(!IsCredibleWeaponThreat(900,.8,1,.3,true,0.));
    CHECK(!IsCredibleWeaponThreat(900,.8,1,.3,false,181.));
    CHECK(IsCredibleWeaponThreat(900,.8,1,.3,false,-180.));
    CHECK(!IsCredibleWeaponThreat(900,.8,1,.3,false,std::numeric_limits<double>::quiet_NaN()));
    CHECK(CommitThreatDefense(1500,.8,.3,2));
    CHECK(!CommitThreatDefense(1500,.8,.3,1));
    CHECK(CommitThreatDefense(900,.8,.3,1));
    CHECK(CommitThreatDefense(1500,.95,.1,1));
    CHECK(!CommitThreatDefense(1500,.95,.2,1));
    CHECK(!CommitThreatDefense(900,.8,.3,0));
    FGaleBurst ThreatBurst;
    CHECK(!ShouldCommitRivalThreatDefense(900,.95,0,1.,true,0.,1,&ThreatBurst));
    CHECK(ThreatBurst.Start());
    CHECK(FMath::IsNearlyEqual(ThreatBurst.SecondsUntilNext(),GaleBurstInterval));
    CHECK(ShouldCommitRivalThreatDefense(1500,.95,0,1.,true,0.,1,&ThreatBurst));
    CHECK(!ShouldCommitRivalThreatDefense(1500,.8,0,1.,true,0.,1,&ThreatBurst));
    CHECK(ShouldCommitRivalThreatDefense(1500,.8,0,1.,true,0.,2,&ThreatBurst));
    CHECK(!ShouldCommitRivalThreatDefense(900,.95,0,1.,true,181.,2,&ThreatBurst));
    CHECK(!ShouldCommitRivalThreatDefense(900,.5,0,1.,true,0.,2,&ThreatBurst));
    CHECK(!ShouldCommitRivalThreatDefense(900,.95,0,1.,true,0.,0,&ThreatBurst));
    int32 QueuedShots=0;
    for(int32 I=0;I<15;++I)if(ThreatBurst.Advance(.02))++QueuedShots;
    CHECK(QueuedShots==GaleBurstShots-1&&!ThreatBurst.IsActive()&&ThreatBurst.SecondsUntilNext()==0.);
    CHECK(!ShouldCommitRivalThreatDefense(900,.95,0,1.,true,0.,1,&ThreatBurst));
    CHECK(ShouldCommitRivalThreatDefense(900,.95,1,.3,false,0.,1,&ThreatBurst));
    CHECK(ThreatBurst.Start());ThreatBurst.Clear();
    CHECK(!ShouldCommitRivalThreatDefense(900,.95,0,1.,true,0.,1,&ThreatBurst));
    // With spare charges, commitment must match the shared threat bounds.
    for(double Distance:{-1.,0.,900.,1800.,1801.})
        for(double Facing:{.64,.65,.9,1.,1.001})
            for(double Cooldown:{-.01,0.,.1,.4,.41})
            {
                const bool Credible=IsCredibleWeaponThreat(Distance,Facing,1,Cooldown);
                CHECK(CommitThreatDefense(Distance,Facing,Cooldown,2)==Credible);
                CHECK(CommitThreatDefense(Distance,Facing,Cooldown,1)==
                    (Credible&&(Distance<=900.||(Facing>=.9&&Cooldown<=.1))));
                CHECK(!CommitThreatDefense(Distance,Facing,Cooldown,0));
            }
    CHECK(!IsCredibleWeaponThreat(900,.5,1,.3));
    CHECK(!IsCredibleWeaponThreat(900,.8,0,.3));
    CHECK(!IsCredibleWeaponThreat(900,.8,1,.5));
    CHECK(!IsCredibleWeaponThreat(900,std::numeric_limits<double>::quiet_NaN(),1,0));
    for(const auto& V:VehicleLoadouts)
    {
        EDamageKind Kind;
        CHECK(ForwardThreatDamage(V.VehicleId,Kind));
        CHECK(ShouldUseThreatDefense(TEXT("V01"),V.VehicleId,EHitDirection::Rear));
        CHECK(!ShouldUseThreatDefense(TEXT("V01"),V.VehicleId,EHitDirection::Front));
        CHECK(!ShouldUseThreatDefense(TEXT("V03"),V.VehicleId,EHitDirection::Rear));
        CHECK(!ShouldUseThreatDefense(TEXT("V09"),V.VehicleId,EHitDirection::Rear));
        CHECK(!ShouldUseThreatDefense(TEXT("V10"),V.VehicleId,EHitDirection::Rear));
        CHECK(!ShouldUseThreatDefense(TEXT("V12"),V.VehicleId,EHitDirection::Rear));
        CHECK(!ShouldUseThreatDefense(TEXT("V11"),V.VehicleId,EHitDirection::Rear));
        CHECK(!ShouldUseThreatDefense(TEXT("V02"),V.VehicleId,EHitDirection::Unknown));
    }
    CHECK(ShouldUseThreatDefense(TEXT("V08"),TEXT("V08"),EHitDirection::Rear));
    CHECK(!ShouldUseThreatDefense(TEXT("V08"),TEXT("V02"),EHitDirection::Rear));
    CHECK(ShouldUseThreatDefense(TEXT("V04"),TEXT("V02"),EHitDirection::Front));
    CHECK(!ShouldUseThreatDefense(TEXT("V04"),TEXT("V01"),EHitDirection::Rear));
    CHECK(ShouldUseThreatDefense(TEXT("V11"),TEXT("V01"),EHitDirection::Front));
    CHECK(ShouldUseThreatDefense(TEXT("V05"),TEXT("V01"),EHitDirection::Rear));
    CHECK(!ShouldUseThreatDefense(TEXT("V05"),TEXT("V04"),EHitDirection::Rear));
    CHECK(!ShouldUseThreatDefense(TEXT("V99"),TEXT("V01"),EHitDirection::Rear));
    CHECK(!ShouldUseThreatDefense(TEXT("V01"),TEXT("V99"),EHitDirection::Rear));

    // Every approved vehicle, four hit directions and all damage families.
    // These expectations deliberately use chassis IDs rather than copying the
    // effect-kind switch, so catalog changes are covered too.
    for(const auto& V:VehicleLoadouts)
    {
        const auto* Guard=FindEffect(V.VehicleId,EActionSlot::Defense);
        CHECK(Guard!=nullptr);
        if(!Guard)continue;
        const FString Id=V.VehicleId;
        for(auto Dir:{EHitDirection::Front,EHitDirection::Rear,EHitDirection::Side,EHitDirection::Unknown})
        {
            bool AnyThreat=false;
            for(const auto& Attacker:VehicleLoadouts)
                AnyThreat=AnyThreat||ShouldUseThreatDefense(Id,Attacker.VehicleId,Dir);
            CHECK(CanProbeThreatDefense(Guard->Kind,Dir)==AnyThreat);
            for(auto Kind:{EDamageKind::Projectile,EDamageKind::Energy,EDamageKind::Blast,
                EDamageKind::Collision,EDamageKind::Debris,EDamageKind::Heat,
                EDamageKind::Corrosion,EDamageKind::Obstacle,EDamageKind::Landing})
            {
                const bool Expected=
                    (Id==TEXT("V03")&&(Kind==EDamageKind::Collision||Kind==EDamageKind::Debris))||
                    (Id==TEXT("V04")&&Kind==EDamageKind::Heat)||
                    (Id==TEXT("V07")&&Kind==EDamageKind::Corrosion&&Dir==EHitDirection::Unknown)||
                    (Id==TEXT("V09")&&Kind==EDamageKind::Obstacle)||
                    (Id==TEXT("V10")&&(Kind==EDamageKind::Landing||
                        (Kind==EDamageKind::Collision&&Dir==EHitDirection::Side)))||
                    (Id==TEXT("V12")&&Kind==EDamageKind::Collision&&Dir==EHitDirection::Side);
                CHECK(ShouldReactToRivalDamage(Guard->Kind,{10.,Kind,Dir})==Expected);
                CHECK(!ShouldReactToRivalDamage(Guard->Kind,{0.,Kind,Dir}));
                CHECK(!ShouldReactToRivalDamage(Guard->Kind,{-1.,Kind,Dir}));
                CHECK(!ShouldReactToRivalDamage(Guard->Kind,{std::numeric_limits<double>::quiet_NaN(),Kind,Dir}));
                CHECK(!ShouldReactToRivalDamage(Guard->Kind,{std::numeric_limits<double>::infinity(),Kind,Dir}));
            }
        }
        CHECK(!CanProbeThreatDefense(Guard->Kind,static_cast<EHitDirection>(255)));
    }
}
void CheckBendPlanning()
{
    const auto D=MakeDesertPrototype();
    FUpcomingBend Bend;
    CHECK(!FindUpcomingBend(D,1,1,{4000,0,120},Bend));
    CHECK(FindUpcomingBend(D,1,1,{8600,0,120},Bend));
    CHECK(Bend.Distance>=250&&Bend.Distance<=500);
    CHECK(Bend.DirectionDot>.65&&Bend.DirectionDot<.8);
    CHECK(!FindUpcomingBend(D,-1,1,{8600,0,120},Bend));
    for(int32 I=1;I<=12;++I)
    {
        FTrackDefinition Track;
        CHECK(ResolveDefinedWorld(FString::Printf(TEXT("P%02d"),I),Track));
        const auto& Gates=Track.GetGateDistances();
        double W=0,Remaining=0,S=0,Start=0,End=0,Fraction=0;
        FVector P,F,Along;
        CHECK(Track.Sample(Gates[0]+.5,P,F,W));
        CHECK(Track.ProjectExpectedSector(0,0,P,S,Start,End));
        CHECK(FMath::IsNearlyEqual(S,End,.001));
        CHECK(Track.SectorFraction(0,0,P,Fraction)&&Fraction<1.);
        CHECK(!DefinedStraightHorizon(Track,0,0,P,Along,Remaining));
        CHECK(FMath::IsNearlyEqual(Remaining,0.,.001));
        CHECK(Track.Sample(Gates[0]-200.,P,F,W));
        CHECK(DefinedStraightHorizon(Track,0,0,P,Along,Remaining));
        CHECK(FMath::IsNearlyEqual(Remaining,200.,.001));
        FTrackRoadPlan Road;CHECK(BuildTrackRoadPlan(Track,Road));
        FVector Aim,Expected;
        bool Recovering=false;
        for(int64 Progress:{int64(0),int64(Gates.Num())})
        {
            const double TargetGate=Gates[0]+(Progress==0?0.:Track.GetLength());
            CHECK(Track.Sample(TargetGate-.5,P,F,W));
            CHECK(ResolveDefinedRoute(Track,Road,0,Progress,P,1200.,false,Aim,Recovering));
            CHECK(!Recovering);
            CHECK(Track.Sample(TargetGate+300.,Expected,F,W));
            CHECK(FVector::Dist2D(Aim,Expected)<.01);
            CHECK(Track.Sample(TargetGate-450.,Expected,F,W));
            for(double PlaneOffset:{0.,.5})
            {
                CHECK(Track.Sample(TargetGate+PlaneOffset,P,F,W));
                CHECK(ResolveDefinedRoute(Track,Road,0,Progress,P,1200.,false,Aim,Recovering));
                CHECK(Recovering&&FVector::Dist2D(Aim,Expected)<.01);
                CHECK(ResolveDefinedRoute(Track,Road,0,Progress,P,1200.,true,Aim,Recovering));
                CHECK(Recovering&&FVector::Dist2D(Aim,Expected)<.01);
            }
            CHECK(Track.Sample(TargetGate-450.,P,F,W));
            CHECK(ResolveDefinedRoute(Track,Road,0,Progress,P,500.,true,Aim,Recovering));
            CHECK(!Recovering);
        }
        // Clearance sampling must reject oversized chords rather than
        // silently increasing the 50 cm sampling interval.
        CHECK(Track.Sample(Gates[0]-450.,P,F,W));
        CHECK(DefinedRouteChord(Road,{},P,P,false));
        CHECK(!DefinedRouteChord(Road,{},P,P+FVector(3200.01,0,0),false));
        TArray<FDefinedTrackObstacle> Blocking;
        Blocking.Add({EDefinedObstacleKind::UrbanBarrier,P,F,FVector(280,180,450)});
        CHECK(!DefinedRouteChord(Road,Blocking,P,P,false));
        // Obstacle clearance is invariant to authored forward-vector scale
        // and fails closed for invalid planar geometry.
        const FVector Side=FVector::CrossProduct(FVector::UpVector,F);
        CHECK(!ClearsDefinedRouteObstacles(Blocking,P+F*260.));
        CHECK(ClearsDefinedRouteObstacles(Blocking,P+F*280.));
        CHECK(!ClearsDefinedRouteObstacles(Blocking,P+Side*210.));
        CHECK(ClearsDefinedRouteObstacles(Blocking,P+Side*230.));
        Blocking[0].Forward=F*3.;
        CHECK(!ClearsDefinedRouteObstacles(Blocking,P+F*260.));
        CHECK(ClearsDefinedRouteObstacles(Blocking,P+F*280.));
        Blocking[0].Forward=FVector(0,0,1);
        CHECK(!ClearsDefinedRouteObstacles(Blocking,P+F*1000.));
        Blocking[0].Forward=F;
        Blocking[0].Size.X=0.;
        CHECK(!ClearsDefinedRouteObstacles(Blocking,P+F*1000.));
        // Route resolution is transactional even when no chord is available.
        FTrackRoadPlan EmptyRoad;
        for(int64 Progress:{int64(0),int64(Gates.Num())})
        {
            const double TargetGate=Gates[0]+(Progress==0?0.:Track.GetLength());
            CHECK(Track.Sample(TargetGate+.5,P,F,W));
            for(bool PreviousRecovery:{false,true})
            {
                const FVector PreviousAim(123,456,789);
                Aim=PreviousAim;
                Recovering=PreviousRecovery;
                CHECK(!ResolveDefinedRoute(Track,EmptyRoad,0,Progress,P,500.,PreviousRecovery,Aim,Recovering));
                CHECK(FVector::Dist2D(Aim,PreviousAim)<.01&&Aim.Z==PreviousAim.Z);
                CHECK(Recovering==PreviousRecovery);
            }
            CHECK(Track.Sample(TargetGate-450.,P,F,W));
            Aim=FVector(123,456,789);
            Recovering=true;
            CHECK(!ResolveDefinedRoute(Track,EmptyRoad,0,Progress,P,500.,true,Aim,Recovering));
            CHECK(Recovering&&Aim.X==123&&Aim.Y==456&&Aim.Z==789);
        }
        const double ClosingEnd=Track.GetLength()+Gates[0];
        CHECK(Track.Sample(ClosingEnd+.5,P,F,W));
        CHECK(Track.ProjectExpectedSector(Gates.Num(),0,P,S,Start,End));
        CHECK(FMath::IsNearlyEqual(S,ClosingEnd,.001));
        CHECK(!DefinedStraightHorizon(Track,0,Gates.Num(),P,Along,Remaining));
        CHECK(FMath::IsNearlyEqual(Remaining,0.,.001));
        CHECK(Track.Sample(ClosingEnd-200.,P,F,W));
        CHECK(DefinedStraightHorizon(Track,0,Gates.Num(),P,Along,Remaining));
        CHECK(FMath::IsNearlyEqual(Remaining,200.,.001));
    }
    const FUpcomingBend Mild{400,.95,850},Sharp{400,.2,850},Narrow{400,.2,450};
    FArcadeDriveTuning Normal,Slippery;
    Slippery.Grip=2;Slippery.Brake=1600;
    CHECK(BendApproachSpeed(Mild,Normal,1)>BendApproachSpeed(Sharp,Normal,1));
    CHECK(BendApproachSpeed(Sharp,Normal,1)>BendApproachSpeed(Narrow,Normal,1));
    CHECK(BendApproachSpeed(Sharp,Normal,1)>BendApproachSpeed(Sharp,Slippery,1));
    CHECK(BendApproachSpeed(Sharp,Normal,1)>BendApproachSpeed(Sharp,Normal,1.25));
    CHECK(BendApproachSpeed({-1,.2,850},Normal,1)==0);
    FGreyboxRivalBrain B;
    B.Initialize(0,.8);
    B.SetDefinedRouteTarget({5000,0,120});
    const auto Fast=B.Update({1000,0,120},0,1300,.02);
    const auto Limited=B.Update({1000,0,120},0,1300,.02,10000,10000,10000,10000,Normal,0,nullptr,nullptr,{},nullptr,false,800);
    CHECK(Limited.Throttle<Fast.Throttle&&Limited.Brake>=.8);
}
void CheckDriverRacePreferences()
{
    const auto Aggressive=ResolveDriverRacePreferences(TEXT("D10"));
    const auto Careful=ResolveDriverRacePreferences(TEXT("D11"));
    const auto Heavy=ResolveDriverRacePreferences(TEXT("D08"));
    CHECK(CanBeginDriverPass(Aggressive,800,160,2450));
    CHECK(!CanBeginDriverPass(Careful,800,160,2450));
    CHECK(!CanBeginDriverPass(Heavy,800,210,2800));
    CHECK(CanBeginDriverPass(Heavy,800,230,2800));
    CHECK(!CanBeginDriverPass(Aggressive,200,500,3000));
    CHECK(!CanBeginDriverPass(Aggressive,800,500,2399));
    CHECK(DriverResourcePreference(Aggressive,true,.20)>=1.);
    CHECK(DriverResourcePreference(Aggressive,true,.60)<DriverResourcePreference(Careful,true,.60));
    CHECK(DriverResourcePreference(ResolveDriverRacePreferences(TEXT("D03")),false,.8)>
        DriverResourcePreference(ResolveDriverRacePreferences(TEXT("D06")),false,.8));
    for(const auto& Driver:DriverProfiles)
    {
        const auto P=ResolveDriverRacePreferences(Driver.Id);
        CHECK(P.PassClosing>=150&&P.PassClosing<=220);
        CHECK(P.PassHorizon>=2400&&P.PassHorizon<=2700);
        CHECK(P.RepairWeight>=.95&&P.RepairWeight<=1.15);
        CHECK(P.RechargeWeight>=.95&&P.RechargeWeight<=1.15);
        CHECK(!CanBeginDriverPass(P,800,149,3000));
        CHECK(CanBeginDriverPass(P,800,250,3000));
        CHECK(DriverResourcePreference(P,true,.25)>=1);
        for(int Total:{1,3,5})
            for(int Lap=0;Lap<Total;++Lap)
                for(int Rank:{1,2,4})
                    for(double Health:{.30,.40,.40001,1.})
                    {
                        const auto Adjusted=AdaptDriverPassing(P,Rank,Lap,Total,Health);
                        const bool Active=Rank>1&&Lap==Total-1&&Health>.40;
                        CHECK(Adjusted.PassClosing==(Active?FMath::Max(150.,P.PassClosing-20.):P.PassClosing));
                        CHECK(Adjusted.PassHorizon==(Active?FMath::Max(2400.,P.PassHorizon-100.):P.PassHorizon));
                        CHECK(!CanBeginDriverPass(Adjusted,800,149,3000));
                        CHECK(!CanBeginDriverPass(Adjusted,800,250,2399));
                        CHECK(Adjusted.RepairWeight==P.RepairWeight&&Adjusted.RechargeWeight==P.RechargeWeight);
                    }
    }
}
void CheckRivals()
{
    for(int32 W=1;W<=12;++W)
    {
        const auto World=FString::Printf("P%02d",W);
        FGreyboxCourse C;
        CHECK(FGreyboxCourse::Resolve(World,C));
        for(const auto& Vehicle:VehicleLoadouts)
        {
            FWorldDriveProfile Surface;
            CHECK(ResolveWorldDrive(World,Vehicle.VehicleId,Surface));
            const FArcadeDriveTuning Base;
            const auto T=ComposeDriveTuning(Base,Surface,{});
            CHECK(T.MaxSpeed>0 && T.Grip>0 && T.Acceleration>0 && T.Brake>0);
            for(const auto& Driver:DriverProfiles)
            {
                const auto Tactics=ResolveDriverTactics(Driver.Id);
                CHECK(ShouldAttackForward(Tactics,1.,1));
                CHECK(!ShouldAttackForward(Tactics,1.01,1));
                CHECK(!ShouldAttackForward(Tactics,0.,1));
                CHECK(!ShouldAttackForward(Tactics,1.,0));
                CHECK(ShouldDeployRear(Tactics,Tactics.RearRange,1,true));
                CHECK(!ShouldDeployRear(Tactics,Tactics.RearRange+1.,1,true));
                CHECK(!ShouldDeployRear(Tactics,0.,0,true));
                auto InvalidTactics=Tactics;
                InvalidTactics.AttackHealth=-.1;
                CHECK(!ShouldAttackForward(InvalidTactics,1.,1));
                InvalidTactics=Tactics;
                InvalidTactics.RearReserve=-1;
                CHECK(!ShouldDeployRear(InvalidTactics,0.,1,true));
                InvalidTactics=Tactics;
                InvalidTactics.RearRange=std::numeric_limits<double>::infinity();
                CHECK(!ShouldDeployRear(InvalidTactics,0.,1,true));
                const auto Drive=ApplyDriverDrive(T,&Driver);
                FGreyboxRivalBrain B;
                B.Initialize(0,.7,C,Tactics);
                B.SynchronizeRoute(0,FVector(1600,0,120),0);
                CHECK(!B.IsRouteRecovering());
                const auto Input=B.Update(FVector(1600,0,120),0,0,.02,10000,10000,10000,10000,Drive);
                CHECK(Input.Throttle>0 && Input.Throttle<=1);
                CHECK(std::abs(Input.Steering)<1.e-6);
                CHECK(Input.Brake==0);
                const auto Emergency=B.Update(FVector(1600,0,120),0,1200,.02,100,100,100,100,Drive);
                CHECK(Emergency.Brake>=.85);
                // A validated passing target must not suppress braking at
                // high speed merely because the forward gap exceeds 350 cm.
                const FVector PassAim(2600,340,120);
                const FVector PassPosition(1600,0,120);
                B.SetDefinedRouteTarget(FVector(4600,0,120));
                auto& PassState=B.GetPassingState();
                PassState.Start(1,FGuid::NewGuid());
                CHECK(PassState.GetSide()==1);
                const auto FastPass=B.Update(PassPosition,0,1800,.02,500,3000,3000,3000,
                    Drive,0,nullptr,&PassAim,{},nullptr,true);
                CHECK(FastPass.Brake>=.85);
                CHECK(FastPass.Throttle<=.2);
                CHECK(PassState.GetSide()==0&&!PassState.CanStart());
                // With no new tactical target, steering returns to the
                // validated route; the cooldown prevents immediate retry.
                const auto Rejoin=B.Update(PassPosition,0,300,.02,10000,10000,10000,10000,Drive);
                CHECK(std::abs(Rejoin.Steering)<1.e-6);
                for(int Tick=0;Tick<10;++Tick)PassState.Advance(.05);
                CHECK(!PassState.CanStart());
                for(int Tick=0;Tick<4;++Tick)PassState.Advance(.05);
                CHECK(PassState.CanStart());
                // Defensive commitment must yield to emergency braking too.
                auto& DefenseState=B.GetDefenseState();
                DefenseState.Start(-1);
                CHECK(DefenseState.GetSide()==-1);
                const FVector DefenseAim(2600,-180,120);
                const auto DefensiveEmergency=B.Update(PassPosition,0,1800,.02,500,3000,3000,3000,
                    Drive,0,nullptr,nullptr,{},&DefenseAim,true);
                CHECK(DefensiveEmergency.Brake>=.85);
                CHECK(DefenseState.GetSide()==0&&!DefenseState.CanStart());
                const auto DefensiveRejoin=B.Update(PassPosition,0,300,.02,10000,10000,10000,10000,Drive);
                CHECK(std::abs(DefensiveRejoin.Steering)<1.e-6);
                for(int Tick=0;Tick<39;++Tick)DefenseState.Advance(.05);
                CHECK(!DefenseState.CanStart());
                for(int Tick=0;Tick<3;++Tick)DefenseState.Advance(.05);
                CHECK(DefenseState.CanStart());

            }
        }
        const auto G=C.Gates();
        for(int32 I=0;I<G.Num();++I)
        {
            const auto& Gate=G[I];
            const auto Before=Gate.Center-Gate.Forward*200;
            const auto After=Gate.Center+Gate.Forward*200;
            CHECK(!ResolveRivalRoute(C,I,Before,0).bRecovering);
            CHECK(ResolveRivalRoute(C,I,After,0).bRecovering);
        }
    }
    FGreyboxCourse C;
    const FVector P(2500,0,120),Corner(5000,0,120),Lead(3100,0,120);
    FVector Target;
    CHECK(CanBeginPass(600,200,2500));
    CHECK(!CanBeginPass(600,100,2500));
    CHECK(!CanBeginPass(600,200,2000));
    CHECK(PassingLaneThreat(-800,340,700,0,600,340));
    CHECK(!PassingLaneThreat(-1500,340,0,0,600,340));
    CHECK(PassingLaneThreat(400,700,0,-600,600,340));
    CHECK(!PassingLaneThreat(400,-340,0,0,600,340));
    CHECK(PassingLaneThreat(400,340,0,0,600,340));
    CHECK(!PassingLaneThreat(2000,340,0,0,600,340));
    // Fast lateral crossing between the former 0/.35/.70 s samples.
    CHECK(PassingLaneThreat(400,-200,0,3600,600,340));
    // Fast longitudinal crossing between samples.
    CHECK(PassingLaneThreat(-1000,340,6000,0,600,340));
    // Separate axis occupancy intervals must not count as a collision.
    CHECK(!PassingLaneThreat(-1000,340,1000,3000,600,340));
    // Conservative boundary contact and stationary outside traffic.
    CHECK(PassingLaneThreat(400,610,0,0,600,340));
    CHECK(!PassingLaneThreat(400,610.01,0,0,600,340));
    CHECK(!PassingLaneThreat(-1201,340,1000,0,600,340));
    CHECK(PassingLaneThreat(-1200,340,1000,0,600,340));
    CHECK(PassingLaneThreat(400,340,0,std::numeric_limits<double>::quiet_NaN(),600,340));
    CHECK(PreferredPassingSide(1000,1500,200)==1);
    CHECK(PreferredPassingSide(1000,1050,200)==-1);
    CHECK(PreferredPassingSide(1050,1000,-200)==1);
    CHECK(CanContinuePass(2000,.8,.3,400));
    CHECK(!CanContinuePass(1800,.8,.3,400));
    CHECK(!CanContinuePass(2000,.2,.3,400));
    CHECK(!CanContinuePass(2000,.8,.3,349));
    CHECK(MakePassingTarget(C,P,Corner,Lead,-1,Target));
    CHECK(Target.Y<0);
    CHECK(MakePassingTarget(C,P,Corner,Lead,1,Target));
    CHECK(Target.Y>0);
    // Once the passing side is reached, the selected lead has moved out of
    // the initial 270 cm acquisition band. Do not select a different car
    // or aim back at the racing line while the two hulls remain alongside.
    const FGuid LeadId=FGuid::NewGuid(),OtherId=FGuid::NewGuid();
    FRivalPassingState Commitment;
    const auto IdleTrace=ReadPassingTrace(Commitment);
    CHECK(ComparePassingTrace(IdleTrace,IdleTrace)==EPassingTraceChange::None);
    CHECK(Commitment.AcceptsLead(LeadId,600.,0.,0.));
    CHECK(!Commitment.AcceptsLead(LeadId,0.,-340.,0.));
    Commitment.Start(1,LeadId);
    CHECK(Commitment.GetSide()==1&&Commitment.GetLeadId()==LeadId);
    const auto ActiveTrace=ReadPassingTrace(Commitment);
    CHECK(ComparePassingTrace(IdleTrace,ActiveTrace)==EPassingTraceChange::Started);
    CHECK(ComparePassingTrace(ActiveTrace,ReadPassingTrace(Commitment))==EPassingTraceChange::None);
    CHECK(ComparePassingTrace(ActiveTrace,{1,OtherId})==EPassingTraceChange::Changed);
    CHECK(ComparePassingTrace(ActiveTrace,{-1,LeadId})==EPassingTraceChange::Changed);
    CHECK(!Commitment.AcceptsLead(OtherId,300.,0.,0.));
    CHECK(Commitment.AcceptsLead(LeadId,0.,-340.,0.));
    CHECK(Commitment.AcceptsLead(LeadId,-349.,-340.,0.));
    CHECK(!Commitment.AcceptsLead(LeadId,-350.,-340.,0.));
    CHECK(!Commitment.AcceptsLead(LeadId,0.,-340.,180.));
    const FVector SidePosition(2500.,340.,120.),SideLead(2500.,0.,120.),SideCorner(5000.,340.,120.);
    CHECK(!MakePassingTarget(C,SidePosition,SideCorner,SideLead,1,Target));
    CHECK(MakePassingTarget(C,SidePosition,SideCorner,SideLead,1,Target,true));
    CHECK(Target.X>SidePosition.X&&Target.Y==SidePosition.Y);
    FTrackDefinition PassTrack=MakeDesertPrototype();FTrackRoadPlan PassRoad;
    CHECK(BuildTrackRoadPlan(PassTrack,PassRoad));
    for(double Gap:{300.,0.,-349.})
    {
        CHECK(DefinedPassTarget(PassRoad,SidePosition,FVector(1.,0.,0.),2500.,SideLead+FVector(Gap,0.,0.),1,Target,true));
        CHECK(Target.X>SidePosition.X&&Target.Y==SidePosition.Y);
    }
    CHECK(!DefinedPassTarget(PassRoad,SidePosition,FVector(1.,0.,0.),2500.,SideLead+FVector(-350.,0.,0.),1,Target,true));
    CHECK(!DefinedPassTarget(PassRoad,SidePosition,FVector(1.,0.,0.),1799.,SideLead,1,Target,true));
    // If the committed opponent is lost, the cooldown prevents retargeting
    // during the same manoeuvre. Reset and expiry discard the identity.
    Commitment.Start(-1,OtherId);
    CHECK(Commitment.GetSide()==1&&Commitment.GetLeadId()==LeadId);
    Commitment.Stop();
    CHECK(ComparePassingTrace(ActiveTrace,ReadPassingTrace(Commitment))==EPassingTraceChange::Ended);
    CHECK(!Commitment.GetLeadId().IsValid()&&!Commitment.CanStart());
    Commitment.Start(-1,OtherId);CHECK(Commitment.GetSide()==0);
    Commitment.Clear();Commitment.Start(-1,OtherId);
    CHECK(Commitment.GetLeadId()==OtherId);
    for(int I=0;I<41;++I)Commitment.Advance(.05);
    CHECK(!Commitment.GetLeadId().IsValid()&&Commitment.GetSide()==0);

    CHECK(CanDefendLine(1,.8,1000,200,3000));
    CHECK(!CanDefendLine(2,.8,1000,200,3000));
    CHECK(!CanDefendLine(1,.2,1000,200,3000));
    CHECK(MakeDefensiveTarget(C,P,Corner,1,Target));
    CHECK(PickupNeed(EPickupKind::Repair,.3,1)>0);
    CHECK(PickupNeed(EPickupKind::Value,.3,.3)==0);
    CHECK(RivalResourceNeed(EPickupKind::Repair,.25,0,0)>RivalResourceNeed(EPickupKind::Recharge,.25,0,0));
    CHECK(RivalResourceNeed(EPickupKind::Repair,1,0,0)==0);
    CHECK(RivalResourceNeed(EPickupKind::Recharge,1,0,1)>.8);
    CHECK(RivalResourceNeed(EPickupKind::Recharge,1,1,0)>.5);
    CHECK(RivalResourceNeed(EPickupKind::Recharge,1,1,1)==0);
    CHECK(RivalResourceNeed(EPickupKind::Value,.2,0,0)==0);
    CHECK(RivalResourceNeed(EPickupKind::Recharge,0,0,0)==0);
    CHECK(RivalResourceNeed(EPickupKind::Recharge,1,-1,0)==0);
    // The critical repair bonus must match the race-strategy boundary
    // irrespective of either magazine's remaining ammunition.
    for(double Front:{0.,.39,.55,1.})
        for(double Rear:{0.,.39,.55,1.})
        {
            CHECK(std::abs(RivalResourceNeed(EPickupKind::Repair,.30,Front,Rear)-1.75)<1e-9);
            CHECK(RivalResourceNeed(EPickupKind::Repair,.30001,Front,Rear)<1.4);
            CHECK(RivalResourceNeed(EPickupKind::Repair,.30,Front,Rear)>
                RivalResourceNeed(EPickupKind::Recharge,.30,Front,Rear));
        }
    for(double Invalid:{-.01,1.01,std::numeric_limits<double>::quiet_NaN()})
        for(auto Kind:{EPickupKind::Repair,EPickupKind::Recharge,EPickupKind::Value})
        {
            CHECK(PickupNeed(Kind,Invalid,.2)==0);
            CHECK(PickupNeed(Kind,.2,Invalid)==0);
            CHECK(RivalResourceNeed(Kind,.2,Invalid,.2)==0);
            CHECK(RivalResourceNeed(Kind,.2,.2,Invalid)==0);
        }
    CHECK(PickupCommitmentScore(.21,true)==0);
    CHECK(PickupCommitmentScore(.5,true)>.5);
    CHECK(PickupCommitmentScore(.5,false)==.5);
    CHECK(PrioritizeRivalRepair(.40,true,.5));
    CHECK(!PrioritizeRivalRepair(.41,true,.5));
    CHECK(!PrioritizeRivalRepair(.2,false,.5));
    CHECK(!PrioritizeRivalRepair(.2,true,.21));
    CHECK(!PrioritizeRivalRepair(0.,true,.5));
    CHECK(PickupApproachSpeedLimit(FVector(2000,0,0),FVector(800,0,0),6.)==0.);
    const double PickupCap=PickupApproachSpeedLimit(FVector(2000,0,0),FVector(400,350,0),6.);
    CHECK(PickupCap>0&&PickupCap<1800.);
    CHECK(PickupApproachSpeedLimit(FVector(2000,0,0),FVector(400,350,0),3.)<PickupCap);
    CHECK(PickupApproachSpeedLimit(FVector(2000,0,0),FVector(-400,350,0),6.)==0.);
    CHECK(PickupCommitmentScore(std::numeric_limits<double>::quiet_NaN(),true)==0);
    CHECK(PickupRouteScore(C,P,Corner,FVector(3100,100,120),1)>0);
    const double DirectPickup=PickupRouteScore(C,P,Corner,FVector(3100,0,120),1.);
    const double LeftPickup=PickupRouteScore(C,P,Corner,FVector(3100,-100,120),1.);
    const double RightPickup=PickupRouteScore(C,P,Corner,FVector(3100,100,120),1.);
    CHECK(DirectPickup>LeftPickup && DirectPickup>RightPickup);
    CHECK(LeftPickup>0 && RightPickup>0);
    CHECK(std::abs(LeftPickup-RightPickup)<1.e-9);
    CHECK(PickupRouteScore(C,P,Corner,FVector(1900,100,120),1)==0);
    CHECK(ResolveRaceStrategy(4,4,2,3,1).Pace>1);
    CHECK(ResolveRaceStrategy(4,4,2,3,.1).Pace<1);
    // Exercise every rank and lap across supported grid sizes, especially
    // the critical health boundary and invalid normalized input.
    for(int Count=2;Count<=12;++Count)
        for(int Rank=1;Rank<=Count;++Rank)
            for(int Lap=0;Lap<3;++Lap)
            {
                const auto Critical=ResolveRaceStrategy(Rank,Count,Lap,3,.30);
                CHECK(Critical.Pace<=.95);
                CHECK(Critical.BrakeMargin>=1.15);
                CHECK(Critical.PickupWeight==1.5);
                CHECK(Critical.PassHealth==.40);
                const auto Healthy=ResolveRaceStrategy(Rank,Count,Lap,3,.30001);
                CHECK(Healthy.PickupWeight<1.5);
                for(double Invalid:{-.01,1.01,std::numeric_limits<double>::quiet_NaN()})
                {
                    const auto Neutral=ResolveRaceStrategy(Rank,Count,Lap,3,Invalid);
                    CHECK(Neutral.Pace==1 && Neutral.BrakeMargin==1 &&
                        Neutral.PickupWeight==1 && Neutral.PassHealth==.30);
                }
            }
    FGreyboxRivalBrain B; B.Initialize(0,.7);
    FArcadeDriveInput I;
    for(int N=0;N<45;++N)I=B.Update(P,0,0,.02,100,500,200,1000);
    CHECK(I.Throttle<0 && I.Steering>0);
    I=B.Update(P,0,0,.02,100,500,200,100);
    CHECK(I.Brake==1 && I.Throttle==0);
    B.Initialize(0,.7);
    for(int N=0;N<45;++N)
    {
        B.NotifyMotionResult(0,0,.02);
        CHECK(B.NeedsRearProbe(0,2000));
        I=B.Update(P,0,0,.02,2000,500,200,1000);
    }
    CHECK(I.Throttle<0);
    B.ResetTransientManeuvers();
    CHECK(!B.NeedsRearProbe(0,2000));
    B.SetDefinedRouteTarget(P,true);
    for(int N=0;N<45;++N)
    {
        B.NotifyMissingRoute(0);
        I=B.Update(P,0,0,.02,2000,500,200,1000);
    }
    CHECK(I.Throttle<0);
    I=B.Update(P,0,0,.02,2000,500,200,100);
    CHECK(I.Brake==1 && I.Throttle==0);
}

// Closed-loop single-car trial: actual production route, brain, drive and timing.
void CheckClosedLoop()
{
    constexpr double Dt=.02;
    for(const char* World:{"P01","P02","P03","P04","P05","P06","P07","P08","P09","P10","P11","P12"})
    {
        FTrackDefinition D;
        FTrackRoadPlan Road;
        TArray<FVector> Grid;
        CHECK(ResolveDefinedWorld(World,D));
        CHECK(BuildTrackRoadPlan(D,Road));
        CHECK(BuildDefinedStartGrid(D,Road,Grid));
        const auto Gates=D.Gates();
        FGreyboxCourse Course;
        CHECK(FGreyboxCourse::Resolve(World,Course));
        const auto Driver=FindDriver("D01");
        FWorldDriveProfile Surface;
        CHECK(ResolveWorldDrive(World,"V01",Surface));
        const auto T=ApplyDriverDrive(ComposeDriveTuning({},Surface,{}),Driver);
        const auto Id=FGuid::NewGuid();
        FRaceDirectorState Race;
        CHECK(Race.Begin({Id},Id,Gates.Num(),3,0));
        FGreyboxRivalBrain Brain;
        Brain.Initialize(0,.7,Course,ResolveDriverTactics("D01"));
        FArcadeDriveState Drive;
        FVector P=Grid[0];
        Drive.Reset();
        int Blocks=0;
        int Recoveries=0;
        const auto Zones=DefinedWorldZones(World);
        TArray<FDefinedTrackObstacle> Obstacles;
        CHECK(BuildDefinedTrackObstacles(D,Road,Zones,Obstacles));
        for(const auto& O:Obstacles)CHECK(!ClearsDefinedRouteObstacles(Obstacles,O.Center));
        // Conservative planar road and obstacle probes, not Unreal sphere sweeps.
        const auto Probe=[&](double Angle)
        {
            const auto F=FRotator(0,Drive.GetYaw()+Angle,0).Vector();
            for(double Dist=50;Dist<=3000;Dist+=50)
                if(!IsInsideRoad(Road,P+F*Dist,160)||!ClearsDefinedRouteObstacles(Obstacles,P+F*Dist))return Dist-50;
            return 3000.;
        };
        bool Valid=true;
        for(int Step=0;Step<90000 && Race.GetPhase()==ERacePhase::Running;++Step)
        {
            const auto* Progress=Race.Find(Id);
            const double Speed=Drive.GetVelocity().Size2D();
            FVector Aim=P;
            bool Recovering=true;
            const bool Found=ResolveDefinedRoute(D,Road,Progress->Checkpoints.GetNextGate(),
                Progress->Checkpoints.GetProgress(),P,Speed,Brain.IsRouteRecovering(),Aim,Recovering,Obstacles);
            if(!Found)Brain.NotifyMissingRoute(Speed);
            Brain.SetDefinedRouteTarget(Aim,Recovering);
            if(Recovering)++Recoveries;
            const double Forward=Probe(0);
            const double Lateral=FVector::DotProduct(Drive.GetVelocity(),FRotator(0,Drive.GetYaw()+90,0).Vector());
            const double CurveLimit=Found&&!Recovering?DefinedBendSpeedLimit(D,Progress->Checkpoints.GetNextGate(),
                Progress->Checkpoints.GetProgress(),P,T,Brain.GetBrakeMargin()):0.;
            auto Input=Brain.Update(P,Drive.GetYaw(),Speed,Dt,Forward,Probe(-35),Probe(35),
                Brain.NeedsRearProbe(Speed,Forward)?std::min({Probe(180),Probe(155),Probe(-155)}):3000.,T,Lateral,
                nullptr,nullptr,{},nullptr,false,CurveLimit);
            if(!Drive.Step(Input,T,Dt)){Valid=false;break;}
            const FVector Candidate=P+Drive.GetVelocity()*Dt;
            FVector Next=Candidate;
            double Fraction=1;
            if(!IsInsideRoad(Road,Candidate,160)||!ClearsDefinedRouteObstacles(Obstacles,Candidate))
            {
                ++Blocks;
                Next=P;Fraction=0;
                Drive.ResolveWall(Drive.GetVelocity().GetSafeNormal()*-1);
            }
            if(!FRaceMotionBatch::Advance(Race,Gates,{{Id,P,Next,true,true,Fraction}},Dt)){Valid=false;break;}
            Brain.NotifyMotionResult(Fraction,FVector::Dist2D(P,Next),Dt);
            P=Next;
        }
        const auto* Result=Race.Find(Id);
        std::cout << "Closed loop " << World << " laps=" << Result->Checkpoints.GetCompletedLaps()
            << " progress=" << Result->Checkpoints.GetProgress() << " elapsed=" << Race.GetElapsed()
            << " blocks=" << Blocks << " recovery ticks=" << Recoveries << " pos=" << P.X << "," << P.Y
            << " yaw=" << Drive.GetYaw() << std::endl;
        CHECK(Valid);
        CHECK(Race.GetPhase()==ERacePhase::Finished);
        CHECK(Result->LapTimes.Num()==3);
        CHECK(Result->FinishRank==1);
    }
}

// Track actual actions and contacts, not just entries in the starting grid.
struct FMixedCombatCoverage
{
    std::set<std::string> Front,Rear,Special,Defense,FrontHits,RearHits;
    int Beams=0,Bursts=0,RearNails=0,AcidTicks=0,Respawns=0,HydroJets=0;
    int Recharges=0,Values=0,Repairs=0,Mitigated=0;
};

// Four independent race observers let the harness follow every finisher.
// Production deliberately ends each local race as soon as its player finishes.
void CheckTrafficRace(bool Combat=false,bool Autonomous=false,bool AllArmed=false,bool Full=false,int32 Seed=173,const char* World="P01",bool Mixed=false,bool EnvironmentalDamage=false,
    FMixedCombatCoverage* Coverage=nullptr)
{
    constexpr double Dt=.02, Radius=110;
    FTrackDefinition D;
    FTrackRoadPlan Road;
    TArray<FVector> Grid;
    CHECK(ResolveDefinedWorld(World,D));
    CHECK(BuildTrackRoadPlan(D,Road));
    CHECK(BuildDefinedStartGrid(D,Road,Grid));
    const auto Gates=D.Gates();
    FGreyboxCourse Course;
    CHECK(FGreyboxCourse::Resolve(World,Course));
    const auto Zones=DefinedWorldZones(World);
    TArray<FDefinedTrackObstacle> Obstacles;
    CHECK(BuildDefinedTrackObstacles(D,Road,Zones,Obstacles));
    const bool MixedCombat=Combat && Mixed;
    CHECK(MixedCombat==(Coverage!=nullptr));
    CHECK(!MixedCombat || (Autonomous && AllArmed && Full));
    CHECK(!Combat || MixedCombat || FString(World)==TEXT("P01"));
    const bool HeatWorld=FString(World)==TEXT("P04");
    const bool AcidWorld=FString(World)==TEXT("P07");
    CHECK(!EnvironmentalDamage || (Mixed && !Combat && (HeatWorld||AcidWorld)));
    const auto ClearPosition=[&](const FVector& P)
    {
        return IsInsideRoad(Road,P,160)&&ClearsDefinedRouteObstacles(Obstacles,P);
    };
    const auto ClearObstacleChord=[&](const FVector& A,const FVector& B)
    {
        const int N=FMath::Max(1,static_cast<int>(std::ceil(FVector::Dist2D(A,B)/50)));
        for(int I=0;I<=N;++I)
            if(!ClearsDefinedRouteObstacles(Obstacles,FMath::Lerp(A,B,double(I)/N)))return false;
        return true;
    };
    // Diagnostic only: a clearance observation is not a confirmed rank overtake.
    enum class EPassEnd { Cleared,Timeout,Route,Lead,Guard,Side,Road,Hazard,Hull,Traffic,Detour,Reset,Finish,Count };
    struct FPassDiagnostics
    {
        int Starts=0;
        int Ends[static_cast<int>(EPassEnd::Count)]={};
        bool Open=false;
        void Start(){CHECK(!Open);Open=true;++Starts;}
        void End(EPassEnd Reason){if(Open){Open=false;++Ends[static_cast<int>(Reason)];}}
        int TotalEnds() const{int N=0;for(int Count:Ends)N+=Count;return N;}
    };
    struct FCar
    {
        FGuid Id=FGuid::NewGuid();
        FArcadeDriveState Drive;
        FArcadeJump Jump;
        FGaleBurst Burst;
        bool LunarLaunchUsed=false,RCSReturn=false;
        double PendingLandingSpeed=0.,PendingLandingDamage=0.;
        FGreyboxRivalBrain Brain;
        FArcadeDriveTuning Tuning;
        FWorldDriveProfile Surface;
        FString Vehicle=TEXT("V01"),Driver=TEXT("D01");
        FVehicleImpairments Impairments;
        int AcidSource=-1;
        double MaxHealth=100.;
        double HealthFraction() const { return Life.GetHealth()/MaxHealth; }
        void ClearConditions() { Impairments.Clear(); AcidSource=-1; }
        bool CanUseMobility() const { return !Impairments.EMP.IsActive() && !Impairments.Freeze.IsActive(); }
        int ZoneTicks=0,WindTicks=0,SporeTicks=0;
        int EnvironmentalDeaths=0,EnvironmentalRespawns=0,EnvironmentalGuards=0;
        double EnvironmentalDamageTaken=0,EnvironmentalDamagePrevented=0;
        FRaceDirectorState View;
        FVehicleLifeState Life;
        FVehicleActionState Actions;
        FVehicleEffectState Effects;
        FRaceLedger Ledger;
        bool Deferred=false;
        int64 DestructionProgress=0;
        int DestroyedStep=-1;
        FVector P,Next;
        bool Finished=false;
        int Blocks=0,PassTicks=0,TrapContacts=0,DetourTicks=0;
        FPassDiagnostics PassDiagnostics;
        // Count ready *decision ticks*, not distinct obstacle encounters.
        int LiftReady=0,LiftApproachRejected=0,LiftManeuverRejected=0,LiftRouteRejected=0,LiftActivationRejected=0,LiftActivated=0;
        int SpecialPerLap[3]={};
        bool TrySpecial()
        {
            if(!Actions.TryActivate(EActionSlot::Special))return false;
            const auto* Progress=View.Find(Id);
            CHECK(Progress);
            const int Lap=Progress->Checkpoints.GetCompletedLaps();
            CHECK(Lap>=0&&Lap<3);
            ++SpecialPerLap[Lap];
            return true;
        }
        double Fraction=1;
    };
    FCar Cars[4];
    TArray<FGuid> Ids;
    const FGuid RaceId=FGuid::NewGuid();
    for(const auto& C:Cars)Ids.Add(C.Id);
    const double Cruise[]={.62,.78,.70,.55};
    for(int I=0;I<4;++I)
    {
        auto& C=Cars[I];
        C.P=Grid[I];
        if(Mixed)
        {
            // Home specialist plus three distinct visiting chassis; drivers
            // rotate independently of the vehicle. Across all worlds every
            // canonical identity occurs in the grid.
            int32 W=(World[1]-'0')*10+World[2]-'0';
            C.Vehicle=FString::Printf(TEXT("V%02d"),(W-1+I*3)%12+1);
            C.Driver=FString::Printf(TEXT("D%02d"),(W+4+I*5)%12+1);
        }
        C.Brain.Initialize(0,Cruise[I],Course,ResolveDriverTactics(C.Driver));
        CHECK(ResolveWorldDrive(World,C.Vehicle,C.Surface));
        C.Tuning=ApplyDriverDrive(ComposeDriveTuning({},C.Surface,{}),FindDriver(C.Driver));
        CHECK(C.View.Begin(Ids,C.Id,Gates.Num(),3,0));
        CHECK(C.Actions.Initialize(C.Vehicle));
        if(MixedCombat)
        {
            const auto* Driver=FindDriver(C.Driver);
            CHECK(Driver);
            C.MaxHealth=DriverHealthCapacity(100.,Driver);
            CHECK(C.Actions.SetFireRate(DriverMultiplier(Driver->Offense)));
        }
        CHECK(C.Life.Initialize(C.MaxHealth));
        C.Actions.SetActive(true);
        CHECK(C.Effects.Initialize(C.Vehicle));
        CHECK(C.Ledger.Begin(RaceId,C.Id,ERaceMode::Development));
    }
    const auto SegmentDistance=[](const FVector& A,const FVector& B,const FVector& P)
    {
        const auto V=B-A;
        const double L=V.SizeSquared2D();
        const double T=L>0?FMath::Clamp(FVector::DotProduct(P-A,V)/L,0.,1.):0.;
        return FVector::Dist2D(A+V*T,P);
    };
    struct FItem { FGuid Id=FGuid::NewGuid(); FVector P; EPickupKind Kind; bool Used=false; };
    // Controlled fixture placements ensure coverage of each contact type.
    TArray<FItem> Items;
    if(Combat&&!Autonomous)
    {
        Items.Add({FGuid::NewGuid(),FVector(1800,0,120),EPickupKind::Repair});
        Items.Add({FGuid::NewGuid(),FVector(2300,0,120),EPickupKind::Recharge});
        Items.Add({FGuid::NewGuid(),FVector(2800,0,120),EPickupKind::Value});
        CHECK(Cars[0].Life.ApplyDamage(25,{Cars[0].P.X,Cars[0].P.Y,Cars[0].P.Z,0})==EHealthChange::Damaged);
        CHECK(Cars[0].Actions.TryActivate(EActionSlot::Forward)!=nullptr);
        CHECK(Cars[0].Actions.TryActivate(EActionSlot::Rear)!=nullptr);
    }
    if(Full)
    {
        const auto Slots=MakeDefinedPickupLayout(D,Seed,Zones);
        CHECK(Slots.Num()==12);
        for(const auto& Slot:Slots)
        {
            CHECK(ClearsDefinedObstacles(Obstacles,Slot.Position));
            Items.Add({FGuid::NewGuid(),Slot.Position,Slot.Kind});
        }
    }
    struct FShot {int Source,Target;FVector P;double Yaw,Age=0;bool Used=false;bool RearNail=false;};
    struct FTrap {int Source;FVector P;FRearHazardImpact Impact;double Age=0;bool Used=false;};
    TArray<FShot> Shots;
    TArray<FTrap> Traps;
    int Fired=0,ProjectilesSpawned=0,BeamActivations=0,BeamTraces=0,BeamHits=0,RearShots=0,RearShotHits=0,Deployed=0,ShotHits=0,TrapHits=0,DefenseUses=0,MitigatedHits=0;
    int Repairs=0,Recharges=0,Values=0,Respawns=0;
    int Boosts=0,CloakUses=0,AnchorUses=0,CleanseUses=0,MudUses=0,HydroUses=0,GripUses=0,LiftUses=0,JumpUses=0,ReturnUses=0,BoostTicks=0,PickupAimTicks=0,RefilledFront=0,RefilledRear=0;
    const auto Active=[](const FCar& C){return !C.Finished&&C.Life.GetPhase()==ELifePhase::Alive;};
    int LandingDeaths=0,Finished=0;
    for(int Step=0;Step<90000 && Finished<4;++Step)
    {
        if(Combat||EnvironmentalDamage)
        {
            for(auto& C:Cars)
            {
                if(C.Finished)continue;
                if(C.Life.GetPhase()==ELifePhase::Destroyed)
                {
                    FTransform Spawn;
                    if(C.Life.Advance(Dt,Spawn))
                    {
                        CHECK(Step-C.DestroyedStep==50);
                        CHECK(C.View.Find(C.Id)->Checkpoints.GetProgress()==C.DestructionProgress);
                        CHECK(C.P.Equals(FVector(Spawn.X,Spawn.Y,Spawn.Z)));
                        C.Drive.Reset(Spawn.Yaw);
                        if(C.Vehicle==TEXT("V10")||C.Vehicle==TEXT("V11"))C.Jump.RestoreAtHeight(Spawn.Z-GaleDeckZ);
                        CHECK(!C.Impairments.HasMovementImpairment()&&!C.Impairments.EMP.IsActive()&&C.AcidSource<0);
                        C.Burst.Clear();C.LunarLaunchUsed=false;C.RCSReturn=false;C.Brain.ResetTransientManeuvers();C.Actions.SetActive(true);
                        C.Deferred=true;++Respawns;
                        if(EnvironmentalDamage)++C.EnvironmentalRespawns;
                    }
                }
                else { C.Actions.Advance(Dt);C.Effects.Advance(Dt);C.Impairments.Advance(Dt); }
                if(C.Deferred)
                {
                    bool Overlap=false;
                    for(const auto& O:Cars)if(&O!=&C&&Active(O)&&FVector::Dist2D(C.P,O.P)<2*Radius)Overlap=true;
                    if(!Overlap)C.Deferred=false;
                }
            }
            // Inject a confirmed hit at a known step; no projectile flight is claimed.
            if(Combat&&!Autonomous&&Step==100)
            {
                auto& Source=Cars[0];auto& Target=Cars[3];
                CHECK(Source.Actions.TryActivate(EActionSlot::Rear)!=nullptr);
                const auto Life=Target.Life.GetLifeId();
                const auto Damage=ResolveVehicleDamage(Target.Effects,{100,EDamageKind::Projectile,EHitDirection::Front});
                CHECK(Target.Life.ApplyDamage(Damage,{Target.P.X,Target.P.Y,Target.P.Z,Target.Drive.GetYaw()})==EHealthChange::Destroyed);
                CHECK(Source.Ledger.RecordDestruction(RaceId,Source.Id,Target.Id,Life,20));
                CHECK(!Source.Ledger.RecordDestruction(RaceId,Source.Id,Target.Id,Life,20));
                Target.DestroyedStep=Step;Target.DestructionProgress=Target.View.Find(Target.Id)->Checkpoints.GetProgress();
                Target.Actions.SetActive(false);Target.Effects.Clear();Target.Drive.Reset(Target.Drive.GetYaw());
            }
        }
        const auto CombatStep=[&]()
        {
            // Single-shooter and four-armed grids share the same simulation.
            // Production tactics choose a target; test-only sampled road
            // visibility and sphere intersections replace UE collision queries.
            const auto WallFraction=[&](const FVector& A,const FVector& B,double Clearance)
            {
                const int N=FMath::Max(1,static_cast<int>(std::ceil(FVector::Dist2D(A,B)/25)));
                for(int I=0;I<=N;++I)
                {
                    const auto P=FMath::Lerp(A,B,double(I)/N);
                    if(!IsInsideRoad(Road,P,Clearance)||!ClearsDefinedRouteObstacles(Obstacles,P,Clearance))
                        return FMath::Max(0.,double(I-1)/N);
                }
                return 1.;
            };
            const auto FindTarget=[&](int Source,const FVector& A,const FVector& B,double R,double WallRadius=0.,int Ignored=-1)
            {
                int Target=-1;double First=1.;
                for(int J=0;J<4;++J)
                {
                    if(J==Source||J==Ignored||!Active(Cars[J]))continue;
                    double T=0;
                    if(FindPickupContact({Cars[Source].Id,A,B,true,true,1},Cars[J].P,R,T)&&T<First)
                    {First=T;Target=J;}
                }
                return Target>=0 && First<WallFraction(A,B,WallRadius)?Target:-1;
            };
            const auto Damage=[&](int Source,int Target,double Amount,EDamageKind Kind,EHitDirection Dir)
            {
                auto& S=Cars[Source];auto& T=Cars[Target];
                CHECK(Source!=Target&&Active(T));
                const auto* Guard=FindEffect(T.Vehicle,EActionSlot::Defense);
                if(Guard&&ShouldReactToRivalDamage(Guard->Kind,{Amount,Kind,Dir})&&!T.Impairments.EMP.IsActive()&&
                    T.Effects.CanStart(EActionSlot::Defense,{})&&T.Actions.TryActivate(EActionSlot::Defense))
                {
                    CHECK(T.Effects.Start(EActionSlot::Defense,{}));++DefenseUses;
                }
                const uint64 Life=T.Life.GetLifeId();
                const double Applied=ResolveVehicleDamage(T.Effects,{Amount,Kind,Dir});
                if(Applied<Amount)++MitigatedHits;
                if(T.Life.ApplyDamage(Applied,{T.P.X,T.P.Y,T.P.Z,T.Drive.GetYaw()})==EHealthChange::Destroyed)
                {
                    CHECK(S.Ledger.RecordDestruction(RaceId,S.Id,T.Id,Life,20));
                    CHECK(!S.Ledger.RecordDestruction(RaceId,S.Id,T.Id,Life,20));
                    T.DestroyedStep=Step;T.DestructionProgress=T.View.Find(T.Id)->Checkpoints.GetProgress();
                    T.Actions.SetActive(false);T.Effects.Clear();T.Burst.Clear();T.ClearConditions();
                    T.Jump.Clear();T.RCSReturn=false;T.Drive.Reset(T.Drive.GetYaw());
                }
            };
            // Delayed corrosion belongs to the latest source and is resolved
            // after the finish check, before this step's new weapon contacts.
            if(MixedCombat)for(int J=0;J<4;++J)
            {
                auto& C=Cars[J];
                if(!Active(C)||C.AcidSource<0)continue;
                const double Amount=C.Impairments.Acid.Advance(Dt);
                if(Amount>0.)
                {
                    Damage(C.AcidSource,J,Amount,EDamageKind::Corrosion,EHitDirection::Unknown);
                    ++Coverage->AcidTicks;
                }
                if(!C.Impairments.Acid.IsActive())C.AcidSource=-1;
            }
            const auto DecideAttacks=[&]()
            {
                for(int Source=0;Source<4;++Source)
                {
                    if(!AllArmed&&Source!=1)continue;
                    auto& Shooter=Cars[Source];
                    if(!Active(Shooter))continue;
                    if(Shooter.Impairments.EMP.IsActive())continue;
                    const auto F=FRotator(0,Shooter.Drive.GetYaw(),0).Vector();
                    const auto Tactics=ResolveDriverTactics(Shooter.Driver);
                    const auto* ShooterProgress=Shooter.View.Find(Shooter.Id);
                    const bool Recovering=Shooter.Brain.IsRouteRecovering()||Shooter.Brain.IsMotionRecovering();
                    const bool FinalLapChase=ShooterProgress&&ShooterProgress->Checkpoints.GetCompletedLaps()==2&&
                        Shooter.View.GetRank(Shooter.Id)>1;
                    const double Health=Shooter.HealthFraction();
                    const auto* Guard=FindEffect(Shooter.Vehicle,EActionSlot::Defense);
                    const bool DefenseReady=AllArmed&&Guard&&Shooter.Actions.CanActivate(EActionSlot::Defense)&&
                        Shooter.Effects.CanStart(EActionSlot::Defense,{});
                    const bool FrontGuard=DefenseReady&&CanProbeThreatDefense(Guard->Kind,EHitDirection::Front);
                    const bool RearGuard=DefenseReady&&CanProbeThreatDefense(Guard->Kind,EHitDirection::Rear);
                    const bool SideGuard=DefenseReady&&CanProbeThreatDefense(Guard->Kind,EHitDirection::Side);
                    const bool CloakReady=Full&&Shooter.Vehicle==TEXT("V09")&&!IsCloaked(Shooter.Effects)&&
                        Shooter.Actions.CanActivate(EActionSlot::Special)&&Shooter.Effects.CanStart(EActionSlot::Special,{});
                    const bool ForwardReady=Shooter.Actions.CanActivate(EActionSlot::Forward)&&
                        !Shooter.Burst.IsActive()&&ShouldAttackForward(Tactics,Health,Shooter.Actions.GetCharges(EActionSlot::Forward));
                    const bool RearReady=Shooter.Actions.CanActivate(EActionSlot::Rear)&&
                        FMath::IsFinite(Health)&&Health>0.&&Health<=1.&&
                        AllowRivalRearAction(Recovering,FVector::DotProduct(Shooter.Drive.GetVelocity(),F),
                            Shooter.Jump.IsAirborne()||FMath::Abs(Shooter.P.Z-GaleDeckZ)>80.,Shooter.Vehicle!=TEXT("V06"));
                    // Match live activation eligibility and the 1800 cm threat
                    // horizon. The fixture still substitutes planar visibility.
                    FForwardBeamProfile BeamProfile;
                    const bool BeamWeapon=ResolveForwardBeam(Shooter.Vehicle,BeamProfile);
                    const int Front=(FrontGuard||CloakReady||(ForwardReady&&!BeamWeapon))?
                        FindTarget(Source,Shooter.P,Shooter.P+F*1800.,Radius):-1;
                    const int Rear=(RearGuard||CloakReady||RearReady)?
                        FindTarget(Source,Shooter.P,Shooter.P-F*1800.,Radius):-1;
                    const auto CommitProtection=[&](int Target,EHitDirection Direction,EActionSlot Slot)
                    {
                        if(Target<0||!Active(Cars[Target]))return false;
                        const auto& Attacker=Cars[Target];
                        if(IsCloaked(Attacker.Effects)||
                            (Slot==EActionSlot::Defense&&!ShouldUseThreatDefense(Shooter.Vehicle,Attacker.Vehicle,Direction)))return false;
                        const FVector Aim=(Shooter.P-Attacker.P).GetSafeNormal2D();
                        const double Facing=FVector::DotProduct(FRotator(0,Attacker.Drive.GetYaw(),0).Vector(),Aim);
                        const double Distance=FVector::Dist2D(Shooter.P,Attacker.P);
                        const double Cooldown=Attacker.Actions.GetRemaining(EActionSlot::Forward);
                        if(!ShouldCommitRivalThreatDefense(Distance,Facing,Attacker.Actions.GetCharges(EActionSlot::Forward),
                            Cooldown,Attacker.Impairments.EMP.IsActive(),Shooter.P.Z-Attacker.P.Z,
                            Shooter.Actions.GetCharges(Slot),Attacker.Vehicle==TEXT("V06")?&Attacker.Burst:nullptr))return false;
                        FForwardBeamProfile Incoming;
                        if(!ResolveForwardBeam(Attacker.Vehicle,Incoming))return true;
                        const FVector AF=FRotator(0,Attacker.Drive.GetYaw(),0).Vector();
                        const FVector AR=FVector::CrossProduct(FVector::UpVector,AF);
                        for(int32 I=0;I<Incoming.Count;++I)
                        {
                            FVector A,B;
                            CHECK(BuildForwardBeamRay(Incoming,I,Attacker.P,AF,AR,A,B));
                            if(FindTarget(Target,A,B,Radius)==Source)return true;
                        }
                        return false;
                    };
                    bool CommitDefense=(RearGuard&&CommitProtection(Rear,EHitDirection::Rear,EActionSlot::Defense))||
                        (FrontGuard&&CommitProtection(Front,EHitDirection::Front,EActionSlot::Defense));
                    bool CommitCloak=CloakReady&&(CommitProtection(Rear,EHitDirection::Rear,EActionSlot::Special)||
                        CommitProtection(Front,EHitDirection::Front,EActionSlot::Special));
                    if((SideGuard&&!CommitDefense)||(CloakReady&&!CommitCloak))
                    {
                        const FVector Right=FVector::CrossProduct(FVector::UpVector,F);
                        for(double Side:{-1.,1.})
                        {
                            const int SideTarget=FindTarget(Source,Shooter.P,Shooter.P+Right*Side*1800.,Radius);
                            if(SideGuard&&!CommitDefense)CommitDefense=CommitProtection(SideTarget,EHitDirection::Side,EActionSlot::Defense);
                            if(CloakReady&&!CommitCloak)CommitCloak=CommitProtection(SideTarget,EHitDirection::Side,EActionSlot::Special);
                            if((!SideGuard||CommitDefense)&&(!CloakReady||CommitCloak))break;
                        }
                    }
                    const bool ProjectileGuardReady=FrontGuard||RearGuard||SideGuard;
                    if((ProjectileGuardReady&&!CommitDefense)||(CloakReady&&!CommitCloak))
                    {
                        for(const auto& Shot:Shots)
                        {
                            if(Shot.Used||Shot.Source==Source)continue;
                            EProjectileProfile Profile=EProjectileProfile::RearNail;
                            if(!Shot.RearNail)CHECK(ResolveForwardProjectile(Cars[Shot.Source].Vehicle,Profile));
                            FProjectileBallistics B;
                            CHECK(ResolveProjectileBallistics(Profile,B));
                            const bool ActiveGuide=Shot.Target>=0&&Active(Cars[Shot.Target])&&CanMaintainGuidance(Cars[Shot.Target].Effects);
                            const bool Guided=ActiveGuide&&Shot.Target==Source;
                            EDamageKind Kind=EDamageKind::Projectile;
                            CHECK(ResolveProjectileDamageKind(Profile,Kind));
                            const bool PotentialGuard=ProjectileGuardReady&&!CommitDefense&&Guard&&CanCounterDamageThreat(Guard->Kind,Kind,Guided);
                            const bool PotentialCloak=CloakReady&&!CommitCloak&&Guided;
                            if(!PotentialGuard&&!PotentialCloak)continue;
                            const FProjectileForecastInput Input{Shot.P,FRotator(0,Shot.Yaw,0).Vector(),Shot.Yaw,B.Speed,
                                Shooter.P,Shooter.Drive.GetVelocity(),Radius+B.Radius,B.Lifetime-Shot.Age,ActiveGuide,
                                ActiveGuide?Cars[Shot.Target].P:FVector::ZeroVector,
                                ActiveGuide?Cars[Shot.Target].Drive.GetVelocity():FVector::ZeroVector};
                            FProjectileThreatPath Path;
                            if(!PredictProjectileThreatPath(Input,Path))continue;
                            FIncomingProjectile Threat;
                            const auto ClearSegment=[&](const FVector& A,const FVector& End)
                            {
                                // As in the actor sweep, exclude both the source and
                                // the defender whose motion was already extrapolated.
                                return WallFraction(A,End,B.Radius)>=1.&&
                                    FindTarget(Shot.Source,A,End,Radius+B.Radius,B.Radius,Source)<0;
                            };
                            if(!Threat.Consider(Path,F,Kind,Guided,ClearSegment))continue;
                            if(PotentialGuard)CommitDefense=ShouldUseDamageThreatDefense(Shooter.Vehicle,Threat.Kind,Threat.Direction,Threat.Guided);
                            if(PotentialCloak)CommitCloak=Threat.Guided;
                            if((!ProjectileGuardReady||CommitDefense)&&(!CloakReady||CommitCloak))break;
                        }
                    }
                    if(DefenseReady&&!CommitDefense&&CanProbeHazardDefense(Shooter.Vehicle))
                    {
                        for(const auto& Trap:Traps)
                        {
                            if(Trap.Used||Trap.Source==Source||Trap.Impact.Damage<=0.)continue;
                            double Time=0.;
                            if(!PredictHazardContact(Trap.P,Shooter.P,Shooter.Drive.GetVelocity(),Trap.Impact.Radius,Trap.Age,Time))continue;
                            const FVector Predicted=Shooter.P+Shooter.Drive.GetVelocity()*Time;
                            if(WallFraction(Trap.P,Predicted,0.)<1.)continue;
                            const FVector Delta=Trap.P-Predicted;
                            const auto Dir=Delta.IsNearlyZero()?EHitDirection::Unknown:
                                ClassifyImpact(FVector::DotProduct(F,Delta.GetSafeNormal2D()));
                            if(ShouldUseHazardDefense(Shooter.Vehicle,{Trap.Impact.Damage,Trap.Impact.Kind,Dir}))
                            {CommitDefense=true;break;}
                        }
                    }
                    if(CommitDefense&&Shooter.Actions.TryActivate(EActionSlot::Defense))
                    {
                        CHECK(Shooter.Effects.Start(EActionSlot::Defense,{}));++DefenseUses;
                    }
                    if(CommitCloak&&Shooter.TrySpecial())
                    {
                        CHECK(Shooter.Effects.Start(EActionSlot::Special,{}));++CloakUses;
                    }
                    const auto Contact=[&](int Target)
                    {
                        FRivalBeamContact C;
                        if(Target<0||!Active(Cars[Target])||IsCloaked(Cars[Target].Effects))return C;
                        C.Eligible=true;
                        C.Distance=FVector::Dist2D(Shooter.P,Cars[Target].P);
                        C.TargetHealth=Cars[Target].HealthFraction();
                        C.Closing=FVector::DotProduct(Shooter.Drive.GetVelocity()-Cars[Target].Drive.GetVelocity(),
                            (Cars[Target].P-Shooter.P).GetSafeNormal2D());
                        return C;
                    };
                    int Attack=-1;
                    if(ForwardReady&&BeamWeapon)
                    {
                        FRivalBeamContact Contacts[3];
                        int Targets[3]={-1,-1,-1};
                        const FVector Right=FVector::CrossProduct(FVector::UpVector,F);
                        for(int32 I=0;I<BeamProfile.Count;++I)
                        {
                            FVector Start,End;
                            CHECK(BuildForwardBeamRay(BeamProfile,I,Shooter.P,F,Right,Start,End));
                            Targets[I]=FindTarget(Source,Start,End,Radius);
                            Contacts[I]=Contact(Targets[I]);
                        }
                        const int Ray=FindRivalBeamOpportunity(Tactics,Health,Shooter.Actions.GetCharges(EActionSlot::Forward),
                            Contacts,BeamProfile.Count,FinalLapChase&&!Recovering);
                        if(Ray>=0)Attack=Targets[Ray];
                    }
                    else if(ForwardReady)
                    {
                        const auto C=Contact(Front);
                        if(C.Eligible&&ShouldCommitForwardShot(Tactics,Health,Shooter.Actions.GetCharges(EActionSlot::Forward),
                            C.Distance,C.TargetHealth,C.Closing,FinalLapChase&&!Recovering))Attack=Front;
                    }
                    if(Attack>=0&&Shooter.Actions.TryActivate(EActionSlot::Forward))
                    {
                        EProjectileProfile Profile;
                        const bool Guided=ResolveForwardProjectile(Shooter.Vehicle,Profile)&&
                            AllowsProjectileGuidance(Profile)&&CanMaintainGuidance(Cars[Attack].Effects);
                        const auto SpawnShot=[&](double Angle)
                        {
                            Shots.Add({Source,Guided?Attack:-1,Shooter.P,Shooter.Drive.GetYaw()+Angle});
                            ++ProjectilesSpawned;
                        };
                        if(BeamWeapon)
                        {
                            const FVector Right=FVector::CrossProduct(FVector::UpVector,F);
                            double Hits[4]={};
                            for(int32 I=0;I<BeamProfile.Count;++I)
                            {
                                ++BeamTraces;
                                FVector Start,End;
                                CHECK(BuildForwardBeamRay(BeamProfile,I,Shooter.P,F,Right,Start,End));
                                const int Target=FindTarget(Source,Start,End,Radius);
                                if(Target>=0)Hits[Target]+=BeamProfile.Damage;
                            }
                            ++BeamActivations;
                            for(int Target=0;Target<4;++Target)
                                if(Hits[Target]>0.&&Active(Cars[Target]))
                                {
                                    const FVector Incoming=Shooter.Vehicle==TEXT("V02")?
                                        (Shooter.P-Cars[Target].P).GetSafeNormal():F*-1;
                                    const auto Dir=ClassifyImpact(FVector::DotProduct(
                                        FRotator(0,Cars[Target].Drive.GetYaw(),0).Vector(),Incoming));
                                    Damage(Source,Target,Hits[Target]*DriverWeaponMultiplier(FindDriver(Shooter.Driver)),
                                        EDamageKind::Energy,Dir);
                                    if(Coverage)Coverage->FrontHits.insert(*Shooter.Vehicle);
                                    ++BeamHits;
                                }
                        }
                        else if(Shooter.Vehicle==TEXT("V04"))
                            for(double Angle:MagmaSalvoAngles)SpawnShot(Angle);
                        else if(Shooter.Vehicle==TEXT("V10"))
                            for(double Angle:RapidRocketAngles)SpawnShot(Angle);
                        else
                        {
                            SpawnShot(0.);
                            if(Shooter.Vehicle==TEXT("V06"))
                            {
                                CHECK(Shooter.Burst.Start() && Coverage);
                                ++Coverage->Bursts;
                            }
                        }
                        if(Coverage)Coverage->Front.insert(*Shooter.Vehicle);
                        ++Fired;
                    }
                    if(RearReady&&Rear>=0&&Active(Cars[Rear])&&!IsCloaked(Cars[Rear].Effects))
                    {
                        // Match live AI closing speed along the actual line
                        // between the rear target and shooter, not chassis yaw.
                        const FVector Toward=(Shooter.P-Cars[Rear].P).GetSafeNormal2D();
                        const bool Closing=FVector::DotProduct(Cars[Rear].Drive.GetVelocity()-Shooter.Drive.GetVelocity(),Toward)>100;
                        auto P=Shooter.P-F*RearHazardOffset;P.Z=GaleDeckZ;
                        const bool Nail=Shooter.Vehicle==TEXT("V06");
                        if(AllowRivalRearAction(Shooter.Brain.IsRouteRecovering()||Shooter.Brain.IsMotionRecovering(),
                           FVector::DotProduct(Shooter.Drive.GetVelocity(),F),Shooter.Jump.IsAirborne()||
                           FMath::Abs(Shooter.P.Z-GaleDeckZ)>80.,!Nail)&&
                           (Nail||(IsInsideRoad(Road,P,60)&&ClearsDefinedRouteObstacles(Obstacles,P,60)))&&ShouldCommitRearShot(Tactics,Health,FVector::Dist2D(Shooter.P,Cars[Rear].P),
                           Shooter.Actions.GetCharges(EActionSlot::Rear),Closing,FinalLapChase)&&Shooter.Actions.TryActivate(EActionSlot::Rear))
                        {
                            if(Nail){Shots.Add({Source,-1,Shooter.P,Shooter.Drive.GetYaw()+180.,0.,false,true});++RearShots;}
                            else
                            {
                                EHazardProfile Profile;
                                FRearHazardImpact Impact;
                                CHECK(ResolveRearHazard(Shooter.Vehicle,Profile));
                                CHECK(ResolveRearHazardImpact(Profile,DriverWeaponMultiplier(FindDriver(Shooter.Driver)),Impact));
                                Traps.Add({Source,P,Impact});++Deployed;
                            }
                            if(Coverage)Coverage->Rear.insert(*Shooter.Vehicle);
                        }
                    }
                }
            };
            const auto StepTraps=[&]()
            {
                for(auto& Trap:Traps)
                {
                    if(Trap.Used)continue;
                    Trap.Age+=Dt;
                    if(Trap.Age>=HazardLifetime){Trap.Used=true;continue;}
                    if(Trap.Age<HazardArmSeconds)continue;
                    const auto& Impact=Trap.Impact;
                    for(int J=0;J<4;++J)
                    {
                        if(J==Trap.Source||!Active(Cars[J]))continue;
                        const auto Delta=Trap.P-Cars[J].P;
                        if(!HazardInRange(Delta,Impact.Radius)||WallFraction(Trap.P,Cars[J].P,0)<1)continue;
                        const auto Dir=Delta.IsNearlyZero()?EHitDirection::Unknown:
                            ClassifyImpact(FVector::DotProduct(FRotator(0,Cars[J].Drive.GetYaw(),0).Vector(),Delta.GetSafeNormal2D()));
                        if(Impact.Damage>0.)Damage(Trap.Source,J,Impact.Damage,Impact.Kind,Dir);
                        auto& Target=Cars[J];
                        if(Active(Target)&&Impact.ApplyImpairment(Target.Impairments,Target.Vehicle,Target.Surface.SporeExposure))
                            Target.AcidSource=Trap.Source;
                        if(Coverage)Coverage->RearHits.insert(*Cars[Trap.Source].Vehicle);
                        ++Target.TrapContacts;
                        ++TrapHits;Trap.Used=true;break;
                    }
                }
            };
            // Mixed races process existing contacts before new AI requests.
            // Retain the original single-chassis stress test's per-tick fire.
            if(MixedCombat)
            {
                for(int Source=0;Source<4;++Source)
                {
                    auto& Shooter=Cars[Source];
                    if(!Active(Shooter))continue;
                    // Previously committed burst followups survive an EMP.
                    if(Shooter.Vehicle==TEXT("V06")&&Shooter.Burst.Advance(Dt))
                    {
                        Shots.Add({Source,-1,Shooter.P,Shooter.Drive.GetYaw()});++ProjectilesSpawned;
                    }
                }
                StepTraps();
            }
            else DecideAttacks();
            for(auto& Shot:Shots)
            {
                if(Shot.Used)continue;
                const auto& Vehicle=Cars[Shot.Source].Vehicle;
                EProjectileProfile Profile=EProjectileProfile::RearNail;
                if(!Shot.RearNail)CHECK(ResolveForwardProjectile(Vehicle,Profile));
                FProjectileBallistics Ballistic;
                CHECK(ResolveProjectileBallistics(Profile,Ballistic));
                const double Lifetime=Ballistic.Lifetime;
                const double Speed=Ballistic.Speed;
                const double ShotRadius=Ballistic.Radius;
                const double Seconds=ActiveProjectileStep(Shot.Age,Dt,Lifetime);
                if(Seconds<=0){Shot.Used=true;continue;}
                Shot.Age+=Seconds;
                if(Shot.Target>=0&&Active(Cars[Shot.Target])&&CanMaintainGuidance(Cars[Shot.Target].Effects))
                    Shot.Yaw=GuidedProjectileYaw(Shot.Yaw,Cars[Shot.Target].P-Shot.P,Seconds);
                else Shot.Target=-1;
                const auto F=FRotator(0,Shot.Yaw,0).Vector();
                const auto End=Shot.P+F*(Speed*Seconds);
                const int Hit=FindTarget(Shot.Source,Shot.P,End,Radius+ShotRadius,ShotRadius);
                if(Hit>=0)
                {
                    const auto Dir=ClassifyImpact(FVector::DotProduct(FRotator(0,Cars[Hit].Drive.GetYaw(),0).Vector(),F*-1));
                    EDamageKind Kind=EDamageKind::Projectile;
                    CHECK(ResolveProjectileDamageKind(Profile,Kind));
                    Damage(Shot.Source,Hit,Ballistic.Damage*DriverWeaponMultiplier(FindDriver(Cars[Shot.Source].Driver)),Kind,Dir);
                    if(Vehicle==TEXT("V07")&&Active(Cars[Hit]))
                    {
                        CHECK(Cars[Hit].Impairments.Acid.Apply(AcidDuration,
                            AcidProjectileRate*DriverWeaponMultiplier(FindDriver(Cars[Shot.Source].Driver))));
                        Cars[Hit].AcidSource=Shot.Source;
                    }
                    if(Shot.RearNail)
                    {
                        ++RearShotHits;
                        if(Coverage)Coverage->RearHits.insert(*Vehicle);
                    }
                    else
                    {
                        if(Coverage)Coverage->FrontHits.insert(*Vehicle);
                        ++ShotHits;
                    }
                    Shot.Used=true;
                }
                else if(WallFraction(Shot.P,End,ShotRadius)<1||Shot.Age>=Lifetime)Shot.Used=true;
                else Shot.P=End;
            }
            if(!MixedCombat)StepTraps();
            else if((Step+1)%10==0)DecideAttacks(); // 10 x 20 ms per AI decision
        };
        // Preserve the original timing of the fixed V01 regressions.
        if(Autonomous&&!MixedCombat)CombatStep();
        for(auto& C:Cars)
        {
            C.Next=C.P;C.Fraction=0;C.PendingLandingSpeed=0.;C.PendingLandingDamage=0.;
            if(C.Finished)C.PassDiagnostics.End(EPassEnd::Finish);
            else if(!Active(C)||C.Brain.GetPassingState().GetSide()==0)C.PassDiagnostics.End(EPassEnd::Reset);
            if(!Active(C))continue;
            const auto* Progress=C.View.Find(C.Id);
            const double Speed=C.Drive.GetVelocity().Size2D();
            FVector Aim=C.P;bool Recovering=true;
            const bool Found=ResolveDefinedRoute(D,Road,Progress->Checkpoints.GetNextGate(),
                Progress->Checkpoints.GetProgress(),C.P,Speed,C.Brain.IsRouteRecovering(),Aim,Recovering,Obstacles);
            if(!Found)C.Brain.NotifyMissingRoute(Speed);
            C.Brain.SetDefinedRouteTarget(Aim,Recovering);
            const auto Probe=[&](double Angle)
            {
                const auto F=FRotator(0,C.Drive.GetYaw()+Angle,0).Vector();
                double Limit=3000;
                for(double Dist=50;Dist<=Limit;Dist+=50)
                    if(!ClearPosition(C.P+F*Dist)){Limit=Dist-50;break;}
                for(const auto& Other:Cars)
                {
                    if(&Other==&C||!Active(Other)||C.Deferred||Other.Deferred)continue;
                    const auto Delta=Other.P-C.P;
                    const double Along=FVector::DotProduct(Delta,F);
                    const double SideSq=FMath::Max(0.,Delta.SizeSquared2D()-Along*Along);
                    constexpr double R=Radius+100;
                    if(Along>=0&&SideSq<R*R)
                        Limit=FMath::Min(Limit,FMath::Max(0.,Along-FMath::Sqrt(R*R-SideSq)));
                }
                return Limit;
            };
            const double Front=Probe(0),Left=Probe(-35),Right=Probe(35);
            const auto Strategy=ResolveRaceStrategy(C.View.GetRank(C.Id),4,Progress->Checkpoints.GetCompletedLaps(),3,Full?C.HealthFraction():1);
            const auto Preferences=AdaptDriverPassing(ResolveDriverRacePreferences(C.Driver),
                C.View.GetRank(C.Id),Progress->Checkpoints.GetCompletedLaps(),3,Full?C.HealthFraction():1.);
            FVector Along,PassTarget,PickupTarget;
            double Remaining=0;
            const bool Tactics=Found&&!Recovering&&DefinedStraightHorizon(D,Progress->Checkpoints.GetNextGate(),
                Progress->Checkpoints.GetProgress(),C.P,Along,Remaining);
            const auto HazardBlockedChord=[&](const FVector& A,const FVector& B,double TravelSpeed)
            {
                if(Traps.Num()==0)return false;
                const FHazardRouteLeg Leg(C.P,A,B,TravelSpeed);
                for(const auto& Trap:Traps)
                    if(!Trap.Used && &Cars[Trap.Source]!=&C && Leg.BlockedBy(Trap.P,Trap.Impact.Radius,Trap.Age))return true;
                return false;
            };
            const auto HazardBlocked=[&](const FVector& Target){return HazardBlockedChord(C.P,Target,Speed);};
            double BestPickup=0;
            bool RepairSelected=false;
            if(Full&&Tactics&&Front>350)
            {
                const double FrontAmmo=double(C.Actions.GetCharges(EActionSlot::Forward))/12.;
                const double RearAmmo=double(C.Actions.GetCharges(EActionSlot::Rear))/6.;
                for(const auto& Item:Items)
                {
                    if(Item.Used)continue;
                    const double Score=DefinedPickupScore(Road,C.P,Along,Remaining,Item.P,
                        RivalResourceNeed(Item.Kind,C.HealthFraction(),FrontAmmo,RearAmmo)*
                        DriverResourcePreference(Preferences,Item.Kind==EPickupKind::Repair,C.HealthFraction()))*Strategy.PickupWeight;
                    if(Score<=BestPickup||Score<.22||HazardBlocked(Item.P))continue;
                    bool Clear=true;
                    for(const auto& Other:Cars)
                        if(&Other!=&C&&Active(Other)&&SegmentDistance(C.P,Item.P,Other.P)<Radius+100)Clear=false;
                    if(Clear){BestPickup=Score;PickupTarget=Item.P;RepairSelected=Item.Kind==EPickupKind::Repair;}
                }
            }
            auto& Passing=C.Brain.GetPassingState();
            if(Passing.GetSide()==0)C.PassDiagnostics.End(EPassEnd::Route);
            Passing.Advance(Dt);
            if(Passing.GetSide()==0)C.PassDiagnostics.End(EPassEnd::Timeout);
            bool Pass=false;
            EPassEnd PassEnd=EPassEnd::Route;
            const FCar* Lead=nullptr;
            const bool ContinuingPass=Passing.GetSide()!=0;
            double Gap=1401;
            if(Tactics&&Remaining>1800)
            {
                PassEnd=EPassEnd::Lead;
                const auto Across=FVector::CrossProduct(FVector::UpVector,Along);
                for(const auto& Other:Cars)
                {
                    if(&Other==&C||!Active(Other)||C.Deferred||Other.Deferred)continue;
                    const auto Offset=Other.P-C.P;
                    const double G=FVector::DotProduct(Offset,Along);
                    const double AcrossGap=FVector::DotProduct(Offset,Across);
                    if(ContinuingPass&&Other.Id==Passing.GetLeadId()&&G<=-350.&&G>=-1401.&&
                        FMath::Abs(AcrossGap)<=650.&&FMath::Abs(Offset.Z)<180.)PassEnd=EPassEnd::Cleared;
                    if(G<Gap&&Passing.AcceptsLead(Other.Id,G,AcrossGap,Offset.Z)){Lead=&Other;Gap=G;}
                }
                const auto TrySide=[&](int Side)
                {
                    if((Side<0?Left:Right)<550||!Lead){PassEnd=EPassEnd::Side;return false;}
                    if(!DefinedPassTarget(Road,C.P,Along,Remaining,Lead->P,Side,PassTarget,ContinuingPass)||
                        !ClearObstacleChord(C.P,PassTarget)){PassEnd=EPassEnd::Road;return false;}
                    if(HazardBlocked(PassTarget)){PassEnd=EPassEnd::Hazard;return false;}
                    const FVector Lane=PassTarget-C.P;
                    for(const auto& Other:Cars)
                    {
                        if(&Other==&C||!Active(Other))continue;
                        if(!C.Deferred&&!Other.Deferred&&SegmentDistance(C.P,PassTarget,Other.P)<2*Radius){PassEnd=EPassEnd::Hull;return false;}
                        if(&Other==Lead&&!ContinuingPass)continue;
                        const FVector Offset=Other.P-C.P,Relative=Other.Drive.GetVelocity()-C.Drive.GetVelocity();
                        if(PassingLaneThreat(FVector::DotProduct(Offset,Along),FVector::DotProduct(Offset,Across),
                            FVector::DotProduct(Relative,Along),FVector::DotProduct(Relative,Across),
                            FVector::DotProduct(Lane,Along),FVector::DotProduct(Lane,Across))){PassEnd=EPassEnd::Traffic;return false;}
                    }
                    return true;
                };
                if(Lead)PassEnd=EPassEnd::Guard;
                if(Lead&&!PrioritizeRivalRepair(Full?C.HealthFraction():1.,RepairSelected,BestPickup)&&
                    CanContinuePass(Remaining,Full?C.HealthFraction():1.,Strategy.PassHealth,Front))
                {
                    if(Passing.GetSide()!=0)Pass=TrySide(Passing.GetSide());
                    else if(Passing.CanStart()&&CanBeginDriverPass(Preferences,Gap,
                        FVector::DotProduct(C.Drive.GetVelocity()-Lead->Drive.GetVelocity(),Along),Remaining))
                    {
                        const int Side=PreferredPassingSide(Left,Right,FVector::DotProduct(Lead->P-C.P,Across));
                        if(TrySide(Side)){Passing.Start(Side,Lead->Id);C.PassDiagnostics.Start();Pass=true;}
                        else if(TrySide(-Side)){Passing.Start(-Side,Lead->Id);C.PassDiagnostics.Start();Pass=true;}
                    }
                }
            }
            const bool HazardAhead=Tactics&&Remaining>0.&&HazardBlocked(C.P+Along*FMath::Min(Remaining,RivalDetourHorizon));
            auto& Detour=C.Brain.GetHazardDetourState();
            const auto DetourChordClear=[&](const FVector& A,const FVector& B)
            {
                if(!DefinedTacticalChord(Road,A,B,150.)||!ClearObstacleChord(A,B)||HazardBlockedChord(A,B,Speed))return false;
                for(const auto& Other:Cars)
                {
                    if(&Other==&C||!Active(Other)||Other.Deferred)continue;
                    if(SegmentDistance(A,B,Other.P)<Radius+130.)return false;
                    const FVector Lane=B-C.P,Offset=Other.P-C.P,Relative=Other.Drive.GetVelocity()-C.Drive.GetVelocity();
                    const FVector Across=FVector::CrossProduct(FVector::UpVector,Along);
                    if(PassingLaneThreat(FVector::DotProduct(Offset,Along),FVector::DotProduct(Offset,Across),
                        FVector::DotProduct(Relative,Along),FVector::DotProduct(Relative,Across),
                        FVector::DotProduct(Lane,Along),FVector::DotProduct(Lane,Across)))return false;
                }
                return true;
            };
            const bool AvoidHazard=Detour.Update(C.P,Along,Remaining,Left,Right,Dt,
                Tactics&&!Recovering&&!C.Brain.IsMotionRecovering(),HazardAhead,DetourChordClear);
            if(AvoidHazard){++C.DetourTicks;Pass=false;BestPickup=0.;PassEnd=EPassEnd::Detour;}
            if(!Pass){Passing.Stop();C.PassDiagnostics.End(PassEnd);}else ++C.PassTicks;
            const double Lateral=FVector::DotProduct(C.Drive.GetVelocity(),FRotator(0,C.Drive.GetYaw()+90,0).Vector());
            FArcadeDriveTuning LocalTuning=C.Tuning;
            FVector Wind=FVector::ZeroVector;
            int32 WaterDepth=0;
            double LunarGravity=1.;
            FLocalSurfaceContext Local;
            if(Mixed)
            {
                Local=SampleDefinedLocalSurface(D,Road,Zones,World,C.P);
                WaterDepth=Local.WaterDepth;
                LunarGravity=Local.LunarGravity;
                auto& State=C.Impairments;
                const bool GravityDisturbed=ShouldUseRivalGravityAnchor(
                    State.GravityImpairment.Gravity(Local.Gravity,false),C.Surface.GravityExposure);
                if(Full&&C.Vehicle==TEXT("V08")&&GravityDisturbed&&!State.EMP.IsActive()&&
                    !C.Effects.HasEffect(EEffectKind::GravityStability)&&
                    C.Effects.CanStart(EActionSlot::Special,{})&&C.TrySpecial())
                {
                    CHECK(C.Effects.Start(EActionSlot::Special,{}));++AnchorUses;
                }
                Local.Anchor=C.Effects.HasEffect(EEffectKind::GravityStability);
                if(FindDefinedZone(D,Road,Zones,C.P))++C.ZoneTicks;
                if(!Combat&&!EnvironmentalDamage)State.Advance(Dt);
                if(Local.OrganicZone==2)State.Spores.Apply(1.5,C.Surface.SporeExposure);
                const bool ContinuousSpores=Local.OrganicZone==2 && FMath::IsFinite(C.Surface.SporeExposure) &&
                    C.Surface.SporeExposure>0. && C.Surface.SporeExposure<=1.2;
                if(Full&&C.Vehicle==TEXT("V07")&&!State.EMP.IsActive()&&State.HasRivalPurgeOpportunity(ContinuousSpores))
                {
                    FEffectContext Context;
                    Context.bHasMovementImpairment=State.HasMovementImpairment();
                    if(C.Effects.CanStart(EActionSlot::Special,Context)&&C.TrySpecial())
                    {
                        CHECK(C.Effects.Start(EActionSlot::Special,Context));
                        State.ClearMovement();C.AcidSource=-1;
                        CHECK(!State.HasMovementImpairment());
                        ++CleanseUses;
                    }
                }
                Local.Gravity=State.GravityImpairment.Gravity(Local.Gravity,Local.Anchor);
                Local.MudResistance=C.Effects.HasEffect(EEffectKind::MudResistance);
                LocalTuning=ComposeDriveTuning({},ComposeLocalSurface(C.Surface,C.Vehicle,Local),{});
                if(State.Spores.IsActive())++C.SporeTicks;
                Wind=DefinedWindAcceleration(D,Road,Zones,C.P,Step*Dt,C.Surface.WindExposure);
                if(!Wind.IsNearlyZero())++C.WindTicks;
            }
            const auto Effective=[&](){
                auto Result=LocalTuning;
                if(Full&&C.Effects.HasEffect(EEffectKind::GripBoost))Result.Grip*=1.5;
                if(Full&&C.Effects.HasEffect(EEffectKind::Acceleration))
                    Result=C.Vehicle==TEXT("V12")?ApplyUrbanDash(Result):ApplyAccelerationAbility(Result,C.Vehicle==TEXT("V04"));
                Result=ApplyHydroJet(Result,WaterDepth,Full&&C.Effects.HasEffect(EEffectKind::WaterPropulsion));
                if(Mixed)
                {
                    C.Impairments.ApplyToDrive(Result);
                    Result=ApplyDriverDrive(Result,FindDriver(C.Driver));
                }
                return Result;
            };
            if(BestPickup>0&&!Pass)++PickupAimTicks;
            const auto EffectiveTuning=Effective();
            const double CurveLimit=Found&&!Recovering?DefinedBendSpeedLimit(D,Progress->Checkpoints.GetNextGate(),
                Progress->Checkpoints.GetProgress(),C.P,EffectiveTuning,C.Brain.GetBrakeMargin()*Strategy.BrakeMargin):0.;
            const bool AllowAcceleration=ClearRivalAccelerationRoute(Speed,Front,Remaining,
                !Tactics||Recovering||Pass||BestPickup>0||AvoidHazard,HazardAhead,
                [&](double Distance){return HazardBlocked(C.P+Along*Distance);});
            const auto StraightBoost=RivalStraightBoost(C.Vehicle,AllowAcceleration,
                Full&&C.Effects.IsActive(EActionSlot::Special),WaterDepth);
            auto Input=C.Brain.Update(C.P,C.Drive.GetYaw(),Speed,Dt,Front,Left,Right,
                C.Brain.NeedsRearProbe(Speed,Front)?std::min({Probe(180),Probe(155),Probe(-155)}):3000.,
                EffectiveTuning,Lateral,BestPickup>0?&PickupTarget:nullptr,Pass?&PassTarget:nullptr,Strategy,nullptr,Tactics,CurveLimit,StraightBoost,AvoidHazard?&Detour.Target():nullptr);
            const double ForwardSpeed=FVector::DotProduct(C.Drive.GetVelocity(),FRotator(0,C.Drive.GetYaw(),0).Vector());
            const bool AccelerationCharge=AllowRivalAccelerationCharge(C.Actions.GetCharges(EActionSlot::Special),
                Progress->Checkpoints.GetCompletedLaps(),3,C.View.GetRank(C.Id),4,Full?C.HealthFraction():1.);
            const bool AccelerationAllowed=AllowAcceleration&&!C.Brain.IsMotionRecovering()&&AccelerationCharge;
            // The live pawn gates MudSurge on the world surface. A marked
            // patch applies an additional local penalty to the drive tuning.
            if(Mixed&&Full&&C.CanUseMobility()&&C.Vehicle==TEXT("V03")&&
                ShouldUseRivalMudAssist(Input,C.Surface.bMud,ForwardSpeed,EffectiveTuning.MaxSpeed,Front,AccelerationAllowed)&&
                C.Effects.CanStart(EActionSlot::Special,{})&&C.TrySpecial())
            {
                CHECK(C.Effects.Start(EActionSlot::Special,{}));++MudUses;
                Local.MudResistance=true;
                LocalTuning=ComposeDriveTuning({},ComposeLocalSurface(C.Surface,C.Vehicle,Local),{});
            }
            const bool BraceJump=C.Vehicle==TEXT("V10")&&C.Jump.IsAirborne();
            const bool BraceStop=C.Vehicle==TEXT("V03")&&Input.Brake>0&&FMath::IsFinite(Front)&&
                Front>=0.&&Front<500.&&ForwardSpeed>900.;
            if(MixedCombat&&(BraceJump||BraceStop)&&!C.Impairments.EMP.IsActive()&&
                C.Effects.CanStart(EActionSlot::Defense,{})&&C.Actions.TryActivate(EActionSlot::Defense))
            {
                CHECK(C.Effects.Start(EActionSlot::Defense,{}));++DefenseUses;
            }
            if(Full&&C.CanUseMobility()&&C.Vehicle==TEXT("V02")&&Input.Throttle>0&&Input.Brake==0.&&
                ShouldUseRivalTractionAssist(C.Surface.Grip,FMath::Abs(Lateral),ForwardSpeed,Front)&&
                !C.Effects.HasEffect(EEffectKind::GripBoost)&&
                C.Effects.CanStart(EActionSlot::Special,{})&&C.TrySpecial())
            {
                CHECK(C.Effects.Start(EActionSlot::Special,{}));++GripUses;
            }
            if(Full&&C.CanUseMobility()&&C.Vehicle==TEXT("V05")&&
                ShouldUseRivalHydroJet(Input,WaterDepth,
                    FVector::DotProduct(C.Drive.GetVelocity(),FRotator(0,C.Drive.GetYaw(),0).Vector()),
                    EffectiveTuning.MaxSpeed,Front,AccelerationAllowed)&&
                !C.Effects.HasEffect(EEffectKind::WaterPropulsion))
            {
                FEffectContext Context;Context.bInWater=true;
                if(C.Effects.CanStart(EActionSlot::Special,Context)&&C.TrySpecial())
                {
                    CHECK(C.Effects.Start(EActionSlot::Special,Context));++HydroUses;
                }
            }
            // The portable collision fixture remains planar; share the
            // runtime trigger and bounded flight plans, but leave actual
            // three-dimensional hull sweep validation to native UE testing.
            const auto* SpecialProfile=FindEffect(C.Vehicle,EActionSlot::Special);
            const bool CompetingManeuver=!Tactics||Recovering||C.Brain.IsMotionRecovering()||Pass||BestPickup>0.||HazardAhead||AvoidHazard;
            const auto ClearFlight=[&](const FVector& A,const FVector& B){return !HazardBlockedChord(A,B,ForwardSpeed);};
            const bool LiftOpportunity=ShouldUseRivalGaleLift(Input,ForwardSpeed,Front,CompetingManeuver);
            if(Full&&C.CanUseMobility()&&C.Vehicle==TEXT("V06")&&
                SpecialProfile&&SpecialProfile->Kind==EEffectKind::VerticalLift&&
                C.Actions.CanActivate(EActionSlot::Special)&&C.Effects.CanStart(EActionSlot::Special,{}))
            {
                ++C.LiftReady;
                if(!LiftOpportunity)
                {
                    if(ShouldUseRivalGaleLift(Input,ForwardSpeed,Front,false))++C.LiftManeuverRejected;
                    else ++C.LiftApproachRejected;
                }
                else if(!ClearRivalGaleRoute(C.P,FRotator(0,C.Drive.GetYaw(),0).Vector(),ForwardSpeed,
                    Front,SpecialProfile->DurationSeconds,Remaining,ClearFlight))++C.LiftRouteRejected;
                else if(!C.TrySpecial())++C.LiftActivationRejected;
                else
                {
                    CHECK(C.Effects.Start(EActionSlot::Special,{}));++LiftUses;++C.LiftActivated;
                }
            }
            if(Full&&C.CanUseMobility()&&C.Vehicle==TEXT("V10")&&!C.Jump.IsAirborne()&&LiftOpportunity)
            {
                FEffectContext Context;Context.bGrounded=FMath::Abs(C.P.Z-GaleDeckZ)<1.;
                FRivalJumpPlan Plan;
                if(C.Actions.CanActivate(EActionSlot::Special)&&C.Effects.CanStart(EActionSlot::Special,Context)&&
                    PlanRivalSuspensionJump(ForwardSpeed,LunarGravity,Front,Remaining,Plan)&&
                    ClearRivalJumpRoute(C.P,FRotator(0,C.Drive.GetYaw(),0).Vector(),GaleDeckZ,Plan,ClearFlight)&&
                    C.TrySpecial())
                {
                    CHECK(C.Effects.Start(EActionSlot::Special,Context));CHECK(C.Jump.Start(650));++JumpUses;
                }
            }
            if(Full&&!C.Impairments.EMP.IsActive()&&C.Vehicle==TEXT("V11")&&C.Jump.IsAirborne()&&!C.RCSReturn&&
                ((FMath::IsFinite(Front)&&Front>=0.&&Front<900.)||C.Jump.GetHeight()>180.))
            {
                FEffectContext Context;Context.bGrounded=false;
                FRivalJumpPlan Plan;
                if(C.Actions.CanActivate(EActionSlot::Special)&&C.Effects.CanStart(EActionSlot::Special,Context)&&
                    PlanRivalRCSReturn(C.Jump,C.Drive.GetVelocity().Size2D(),LunarGravity,Plan)&&
                    ClearRivalRCSRoute(C.P,C.Drive.GetVelocity(),GaleDeckZ,Plan,
                        [&](const FVector& A,const FVector& B,double Delay,double Duration)
                        {
                            const FHazardRouteLeg Leg(A,B,Delay,Duration);
                            for(const auto& Trap:Traps)
                                if(!Trap.Used && &Cars[Trap.Source]!=&C&&Leg.BlockedBy(Trap.P,Trap.Impact.Radius,Trap.Age))return false;
                            return true;
                        })&&C.TrySpecial())
                {
                    CHECK(C.Effects.Start(EActionSlot::Special,Context));C.RCSReturn=true;++ReturnUses;
                }
            }
            const bool AccelerationReady=ShouldUseRivalLandBoost(C.Vehicle,Input,
                FVector::DotProduct(C.Drive.GetVelocity(),FRotator(0,C.Drive.GetYaw(),0).Vector()),
                EffectiveTuning.MaxSpeed,Front,AccelerationAllowed);
            if(Full&&C.CanUseMobility()&&SpecialProfile&&SpecialProfile->Kind==EEffectKind::Acceleration&&
                AccelerationReady&&
                C.Effects.CanStart(EActionSlot::Special,{})&&C.TrySpecial())
            {
                CHECK(C.Effects.Start(EActionSlot::Special,{}));++Boosts;
            }
            if(Full&&C.Effects.HasEffect(EEffectKind::Acceleration))++BoostTicks;
            CHECK(C.Drive.Step(Input,Effective(),Dt,Wind));
            C.Next=C.P+C.Drive.GetVelocity()*Dt;C.Fraction=1;
            // Track vertical motion independently of planar road collision.
            if(Full&&C.Vehicle==TEXT("V06"))
                C.Next.Z=C.P.Z+GaleVerticalDelta(C.P.Z,C.Effects.HasEffect(EEffectKind::VerticalLift),Dt);
            if(Full&&C.Vehicle==TEXT("V11"))
            {
                if(LunarGravity>.16)C.LunarLaunchUsed=false;
                if(!C.Jump.IsAirborne()&&CanLunarLaunch(LunarGravity,C.Drive.GetVelocity().Size2D(),C.LunarLaunchUsed))
                    C.LunarLaunchUsed=C.Jump.Start(350);
            }
            if(Full&&(C.Vehicle==TEXT("V10")||C.Vehicle==TEXT("V11"))&&C.Jump.IsAirborne())
            {
                C.Jump.Advance(Dt,C.PendingLandingSpeed,LunarGravity,C.RCSReturn);
                C.Next.Z=GaleDeckZ+C.Jump.GetHeight();
            }
        }
        // Approximate sequential swept pawn movement. Stop at contact, remove
        // only inward velocity. The previous all-or-nothing mutual rejection
        // could create artificial two-car deadlocks.
        TArray<FRacerMotion> Motions;
        for(int I=0;I<4;++I)
        {
            auto& C=Cars[I];
            if(!Active(C))continue;
            const auto Delta=C.Next-C.P;
            double Hit=1;
            FVector Normal=FVector::ZeroVector;
            if(!ClearPosition(C.Next))
            {
                double Lo=0,Hi=1;
                for(int B=0;B<24;++B)
                {
                    const double Mid=(Lo+Hi)*.5;
                    if(ClearPosition(C.P+Delta*Mid))Lo=Mid;else Hi=Mid;
                }
                Hit=Lo;
                const auto Contact=C.P+Delta*Hit;
                double Best=MAX_dbl;
                for(const auto* Edge:{&Road.LeftEdge,&Road.RightEdge})
                    for(int32 K=0;K<Edge->Num();++K)
                    {
                        const auto A=(*Edge)[K],B=(*Edge)[(K+1)%Edge->Num()];
                        const auto V=B-A;
                        const double T=FMath::Clamp(FVector::DotProduct(Contact-A,V)/V.SizeSquared2D(),0.,1.);
                        auto N=Contact-(A+V*T);N.Z=0;
                        if(N.SizeSquared2D()<Best){Best=N.SizeSquared2D();Normal=N.GetSafeNormal2D();}
                    }
                // Resolve static obstacle contact using the nearest expanded
                // oriented-box face, rather than a road-edge normal.
                const FVector Beyond=C.P+Delta*Hi;
                for(const auto& O:Obstacles)
                {
                    const FVector Side=FVector::CrossProduct(FVector::UpVector,O.Forward);
                    const FVector Rel=Beyond-O.Center;
                    const double X=FVector::DotProduct(Rel,O.Forward),Y=FVector::DotProduct(Rel,Side);
                    const double DX=O.Size.X*.5+130-FMath::Abs(X),DY=O.Size.Y*.5+130-FMath::Abs(Y);
                    if(DX>=0&&DY>=0)
                    {
                        Normal=DX<DY?O.Forward*(X>=0?1.:-1.):Side*(Y>=0?1.:-1.);
                        break;
                    }
                }
            }
            const double A=Delta.SizeSquared2D();
            // Even sub-micrometre motion can cross an already touching sphere.
            if(A>0.)
                for(int J=0;J<4;++J)
                {
                    if(I==J||!Active(Cars[J])||C.Deferred||Cars[J].Deferred)continue;
                    const auto Other=J<I?Cars[J].Next:Cars[J].P;
                    const auto Offset=C.P-Other;
                    const double B=Offset.X*Delta.X+Offset.Y*Delta.Y;
                    const double C0=Offset.SizeSquared2D()-FMath::Square(2*Radius);
                    const double Disc=B*B-A*C0;
                    if(B>=0||Disc<0)continue;
                    // Rationalized smaller root avoids cancellation close to contact.
                    const double Contact=FMath::Max(0.,C0/(-B+FMath::Sqrt(Disc)));
                    if(Contact<Hit)
                    {
                        Hit=FMath::Max(0.,Contact-1.e-7);
                        Normal=(C.P+Delta*Contact-Other).GetSafeNormal2D();
                    }
                }
            C.Fraction=Hit;C.Next=C.P+Delta*Hit;
            if(Full&&(C.Vehicle==TEXT("V10")||C.Vehicle==TEXT("V11")))
            {
                C.Jump.Reconcile(C.Next.Z-GaleDeckZ,Hit<1.);
                if(!C.Jump.IsAirborne())
                {
                    if(C.PendingLandingSpeed>0&&!C.RCSReturn)
                        C.PendingLandingDamage=LandingDamage(C.PendingLandingSpeed,C.Vehicle==TEXT("V11")?.6:.4);
                    C.RCSReturn=false;
                }
            }
            C.Brain.NotifyMotionResult(Hit,FVector::Dist2D(C.P,C.Next),Dt);
            if(Hit<1){++C.Blocks;C.Drive.ResolveWall(Normal);}
            Motions.Add({C.Id,C.P,C.Next,true,true,C.Fraction});
        }
        struct FContact {double Time;int Car,Item;};
        TArray<FContact> Contacts;
        if(Combat)
        {
            for(int Item=0;Item<Items.Num();++Item)
            {
                if(Items[Item].Used)continue;
                for(const auto& M:Motions)
                {
                    double Time;
                    if(FindPickupContact(M,Items[Item].P,170,Time))
                        Contacts.Add({Time,Ids.IndexOfByKey(M.Racer),Item});
                }
            }
            Contacts.Sort([](const FContact& A,const FContact& B){
                if(A.Time!=B.Time)return A.Time<B.Time;
                if(A.Car!=B.Car)return A.Car<B.Car;
                return A.Item<B.Item;
            });
        }
        TArray<FTimedRaceContact> Timed;
        for(int I=0;I<Contacts.Num();++I)Timed.Add({Contacts[I].Time,I});
        bool ContactsDispatched=false;
        for(auto& C:Cars)if(!C.Finished)
        {
            // Use one observer for globally shared pickup callbacks; others
            // receive the same motion batch without duplicating side effects.
            if((Full&&!ContactsDispatched)||(!Full&& &C==&Cars[0]))
            {
                ContactsDispatched=true;
                CHECK(FRaceMotionBatch::Advance(C.View,Gates,Motions,Dt,Timed,[&](int Index){
                    const auto& Contact=Contacts[Index];auto& Item=Items[Contact.Item];auto& Racer=Cars[Contact.Car];
                    if(Item.Used||!Active(Racer)||C.View.Find(Racer.Id)->Checkpoints.IsFinished())return;
                    switch(Item.Kind)
                    {
                        case EPickupKind::Repair: Item.Used=Racer.Life.Repair(35)>0;if(Item.Used)++Repairs;break;
                        case EPickupKind::Recharge:{
                            const int Front=Racer.Actions.Refill(EActionSlot::Forward,6);
                            const int Rear=Racer.Actions.Refill(EActionSlot::Rear,3);
                            RefilledFront+=Front;RefilledRear+=Rear;
                            Item.Used=Front+Rear>0;if(Item.Used)++Recharges;break;
                        }
                        case EPickupKind::Value:
                            Item.Used=Racer.Ledger.RecordValuePickup(RaceId,Racer.Id,Item.Id,15);
                            if(Item.Used){++Values;CHECK(!Racer.Ledger.RecordValuePickup(RaceId,Racer.Id,Item.Id,15));}
                            break;
                    }
                }));
            }
            else CHECK(FRaceMotionBatch::Advance(C.View,Gates,Motions,Dt));
        }
        for(auto& C:Cars)
        {
            if(C.Finished)continue;
            C.P=C.Next;
            if(C.View.GetPhase()==ERacePhase::Finished){C.Finished=true;++Finished;}
        }
        if(Full)
            for(auto& C:Cars)
            {
                if(!Active(C)||C.PendingLandingDamage<=0.)continue;
                const FDamageEvent Landing{C.PendingLandingDamage,EDamageKind::Landing,EHitDirection::Unknown};
                const auto* Guard=FindEffect(C.Vehicle,EActionSlot::Defense);
                if(Guard&&ShouldReactToRivalDamage(Guard->Kind,Landing)&&!C.Impairments.EMP.IsActive()&&
                    C.Effects.CanStart(EActionSlot::Defense,{})&&C.Actions.TryActivate(EActionSlot::Defense))
                {
                    CHECK(C.Effects.Start(EActionSlot::Defense,{}));++DefenseUses;
                }
                const double Applied=ResolveVehicleDamage(C.Effects,Landing);
                if(Applied<Landing.Amount)++MitigatedHits;
                C.PendingLandingDamage=0.;
                if(C.Life.ApplyDamage(Applied,{C.P.X,C.P.Y,C.P.Z,C.Drive.GetYaw()})==EHealthChange::Destroyed)
                {
                    ++LandingDeaths;C.DestroyedStep=Step;
                    C.DestructionProgress=C.View.Find(C.Id)->Checkpoints.GetProgress();
                    C.Actions.SetActive(false);C.Effects.Clear();C.ClearConditions();
                    C.Jump.Clear();C.Burst.Clear();C.RCSReturn=false;C.Drive.Reset(C.Drive.GetYaw());C.Brain.ResetTransientManeuvers();
                }
            }
        // Environment damage is resolved only after committed movement and
        // finish adjudication, as in the race coordinator. No attacker or
        // reward event is synthesized for a terrain-caused destruction.
        if(EnvironmentalDamage)
            for(auto& C:Cars)
            {
                if(!Active(C))continue;
                const double Raw=HeatWorld?
                    HeatDamageInZone(IsDefinedHeat(D,Road,Zones,C.P),C.Surface.HeatExposure,Dt):
                    DefinedCorrosionDamage(D,Road,Zones,C.P,C.Surface.CorrosionExposure,Dt);
                if(Raw<=0)continue;
                const auto Kind=HeatWorld?EDamageKind::Heat:EDamageKind::Corrosion;
                const FDamageEvent Exposure{Raw,Kind,EHitDirection::Unknown};
                const auto* Guard=FindEffect(C.Vehicle,EActionSlot::Defense);
                if(Guard&&ShouldReactToRivalDamage(Guard->Kind,Exposure)&&!C.Impairments.EMP.IsActive()&&
                    C.Effects.CanStart(EActionSlot::Defense,{})&&C.Actions.CanActivate(EActionSlot::Defense))
                {
                    CHECK(C.Actions.TryActivate(EActionSlot::Defense)!=nullptr);
                    CHECK(C.Effects.Start(EActionSlot::Defense,{}));
                    ++C.EnvironmentalGuards;
                }
                const double Applied=ResolveVehicleDamage(C.Effects,Exposure);
                C.EnvironmentalDamageTaken+=Applied;
                C.EnvironmentalDamagePrevented+=Raw-Applied;
                if(C.Life.ApplyDamage(Applied,{C.P.X,C.P.Y,C.P.Z,C.Drive.GetYaw()})==EHealthChange::Destroyed)
                {
                    ++C.EnvironmentalDeaths;
                    C.DestroyedStep=Step;
                    C.DestructionProgress=C.View.Find(C.Id)->Checkpoints.GetProgress();
                    C.Actions.SetActive(false);C.Effects.Clear();C.ClearConditions();
                    C.Drive.Reset(C.Drive.GetYaw());
                    C.Brain.ResetTransientManeuvers();
                }
            }
        if(MixedCombat)CombatStep();
        for(auto& Observer:Cars)
        {
            if(Observer.Finished)continue;
            for(const auto& C:Cars)
            {
                const auto* Progress=Observer.View.Find(C.Id);
                double F=0;
                if(D.SectorFraction(Progress->Checkpoints.GetProgress(),Progress->Checkpoints.GetNextGate(),C.P,F))
                    Observer.View.UpdateSectorFraction(C.Id,F,true,true);
            }
        }
        for(int I=0;I<4;++I)for(int J=I+1;J<4;++J)
            if(Active(Cars[I])&&Active(Cars[J])&&!Cars[I].Deferred&&!Cars[J].Deferred)
                CHECK(FVector::Dist2D(Cars[I].P,Cars[J].P)>=2*Radius-1.e-6);
    }
    std::set<int32> Ranks;
    for(int I=0;I<4;++I)
    {
        auto& C=Cars[I];const auto* Result=C.View.Find(C.Id);
        C.PassDiagnostics.End(EPassEnd::Finish);
        CHECK(C.PassDiagnostics.Starts==C.PassDiagnostics.TotalEnds());
        std::cout << (EnvironmentalDamage?"EnvironmentalRace":Mixed?"Mixed":Full?"Full":AllArmed?"AllArmed":Autonomous?"Autonomous":Combat?"Combat":"Traffic") << " " << World << " car=" << I+1 << " rank=" << Result->FinishRank
            << " laps=" << Result->Checkpoints.GetCompletedLaps() << " time=" << Result->FinishTime
            << " blocks=" << C.Blocks << " pass ticks=" << C.PassTicks << " pos=" << C.P.X << "," << C.P.Y << std::endl;
        if(Mixed)
        {
            static constexpr const char* Reasons[]={"cleared","timeout","route","lead","guard","side","road","hazard","hull","traffic","detour","reset","finish"};
            static_assert(sizeof(Reasons)/sizeof(Reasons[0])==static_cast<int>(EPassEnd::Count));
            std::cout<<"Passing diagnostic "<<World<<" car="<<I+1<<" starts="<<C.PassDiagnostics.Starts;
            for(int J=0;J<static_cast<int>(EPassEnd::Count);++J)std::cout<<" "<<Reasons[J]<<"="<<C.PassDiagnostics.Ends[J];
            std::cout<<std::endl;
            std::cout << "Mixed environment " << World << " car=" << I+1 << " zone ticks=" << C.ZoneTicks
                << " wind ticks=" << C.WindTicks << " spore ticks=" << C.SporeTicks << std::endl;
            if(!Zones.IsEmpty())CHECK(C.ZoneTicks>0);
            CHECK((C.WindTicks>0)==(FString(World)==TEXT("P06")));
            if(!MixedCombat)CHECK((C.SporeTicks>0)==(FString(World)==TEXT("P09")));
            else
            {
                if(C.Actions.GetCharges(EActionSlot::Special)<3)Coverage->Special.insert(*C.Vehicle);
                if(C.Actions.GetCharges(EActionSlot::Defense)<3)Coverage->Defense.insert(*C.Vehicle);
                CHECK(C.SpecialPerLap[0]+C.SpecialPerLap[1]+C.SpecialPerLap[2]==3-C.Actions.GetCharges(EActionSlot::Special));
                if(C.Vehicle==TEXT("V06"))
                {
                    CHECK(C.LiftReady==C.LiftApproachRejected+C.LiftManeuverRejected+
                        C.LiftRouteRejected+C.LiftActivationRejected+C.LiftActivated);
                    CHECK(C.LiftActivated==3-C.Actions.GetCharges(EActionSlot::Special));
                    std::cout<<"Lift diagnostic "<<World<<" car="<<I+1<<" readyTicks="<<C.LiftReady
                        <<" approachRejected="<<C.LiftApproachRejected<<" maneuverRejected="<<C.LiftManeuverRejected
                        <<" routeRejected="<<C.LiftRouteRejected<<" activationRejected="<<C.LiftActivationRejected
                        <<" uses="<<C.LiftActivated<<std::endl;
                }
                std::cout << "Loadout " << *C.Vehicle << " " << *C.Driver
                    << " special=" << 3-C.Actions.GetCharges(EActionSlot::Special)
                    << " defense=" << 3-C.Actions.GetCharges(EActionSlot::Defense)
                    << " world=" << World << " seed=" << Seed << " rank=" << Result->FinishRank
                    << " time=" << Result->FinishTime << " specialsByLap=" << C.SpecialPerLap[0]
                    << "," << C.SpecialPerLap[1] << "," << C.SpecialPerLap[2]
                    << " trapHitsTaken=" << C.TrapContacts << " detourTicks=" << C.DetourTicks << std::endl;
            }
        }
        if(EnvironmentalDamage)
        {
            std::cout << "EnvironmentalRace damage " << World << " car=" << I+1
                << " damage=" << C.EnvironmentalDamageTaken << " mitigated=" << C.EnvironmentalDamagePrevented
                << " guards=" << C.EnvironmentalGuards << " deaths=" << C.EnvironmentalDeaths
                << " respawns=" << C.EnvironmentalRespawns << std::endl;
            CHECK(C.EnvironmentalDamageTaken>0);
            CHECK(C.EnvironmentalDeaths==C.EnvironmentalRespawns);
            CHECK(C.Ledger.GetCredits()==0&&C.Ledger.GetConfirmedDestructions()==0);
            const bool Specialist=HeatWorld?C.Vehicle==TEXT("V04"):C.Vehicle==TEXT("V07");
            if(Specialist)
            {
                CHECK(C.EnvironmentalGuards>0&&C.EnvironmentalGuards<=3);
                CHECK(C.EnvironmentalDamagePrevented>0);
            }
            else CHECK(C.EnvironmentalGuards==0&&C.EnvironmentalDamagePrevented==0);
        }
        if(C.Finished)Ranks.insert(Result->FinishRank);
    }
    CHECK(Finished==4);
    if(EnvironmentalDamage)
    {
        int Deaths=0;
        for(const auto& C:Cars)Deaths+=C.EnvironmentalDeaths;
        CHECK(Deaths>0);
    }
    CHECK(Ranks==std::set<int32>({1,2,3,4}));
    for(const auto& C:Cars)CHECK(C.View.Find(C.Id)->LapTimes.Num()==3);
    if(Combat&&!Autonomous)
    {
        std::cout << "Combat contacts repairs=" << Repairs << " recharge=" << Recharges << " values=" << Values << " respawns=" << Respawns << " credits=" << Cars[0].Ledger.GetCredits() << std::endl;
        CHECK(Repairs==1 && Recharges==1 && Values==1 && Respawns==1);
        CHECK(Cars[0].Ledger.GetConfirmedDestructions()==1);
        int64 Total=0;for(auto& C:Cars){Total+=C.Ledger.GetCredits();FRaceReward Reward;CHECK(C.Ledger.Finish(RaceId,C.View.GetRank(C.Id),Reward));CHECK(Reward.Credits==0);}
        CHECK(Total==35);
    }
    if(Autonomous)
    {
        std::cout << (Full?"Full":AllArmed?"AllArmed":"Autonomous") << " combat shots=" << Fired << " hits=" << ShotHits
            << " beams=" << BeamTraces << " beam hits=" << BeamHits << " projectiles=" << ProjectilesSpawned << " traps=" << Deployed << " trap hits=" << TrapHits << " respawns=" << Respawns
            << " defense uses=" << DefenseUses << " mitigated hits=" << MitigatedHits << std::endl;
        CHECK(Fired>0&&ShotHits+BeamHits>0);
        int AccountedTraps=0;
        for(const auto& C:Cars)AccountedTraps+=C.TrapContacts;
        CHECK(AccountedTraps==TrapHits);
        CHECK(Deployed+RearShots>0&&TrapHits+RearShotHits>0);
        CHECK(BeamActivations<=Fired&&BeamTraces>=BeamActivations&&BeamTraces<=3*BeamActivations);
        CHECK(BeamHits<=BeamTraces);
        CHECK(ProjectilesSpawned>=Fired-BeamActivations&&ProjectilesSpawned<=GaleBurstShots*(Fired-BeamActivations));
        CHECK(ShotHits<=ProjectilesSpawned&&TrapHits<=Deployed&&RearShotHits<=RearShots);
        int SpentFront=0,SpentRear=0,SpentDefense=0,SpentSpecial=0;
        int64 TotalCredits=0;
        int64 Kills=0;
        for(auto& C:Cars)
        {
            CHECK(C.Ledger.GetCredits()==20*C.Ledger.GetConfirmedDestructions()+15*C.Ledger.GetValuePickupCount());
            TotalCredits+=C.Ledger.GetCredits();
            Kills+=C.Ledger.GetConfirmedDestructions();
            SpentFront+=12-C.Actions.GetCharges(EActionSlot::Forward);
            SpentRear+=6-C.Actions.GetCharges(EActionSlot::Rear);
            SpentDefense+=3-C.Actions.GetCharges(EActionSlot::Defense);
            SpentSpecial+=3-C.Actions.GetCharges(EActionSlot::Special);
            FRaceReward Reward;
            CHECK(C.Ledger.Finish(RaceId,C.View.GetRank(C.Id),Reward));
            CHECK(Reward.Credits==0&&Reward.CareerPoints==0);
        }
        CHECK(SpentFront+RefilledFront==Fired&&SpentRear+RefilledRear==Deployed+RearShots&&SpentDefense==DefenseUses&&SpentSpecial==Boosts+CloakUses+AnchorUses+CleanseUses+MudUses+HydroUses+GripUses+LiftUses+JumpUses+ReturnUses);
        CHECK(Kills+LandingDeaths==Respawns);
        if(AllArmed&&!MixedCombat){CHECK(DefenseUses>0);CHECK(MitigatedHits>0);}
        std::cout << "Confirmed destruction events=" << Kills << " credits=" << TotalCredits << std::endl;
        CHECK(TotalCredits==Kills*20+Values*15);
        if(Full)
        {
            std::cout << "Full seed=" << Seed << " pickups repair=" << Repairs << " recharge=" << Recharges << " value=" << Values
                << " front refill=" << RefilledFront << " rear refill=" << RefilledRear
                << " boost=" << Boosts << " boost ticks=" << BoostTicks << " pickup aim ticks=" << PickupAimTicks << std::endl;
            CHECK(Repairs<=4&&Recharges<=4&&Values<=4);
            if(!MixedCombat)
            {
                CHECK(Boosts>0&&BoostTicks>0&&PickupAimTicks>0);
                CHECK(Recharges>0&&RefilledFront+RefilledRear>0);
                CHECK(Values>0);
            }
            else
            {
                // Some grids have no accelerator or compatible directional
                // shield. Check those interactions across all mixed races.
                CHECK((Boosts>0)==(BoostTicks>0));
                CHECK((Recharges>0)==(RefilledFront+RefilledRear>0));
                if(HydroUses>0)CHECK(FString(World)==TEXT("P05")&&HydroUses<=3);
                Coverage->HydroJets+=HydroUses;
                Coverage->Beams+=BeamHits;Coverage->RearNails+=RearShotHits;
                Coverage->Mitigated+=MitigatedHits;Coverage->Respawns+=Respawns;
                Coverage->Repairs+=Repairs;Coverage->Recharges+=Recharges;Coverage->Values+=Values;
            }
        }
    }
}

void CheckMixedCombat()
{
    FMixedCombatCoverage Coverage;
    for(const char* World:{"P01","P02","P03","P04","P05","P06","P07","P08","P09","P10","P11","P12"})
        CheckTrafficRace(true,true,true,true,173,World,true,false,&Coverage);
    std::cout << "Mixed combat chassis: front=" << Coverage.Front.size() << " rear=" << Coverage.Rear.size()
        << " front hits=" << Coverage.FrontHits.size() << " rear hits=" << Coverage.RearHits.size() << " special=" << Coverage.Special.size()
        << " defense=" << Coverage.Defense.size() << " beam hits=" << Coverage.Beams
        << " hydro jets=" << Coverage.HydroJets << " bursts=" << Coverage.Bursts << " nail hits=" << Coverage.RearNails
        << " acid ticks=" << Coverage.AcidTicks << " respawns=" << Coverage.Respawns << std::endl;
    CHECK(Coverage.HydroJets>0&&Coverage.Special.contains("V05"));
    for(const char* Vehicle:{"V01","V04","V12"})CHECK(Coverage.Special.contains(Vehicle));
    CHECK(Coverage.Front.size()==12&&Coverage.Rear.size()==12);
    CHECK(Coverage.FrontHits==Coverage.Front&&Coverage.RearHits==Coverage.Rear);
    CHECK(Coverage.Special.size()>=6&&Coverage.Defense.size()>=4);
    CHECK(Coverage.Beams>0&&Coverage.Bursts>0&&Coverage.RearNails>0&&Coverage.AcidTicks>0);
    CHECK(Coverage.Respawns>0&&Coverage.Mitigated>0);
    CHECK(Coverage.Repairs>0&&Coverage.Recharges>0&&Coverage.Values>0);
}

void CheckCameraFraming()
{
    FPrototypeCameraState C;
    CHECK(C.GetOffset(false).Z==1400);
    CHECK(C.GetOffset(true).Z==1800);
    CHECK(C.GetFieldOfView()==90&&C.GetImpact()==0);
    FFinishCameraFrame Finish;
    const FVector Offset(300,0,1800);
    CHECK(ReadFinishCameraFrame(Offset,94.,0.,Finish));
    CHECK(Finish.Offset.X==300&&Finish.Offset.Z==1800&&Finish.FieldOfView==94.);
    CHECK(ReadFinishCameraFrame(Offset,94.,1.25,Finish));
    CHECK(Finish.Offset.X==150&&Finish.Offset.Z==2125&&Finish.FieldOfView==91.);
    CHECK(ReadFinishCameraFrame(Offset,94.,2.5,Finish));
    CHECK(Finish.Offset.X==0&&Finish.Offset.Z==2450&&Finish.FieldOfView==88.);
    CHECK(ReadFinishCameraFrame(Offset,94.,100.,Finish)&&Finish.Offset.Z==2450);
    CHECK(!ReadFinishCameraFrame(Offset,94.,-1.,Finish)&&Finish.Offset.Z==2450);
    CHECK(!ReadFinishCameraFrame(Offset,94.,std::numeric_limits<double>::quiet_NaN(),Finish));
    CHECK(!ReadFinishCameraFrame(FVector(0,0,400),94.,1.,Finish));
    CHECK(!ReadFinishCameraFrame(Offset,180.,1.,Finish));
    for(double Dt:{.01,.02,.025,.05})
    {
        C.Reset();
        for(int I=0;I<static_cast<int>(2.0/Dt);++I)
        {
            C.Advance(FVector(5000,0,500),Dt);
            auto P=C.GetOffset(false);
            CHECK(P.X>=0&&P.X<=450.000001);
            CHECK(P.Y==0&&P.Z>=1400&&P.Z<=2000.000001);
        }
        CHECK(C.GetOffset(false).X>449);
        CHECK(C.GetOffset(true).Z>2399);
        CHECK(C.GetFieldOfView()>95.99&&C.GetFieldOfView()<=96.000001);
        for(int I=0;I<static_cast<int>(2.0/Dt);++I)C.Advance(FVector(5000,0,0),Dt,1.);
        CHECK(C.GetOffset(false).X>337&&C.GetOffset(false).X<338);
        for(int I=0;I<static_cast<int>(2.0/Dt);++I)C.Advance(FVector(-2500,0,0),Dt);
        CHECK(C.GetOffset(false).X < -449);
        for(int I=0;I<static_cast<int>(2.0/Dt);++I)C.Advance(FVector::ZeroVector,Dt);
        CHECK(C.GetOffset(false).Size2D()<.1);
        CHECK(C.GetOffset(false).Z<1400.1);
        CHECK(C.GetFieldOfView()<90.001);
        const auto Before=C.GetOffset(false);
        C.Advance(FVector(1000,0,0),1);
        C.Advance(FVector(std::numeric_limits<double>::quiet_NaN(),0,0),Dt);
        const auto After=C.GetOffset(false);
        CHECK(After.X==Before.X&&After.Y==Before.Y&&After.Z==Before.Z);
    }
    C.Reset();
    CHECK(C.GetOffset(false).Size2D()==0&&C.GetOffset(false).Z==1400);
    C.NotifyImpact(.1);CHECK(FMath::IsNearlyEqual(C.GetImpact(),.3,.000001));
    C.NotifyImpact(10);CHECK(C.GetImpact()==1);
    C.NotifyImpact(.01);CHECK(C.GetImpact()==1);
    C.NotifyImpact(std::numeric_limits<double>::quiet_NaN());CHECK(C.GetImpact()==1);
    for(int I=0;I<20;++I)C.Advance(FVector::ZeroVector,.02);
    CHECK(C.GetImpact()==0);
    C.NotifyImpact(.2);C.Reset();CHECK(C.GetImpact()==0&&C.GetFieldOfView()==90);
}

void CheckLocalDriveInput()
{
    const double NaN=std::numeric_limits<double>::quiet_NaN();
    for(int Mask=0;Mask<16;++Mask)
    {
        const bool F=Mask&1,B=Mask&2,L=Mask&4,R=Mask&8;
        const auto I=ResolveLocalDriveInput(F,B,L,R,1,0,-1,true);
        CHECK(I.Throttle==((F||B)?double(F)-double(B):1.0));
        CHECK(I.Steering==((L||R)?double(R)-double(L):-1.0));
        CHECK(I.Brake==1);
    }
    for(double DeadZone:{.12,.15})
    {
        double Previous=-1;
        for(int I=-1000;I<=1000;++I)
        {
            const double X=I/1000.0;
            const double V=RescaleDeadZone(X,DeadZone);
            CHECK(V>=-1.000001&&V<=1.000001&&V>=Previous-1e-12);
            CHECK(FMath::Abs(V+RescaleDeadZone(-X,DeadZone))<1e-12);
            if(FMath::Abs(X)<=DeadZone)CHECK(V==0);
            Previous=V;
        }
        CHECK(RescaleDeadZone(NaN,DeadZone)==0);
        CHECK(RescaleDeadZone(2,DeadZone)==1);
    }
    const auto Neutral=ResolveLocalDriveInput(false,false,false,false,.6,.6,.1,false);
    CHECK(Neutral.Throttle==0&&Neutral.Steering==0&&Neutral.Brake==0);
    const auto Invalid=ResolveLocalDriveInput(false,false,false,false,NaN,-1,NaN,false);
    CHECK(Invalid.Throttle==0&&Invalid.Steering==0);
    const auto Reverse=ResolveLocalDriveInput(false,false,false,false,0,1,0,false);
    CHECK(Reverse.Throttle==-1);
}

void CheckUpgradeEconomy()
{
    const int32 Expected[4][5]={{40,80,120,180,250},{30,60,90,135,190},{50,100,150,225,315},{45,90,135,200,280}};
    FVehicleUpgrades U;
    CHECK(SummarizeUpgrades(U).Remaining==2765);
    for(uint8 I=0;I<4;++I)
    {
        const auto Category=static_cast<EUpgradeCategory>(I);
        for(uint8 Level=0;Level<MaxUpgradeLevel;++Level)
        {
            CHECK(NextUpgradePrice(Category,Level)==Expected[I][Level]);
            const auto Before=SummarizeUpgrades(U);
            ++U.Levels[I];
            const auto After=SummarizeUpgrades(U);
            CHECK(After.Installed==Before.Installed+1);
            CHECK(After.Invested-Before.Invested==Expected[I][Level]);
            CHECK(After.Invested+After.Remaining==2765);
            CHECK(FMath::Abs(UpgradeMultiplier(U,Category)-(1.+.1*(Level+1)))<1e-12);
        }
        CHECK(NextUpgradePrice(Category,MaxUpgradeLevel)==0);
    }
    CHECK(NextUpgradePrice(EUpgradeCategory::Count,0)==0);
    CHECK(NextUpgradePrice(EUpgradeCategory::Engine,255)==0);
    const auto Maxed=SummarizeUpgrades(U);
    CHECK(Maxed.Installed==20&&Maxed.Invested==2765&&Maxed.Remaining==0);
    CHECK(MakeCareerOverviewRow(50,true,true,U).UpgradeTiers==20);
    CHECK(MakeCareerOverviewRow(0,false,false,U).UpgradeTiers==0);
    const FArcadeDriveTuning Base;
    const auto Tuned=ComposeDriveTuning(Base,FWorldDriveProfile{},U);
    CHECK(Tuned.MaxSpeed==Base.MaxSpeed*1.5);
    CHECK(Tuned.Acceleration==Base.Acceleration*1.5);
    CHECK(Tuned.Grip==Base.Grip*1.5);
    CHECK(Tuned.Brake==Base.Brake&&Tuned.ReverseSpeed==Base.ReverseSpeed);
    U.Levels[0]=6;
    CHECK(SummarizeUpgrades(U).Installed==0);
}
// An explicit local diagnostic reuses the full armed race fixture. CI runs
// without arguments and always executes the whole suite.
bool ParseMixedSeed(std::string_view Text,int32& Seed)
{
    if(Text.empty())return false;
    int32 Parsed=0;
    const auto Result=std::from_chars(Text.data(),Text.data()+Text.size(),Parsed);
    if(Result.ec!=std::errc{}||Result.ptr!=Text.data()+Text.size())return false;
    Seed=Parsed;
    return true;
}

int main(int argc,char** argv)
{
    if(argc>1)
    {
        int32 Seed=0;
        if(argc<4||argc>15||std::string_view(argv[1])!="--mixed"||!ParseMixedSeed(argv[2],Seed))
        {
            std::cerr<<"Usage: rr-portable-logic --mixed SEED P01 [P02 ... P12]\n";
            return 2;
        }
        std::set<std::string> Worlds;
        for(int I=3;I<argc;++I)
        {
            FTrackDefinition Definition;
            if(!ResolveDefinedWorld(argv[I],Definition)||!Worlds.insert(argv[I]).second)
            {
                std::cerr<<"Expected unique worlds P01 to P12\n";
                return 2;
            }
        }
        FMixedCombatCoverage Coverage;
        for(int I=3;I<argc;++I)
            CheckTrafficRace(true,true,true,true,Seed,argv[I],true,false,&Coverage);
        std::cout<<"PASS: "<<Worlds.size()<<" selected mixed races, seed "<<Seed
            <<", "<<Checks<<" assertions (diagnostic only)\n";
        return 0;
    }
    int32 SampleSeed=0;
    CHECK(ParseMixedSeed("173",SampleSeed)&&SampleSeed==173);
    for(const char* Bad:{"","-","42x"," 17","2147483648","-2147483649"})CHECK(!ParseMixedSeed(Bad,SampleSeed));
    CHECK(SampleSeed==173);
    CHECK(ParseMixedSeed("0",SampleSeed)&&SampleSeed==0);
    CHECK(ParseMixedSeed("-2147483648",SampleSeed)&&SampleSeed==std::numeric_limits<int32>::min());
    CHECK(ParseMixedSeed("2147483647",SampleSeed)&&SampleSeed==std::numeric_limits<int32>::max());
    CheckUpgradeEconomy();CheckTrackGuidance();CheckTrackFinish();CheckPickupVisuals();CheckRivalCombatPolicy();CheckBendPlanning();CheckDriverRacePreferences();CheckRaceAnnouncements();CheckDrivingAudio();
    CheckPrototypeChassis();CheckMinimapPlayerMarker();CheckMenuCircuitPreview();CheckMenuChassisPreview();CheckMenuLoadoutDetails();CheckMenuCatalogStrip();CheckMenuVehiclePerformance();CheckRaceIntervals();CheckLapGateProgress();CheckRaceHUDPresentation();CheckDriveVisual();CheckActionVisual();CheckCombatVisual();CheckRivalHydroJet();CheckRivalStraightPace();CheckIncomingProjectile();CheckIncomingVolley();CheckPlayerHazardWarning();CheckRearHazardImpacts();CheckImpairmentTimers();CheckHazardVisual();CheckGroundVisual();CheckVehicleAudio();CheckWorldAudio();CheckSpatialAudio();CheckMusicPlaylist();CheckPrototypeScenery();CheckWorldLighting();CheckPrototypeWeather();
    CheckLocalDriveInput();
    CheckCameraFraming();
    CheckActions();CheckCheckpoints();CheckMenu();CheckAudioMix();CheckCareerPause();CheckCareerSetup();CheckGarageMenu();CheckCareerAdvance();CheckCareerOverview();CheckCareerTrackRecords();CheckDamage();CheckLifecycle();CheckRaceAndLedger();CheckDrive();CheckTracks();CheckLocalSurfaceMatrix();CheckEnvironmentalDamage();CheckSpecialConsumers();CheckRivalRoster();CheckRivals();CheckClosedLoop();CheckTrafficRace();
    for(const char* World:{"P02","P03","P04","P05","P06","P07","P08","P09","P10","P11","P12"})
        CheckTrafficRace(false,false,false,false,173,World);
    for(const char* World:{"P01","P02","P03","P04","P05","P06","P07","P08","P09","P10","P11","P12"})
        CheckTrafficRace(false,false,false,false,173,World,true);
    CheckTrafficRace(false,false,false,false,173,"P04",true,true);
    CheckTrafficRace(false,false,false,false,173,"P07",true,true);
    CheckMixedCombat();
    CheckTrafficRace(true);CheckTrafficRace(true,true);CheckTrafficRace(true,true,true);CheckTrafficRace(true,true,true,true);CheckTrafficRace(true,true,true,true,17);CheckTrafficRace(true,true,true,true,42);
    CHECK(FCombatHUDReadout::Fraction(-1,100)==0);
    CHECK(FCombatHUDReadout::Fraction(101,100)==1);
    CHECK(FCombatHUDReadout::Fraction(50,100)==.5);
    CHECK(FCombatHUDReadout::Fraction(1,0)==0);
    CHECK(FCombatHUDReadout::Fraction(std::numeric_limits<double>::quiet_NaN(),100)==0);
    CHECK(FCombatHUDReadout::Status(true,true,1,0)==EActionHUDStatus::Disabled);
    CHECK(FCombatHUDReadout::Status(false,false,1,0)==EActionHUDStatus::Inactive);
    CHECK(FCombatHUDReadout::Status(true,false,0,0)==EActionHUDStatus::Empty);
    CHECK(FCombatHUDReadout::Status(true,false,1,.1)==EActionHUDStatus::Cooling);
    CHECK(FCombatHUDReadout::Status(true,false,1,0)==EActionHUDStatus::Available);
    CHECK(FCombatHUDReadout::Status(true,false,0,4.,2.,false)==EActionHUDStatus::EffectActive);
    CHECK(FCombatHUDReadout::Status(true,true,0,4.,2.,false)==EActionHUDStatus::Disabled);
    CHECK(FCombatHUDReadout::Status(false,false,1,0.,2.,true)==EActionHUDStatus::Inactive);
    CHECK(FCombatHUDReadout::Status(true,false,1,0.,0.,false)==EActionHUDStatus::ContextBlocked);
    CHECK(FCombatHUDReadout::Status(true,false,1,2.,0.,false)==EActionHUDStatus::Cooling);
    CHECK(FCombatHUDReadout::Status(true,false,0,0.,0.,false)==EActionHUDStatus::Empty);
    FRaceLedger SummaryLedger;
    const auto SummaryRace=FGuid::NewGuid(),SummaryPlayer=FGuid::NewGuid(),SummaryRival=FGuid::NewGuid(),SummaryPickup=FGuid::NewGuid();
    CHECK(SummaryLedger.Begin(SummaryRace,SummaryPlayer,ERaceMode::Career));
    CHECK(SummaryLedger.GetSummary().IsConsistent());
    CHECK(SummaryLedger.RecordDestruction(SummaryRace,SummaryPlayer,SummaryRival,1,20));
    CHECK(!SummaryLedger.RecordDestruction(SummaryRace,SummaryPlayer,SummaryRival,1,20));
    CHECK(SummaryLedger.RecordValuePickup(SummaryRace,SummaryPlayer,SummaryPickup,15));
    CHECK(!SummaryLedger.RecordValuePickup(SummaryRace,SummaryPlayer,SummaryPickup,15));
    auto Summary=SummaryLedger.GetSummary();
    CHECK(Summary.IsConsistent()&&Summary.Destructions==1&&Summary.Pickups==1&&Summary.DestructionCredits==20&&Summary.PickupCredits==15&&Summary.Total==35);
    FRaceReward SummaryReward;
    CHECK(!SummaryLedger.Finish(SummaryRace,5,SummaryReward));
    CHECK(SummaryLedger.Finish(SummaryRace,2,SummaryReward)&&SummaryReward.Credits==35);
    CHECK(SummaryLedger.GetSummary().Total==35);
    FCareerCombatRecords CombatHistory;
    CHECK(CombatHistory.IsValid()&&CombatHistory.CapturedRaces==0);
    CHECK(CombatHistory.Record(Summary,35));
    CHECK(CombatHistory.CapturedRaces==1&&CombatHistory.Destructions==1&&CombatHistory.Pickups==1);
    CHECK(!CombatHistory.Record(Summary,36));
    CHECK(CombatHistory.CapturedRaces==1);
    CHECK(CombatHistory.Record(FRaceRewardSummary{},0));
    CHECK(CombatHistory.CapturedRaces==2&&CombatHistory.DestructionCredits==20);
    FCareerCombatRecords CombatWorlds[12]={};
    CombatWorlds[0]=CombatHistory;
    CHECK(CombatWorlds[2].Record({2,40,3,45,85},85));
    const auto CombatTotals=SummarizeCareerCombat(CombatWorlds,12,10);
    CHECK(CombatTotals.Valid&&CombatTotals.HasHistory()&&CombatTotals.Worlds==2);
    CHECK(CombatTotals.Captured==3&&CombatTotals.Settled==10);
    CHECK(CombatTotals.Destructions==3&&CombatTotals.Pickups==4&&CombatTotals.Credits==120);
    CHECK(!SummarizeCareerCombat(CombatWorlds,12,2).Valid);
    CHECK(!SummarizeCareerCombat(CombatWorlds,13,10).Valid);
    FCareerCombatRecords Unknown[12]={};
    CHECK(SummarizeCareerCombat(Unknown,12,20).Valid&&!SummarizeCareerCombat(Unknown,12,20).HasHistory());
    CombatWorlds[1]={1,1,MAX_int64,0,0};
    CHECK(!SummarizeCareerCombat(CombatWorlds,12,10).Valid);
    FCareerOverviewMenu CombatMenu;
    CombatMenu.Open();
    CHECK(!CombatMenu.Update(false,false,true)&&!CombatMenu.IsCombatPage());
    CHECK(!CombatMenu.Update(false,false));
    CHECK(!CombatMenu.Update(false,false,true)&&CombatMenu.IsCombatPage());
    CHECK(!CombatMenu.Update(false,false,true)&&CombatMenu.IsCombatPage());
    CHECK(!CombatMenu.Update(false,false));
    CHECK(!CombatMenu.Update(false,false,true)&&!CombatMenu.IsCombatPage());
    Summary.Total=36;CHECK(!Summary.IsConsistent());
    FRaceRewardNotice RewardFeed;
    CHECK(!RewardFeed.Read(0.).Visible());
    CHECK(RewardFeed.Record(ERewardNoticeKind::Destruction,0,20,1.));
    CHECK(!RewardFeed.Record(ERewardNoticeKind::Destruction,20,20,1.1));
    CHECK(RewardFeed.Record(ERewardNoticeKind::ValuePickup,20,35,1.25));
    CHECK(RewardFeed.Record(ERewardNoticeKind::Destruction,35,55,1.5));
    CHECK(RewardFeed.Read(1.5).Destruction==40&&RewardFeed.Read(1.5).Pickup==15);
    CHECK(RewardFeed.Read(3.125).Destruction==40&&RewardFeed.Read(3.125).Pickup==0);
    CHECK(!RewardFeed.Read(3.5).Visible());
    CHECK(RewardFeed.Record(ERewardNoticeKind::Destruction,55,75,4.));
    CHECK(RewardFeed.Read(4.).Destruction==20);
    CHECK(!RewardFeed.Record(ERewardNoticeKind::ValuePickup,75,60,4.));
    CHECK(!RewardFeed.Read(-1.).Visible());
    RewardFeed.Reset();
    CHECK(!RewardFeed.Read(4.).Visible());
    FActionRejectAudioCadence RejectAudio;
    ERaceSound RejectSound=ERaceSound::Engine;
    CHECK(!RejectAudio.TryCue(EActionAttemptNotice::Accepted,0.,RejectSound));
    CHECK(!RejectAudio.TryCue(EActionAttemptNotice::None,0.,RejectSound));
    CHECK(!RejectAudio.TryCue(EActionAttemptNotice::Empty,-1.,RejectSound));
    CHECK(RejectAudio.TryCue(EActionAttemptNotice::Empty,0.,RejectSound)&&RejectSound==ERaceSound::ActionEmpty);
    CHECK(!RejectAudio.TryCue(EActionAttemptNotice::Placement,0.,RejectSound));
    CHECK(!RejectAudio.TryCue(EActionAttemptNotice::Cooling,.125,RejectSound));
    CHECK(RejectAudio.TryCue(EActionAttemptNotice::EMP,.25,RejectSound)&&RejectSound==ERaceSound::ActionBlocked);
    CHECK(!RejectAudio.TryCue(EActionAttemptNotice::Context,.375,RejectSound));
    RejectAudio.Clear();
    CHECK(RejectAudio.TryCue(EActionAttemptNotice::Rejected,.375,RejectSound));
    TArray<int16> EmptyPCM,BlockedPCM;
    CHECK(MakeRaceSound(ERaceSound::ActionEmpty,EmptyPCM)&&MakeRaceSound(ERaceSound::ActionBlocked,BlockedPCM));
    CHECK(EmptyPCM.Num()==2400&&BlockedPCM.Num()==3360&&!(EmptyPCM==BlockedPCM));
    FActionAttemptNotices Attempts;
    CHECK(Attempts.Read(EActionSlot::Forward,0.)==EActionAttemptNotice::None);
    CHECK(ReadRejectedActionNotice(EActionHUDStatus::Disabled,false)==EActionAttemptNotice::EMP);
    CHECK(ReadRejectedActionNotice(EActionHUDStatus::Empty,false)==EActionAttemptNotice::Empty);
    CHECK(ReadRejectedActionNotice(EActionHUDStatus::Cooling,false)==EActionAttemptNotice::Cooling);
    CHECK(ReadRejectedActionNotice(EActionHUDStatus::EffectActive,false)==EActionAttemptNotice::Active);
    CHECK(ReadRejectedActionNotice(EActionHUDStatus::ContextBlocked,false)==EActionAttemptNotice::Context);
    CHECK(ReadRejectedActionNotice(EActionHUDStatus::Available,true)==EActionAttemptNotice::Placement);
    CHECK(ReadRejectedActionNotice(EActionHUDStatus::Available,false)==EActionAttemptNotice::Rejected);
    Attempts.Record(EActionSlot::Forward,EActionAttemptNotice::Accepted,2.);
    Attempts.Record(EActionSlot::Rear,EActionAttemptNotice::Placement,2.25);
    CHECK(Attempts.Read(EActionSlot::Forward,2.5)==EActionAttemptNotice::Accepted);
    CHECK(Attempts.Read(EActionSlot::Rear,2.5)==EActionAttemptNotice::Placement);
    CHECK(Attempts.Read(EActionSlot::Forward,3.)==EActionAttemptNotice::None);
    CHECK(Attempts.Read(EActionSlot::Rear,3.)==EActionAttemptNotice::Placement);
    CHECK(Attempts.Read(EActionSlot::Rear,1.)==EActionAttemptNotice::None);
    Attempts.Record(EActionSlot::Rear,EActionAttemptNotice::Accepted,3.);
    CHECK(Attempts.Read(EActionSlot::Rear,3.)==EActionAttemptNotice::Accepted);
    Attempts.Record(EActionSlot::Rear,EActionAttemptNotice::Rejected,-1.);
    CHECK(Attempts.Read(EActionSlot::Rear,3.)==EActionAttemptNotice::Accepted);
    Attempts.Clear();
    CHECK(Attempts.Read(EActionSlot::Rear,3.)==EActionAttemptNotice::None);
    CHECK(Attempts.Read(EActionSlot::Count,3.)==EActionAttemptNotice::None);
    FVehicleEffectState HUDGuard;
    CHECK(HUDGuard.Initialize(TEXT("V02")));
    CHECK(HUDGuard.Start(EActionSlot::Defense,FEffectContext{}));
    CHECK(HUDGuard.GetRemaining(EActionSlot::Defense)==3.);
    HUDGuard.Advance(1.);
    CHECK(HUDGuard.GetRemaining(EActionSlot::Defense)==2.);
    CHECK(HUDGuard.ConsumeSingleHitGuard());
    CHECK(HUDGuard.GetRemaining(EActionSlot::Defense)==0.);
    CHECK(HUDGuard.GetRemaining(EActionSlot::Count)==0.);
    CHECK(HUDGuard.Start(EActionSlot::Defense,FEffectContext{}));
    HUDGuard.Clear();
    CHECK(HUDGuard.GetRemaining(EActionSlot::Defense)==0.);
    std::cout << "PASS: " << Checks << " portable C++ assertions; not an Unreal build\n";
}
