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
    TestTrue(TEXT("V3 encode twelve"),FCareerSaveCodec::Encode(Loaded,Bytes));
    TestTrue(TEXT("V3 decode twelve"),FCareerSaveCodec::Decode(Bytes,Migrated));
    TestEqual(TEXT("P12 retained"),Migrated.GetPoints(TEXT("P12")),int64(50));
    TestTrue(TEXT("Champion survives reload"),Migrated.IsCareerComplete());
    TestEqual(TEXT("All worlds qualified after reload"),Migrated.GetQualifiedWorldCount(),12);
    return true;
}
#endif
