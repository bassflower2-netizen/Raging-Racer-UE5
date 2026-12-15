#include "MireCombatRules.h"
#include "VehicleDamageRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMireCombatRulesTest,"RagingRacer.Combat.Mire",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FMireCombatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FOilSlipState Oil;
    TestEqual(TEXT("Normal grip"),Oil.GripMultiplier(),1.0);
    Oil.Apply(2.5);
    TestEqual(TEXT("Oil grip"),Oil.GripMultiplier(),0.4);
    Oil.Advance(1.0);
    Oil.Apply(2.5);
    TestEqual(TEXT("Refresh not stack"),Oil.GripMultiplier(),0.4);
    Oil.Advance(2.6);
    TestEqual(TEXT("Expired"),Oil.GripMultiplier(),1.0);
    Oil.Apply(2.5); Oil.Clear();
    TestEqual(TEXT("Reset"),Oil.GripMultiplier(),1.0);
    FVehicleEffectState State;
    State.Initialize(TEXT("V03"));
    TestTrue(TEXT("MudSurge"),State.Start(EActionSlot::Special,{}));
    TestTrue(TEXT("SplitterGuard"),State.Start(EActionSlot::Defense,{}));
    TestEqual(TEXT("Debris reduced"),ResolveVehicleDamage(State,{20,EDamageKind::Debris}),10.0);
    TestEqual(TEXT("Collision reduced"),ResolveVehicleDamage(State,{20,EDamageKind::Collision}),10.0);
    TestEqual(TEXT("Energy not reduced"),ResolveVehicleDamage(State,{20,EDamageKind::Energy}),20.0);
    State.Advance(4.1);
    TestFalse(TEXT("MudSurge expired"),State.HasEffect(EEffectKind::MudResistance));
    TestEqual(TEXT("Guard expired"),ResolveVehicleDamage(State,{20,EDamageKind::Collision}),20.0);
    return true;
}
#endif
