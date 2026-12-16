#include "CareerProgress.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerUpgradesTest, "RagingRacer.Career.Upgrades", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerUpgradesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress C;
    TestFalse(TEXT("No funds"), C.PurchaseUpgrade(TEXT("P01"), TEXT("V01"), EUpgradeCategory::Engine));
    for (int32 I=0; I<5; ++I)
        TestTrue(TEXT("Earn credits"), C.Settle(FGuid::NewGuid(), TEXT("P01"), {800,10}));
    TestFalse(TEXT("Locked world"), C.PurchaseUpgrade(TEXT("P03"), TEXT("V01"), EUpgradeCategory::Engine));
    TestFalse(TEXT("Unowned chassis"), C.PurchaseUpgrade(TEXT("P02"), TEXT("V02"), EUpgradeCategory::Engine));
    TestFalse(TEXT("Invalid category"), C.PurchaseUpgrade(TEXT("P01"), TEXT("V01"), EUpgradeCategory::Count));
    for (uint8 I=0; I<4; ++I)
    {
        const auto Category = static_cast<EUpgradeCategory>(I);
        const int32 Expected[4][5]={{40,80,120,180,250},{30,60,90,135,190},{50,100,150,225,315},{45,90,135,200,280}};
        for(int32 Level=1;Level<=5;++Level)
        {
            TestEqual(TEXT("Next level price"),C.GetUpgradePrice(TEXT("P01"),TEXT("V01"),Category),Expected[I][Level-1]);
            TestTrue(TEXT("Purchase tier"), C.PurchaseUpgrade(TEXT("P01"), TEXT("V01"), Category));
            TestEqual(TEXT("Installed level"), int32(C.GetUpgrades(TEXT("V01")).GetLevel(Category)), Level);
            TestEqual(TEXT("Multiplier"), UpgradeMultiplier(C.GetUpgrades(TEXT("V01")), Category), (100+10*Level)/100.0);
        }
        TestFalse(TEXT("Reject sixth level"), C.PurchaseUpgrade(TEXT("P01"), TEXT("V01"),Category));
        TestEqual(TEXT("Max level price"),C.GetUpgradePrice(TEXT("P01"),TEXT("V01"),Category),0);
    }
    TestEqual(TEXT("Exact total debit"), C.GetCredits(), int64(1235));
    TestTrue(TEXT("Buy second vehicle"), C.PurchaseVehicle(TEXT("P02"), TEXT("V02")));
    TestEqual(TEXT("Separate chassis"), UpgradeMultiplier(C.GetUpgrades(TEXT("V02")), EUpgradeCategory::Engine), 1.0);
    TestTrue(TEXT("Second vehicle traction"), C.PurchaseUpgrade(TEXT("P02"), TEXT("V02"), EUpgradeCategory::Traction));
    TestEqual(TEXT("Credits"), C.GetCredits(), int64(1105));
    TestEqual(TEXT("Points untouched"), C.GetPoints(TEXT("P01")), int64(50));
    return true;
}
#endif
