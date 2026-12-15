#include "CareerProgress.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerProgressTest, "RagingRacer.Career.Progress", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerProgressTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress Career;
    TestFalse(TEXT("New career incomplete"),Career.IsCareerComplete());
    TestEqual(TEXT("No qualified worlds"),Career.GetQualifiedWorldCount(),0);
    TestTrue(TEXT("Starter world"), Career.IsUnlocked(TEXT("P01")));
    TestFalse(TEXT("Second locked"), Career.IsUnlocked(TEXT("P02")));
    TestFalse(TEXT("Third locked"), Career.IsUnlocked(TEXT("P03")));
    TestFalse(TEXT("Fourth locked"), Career.IsUnlocked(TEXT("P04")));
    TestFalse(TEXT("Unknown locked"), Career.IsUnlocked(TEXT("P13")));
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
    TestFalse(TEXT("P05 still locked"),Career.IsUnlocked(TEXT("P05")));
    for (int32 Slot=4; Slot<=12; ++Slot)
    {
        const FString World=FString::Printf(TEXT("P%02d"),Slot);
        TestTrue(TEXT("Sequential qualification"),Career.IsUnlocked(World));
        TestFalse(TEXT("Not complete before world settlement"),Career.IsCareerComplete());
        for (int32 I=0; I<5; ++I) TestTrue(TEXT("Settle"),Career.Settle(FGuid::NewGuid(),World,{0,10}));
        TestEqual(TEXT("Qualified worlds"),Career.GetQualifiedWorldCount(),Slot);
        TestEqual(TEXT("Separate points"),Career.GetPoints(World),int64(50));
    }
    TestTrue(TEXT("Career completed"),Career.IsCareerComplete());
    TestTrue(TEXT("Champion may replay"),Career.CanEnterRace(TEXT("P01"),TEXT("V01")));
    TestFalse(TEXT("Reject noncanonical world"),Career.IsUnlocked(TEXT("P1")));
    TestFalse(TEXT("Reject out of range"),Career.IsUnlocked(TEXT("P13")));
    TestEqual(TEXT("Hydro offer"),Career.GetOfferPrice(TEXT("P05"),TEXT("V05")),int64(250));
    TestEqual(TEXT("Gale offer"),Career.GetOfferPrice(TEXT("P06"),TEXT("V06")),int64(300));
    TestEqual(TEXT("Acid offer"),Career.GetOfferPrice(TEXT("P07"),TEXT("V07")),int64(350));
    TestEqual(TEXT("Titan offer"),Career.GetOfferPrice(TEXT("P08"),TEXT("V08")),int64(400));
    TestEqual(TEXT("Spore offer"),Career.GetOfferPrice(TEXT("P09"),TEXT("V09")),int64(450));
    TestEqual(TEXT("Canyon offer"),Career.GetOfferPrice(TEXT("P10"),TEXT("V10")),int64(500));
    TestEqual(TEXT("Lunar offer"),Career.GetOfferPrice(TEXT("P11"),TEXT("V11")),int64(550));
    TestEqual(TEXT("Neon offer"),Career.GetOfferPrice(TEXT("P12"),TEXT("V12")),int64(600));
    TestEqual(TEXT("Unknown dealer rejected"),Career.GetOfferPrice(TEXT("P13"),TEXT("V13")),int64(0));
    return true;
}
#endif
