#include "BaryonGravityRules.h"
#include "GreyboxCourse.h"
#include "DefinedWorldCatalog.h"
#include "DefinedEnvironmentZones.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBaryonGravityRulesTest,"RagingRacer.Drive.BaryonGravity",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FBaryonGravityRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P08"),Course)) return false;
    const auto Zones=Course.GravityZones();
    if (Zones.Num()!=2) return false;
    TestEqual(TEXT("Heavy gravity"),Course.GravityAt(Zones[0].GetCenter()),2.5);
    TestEqual(TEXT("Light gravity"),Course.GravityAt(Zones[1].GetCenter()),0.35);
    TestEqual(TEXT("Grid neutral"),Course.GravityAt(FVector(1600,0,120)),1.0);
    FWorldDriveProfile Base,Titan;
    ResolveWorldDrive(TEXT("P08"),TEXT("V08"),Titan);
    const auto Heavy=ApplyGravitySurface(Base,2.5);
    const auto Light=ApplyGravitySurface(Base,0.35);
    TestTrue(TEXT("Heavy slower acceleration"),Heavy.Acceleration<Base.Acceleration);
    TestTrue(TEXT("Light reduced traction"),Light.Grip<Base.Grip);
    TestTrue(TEXT("Titan less affected"),ApplyGravitySurface(Titan,2.5).Acceleration/Titan.Acceleration>Heavy.Acceleration/Base.Acceleration);
    TestEqual(TEXT("Anchor neutralizes"),ApplyGravitySurface(Titan,2.5,true).Grip,Titan.Grip);
    TestEqual(TEXT("Neutral preserves"),ApplyGravitySurface(Base,1).MaxSpeed,Base.MaxSpeed);
    TestEqual(TEXT("Invalid gravity ignored"),ApplyGravitySurface(Base,-1).Grip,Base.Grip);
    const auto D=MakeBaryonPrototype();
    const auto DefinedZones=DefinedWorldZones(TEXT("P08"));
    FTrackRoadPlan Road;
    if(!TestTrue(TEXT("Baryon road"),BuildTrackRoadPlan(D,Road)))return false;
    TestTrue(TEXT("Valid gravity zones"),ValidateDefinedZones(D,DefinedZones));
    TestEqual(TEXT("Four gravity zones"),DefinedZones.Num(),4);
    for(const auto& Zone:DefinedZones)
    {
        FVector Point,Forward;double Width;
        if(!D.Sample((Zone.Start+Zone.End)*.5,Point,Forward,Width))return false;
        const double G=Zone.Kind==EDefinedZoneKind::HighGravity?2.5:.35;
        TestEqual(TEXT("Defined gravity matches zone"),DefinedGravityAt(D,Road,DefinedZones,Point),G);
        TestEqual(TEXT("Anchor neutralizes defined gravity"),ApplyGravitySurface(Titan,G,true).Grip,Titan.Grip);
        TestEqual(TEXT("Above gravity zone"),DefinedGravityAt(D,Road,DefinedZones,FVector(Point.X,Point.Y,500)),1.0);
        TArray<FVector> V;TArray<int32> I;
        TestTrue(TEXT("Gravity overlay"),BuildDefinedZoneOverlay(D,Road,Zone,V,I));
        for(const auto& Vertex:V)TestTrue(TEXT("Overlay clearance"),IsInsideRoad(Road,Vertex,50));
    }
    TestEqual(TEXT("Neutral grid"),DefinedGravityAt(D,Road,DefinedZones,FVector(1600,0,120)),1.0);
    TestEqual(TEXT("Offroad neutral"),DefinedGravityAt(D,Road,DefinedZones,FVector(500000,500000,120)),1.0);
    return true;
}
#endif
