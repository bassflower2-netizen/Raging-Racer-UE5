#include "PendingRaceStore.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPendingRaceStoreTest, "RagingRacer.Career.PendingStore", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FPendingRaceStoreTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FString Dir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Automation"), FGuid::NewGuid().ToString());
    const FString Path = FPaths::Combine(Dir, TEXT("career.bin"));
    FCareerProgress Career;
    FPendingRaceRecord R;
    R.Race = FGuid::NewGuid();
    R.Profile = Career.GetProfileId();
    R.World = TEXT("P01");
    R.Vehicle = TEXT("V01");
    R.Rank = 2;
    R.Credits = 35;
    R.bHasRewardSummary=true;
    R.RewardSummary={1,20,1,15,35};
    FPendingRaceStore Store(Path);
    FPendingRaceRecord Loaded;
    TestTrue(TEXT("Initially missing"), Store.Load(Loaded) == ESaveStatus::Missing);
    if (!TestTrue(TEXT("Stage"), Store.Stage(R) == ESaveStatus::Valid))
    {
        IFileManager::Get().DeleteDirectory(*Dir, false, true);
        return false;
    }
    TestTrue(TEXT("Same stage idempotent"), Store.Stage(R) == ESaveStatus::Valid);
    auto Changed=R;
    Changed.RewardSummary={0,0,1,35,35};
    TestTrue(TEXT("Same total different source conflicts"),Store.Stage(Changed)==ESaveStatus::Conflict);
    auto Other = R;
    Other.Race = FGuid::NewGuid();
    TestTrue(TEXT("Cannot replace pending"), Store.Stage(Other) == ESaveStatus::Conflict);
    TestTrue(TEXT("Cannot clear unsettled"), Store.ClearSettled(Career) == ESaveStatus::Conflict);
    FPendingRaceStore Reopened(Path);
    TestTrue(TEXT("Reload"), Reopened.Load(Loaded) == ESaveStatus::Valid);
    TestTrue(TEXT("Apply"), Loaded.Apply(Career));
    FCareerSaveStore Saves(Path);
    TArray<uint8> Empty, Revision;
    TestTrue(TEXT("Persist result"), Saves.Save(Career, Empty, Revision) == ESaveStatus::Valid);
    FCareerProgress Persisted;
    TestTrue(TEXT("Read persisted"), Saves.Load(Persisted, Revision) == ESaveStatus::Valid);
    const auto Combat=Persisted.GetCombatRecords(TEXT("P01"));
    TestTrue(TEXT("Persisted exact summary"),Combat.CapturedRaces==1&&Combat.Destructions==1&&Combat.Pickups==1&&Combat.DestructionCredits==20&&Combat.PickupCredits==15);
    TestTrue(TEXT("Clear settled"), Reopened.ClearSettled(Persisted) == ESaveStatus::Valid);
    TestTrue(TEXT("Cleared"), Reopened.Load(Loaded) == ESaveStatus::Missing);
    TArray<uint8> Bad = {1,2,3};
    TestTrue(TEXT("Corrupt fixture"), FFileHelper::SaveArrayToFile(Bad, *(Path + TEXT(".pending"))));
    TestTrue(TEXT("Corruption blocks staging"), Store.Stage(R) == ESaveStatus::Invalid);
    IFileManager::Get().DeleteDirectory(*Dir, false, true);
    return true;
}
#endif
