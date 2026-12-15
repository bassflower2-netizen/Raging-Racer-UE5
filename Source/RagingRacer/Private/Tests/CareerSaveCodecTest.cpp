#include "CareerSaveCodec.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerSaveCodecTest, "RagingRacer.Career.SaveCodec", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerSaveCodecTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress Original;
    const auto Race = FGuid::NewGuid();
    Original.Settle(Race, TEXT("P01"), {100,10});
    Original.PurchaseUpgrade(TEXT("P01"), TEXT("V01"), EUpgradeCategory::Engine);
    TArray<uint8> Bytes;
    if (!TestTrue(TEXT("Encode"), FCareerSaveCodec::Encode(Original, Bytes))) return false;
    FCareerProgress Loaded;
    TestTrue(TEXT("Decode"), FCareerSaveCodec::Decode(Bytes, Loaded));
    TestTrue(TEXT("Profile"), Loaded.GetProfileId() == Original.GetProfileId());
    TestEqual(TEXT("Credits"), Loaded.GetCredits(), int64(60));
    TestEqual(TEXT("Upgrade"), int32(Loaded.GetUpgrades(TEXT("V01")).GetLevel(EUpgradeCategory::Engine)), 1);
    TestFalse(TEXT("Settled ID retained"), Loaded.Settle(Race, TEXT("P01"), {100,10}));
    auto Bad = Bytes;
    Bad[0] ^= 1;
    TestFalse(TEXT("Corrupt header"), FCareerSaveCodec::Decode(Bad, Loaded));
    Bad = Bytes;
    Bad.Last() ^= 1;
    TestFalse(TEXT("Corrupt CRC"), FCareerSaveCodec::Decode(Bad, Loaded));
    Bad = Bytes;
    Bad.Pop();
    TestFalse(TEXT("Truncated"), FCareerSaveCodec::Decode(Bad, Loaded));
    Bad = Bytes;
    Bad.Add(0);
    TestFalse(TEXT("Trailing data"), FCareerSaveCodec::Decode(Bad, Loaded));
    TestEqual(TEXT("Failed decode preserves state"), Loaded.GetCredits(), int64(60));
    return true;
}
#endif
