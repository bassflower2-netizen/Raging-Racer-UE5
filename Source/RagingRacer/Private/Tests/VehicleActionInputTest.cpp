#include "VehicleActionInput.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVehicleActionInputTest, "RagingRacer.Combat.Input", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FVehicleActionInputTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestTrue(TEXT("X forward"), ResolveActionKey(EKeys::Gamepad_FaceButton_Left) == EActionSlot::Forward);
    TestTrue(TEXT("B rear"), ResolveActionKey(EKeys::Gamepad_FaceButton_Right) == EActionSlot::Rear);
    TestTrue(TEXT("Y special"), ResolveActionKey(EKeys::Gamepad_FaceButton_Top) == EActionSlot::Special);
    TestTrue(TEXT("A defense"), ResolveActionKey(EKeys::Gamepad_FaceButton_Bottom) == EActionSlot::Defense);
    TestTrue(TEXT("Keyboard parity"), ResolveActionKey(EKeys::One) == EActionSlot::Forward && ResolveActionKey(EKeys::Two) == EActionSlot::Rear && ResolveActionKey(EKeys::Three) == EActionSlot::Special && ResolveActionKey(EKeys::Four) == EActionSlot::Defense);
    TestTrue(TEXT("Unknown key rejected"), ResolveActionKey(EKeys::Escape) == EActionSlot::Count);
    return true;
}
#endif
