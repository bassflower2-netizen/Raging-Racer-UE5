#include "CareerTransactions.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDriverPersistenceTest,"RagingRacer.Driver.Persistence",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDriverPersistenceTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FString Dir=FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("Automation"),FGuid::NewGuid().ToString());
    const FString Path=FPaths::Combine(Dir,TEXT("career.bin"));
    FCareerTransactions Owner(Path);
    if(!TestTrue(TEXT("Create"),Owner.CreateNew()==ESaveStatus::Valid)) return false;
    TestTrue(TEXT("Choose D04"),Owner.SelectDriver(TEXT("D04"))==ESaveStatus::Valid);
    TestTrue(TEXT("Reject unknown"),Owner.SelectDriver(TEXT("D13"))==ESaveStatus::Invalid);
    FCareerRaceSession Race;
    TestTrue(TEXT("Begin"),Race.Begin(Owner.GetProgress(),TEXT("P01"),TEXT("V01"),FGuid::NewGuid()));
    TestEqual(TEXT("Frozen driver"),Race.GetDriver(),FString(TEXT("D04")));
    FCareerTransactions Reload(Path);
    TestTrue(TEXT("Load"),Reload.Load()==ESaveStatus::Valid);
    TestEqual(TEXT("Persisted driver"),Reload.GetProgress().GetDriverId(),FString(TEXT("D04")));
    TestEqual(TEXT("No selection fee"),Reload.GetProgress().GetCredits(),int64(0));
    TestTrue(TEXT("Change driver"),Reload.SelectDriver(TEXT("D12"))==ESaveStatus::Valid);
    TestEqual(TEXT("Frozen race unchanged"),Race.GetDriver(),FString(TEXT("D04")));
    TestTrue(TEXT("Stale writer rejected"),Owner.SelectDriver(TEXT("D05"))==ESaveStatus::Conflict);
    TestEqual(TEXT("Failed write does not publish"),Owner.GetProgress().GetDriverId(),FString(TEXT("D04")));
    IFileManager::Get().DeleteDirectory(*Dir,false,true);
    return true;
}
#endif
