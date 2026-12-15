#include "NeonCombatRules.h"
#include "VehicleDamageRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FNeonCombatRulesTest,"RagingRacer.Combat.Neon",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FNeonCombatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FArcadeDriveTuning Base;
    const auto Dash=ApplyUrbanDash(Base);
    TestEqual(TEXT("Dash acceleration"),Dash.Acceleration,Base.Acceleration*2);
    TestEqual(TEXT("Dash top speed"),Dash.MaxSpeed,Base.MaxSpeed*1.25);
    TestEqual(TEXT("Pulse battery aggregate"),PulseBatteryDamage*3,33.0);
    FVehicleEffectState State; State.Initialize(TEXT("V12"));
    TestTrue(TEXT("Dash starts"),State.Start(EActionSlot::Special,{}));
    TestTrue(TEXT("Ram plates start"),State.Start(EActionSlot::Defense,{}));
    TestEqual(TEXT("Side collision"),ResolveVehicleDamage(State,{20,EDamageKind::Collision,EHitDirection::Side}),10.0);
    TestEqual(TEXT("Front collision"),ResolveVehicleDamage(State,{20,EDamageKind::Collision,EHitDirection::Front}),20.0);
    TestEqual(TEXT("Side energy unchanged"),ResolveVehicleDamage(State,{20,EDamageKind::Energy,EHitDirection::Side}),20.0);
    State.Advance(1.6);
    TestFalse(TEXT("Dash expired"),State.HasEffect(EEffectKind::Acceleration));
    State.Advance(1.5);
    TestFalse(TEXT("Guard expired"),State.HasEffect(EEffectKind::SideGuard));
    return true;
}
#endif
