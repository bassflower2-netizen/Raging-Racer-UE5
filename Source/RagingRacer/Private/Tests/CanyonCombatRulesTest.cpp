#include "CanyonCombatRules.h"
#include "RubiconRules.h"
#include "VehicleDamageRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCanyonCombatRulesTest,"RagingRacer.Combat.Canyon",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCanyonCombatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FVehicleEffectState State;
    State.Initialize(TEXT("V10"));
    FEffectContext Air; Air.bGrounded=false;
    TestFalse(TEXT("No airborne jump"),State.Start(EActionSlot::Special,Air));
    TestTrue(TEXT("Grounded jump"),State.Start(EActionSlot::Special,{}));
    TestTrue(TEXT("Brace"),State.Start(EActionSlot::Defense,{}));
    TestEqual(TEXT("Landing half"),ResolveVehicleDamage(State,{20,EDamageKind::Landing}),10.0);
    TestEqual(TEXT("Side collision half"),ResolveVehicleDamage(State,{20,EDamageKind::Collision,EHitDirection::Side}),10.0);
    TestEqual(TEXT("Front collision unchanged"),ResolveVehicleDamage(State,{20,EDamageKind::Collision,EHitDirection::Front}),20.0);
    FArcadeJump Jump; Jump.Start();
    double Speed=0; Jump.Advance(.05,Speed);
    Jump.Reconcile(0,true);
    TestFalse(TEXT("Blocked takeoff resets"),Jump.IsAirborne());
    Jump.Start(); Jump.Advance(.05,Speed); Jump.Reconcile(20,true);
    TestTrue(TEXT("Blocked midair stays airborne"),Jump.IsAirborne());
    return true;
}
#endif
