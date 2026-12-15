#include "FreezeState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFreezeStateTest,"RagingRacer.Combat.FreezeState",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FFreezeStateTest::RunTest(const FString& Parameters)
{
    RagingRacer::FFreezeState State;
    TestTrue(TEXT("Normal"),State.GetSpeedMultiplier()==1.0);
    State.Apply(2);
    TestTrue(TEXT("Slowed"),State.GetSpeedMultiplier()==0.55);
    State.Advance(1);
    State.Apply(0.5);
    State.Advance(0.5);
    TestTrue(TEXT("Shorter effect does not shorten existing"),State.IsActive());
    State.Advance(0.5);
    TestFalse(TEXT("Expires"),State.IsActive());
    State.Apply(2);
    State.Clear();
    TestFalse(TEXT("Clears on lifecycle reset"),State.IsActive());
    return true;
}
#endif
