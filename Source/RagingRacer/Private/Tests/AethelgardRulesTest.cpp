#include "AethelgardRules.h"
#include "GreyboxCourse.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAethelgardRulesTest,"RagingRacer.Drive.Aethelgard",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FAethelgardRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P12"),Course)) return false;
    const auto Zones=Course.UrbanZones();
    if (Zones.Num()!=2) return false;
    TestEqual(TEXT("Expressway"),Course.UrbanZoneAt(Zones[0].GetCenter()),1);
    TestEqual(TEXT("Slick pavement"),Course.UrbanZoneAt(Zones[1].GetCenter()),2);
    TestEqual(TEXT("Grid clear"),Course.UrbanZoneAt(FVector(1600,0,120)),0);
    FWorldDriveProfile Standard,Neon;
    ResolveWorldDrive(TEXT("P12"),TEXT("V01"),Standard);
    ResolveWorldDrive(TEXT("P12"),TEXT("V12"),Neon);
    TestTrue(TEXT("Urban specialist"),ApplyUrbanSurface(Neon,2).Grip>ApplyUrbanSurface(Standard,2).Grip);
    TestTrue(TEXT("Expressway grip"),ApplyUrbanSurface(Standard,1).Grip>Standard.Grip);
    TestEqual(TEXT("No zone no change"),ApplyUrbanSurface(Standard,0).Brake,Standard.Brake);
    for (const auto& Barrier:Course.UrbanBarriers())
    {
        const auto Center=Barrier.GetCenter();
        TestTrue(TEXT("Centre corridor remains clear"),FMath::Abs(Center.X)>430 || FMath::Abs(Center.Y-Course.Height)>430);
        for (const auto& Gate:Course.Gates()) TestFalse(TEXT("Gate centre clear"),Barrier.IsInsideOrOn(Gate.Center));
    }
    return true;
}
#endif
