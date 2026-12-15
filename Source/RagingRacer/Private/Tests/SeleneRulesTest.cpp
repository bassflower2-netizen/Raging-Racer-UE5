#include "SeleneRules.h"
#include "RubiconRules.h"
#include "GreyboxCourse.h"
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
    return true;
}
#endif
