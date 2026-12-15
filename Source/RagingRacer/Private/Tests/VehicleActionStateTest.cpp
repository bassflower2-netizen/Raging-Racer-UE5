#include "VehicleActionState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVehicleActionStateTest, "RagingRacer.Combat.ActionState", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FVehicleActionStateTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FVehicleActionState State;
    TestTrue(TEXT("Known chassis"), State.Initialize(TEXT("V01")));
    TestTrue(TEXT("Inactive blocks action"), State.TryActivate(EActionSlot::Forward) == nullptr);
    State.SetActive(true);
    TestTrue(TEXT("Forward ID"), FString(State.TryActivate(EActionSlot::Forward)) == TEXT("MicroRocket"));
    TestEqual(TEXT("One charge consumed"), State.GetCharges(EActionSlot::Forward), 11);
    TestTrue(TEXT("Cooldown blocks duplicate"), State.TryActivate(EActionSlot::Forward) == nullptr);
    TestTrue(TEXT("Independent rear"), State.TryActivate(EActionSlot::Rear) != nullptr);
    TestTrue(TEXT("Independent special"), State.TryActivate(EActionSlot::Special) != nullptr);
    TestTrue(TEXT("Independent defense"), State.TryActivate(EActionSlot::Defense) != nullptr);
    State.Advance(0.39);
    TestFalse(TEXT("Not ready early"), State.CanActivate(EActionSlot::Forward));
    State.Advance(0.02);
    TestTrue(TEXT("Ready after cooldown"), State.CanActivate(EActionSlot::Forward));
    TestEqual(TEXT("Refill capped"), State.Refill(EActionSlot::Forward, MAX_int32), 1);
    TestEqual(TEXT("Full refill no effect"), State.Refill(EActionSlot::Forward, 1), 0);
    for (int32 I = 0; I < 12; ++I)
    {
        TestTrue(TEXT("Consume charge"), State.TryActivate(EActionSlot::Forward) != nullptr);
        State.Advance(1.0);
    }
    TestFalse(TEXT("Empty blocks"), State.CanActivate(EActionSlot::Forward));
    TestTrue(TEXT("Invalid slot rejected"), State.TryActivate(EActionSlot::Count) == nullptr);
    State.SetActive(false);
    TestEqual(TEXT("Inactive refill rejected"), State.Refill(EActionSlot::Forward, 1), 0);
    TestFalse(TEXT("Unknown chassis"), State.Initialize(TEXT("INVALID")));
    State.SetActive(true);
    TestFalse(TEXT("Invalid chassis cannot activate"), State.CanActivate(EActionSlot::Defense));
    return true;
}
#endif
