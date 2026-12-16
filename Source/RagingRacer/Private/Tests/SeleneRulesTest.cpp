#include "SeleneRules.h"
#include "RubiconRules.h"
#include "GreyboxCourse.h"
#include "DefinedWorldCatalog.h"
#include "DefinedTrackObstacles.h"
#include "ZeroGCombatRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSeleneRulesTest,"RagingRacer.Drive.Selene",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSeleneRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P11"),Course)) return false;
    const auto Zones=Course.LunarZones();
    if (Zones.Num()!=2) return false;
    TestEqual(TEXT("Low gravity"),Course.LunarGravityAt(Zones[0].GetCenter()),.16);
    TestEqual(TEXT("Zero gravity"),Course.LunarGravityAt(Zones[1].GetCenter()),0.0);
    FWorldDriveProfile Standard,Striker;
    ResolveWorldDrive(TEXT("P11"),TEXT("V01"),Standard);
    ResolveWorldDrive(TEXT("P11"),TEXT("V11"),Striker);
    TestTrue(TEXT("Specialist grip"),ApplyLunarSurface(Striker,0).Grip>ApplyLunarSurface(Standard,0).Grip);
    TestEqual(TEXT("Normal gravity preserves grip"),ApplyLunarSurface(Standard,1).Grip,Standard.Grip);
    FArcadeJump Normal,Lunar,Return;
    Normal.Start(); Lunar.Start(); Return.Start();
    double Speed=0;
    for (int32 I=0; I<140; ++I) {Normal.Advance(.01,Speed); Lunar.Advance(.01,Speed,0); Return.Advance(.01,Speed,0,I>=40);}
    TestFalse(TEXT("Normal flight ended"),Normal.IsAirborne());
    TestTrue(TEXT("Lunar flight longer"),Lunar.IsAirborne());
    TestFalse(TEXT("Return ended flight"),Return.IsAirborne());
    for (int32 I=0; I<400; ++I) Lunar.Advance(.01,Speed,0);
    TestFalse(TEXT("Bounded zero-g flight"),Lunar.IsAirborne());
    const auto D=MakeSelenePrototype();
    const auto DefinedZones=DefinedWorldZones(TEXT("P11"));
    FTrackRoadPlan Road;
    if(!TestTrue(TEXT("Selene road"),BuildTrackRoadPlan(D,Road)))return false;
    TestTrue(TEXT("Valid lunar zones"),ValidateDefinedZones(D,DefinedZones));
    TestEqual(TEXT("Four lunar zones"),DefinedZones.Num(),4);
    for(const auto& Zone:DefinedZones)
    {
        FVector Point,Forward;double Width;
        if(!D.Sample((Zone.Start+Zone.End)*.5,Point,Forward,Width))return false;
        const double G=Zone.Kind==EDefinedZoneKind::Lunar?.16:0.0;
        TestEqual(TEXT("Local lunar gravity"),DefinedLunarGravityAt(D,Road,DefinedZones,Point),G);
        TestEqual(TEXT("Gravity during flight"),DefinedLunarGravityAt(D,Road,DefinedZones,Point+FVector(0,0,200)),G);
        TestTrue(TEXT("Launch eligible"),CanLunarLaunch(G,900,false));
        TestFalse(TEXT("No repeated launch"),CanLunarLaunch(G,900,true));
        TArray<FVector> V;TArray<int32> I;
        TestTrue(TEXT("Lunar overlay"),BuildDefinedZoneOverlay(D,Road,Zone,V,I));
        for(const auto& Vertex:V)TestTrue(TEXT("Overlay clearance"),IsInsideRoad(Road,Vertex,50));
    }
    TestEqual(TEXT("Grid ambient gravity"),DefinedLunarGravityAt(D,Road,DefinedZones,FVector(1600,0,120)),.35);
    TestFalse(TEXT("No grid auto-launch"),CanLunarLaunch(.35,900,false));
    TArray<FDefinedTrackObstacle> Obstacles;
    if(!TestTrue(TEXT("Meteor plan"),BuildDefinedTrackObstacles(D,Road,DefinedZones,Obstacles)))return false;
    TestEqual(TEXT("Four meteors"),Obstacles.Num(),4);
    for(const auto& Meteor:Obstacles)
    {
        TestTrue(TEXT("Meteor type"),Meteor.Kind==EDefinedObstacleKind::Meteor);
        TestFalse(TEXT("Blocked pickup location"),ClearsDefinedObstacles(Obstacles,Meteor.Center));
    }
    return true;
}
#endif
