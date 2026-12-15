#include "BaryonGravityRules.h"
#include "GreyboxCourse.h"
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
    return true;
}
#endif
