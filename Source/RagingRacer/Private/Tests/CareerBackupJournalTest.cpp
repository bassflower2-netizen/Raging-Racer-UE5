#include "CareerTransactions.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerBackupJournalTest,"RagingRacer.Career.BackupJournal",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerBackupJournalTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FString Dir=FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("Automation"),FGuid::NewGuid().ToString());
    const FString Path=FPaths::Combine(Dir,TEXT("career.bin"));
    FCareerTransactions Owner(Path);
    if(!TestTrue(TEXT("Create"),Owner.CreateNew()==ESaveStatus::Valid)) return false;
    const FGuid Player=FGuid::NewGuid();
    FCareerRaceSession Race;
    Race.Begin(Owner.GetProgress(),TEXT("P01"),TEXT("V01"),Player);
    Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),100);
    TestTrue(TEXT("Finish"),Owner.FinishRace(Race,Race.GetRaceId(),1)==ESaveStatus::Valid);
    TestTrue(TEXT("Upgrade creates backup"),Owner.PurchaseUpgrade(TEXT("P01"),TEXT("V01"),EUpgradeCategory::Engine)==ESaveStatus::Valid);
    FPendingRaceRecord Pending;
    Pending.Race=FGuid::NewGuid(); Pending.Profile=Owner.GetProgress().GetProfileId();
    Pending.World=TEXT("P01"); Pending.Vehicle=TEXT("V01"); Pending.Rank=2; Pending.Credits=15;
    FPendingRaceStore Journal(Path);
    TestTrue(TEXT("Stage pending"),Journal.Stage(Pending)==ESaveStatus::Valid);
    TArray<uint8> Corrupt={1,2,3};
    TestTrue(TEXT("Corrupt primary"),FFileHelper::SaveArrayToFile(Corrupt,*Path));
    FCareerTransactions Reload(Path);
    TestTrue(TEXT("Invalid primary"),Reload.Load()==ESaveStatus::Invalid);
    FCareerProgress Preview;
    TestTrue(TEXT("Inspect backup"),Reload.InspectBackup(Preview)==ESaveStatus::Valid);
    TestTrue(TEXT("Recover and replay"),Reload.RecoverInspectedBackup()==ESaveStatus::Valid);
    TestTrue(TEXT("Ready only after replay"),Reload.IsReady());
    TestEqual(TEXT("Recovered credits plus pending"),Reload.GetProgress().GetCredits(),int64(115));
    TestEqual(TEXT("Recovered points plus pending"),Reload.GetProgress().GetPoints(TEXT("P01")),int64(19));
    TestTrue(TEXT("Journal cleared"),Journal.Load(Pending)==ESaveStatus::Missing);
    TestTrue(TEXT("Reload"),Reload.Load()==ESaveStatus::Valid);
    TestEqual(TEXT("No duplicate credit"),Reload.GetProgress().GetCredits(),int64(115));
    IFileManager::Get().DeleteDirectory(*Dir,false,true);
    return true;
}
#endif
