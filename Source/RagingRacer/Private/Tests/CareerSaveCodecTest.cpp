#include "CareerSaveCodec.h"
#include "Serialization/MemoryWriter.h"
#include "Misc/Crc.h"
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
    // Independently encode the historical v1 format, including its original fixed slots.
    TArray<uint8> Legacy;
    {
        FMemoryWriter Writer(Legacy,true);
        uint32 Magic=0x52524331; int32 Schema=1;
        auto S=Original.ExportSnapshot();
        Writer << Magic << Schema << S.ProfileId << S.Credits;
        for (int32 I=0; I<3; ++I) Writer << S.Points[I];
        int32 Count=S.SettledRaces.Num(); Writer << Count;
        for (auto Id:S.SettledRaces) Writer << Id;
        for (int32 I=1; I<=3; ++I)
        {
            const FString Id=FString::Printf(TEXT("V%02d"),I);
            uint8 Owned=S.OwnedVehicles.Contains(Id)?1:0;
            auto U=Original.GetUpgrades(Id);
            Writer << Owned;
            for (auto& Level:U.Levels) Writer << Level;
        }
        uint32 CRC=FCrc::MemCrc32(Legacy.GetData(),Legacy.Num()); Writer << CRC;
    }
    FCareerProgress Migrated;
    if (!TestTrue(TEXT("Legacy decode"),FCareerSaveCodec::Decode(Legacy,Migrated))) return false;
    TestTrue(TEXT("Legacy identity"),Migrated.GetProfileId()==Original.GetProfileId());
    TestEqual(TEXT("Legacy credits"),Migrated.GetCredits(),int64(60));
    TestEqual(TEXT("Legacy upgrade"),int32(Migrated.GetUpgrades(TEXT("V01")).GetLevel(EUpgradeCategory::Engine)),1);
    TestTrue(TEXT("Legacy settled ID"),Migrated.HasSettledRace(Race));
    TestEqual(TEXT("New world starts zero"),Migrated.GetPoints(TEXT("P04")),int64(0));
    for (const TCHAR* World:{TEXT("P01"),TEXT("P02"),TEXT("P03")})
        for (int32 I=0; I<5; ++I) Migrated.Settle(FGuid::NewGuid(),World,{20,10});
    TestTrue(TEXT("Vulcanis qualified"),Migrated.IsUnlocked(TEXT("P04")));
    TestTrue(TEXT("Purchase V04"),Migrated.PurchaseVehicle(TEXT("P04"),TEXT("V04")));
    TestTrue(TEXT("V04 upgrade"),Migrated.PurchaseUpgrade(TEXT("P04"),TEXT("V04"),EUpgradeCategory::Engine));
    TestTrue(TEXT("P04 result"),Migrated.Settle(FGuid::NewGuid(),TEXT("P04"),{0,8}));
    TestTrue(TEXT("Encode current"),FCareerSaveCodec::Encode(Migrated,Bytes));
    TestTrue(TEXT("Decode current"),FCareerSaveCodec::Decode(Bytes,Loaded));
    TestEqual(TEXT("P04 points retained"),Loaded.GetPoints(TEXT("P04")),int64(8));
    TestTrue(TEXT("V04 retained"),Loaded.OwnsVehicle(TEXT("V04")));
    TestEqual(TEXT("V04 upgrade retained"),int32(Loaded.GetUpgrades(TEXT("V04")).GetLevel(EUpgradeCategory::Engine)),1);
    // Independent historical four-slot v2 byte fixture.
    TArray<uint8> Legacy2;
    {
        FMemoryWriter Writer(Legacy2,true);
        uint32 Magic=0x52524331; int32 Schema=2;
        auto S=Migrated.ExportSnapshot();
        Writer << Magic << Schema << S.ProfileId << S.Credits;
        for (int32 I=0; I<4; ++I) Writer << S.Points[I];
        int32 Count=S.SettledRaces.Num(); Writer << Count;
        for (auto Id:S.SettledRaces) Writer << Id;
        for (int32 I=1; I<=4; ++I)
        {
            const FString Id=FString::Printf(TEXT("V%02d"),I);
            uint8 Owned=S.OwnedVehicles.Contains(Id)?1:0;
            auto U=Migrated.GetUpgrades(Id);
            Writer << Owned;
            for (auto& Level:U.Levels) Writer << Level;
        }
        uint32 CRC=FCrc::MemCrc32(Legacy2.GetData(),Legacy2.Num()); Writer << CRC;
    }
    TestTrue(TEXT("Decode v2 legacy"),FCareerSaveCodec::Decode(Legacy2,Loaded));
    TestEqual(TEXT("V2 P04 retained"),Loaded.GetPoints(TEXT("P04")),int64(8));
    TestTrue(TEXT("V2 ownership retained"),Loaded.OwnsVehicle(TEXT("V04")));
    for (int32 Slot=4; Slot<=12; ++Slot)
        for (int32 I=0; I<5; ++I) Loaded.Settle(FGuid::NewGuid(),FString::Printf(TEXT("P%02d"),Slot),{0,10});
    TestTrue(TEXT("V4 encode twelve"),FCareerSaveCodec::Encode(Loaded,Bytes));
    TestTrue(TEXT("V4 decode twelve"),FCareerSaveCodec::Decode(Bytes,Migrated));
    TestEqual(TEXT("P12 retained"),Migrated.GetPoints(TEXT("P12")),int64(50));
    TestTrue(TEXT("Champion survives reload"),Migrated.IsCareerComplete());
    TestEqual(TEXT("All worlds qualified after reload"),Migrated.GetQualifiedWorldCount(),12);
    TestTrue(TEXT("Select Kira"),Migrated.SelectDriver(TEXT("D12")));
    TestTrue(TEXT("Encode driver"),FCareerSaveCodec::Encode(Migrated,Bytes));
    TestTrue(TEXT("Decode driver"),FCareerSaveCodec::Decode(Bytes,Loaded));
    TestEqual(TEXT("Driver retained"),Loaded.GetDriverId(),FString(TEXT("D12")));
    // Rebuild historical v4 CRC with original one-level upgrades and driver byte.
    constexpr int32 CombatBytes=36;
    auto Legacy7=Bytes;
    Legacy7.RemoveAt(Legacy7.Num()-4-12*CombatBytes,12*CombatBytes);
    Legacy7[4]=7;
    const uint32 CRC7=FCrc::MemCrc32(Legacy7.GetData(),Legacy7.Num()-4);
    for(int32 I=0;I<4;++I)Legacy7[Legacy7.Num()-4+I]=uint8(CRC7>>(8*I));
    TestTrue(TEXT("V7 migration"),FCareerSaveCodec::Decode(Legacy7,Loaded));
    TestEqual(TEXT("Legacy combat history unknown"),Loaded.GetCombatRecords(TEXT("P01")).CapturedRaces,0);
    auto Legacy6=Legacy7;
    constexpr int32 SplitBytes=8+4*MaxSavedSplitGates;
    Legacy6.RemoveAt(Legacy6.Num()-4-12*SplitBytes,12*SplitBytes);
    Legacy6[4]=6;
    const uint32 CRC6=FCrc::MemCrc32(Legacy6.GetData(),Legacy6.Num()-4);
    for(int32 I=0;I<4;++I)Legacy6[Legacy6.Num()-4+I]=uint8(CRC6>>(8*I));
    TestTrue(TEXT("V6 migration"),FCareerSaveCodec::Decode(Legacy6,Loaded));
    TestEqual(TEXT("Legacy splits unknown"),Loaded.GetTrackRecords(TEXT("P01")).Split.GateCount,0);
    auto Legacy5=Legacy6;
    Legacy5.RemoveAt(Legacy5.Num()-4-12*28,12*28);
    Legacy5[4]=5;
    const uint32 CRC5=FCrc::MemCrc32(Legacy5.GetData(),Legacy5.Num()-4);
    for(int32 I=0;I<4;++I)Legacy5[Legacy5.Num()-4+I]=uint8(CRC5>>(8*I));
    TestTrue(TEXT("V5 migration"),FCareerSaveCodec::Decode(Legacy5,Loaded));
    TestEqual(TEXT("Legacy records unknown"),Loaded.GetTrackRecords(TEXT("P01")).Finishes,0);
    auto Legacy4=Legacy5;
    Legacy4[4]=4;
    const uint32 LegacyCRC4=FCrc::MemCrc32(Legacy4.GetData(),Legacy4.Num()-4);
    for(int32 I=0;I<4;++I) Legacy4[Legacy4.Num()-4+I]=uint8(LegacyCRC4>>(8*I));
    TestTrue(TEXT("V4 migration"),FCareerSaveCodec::Decode(Legacy4,Loaded));
    TestEqual(TEXT("V4 driver retained"),Loaded.GetDriverId(),FString(TEXT("D12")));
    TestEqual(TEXT("V4 upgrade retained"),int32(Loaded.GetUpgrades(TEXT("V01")).GetLevel(EUpgradeCategory::Engine)),1);
    // Remove the driver byte, independently rebuild historical v3 CRC.
    auto Legacy3=Legacy5;
    Legacy3.RemoveAt(Legacy3.Num()-5,1);
    Legacy3[4]=3;
    const uint32 CRC3=FCrc::MemCrc32(Legacy3.GetData(),Legacy3.Num()-4);
    for(int32 I=0;I<4;++I) Legacy3[Legacy3.Num()-4+I]=uint8(CRC3>>(8*I));
    TestTrue(TEXT("V3 migration"),FCareerSaveCodec::Decode(Legacy3,Loaded));
    TestEqual(TEXT("Legacy default"),Loaded.GetDriverId(),FString(TEXT("D01")));
    TestTrue(TEXT("Legacy champion preserved"),Loaded.IsCareerComplete());
    auto Invalid=Bytes;
    Invalid[Invalid.Num()-5-12*28-12*SplitBytes-12*CombatBytes]=13;
    const uint32 CRC4=FCrc::MemCrc32(Invalid.GetData(),Invalid.Num()-4);
    for(int32 I=0;I<4;++I) Invalid[Invalid.Num()-4+I]=uint8(CRC4>>(8*I));
    TestFalse(TEXT("Invalid driver with correct CRC"),FCareerSaveCodec::Decode(Invalid,Loaded));
    FCareerProgress Maxed;
    Maxed.Settle(FGuid::NewGuid(),TEXT("P01"),{1000,10});
    for(int32 I=0;I<5;++I)
        TestTrue(TEXT("Buy tier"),Maxed.PurchaseUpgrade(TEXT("P01"),TEXT("V01"),EUpgradeCategory::Engine));
    TestTrue(TEXT("Encode level five"),FCareerSaveCodec::Encode(Maxed,Bytes));
    TestTrue(TEXT("Decode level five"),FCareerSaveCodec::Decode(Bytes,Loaded));
    TestEqual(TEXT("Level five retained"),int32(Loaded.GetUpgrades(TEXT("V01")).GetLevel(EUpgradeCategory::Engine)),5);
    TestEqual(TEXT("Balance retained"),Loaded.GetCredits(),int64(330));
    const auto TimedRace=FGuid::NewGuid();
    FRecordedRaceTiming Timing{1,63000,20000};
    TestTrue(TEXT("Capture split"),MakeSavedLapSplits(42,{8.,14.,20.},20000,Timing.Split));
    TestTrue(TEXT("Timed settlement"),Maxed.Settle(TimedRace,TEXT("P01"),{0,10},Timing));
    TestTrue(TEXT("Encode timed profile"),FCareerSaveCodec::Encode(Maxed,Bytes));
    TestTrue(TEXT("Decode timed profile"),FCareerSaveCodec::Decode(Bytes,Loaded));
    TestEqual(TEXT("Recorded finish"),Loaded.GetTrackRecords(TEXT("P01")).Finishes,1);
    TestEqual(TEXT("Best lap retained"),Loaded.GetTrackRecords(TEXT("P01")).BestLapMs,20000);
    TestTrue(TEXT("Split retained"),Loaded.GetTrackRecords(TEXT("P01")).Split.Equals(Timing.Split));
    TestFalse(TEXT("Duplicate timed settlement"),Loaded.Settle(TimedRace,TEXT("P01"),{0,10},{1,62000,19000}));
    TestEqual(TEXT("Duplicate preserves best"),Loaded.GetTrackRecords(TEXT("P01")).BestRaceMs,63000);
    const FRaceRewardSummary Combat{2,40,1,15,55};
    TestTrue(TEXT("Captured combat settlement"),Maxed.Settle(FGuid::NewGuid(),TEXT("P01"),{55,9},{},&Combat));
    TestTrue(TEXT("Encode v8"),FCareerSaveCodec::Encode(Maxed,Bytes));
    TestTrue(TEXT("Decode v8"),FCareerSaveCodec::Decode(Bytes,Loaded));
    const auto CombatSaved=Loaded.GetCombatRecords(TEXT("P01"));
    TestTrue(TEXT("Exact combat fields"),CombatSaved.CapturedRaces==1&&CombatSaved.Destructions==2&&CombatSaved.Pickups==1&&CombatSaved.DestructionCredits==40&&CombatSaved.PickupCredits==15);
    return true;
}
#endif
