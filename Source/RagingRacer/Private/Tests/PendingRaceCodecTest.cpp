#include "PendingRaceCodec.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPendingRaceCodecTest, "RagingRacer.Career.PendingCodec", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FPendingRaceCodecTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress C;
    FPendingRaceRecord R;
    R.Race = FGuid::NewGuid();
    R.Profile = C.GetProfileId();
    R.World = TEXT("P01");
    R.Vehicle = TEXT("V01");
    R.Rank = 2;
    R.Credits = 35;
    TArray<uint8> Bytes;
    if (!TestTrue(TEXT("Encode"), FPendingRaceCodec::Encode(R, Bytes))) return false;
    FPendingRaceRecord Loaded;
    if (!TestTrue(TEXT("Decode"), FPendingRaceCodec::Decode(Bytes, Loaded))) return false;
    TestTrue(TEXT("Same race"), Loaded.Race == R.Race);
    TestTrue(TEXT("Apply"), Loaded.Apply(C));
    TestTrue(TEXT("Repeat idempotent"), Loaded.Apply(C));
    TestEqual(TEXT("Credits once"), C.GetCredits(), int64(35));
    TestEqual(TEXT("Points once"), C.GetPoints(TEXT("P01")), int64(9));
    FCareerProgress Other;
    TestFalse(TEXT("Wrong profile"), Loaded.Apply(Other));
    auto Bad = Bytes;
    Bad.Last() ^= 1;
    TestFalse(TEXT("CRC rejected"), FPendingRaceCodec::Decode(Bad, Loaded));
    Bad = Bytes;
    Bad.Pop();
    TestFalse(TEXT("Truncated rejected"), FPendingRaceCodec::Decode(Bad, Loaded));
    TestTrue(TEXT("Failed decode preserves record"), Loaded.Race == R.Race);
    return true;
}
#endif
