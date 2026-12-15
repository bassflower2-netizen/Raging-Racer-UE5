#include "TitanCombatRules.h"
#include "VehicleDamageRules.h"
#include "BaryonGravityRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTitanCombatRulesTest,"RagingRacer.Combat.Titan",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FTitanCombatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGravityImpairment Mine;
    Mine.Apply(TitanMineDuration);
    TestEqual(TEXT("Mine raises effective gravity"),Mine.Gravity(1,false),2.5);
    TestEqual(TEXT("Anchor ignores mine"),Mine.Gravity(1,true),1.0);
    Mine.Advance(2); Mine.Apply(3); Mine.Advance(3.1);
    TestFalse(TEXT("Refresh without stacking"),Mine.IsActive());
    Mine.Apply(3); Mine.Clear();
    TestFalse(TEXT("Life reset"),Mine.IsActive());
    FVehicleEffectState State;
    State.Initialize(TEXT("V08"));
    TestTrue(TEXT("Anchor starts"),State.Start(EActionSlot::Special,{}));
    TestTrue(TEXT("Tiles start"),State.Start(EActionSlot::Defense,{}));
    TestEqual(TEXT("Blast half"),ResolveVehicleDamage(State,{48,EDamageKind::Blast}),24.0);
    TestEqual(TEXT("Energy unchanged"),ResolveVehicleDamage(State,{48,EDamageKind::Energy}),48.0);
    State.Advance(3.1);
    TestTrue(TEXT("Anchor still active"),State.HasEffect(EEffectKind::GravityStability));
    TestEqual(TEXT("Tiles expired"),ResolveVehicleDamage(State,{48,EDamageKind::Blast}),48.0);
    State.Advance(1);
    TestFalse(TEXT("Anchor expired"),State.HasEffect(EEffectKind::GravityStability));
    return true;
}
#endif
