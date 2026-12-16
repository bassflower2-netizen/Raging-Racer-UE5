#include "PendingRaceCodec.h"
#include "Misc/Crc.h"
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
    // Historical v1 journal has identical width; schema byte differs.
    auto Legacy=Bytes;
    Legacy[4]=1;
    const uint32 CRC=FCrc::MemCrc32(Legacy.GetData(),Legacy.Num()-4);
    for (int32 I=0; I<4; ++I) Legacy[Legacy.Num()-4+I]=uint8(CRC>>(8*I));
    TestTrue(TEXT("Legacy journal decode"),FPendingRaceCodec::Decode(Legacy,Loaded));
    TestTrue(TEXT("Legacy replay idempotent"),Loaded.Apply(C));
    for (const TCHAR* World:{TEXT("P01"),TEXT("P02"),TEXT("P03")})
        for (int32 I=0; I<5; ++I) C.Settle(FGuid::NewGuid(),World,{20,10});
    TestTrue(TEXT("V04 purchased"),C.PurchaseVehicle(TEXT("P04"),TEXT("V04")));
    R.Race=FGuid::NewGuid(); R.World=TEXT("P04"); R.Vehicle=TEXT("V04");
    TestTrue(TEXT("New journal encode"),FPendingRaceCodec::Encode(R,Bytes));
    TestTrue(TEXT("New journal decode"),FPendingRaceCodec::Decode(Bytes,Loaded));
    TestTrue(TEXT("New journal apply"),Loaded.Apply(C));
    TestTrue(TEXT("New journal replay"),Loaded.Apply(C));
    TestEqual(TEXT("P04 points once"),C.GetPoints(TEXT("P04")),int64(9));
    auto Legacy2=Bytes;
    Legacy2[4]=2;
    const uint32 CRC2=FCrc::MemCrc32(Legacy2.GetData(),Legacy2.Num()-4);
    for (int32 I=0; I<4; ++I) Legacy2[Legacy2.Num()-4+I]=uint8(CRC2>>(8*I));
    TestTrue(TEXT("Legacy v2 journal"),FPendingRaceCodec::Decode(Legacy2,Loaded));
    TestTrue(TEXT("Legacy v2 replay"),Loaded.Apply(C));
    R.Race=FGuid::NewGuid(); R.World=TEXT("P12"); R.Vehicle=TEXT("V01");
    TestTrue(TEXT("V3 journal encode"),FPendingRaceCodec::Encode(R,Bytes));
    TestTrue(TEXT("V3 journal decode"),FPendingRaceCodec::Decode(Bytes,Loaded));
    TestFalse(TEXT("Locked P12 rejected"),Loaded.Apply(C));
    R.World=TEXT("P13");
    TestFalse(TEXT("Noncanonical world rejected"),FPendingRaceCodec::Encode(R,Bytes));

    R.Race=FGuid::NewGuid();R.World=TEXT("P01");R.Vehicle=TEXT("V01");
    R.Timing={2,61500,20000};
    TestTrue(TEXT("Timed v4 encode"),FPendingRaceCodec::Encode(R,Bytes));
    TestEqual(TEXT("Timed v4 size"),Bytes.Num(),68);
    TestTrue(TEXT("Timed v4 decode"),FPendingRaceCodec::Decode(Bytes,Loaded));
    TestEqual(TEXT("Old split unknown"),Loaded.Timing.Split.GateCount,0);
    TestTrue(TEXT("Capture v5 split"),MakeSavedLapSplits(42,{7.,13.,20.},20000,R.Timing.Split));
    TestTrue(TEXT("Split v5 encode"),FPendingRaceCodec::Encode(R,Bytes));
    TestEqual(TEXT("Split v5 size"),Bytes.Num(),332);
    TestTrue(TEXT("Split v5 decode"),FPendingRaceCodec::Decode(Bytes,Loaded));
    TestTrue(TEXT("Exact split roundtrip"),Loaded.Timing.Split.Equals(R.Timing.Split));
    TestTrue(TEXT("Apply split"),Loaded.Apply(C));
    TestTrue(TEXT("Replay split"),Loaded.Apply(C));
    TestEqual(TEXT("Single timed finish"),C.GetTrackRecords(TEXT("P01")).Finishes,1);
    TestTrue(TEXT("Retain split"),C.GetTrackRecords(TEXT("P01")).Split.Equals(R.Timing.Split));
    // Valid CRC must not make an invalid split acceptable.
    auto Corrupt=Bytes;
    Corrupt[68]=65; // GateCount low byte after the 64-byte timed body + revision.
    const uint32 CRC5=FCrc::MemCrc32(Corrupt.GetData(),Corrupt.Num()-4);
    for(int32 I=0;I<4;++I)Corrupt[Corrupt.Num()-4+I]=uint8(CRC5>>(8*I));
    TestFalse(TEXT("Out-of-range gate count"),FPendingRaceCodec::Decode(Corrupt,Loaded));
    TestTrue(TEXT("Bad decode preserves prior split"),Loaded.Timing.Split.Equals(R.Timing.Split));
    R.Timing.Split.CumulativeMs[2]=19999;
    TestFalse(TEXT("Mismatched lap reference"),FPendingRaceCodec::Encode(R,Bytes));
    R.Race=FGuid::NewGuid();
    R.Timing={};
    R.bHasRewardSummary=true;
    R.RewardSummary={1,20,1,15,35};
    TestTrue(TEXT("Encode v6 untimed summary"),FPendingRaceCodec::Encode(R,Bytes));
    TestEqual(TEXT("V6 fixed size"),Bytes.Num(),360);
    TestTrue(TEXT("Decode v6"),FPendingRaceCodec::Decode(Bytes,Loaded));
    TestTrue(TEXT("Captured summary"),Loaded.bHasRewardSummary&&Loaded.RewardSummary.Total==35&&Loaded.Timing.Rank==0);
    TestTrue(TEXT("Apply summary"),Loaded.Apply(C));
    TestTrue(TEXT("Replay summary"),Loaded.Apply(C));
    const auto Combat=C.GetCombatRecords(TEXT("P01"));
    TestTrue(TEXT("Recorded exactly once"),Combat.CapturedRaces==1&&Combat.Destructions==1&&Combat.Pickups==1);
    R.RewardSummary.Total=36;
    TestFalse(TEXT("Reject mismatch"),FPendingRaceCodec::Encode(R,Bytes));
    R.RewardSummary.Total=35;
    R.Race=FGuid::NewGuid();
    R.Timing={2,61500,20000};
    TestTrue(TEXT("Capture v6 split"),MakeSavedLapSplits(42,{7.,13.,20.},20000,R.Timing.Split));
    TestTrue(TEXT("Encode v6 timed"),FPendingRaceCodec::Encode(R,Bytes));
    TestEqual(TEXT("V6 timed fixed size"),Bytes.Num(),360);
    TestTrue(TEXT("Decode v6 timed"),FPendingRaceCodec::Decode(Bytes,Loaded));
    TestTrue(TEXT("Both optional payloads retained"),Loaded.Timing.Split.Equals(R.Timing.Split)&&Loaded.RewardSummary.Total==35);
    auto BadSummary=Bytes;
    // Destruction count starts after the 328-byte split body.
    BadSummary[328]=21; // More destructions than credited units.
    const uint32 CRC6=FCrc::MemCrc32(BadSummary.GetData(),BadSummary.Num()-4);
    for(int32 I=0;I<4;++I)BadSummary[BadSummary.Num()-4+I]=uint8(CRC6>>(8*I));
    TestFalse(TEXT("Invalid summary with valid CRC"),FPendingRaceCodec::Decode(BadSummary,Loaded));
    TestTrue(TEXT("Failed decode preserves record"),Loaded.Timing.Split.Equals(R.Timing.Split));
    return true;
}
#endif
