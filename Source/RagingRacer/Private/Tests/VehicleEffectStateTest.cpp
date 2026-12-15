#include "VehicleEffectState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVehicleEffectStateTest, "RagingRacer.Combat.EffectState", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FVehicleEffectStateTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FVehicleEffectState State;
    FEffectContext Context;
    TestTrue(TEXT("Initialize"), State.Initialize(TEXT("V02")));
    TestTrue(TEXT("Special starts"), State.Start(EActionSlot::Special, Context));
    TestTrue(TEXT("Defense starts independently"), State.Start(EActionSlot::Defense, Context));
    TestFalse(TEXT("No stacking"), State.Start(EActionSlot::Special, Context));
    TestTrue(TEXT("Grip active"), State.HasEffect(EEffectKind::GripBoost));
    TestTrue(TEXT("Guard consumed"), State.ConsumeSingleHitGuard());
    TestFalse(TEXT("Guard only once"), State.ConsumeSingleHitGuard());
    TestTrue(TEXT("Special unaffected"), State.IsActive(EActionSlot::Special));
    State.Advance(2.9);
    TestTrue(TEXT("Still active"), State.IsActive(EActionSlot::Special));
    State.Advance(0.2);
    TestFalse(TEXT("Expired"), State.IsActive(EActionSlot::Special));
    State.Initialize(TEXT("V05"));
    TestFalse(TEXT("Water context required"), State.Start(EActionSlot::Special, Context));
    Context.bInWater = true;
    TestTrue(TEXT("Water context valid"), State.Start(EActionSlot::Special, Context));
    State.Clear();
    TestFalse(TEXT("Reset clears"), State.IsActive(EActionSlot::Special));
    TestFalse(TEXT("Invalid vehicle"), State.Initialize(TEXT("INVALID")));
    TestFalse(TEXT("Invalid vehicle blocked"), State.Start(EActionSlot::Defense, Context));
    TestFalse(TEXT("Invalid slot"), State.Start(EActionSlot::Count, Context));
    return true;
}
#endif
