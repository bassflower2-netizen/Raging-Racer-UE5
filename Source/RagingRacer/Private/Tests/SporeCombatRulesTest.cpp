#include "SporeCombatRules.h"
#include "MyceliaRules.h"
#include "HydroCombatRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSporeCombatRulesTest,"RagingRacer.Combat.Spore",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSporeCombatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FVehicleEffectState State;
    State.Initialize(TEXT("V09"));
    TestTrue(TEXT("Cloak activation"),State.Start(EActionSlot::Special,{}));
    TestTrue(TEXT("Cloaked"),IsCloaked(State));
    TestFalse(TEXT("Guidance denied"),CanMaintainGuidance(State));
    TestEqual(TEXT("Direct hit not immune"),ResolveVehicleDamage(State,{20,EDamageKind::Energy}),20.0);
    TestTrue(TEXT("Vine guard activation"),State.Start(EActionSlot::Defense,{}));
    TestEqual(TEXT("Root protected"),ResolveVehicleDamage(State,{20,TrackImpactKind(true)}),10.0);
    TestEqual(TEXT("Wall unchanged"),ResolveVehicleDamage(State,{20,TrackImpactKind(false)}),20.0);
    State.Advance(3.1);
    TestFalse(TEXT("Cloak expires"),IsCloaked(State));
    TestTrue(TEXT("Guidance restored"),CanMaintainGuidance(State));
    FSporeStatus Trap;
    Trap.Apply(SporeTrapDuration,1);
    TestEqual(TEXT("Grip penalty"),Trap.GripMultiplier(),0.65);
    Trap.Advance(2.6);
    TestFalse(TEXT("Trap expires"),Trap.IsActive());
    return true;
}
#endif
