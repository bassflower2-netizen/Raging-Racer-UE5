#include "CareerSaveStore.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerSaveRecoveryTest, "RagingRacer.Career.SaveRecovery", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerSaveRecoveryTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FString Dir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Automation"), FGuid::NewGuid().ToString());
    const FString Path = FPaths::Combine(Dir, TEXT("career.bin"));
    FCareerSaveStore Store(Path);
    FCareerProgress Career, Restored;
    TArray<uint8> Empty, First, Second, Revision, Backup;
    auto& FM = IFileManager::Get();
    if (!TestTrue(TEXT("Initial write"), Store.Save(Career, Empty, First) == ESaveStatus::Valid))
    {
        FM.DeleteDirectory(*Dir, false, true);
        return false;
    }
    Career.Settle(FGuid::NewGuid(), TEXT("P01"), {50,10});
    TestTrue(TEXT("Second write"), Store.Save(Career, First, Second) == ESaveStatus::Valid);
    TestTrue(TEXT("Inspect backup"), Store.LoadBackup(Restored, Backup) == ESaveStatus::Valid);
    TestTrue(TEXT("Valid primary protected"), Store.RecoverBackup(Backup, Restored, Revision) == ESaveStatus::Conflict);
    TArray<uint8> Corrupt = {1,2,3};
    TestTrue(TEXT("Corrupt fixture"), FFileHelper::SaveArrayToFile(Corrupt, *Path));
    TestTrue(TEXT("Stale backup rejected"), Store.RecoverBackup(Second, Restored, Revision) == ESaveStatus::Conflict);
    TestTrue(TEXT("Explicit recovery"), Store.RecoverBackup(Backup, Restored, Revision) == ESaveStatus::Valid);
    TestTrue(TEXT("Revision restored"), Revision == First);
    TestEqual(TEXT("Recovered balance"), Restored.GetCredits(), int64(0));
    TArray<FString> Archives;
    FM.FindFiles(Archives, *(Path + TEXT(".corrupt.*")), true, false);
    TestEqual(TEXT("One corrupt archive"), Archives.Num(), 1);
    if (Archives.Num() == 1)
    {
        TArray<uint8> Archived;
        FFileHelper::LoadFileToArray(Archived, *FPaths::Combine(Dir, Archives[0]));
        TestTrue(TEXT("Original corrupt bytes preserved"), Archived == Corrupt);
    }
    TestTrue(TEXT("Delete primary fixture"), FM.Delete(*Path));
    TestTrue(TEXT("Missing primary recovery"), Store.RecoverBackup(Backup, Restored, Revision) == ESaveStatus::Valid);
    TArray<uint8> StillBackup;
    TestTrue(TEXT("Backup remains valid"), Store.LoadBackup(Restored, StillBackup) == ESaveStatus::Valid);
    TestTrue(TEXT("Backup unchanged"), StillBackup == First);
    FM.DeleteDirectory(*Dir, false, true);
    return true;
}
#endif
