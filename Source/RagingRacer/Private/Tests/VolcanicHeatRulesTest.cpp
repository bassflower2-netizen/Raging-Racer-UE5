#include "VolcanicHeatRules.h"
#include "VehicleDamageRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVolcanicHeatRulesTest,"RagingRacer.World.VolcanicHeat",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FVolcanicHeatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    FGreyboxCourse::Resolve(TEXT("P04"),Course);
    const auto Zones=Course.HeatZones();
    if (!TestEqual(TEXT("Two zones"),Zones.Num(),2)) return false;
    const FVector P=Zones[0].GetCenter();
    const double Damage=HeatDamage(Course,P,1,0.01);
    TestTrue(TEXT("Heat in zone"),Damage>0);
    TestEqual(TEXT("No grid heat"),HeatDamage(Course,FVector(1600,0,120),1,0.01),0.0);
    TestEqual(TEXT("No heat elsewhere"),HeatDamage({},P,1,0.01),0.0);
    TestEqual(TEXT("Invalid delta"),HeatDamage(Course,P,1,1),0.0);
    TestEqual(TEXT("Magma passive protection"),HeatDamage(Course,P,0.25,0.01),Damage*0.25);
    TestEqual(TEXT("Defined heat matches legacy"),HeatDamageInZone(true,1,0.01),Damage);
    TestEqual(TEXT("Outside defined heat"),HeatDamageInZone(false,1,0.01),0.0);
    TestEqual(TEXT("Defined heat invalid delta"),HeatDamageInZone(true,1,1),0.0);
    TestEqual(TEXT("Defined heat passive protection"),HeatDamageInZone(true,0.25,0.01),Damage*0.25);
    FVehicleEffectState Guard;
    Guard.Initialize(TEXT("V04"));
    Guard.Start(EActionSlot::Defense,{});
    TestEqual(TEXT("CeramicBarrier halves remaining heat"),ResolveVehicleDamage(Guard,{Damage,EDamageKind::Heat}),Damage*0.5);
    return true;
}
#endif
