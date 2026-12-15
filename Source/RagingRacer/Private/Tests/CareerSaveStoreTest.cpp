#include "CareerSaveStore.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerSaveStoreTest, "RagingRacer.Career.SaveStore", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerSaveStoreTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FString Dir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Automation"), FGuid::NewGuid().ToString());
    const FString Path = FPaths::Combine(Dir, TEXT("career.bin"));
    FCareerSaveStore Store(Path);
    FCareerProgress Career, Loaded;
    TArray<uint8> Empty, First, Second, Revision;
    TestTrue(TEXT("Missing"), Store.Load(Loaded, Revision) == ESaveStatus::Missing);
    if (!TestTrue(TEXT("Initial write"), Store.Save(Career, Empty, First) == ESaveStatus::Valid))
    {
        IFileManager::Get().DeleteDirectory(*Dir, false, true);
        return false;
    }
    TestTrue(TEXT("Load"), Store.Load(Loaded, Revision) == ESaveStatus::Valid);
    TestTrue(TEXT("Exact revision"), Revision == First);
    Career.Settle(FGuid::NewGuid(), TEXT("P01"), {50,10});
    TestTrue(TEXT("Second write"), Store.Save(Career, First, Second) == ESaveStatus::Valid);
    TestTrue(TEXT("Stale writer rejected"), Store.Save(Loaded, First, Revision) == ESaveStatus::Conflict);
    FCareerSaveStore Backup(Path + TEXT(".bak"));
    FCareerProgress Old;
    TArray<uint8> BackupRevision;
    TestTrue(TEXT("Backup valid"), Backup.Load(Old, BackupRevision) == ESaveStatus::Valid);
    TestTrue(TEXT("Backup exact"), BackupRevision == First);
    TestEqual(TEXT("Backup balance"), Old.GetCredits(), int64(0));
    TArray<uint8> Corrupt = {1,2,3};
    TestTrue(TEXT("Write corrupt fixture"), FFileHelper::SaveArrayToFile(Corrupt, *Path));
    TestTrue(TEXT("Corrupt primary rejected"), Store.Save(Career, Second, Revision) == ESaveStatus::Invalid);
    TArray<uint8> Actual;
    FFileHelper::LoadFileToArray(Actual, *Path);
    TestTrue(TEXT("Corrupt file preserved"), Actual == Corrupt);
    IFileManager::Get().DeleteDirectory(*Dir, false, true);
    return true;
}
#endif
