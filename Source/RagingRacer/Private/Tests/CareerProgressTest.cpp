#include "CareerProgress.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerProgressTest, "RagingRacer.Career.Progress", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerProgressTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress Career;
    TestTrue(TEXT("Starter world"), Career.IsUnlocked(TEXT("P01")));
    TestFalse(TEXT("Second locked"), Career.IsUnlocked(TEXT("P02")));
    TestFalse(TEXT("Third locked"), Career.IsUnlocked(TEXT("P03")));
    TestFalse(TEXT("Fourth locked"), Career.IsUnlocked(TEXT("P04")));
    TestFalse(TEXT("Unknown locked"), Career.IsUnlocked(TEXT("P05")));
    TestFalse(TEXT("Locked world settlement"), Career.Settle(FGuid::NewGuid(), TEXT("P02"), {20,10}));
    TestFalse(TEXT("Invalid points"), Career.Settle(FGuid::NewGuid(), TEXT("P01"), {20,7}));
    TestFalse(TEXT("Negative credits"), Career.Settle(FGuid::NewGuid(), TEXT("P01"), {-1,10}));
    const auto First = FGuid::NewGuid();
    TestTrue(TEXT("First result"), Career.Settle(First, TEXT("P01"), {20,10}));
    TestFalse(TEXT("Duplicate"), Career.Settle(First, TEXT("P01"), {20,10}));
    for (int32 I=0; I<4; ++I)
        TestTrue(TEXT("Win"), Career.Settle(FGuid::NewGuid(), TEXT("P01"), {20,10}));
    TestEqual(TEXT("Five wins"), Career.GetPoints(TEXT("P01")), int64(50));
    TestEqual(TEXT("Credits"), Career.GetCredits(), int64(100));
    TestTrue(TEXT("Second unlocked"), Career.IsUnlocked(TEXT("P02")));
    TestEqual(TEXT("No carryover"), Career.GetPoints(TEXT("P02")), int64(0));
    for (int32 I=0; I<5; ++I)
        Career.Settle(FGuid::NewGuid(), TEXT("P02"), {0,9});
    TestFalse(TEXT("45 insufficient"), Career.IsUnlocked(TEXT("P03")));
    Career.Settle(FGuid::NewGuid(), TEXT("P02"), {0,9});
    TestTrue(TEXT("54 qualifies"), Career.IsUnlocked(TEXT("P03")));
    TestTrue(TEXT("Earlier world remains"), Career.IsUnlocked(TEXT("P01")));
    TestTrue(TEXT("No points for fourth"), Career.Settle(FGuid::NewGuid(), TEXT("P03"), {15,0}));
    TestEqual(TEXT("Third world points"), Career.GetPoints(TEXT("P03")), int64(0));
    TestEqual(TEXT("Value credits retained"), Career.GetCredits(), int64(115));
    for (int32 I=0; I<5; ++I) Career.Settle(FGuid::NewGuid(),TEXT("P03"),{20,9});
    TestFalse(TEXT("P04 requires 50"),Career.IsUnlocked(TEXT("P04")));
    Career.Settle(FGuid::NewGuid(),TEXT("P03"),{0,8});
    TestTrue(TEXT("P04 qualified"),Career.IsUnlocked(TEXT("P04")));
    TestEqual(TEXT("P04 dealer offer"),Career.GetOfferPrice(TEXT("P04"),TEXT("V04")),int64(200));
    TestFalse(TEXT("P05 still unavailable"),Career.IsUnlocked(TEXT("P05")));
    return true;
}
#endif
