#include "MyceliaRules.h"
#include "GreyboxCourse.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMyceliaRulesTest,"RagingRacer.World.Mycelia",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FMyceliaRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P09"),Course)) return false;
    const auto Zones=Course.OrganicZones();
    if (Zones.Num()!=2) return false;
    TestEqual(TEXT("Organic floor"),Course.OrganicZoneAt(Zones[0].GetCenter()),1);
    TestEqual(TEXT("Spore cloud"),Course.OrganicZoneAt(Zones[1].GetCenter()),2);
    TestEqual(TEXT("Grid clear"),Course.OrganicZoneAt(FVector(1600,0,120)),0);
    FWorldDriveProfile Normal,Spore;
    ResolveWorldDrive(TEXT("P09"),TEXT("V01"),Normal);
    ResolveWorldDrive(TEXT("P09"),TEXT("V09"),Spore);
    TestTrue(TEXT("Specialist grip"),ApplyOrganicSurface(Spore,1).Grip>ApplyOrganicSurface(Normal,1).Grip);
    TestEqual(TEXT("No floor effect outside zone"),ApplyOrganicSurface(Normal,0).Grip,Normal.Grip);
    FSporeStatus A,B;
    A.Apply(1.5,1); B.Apply(1.5,.2);
    TestTrue(TEXT("Resistance"),B.GripMultiplier()>A.GripMultiplier());
    A.Apply(1.5,1);
    TestEqual(TEXT("No stacking"),A.GripMultiplier(),0.65);
    A.Advance(1.6);
    TestEqual(TEXT("Recovery"),A.GripMultiplier(),1.0);
    B.Clear();
    TestFalse(TEXT("Purge"),B.IsActive());
    return true;
}
#endif
