#include "CareerTransactions.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerTransactionRecoveryTest, "RagingRacer.Career.TransactionRecovery", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerTransactionRecoveryTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FString Dir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Automation"), FGuid::NewGuid().ToString());
    const FString Path = FPaths::Combine(Dir, TEXT("career.bin"));
    FCareerTransactions Owner(Path);
    if (!TestTrue(TEXT("Create"), Owner.CreateNew() == ESaveStatus::Valid))
    {
        IFileManager::Get().DeleteDirectory(*Dir, false, true);
        return false;
    }
    const FGuid Player = FGuid::NewGuid();
    FCareerRaceSession Race;
    Race.Begin(Owner.GetProgress(), TEXT("P01"), TEXT("V01"), Player);
    Race.RecordValuePickup(Race.GetRaceId(), Player, FGuid::NewGuid(), 100);
    TestTrue(TEXT("Finish"), Owner.FinishRace(Race, Race.GetRaceId(), 1) == ESaveStatus::Valid);
    TestTrue(TEXT("Upgrade"), Owner.PurchaseUpgrade(TEXT("P01"), TEXT("V01"), EUpgradeCategory::Engine) == ESaveStatus::Valid);
    TestTrue(TEXT("Recovery requires inspection"), Owner.RecoverInspectedBackup() == ESaveStatus::Conflict);
    FCareerProgress Preview;
    TestTrue(TEXT("Inspect"), Owner.InspectBackup(Preview) == ESaveStatus::Valid);
    TestEqual(TEXT("Preview balance"), Preview.GetCredits(), int64(100));
    TestEqual(TEXT("Inspection does not change current"), Owner.GetProgress().GetCredits(), int64(60));
    TestTrue(TEXT("Valid primary protected"), Owner.RecoverInspectedBackup() == ESaveStatus::Conflict);
    TArray<uint8> Corrupt = {1,2,3};
    TestTrue(TEXT("Corrupt fixture"), FFileHelper::SaveArrayToFile(Corrupt, *Path));
    TestTrue(TEXT("Load detects corruption"), Owner.Load() == ESaveStatus::Invalid);
    TestFalse(TEXT("Blocked"), Owner.IsReady());
    TestTrue(TEXT("Inspect after failure"), Owner.InspectBackup(Preview) == ESaveStatus::Valid);
    TestTrue(TEXT("Recover"), Owner.RecoverInspectedBackup() == ESaveStatus::Valid);
    TestTrue(TEXT("Ready"), Owner.IsReady());
    TestEqual(TEXT("Recovered balance"), Owner.GetProgress().GetCredits(), int64(100));
    TestTrue(TEXT("Purchases work after recovery"), Owner.PurchaseUpgrade(TEXT("P01"), TEXT("V01"), EUpgradeCategory::Engine) == ESaveStatus::Valid);
    TestEqual(TEXT("Balance"), Owner.GetProgress().GetCredits(), int64(60));
    IFileManager::Get().DeleteDirectory(*Dir, false, true);
    return true;
}
#endif
