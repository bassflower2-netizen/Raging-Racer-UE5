#include "VehicleEffectCatalog.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVehicleEffectCatalogTest, "RagingRacer.Combat.EffectCatalog", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FVehicleEffectCatalogTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    for (int32 I = 1; I <= 12; ++I)
    {
        for (uint8 S = 0; S < 4; ++S)
        {
            const auto* Profile = FindEffect(FString::Printf(TEXT("V%02d"), I), static_cast<EActionSlot>(S));
            if (TestNotNull(TEXT("Effect profile exists"), Profile))
                TestTrue(TEXT("Nonnegative duration"), Profile->DurationSeconds >= 0.0);
        }
    }
    TestTrue(TEXT("Invalid vehicle"), FindEffect(TEXT("V99"), EActionSlot::Forward) == nullptr);
    TestTrue(TEXT("Invalid slot"), FindEffect(TEXT("V01"), EActionSlot::Count) == nullptr);
    FEffectContext Context;
    const auto* Jump = FindEffect(TEXT("V10"), EActionSlot::Special);
    const auto* Return = FindEffect(TEXT("V11"), EActionSlot::Special);
    const auto* Hydro = FindEffect(TEXT("V05"), EActionSlot::Special);
    const auto* Purge = FindEffect(TEXT("V07"), EActionSlot::Special);
    if (!Jump || !Return || !Hydro || !Purge) return false;
    TestTrue(TEXT("Ground jump"), CanTriggerEffect(*Jump, Context));
    TestFalse(TEXT("Grounded return blocked"), CanTriggerEffect(*Return, Context));
    Context.bGrounded = false;
    TestFalse(TEXT("Air jump blocked"), CanTriggerEffect(*Jump, Context));
    TestTrue(TEXT("Airborne return"), CanTriggerEffect(*Return, Context));
    TestFalse(TEXT("Dry propulsion blocked"), CanTriggerEffect(*Hydro, Context));
    Context.bInWater = true;
    TestTrue(TEXT("Water propulsion"), CanTriggerEffect(*Hydro, Context));
    TestFalse(TEXT("No impairment to purge"), CanTriggerEffect(*Purge, Context));
    Context.bHasMovementImpairment = true;
    TestTrue(TEXT("Purge impairment"), CanTriggerEffect(*Purge, Context));
    return true;
}
#endif
