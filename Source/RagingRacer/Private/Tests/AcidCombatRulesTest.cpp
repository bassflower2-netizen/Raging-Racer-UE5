#include "AcidCombatRules.h"
#include "VehicleDamageRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAcidCombatRulesTest,"RagingRacer.Combat.Acid",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FAcidCombatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FAcidStatus Acid;
    TestTrue(TEXT("Apply"),Acid.Apply(3,6));
    TestEqual(TEXT("Slow"),Acid.SpeedMultiplier(),0.8);
    double Total=0;
    for (int32 I=0; I<310; ++I) Total+=Acid.Advance(0.01);
    TestTrue(TEXT("Bounded total"),FMath::IsNearlyEqual(Total,18.0,0.0001));
    TestFalse(TEXT("Expired"),Acid.IsActive());
    Acid.Apply(3,6); Acid.Apply(3,8);
    TestTrue(TEXT("Latest replaces"),FMath::IsNearlyEqual(Acid.Advance(0.01),0.08));
    Acid.Clear();
    TestEqual(TEXT("Purge restores speed"),Acid.SpeedMultiplier(),1.0);
    FVehicleEffectState State;
    State.Initialize(TEXT("V07"));
    TestFalse(TEXT("No impairment no purge"),State.Start(EActionSlot::Special,{}));
    FEffectContext Context; Context.bHasMovementImpairment=true;
    TestTrue(TEXT("Purge allowed"),State.Start(EActionSlot::Special,Context));
    TestTrue(TEXT("Armor"),State.Start(EActionSlot::Defense,{}));
    TestEqual(TEXT("Corrosion half"),ResolveVehicleDamage(State,{20,EDamageKind::Corrosion}),10.0);
    return true;
}
#endif
