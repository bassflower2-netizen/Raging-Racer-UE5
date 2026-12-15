#include "VehicleLoadouts.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVehicleLoadoutsTest, "RagingRacer.Combat.Loadouts", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FVehicleLoadoutsTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestEqual(TEXT("Vehicle count"), int32(UE_ARRAY_COUNT(VehicleLoadouts)), 12);
    TSet<FString> AllActions;
    for (int32 I = 1; I <= 12; ++I)
    {
        const auto* Loadout = FindLoadout(FString::Printf(TEXT("V%02d"), I));
        if (!TestNotNull(TEXT("Vehicle exists"), Loadout)) continue;
        for (uint8 S = 0; S < 4; ++S)
        {
            const TCHAR* Id = ActionId(*Loadout, static_cast<EActionSlot>(S));
            if (!TestNotNull(TEXT("Action exists"), Id)) continue;
            const FString Key(Id);
            TestFalse(TEXT("Non-empty action"), Key.IsEmpty());
            TestFalse(TEXT("Unique action"), AllActions.Contains(Key));
            AllActions.Add(Key);
        }
        TestTrue(TEXT("Invalid slot rejected"), ActionId(*Loadout, EActionSlot::Count) == nullptr);
    }
    TestEqual(TEXT("48 actions"), AllActions.Num(), 48);
    TestTrue(TEXT("Unknown vehicle rejected"), FindLoadout(TEXT("V99")) == nullptr);
    return true;
}
#endif
