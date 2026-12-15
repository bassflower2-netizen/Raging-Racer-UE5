#include "CareerProgress.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerGarageTest, "RagingRacer.Career.Garage", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerGarageTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress C;
    TestTrue(TEXT("Starter owned"), C.OwnsVehicle(TEXT("V01")));
    TestFalse(TEXT("Other car not owned"), C.OwnsVehicle(TEXT("V02")));
    TestFalse(TEXT("Locked world"), C.CanEnterRace(TEXT("P02"), TEXT("V01")));
    TestFalse(TEXT("Locked dealer"), C.PurchaseVehicle(TEXT("P02"), TEXT("V02")));
    for (int32 I=0; I<5; ++I)
        TestTrue(TEXT("Qualifying race"), C.Settle(FGuid::NewGuid(), TEXT("P01"), {10,10}));
    TestEqual(TEXT("Dealer price"), C.GetOfferPrice(TEXT("P02"), TEXT("V02")), int64(100));
    TestFalse(TEXT("Insufficient funds"), C.PurchaseVehicle(TEXT("P02"), TEXT("V02")));
    TestEqual(TEXT("No debit"), C.GetCredits(), int64(50));
    TestTrue(TEXT("Starter still eligible"), C.CanEnterRace(TEXT("P02"), TEXT("V01")));
    TestFalse(TEXT("Unowned car blocked"), C.CanEnterRace(TEXT("P02"), TEXT("V02")));
    C.Settle(FGuid::NewGuid(), TEXT("P01"), {50,0});
    TestFalse(TEXT("Wrong dealer"), C.PurchaseVehicle(TEXT("P01"), TEXT("V02")));
    TestTrue(TEXT("Buy car"), C.PurchaseVehicle(TEXT("P02"), TEXT("V02")));
    TestTrue(TEXT("Purchased car eligible"), C.CanEnterRace(TEXT("P02"), TEXT("V02")));
    TestEqual(TEXT("Exact debit"), C.GetCredits(), int64(0));
    TestFalse(TEXT("Duplicate purchase"), C.PurchaseVehicle(TEXT("P02"), TEXT("V02")));
    TestEqual(TEXT("Points not spent"), C.GetPoints(TEXT("P01")), int64(50));
    for (int32 I=0; I<5; ++I)
        C.Settle(FGuid::NewGuid(), TEXT("P02"), {30,10});
    TestTrue(TEXT("Third dealer"), C.PurchaseVehicle(TEXT("P03"), TEXT("V03")));
    TestTrue(TEXT("Third car eligible"), C.CanEnterRace(TEXT("P03"), TEXT("V03")));
    TestFalse(TEXT("Unknown vehicle"), C.CanEnterRace(TEXT("P03"), TEXT("V99")));
    return true;
}
#endif
