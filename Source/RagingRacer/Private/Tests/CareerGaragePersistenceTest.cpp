#include "CareerTransactions.h"
#include "CareerRaceSetup.h"
#include "GreyboxCareerAccess.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerGaragePersistenceTest,"RagingRacer.Career.GaragePersistence",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerGaragePersistenceTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FString Dir=FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("Automation"),FGuid::NewGuid().ToString());
    const FString Path=FPaths::Combine(Dir,TEXT("career.bin"));
    const auto Run=[&]()->bool
    {
        FCareerTransactions Owner(Path);
        if(!TestTrue(TEXT("Create isolated profile"),Owner.CreateNew()==ESaveStatus::Valid))return false;
        TestTrue(TEXT("Reject locked chassis"),Owner.PurchaseVehicle(TEXT("P02"),TEXT("V02"))==ESaveStatus::Invalid);
        TestTrue(TEXT("Reject unaffordable upgrade"),Owner.PurchaseUpgrade(TEXT("P01"),TEXT("V01"),EUpgradeCategory::Engine)==ESaveStatus::Invalid);
        const auto Player=FGuid::NewGuid();
        for(int32 I=0;I<5;++I)
        {
            FCareerRaceSession Race;
            if(!TestTrue(TEXT("Start authorized race"),Race.Begin(Owner.GetProgress(),TEXT("P01"),TEXT("V01"),Player)))return false;
            for(int32 J=0;J<4;++J)
                if(!TestTrue(TEXT("Value pickup"),Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15)))return false;
            if(!TestTrue(TEXT("Persist finish"),Owner.FinishRace(Race,Race.GetRaceId(),1)==ESaveStatus::Valid))return false;
        }
        TestEqual(TEXT("Five wins and pickups"),Owner.GetProgress().GetCredits(),int64(300));
        TestTrue(TEXT("Buy V02"),Owner.PurchaseVehicle(TEXT("P02"),TEXT("V02"))==ESaveStatus::Valid);
        TestTrue(TEXT("Upgrade V02"),Owner.PurchaseUpgrade(TEXT("P02"),TEXT("V02"),EUpgradeCategory::Engine)==ESaveStatus::Valid);
        TestTrue(TEXT("Duplicate vehicle rejected"),Owner.PurchaseVehicle(TEXT("P02"),TEXT("V02"))==ESaveStatus::Invalid);
        TestTrue(TEXT("Upgrade V02 level two"),Owner.PurchaseUpgrade(TEXT("P02"),TEXT("V02"),EUpgradeCategory::Engine)==ESaveStatus::Valid);
        TestTrue(TEXT("Unaffordable level three rejected"),Owner.PurchaseUpgrade(TEXT("P02"),TEXT("V02"),EUpgradeCategory::Engine)==ESaveStatus::Invalid);
        TestEqual(TEXT("Exact debit"),Owner.GetProgress().GetCredits(),int64(80));
        FCareerTransactions Reloaded(Path);
        if(!TestTrue(TEXT("Reload persisted purchases"),Reloaded.Load()==ESaveStatus::Valid))return false;
        const auto& C=Reloaded.GetProgress();
        TestTrue(TEXT("Vehicle retained"),C.OwnsVehicle(TEXT("V02")));
        TestEqual(TEXT("Balance retained"),C.GetCredits(),int64(80));
        TestEqual(TEXT("Upgrade retained"),int32(C.GetUpgrades(TEXT("V02")).GetLevel(EUpgradeCategory::Engine)),2);
        TestEqual(TEXT("Upgrade isolated"),int32(C.GetUpgrades(TEXT("V01")).GetLevel(EUpgradeCategory::Engine)),0);
        const auto Allowed=[&](const FString& W,const FString& V){return CanEnterGreyboxCareer(C,W,V);};
        FCareerRaceSetup S;S.EnableGarage();
        TestTrue(TEXT("Resume purchased pair"),S.Resume(TEXT("P02"),TEXT("V02"),Allowed));
        TestEqual(TEXT("Owned vehicle selected"),S.VehicleId(),FString(TEXT("V02")));
        TestEqual(TEXT("Unlocked world selected"),S.WorldId(),FString(TEXT("P02")));
        return true;
    };
    const bool Ok=Run();
    IFileManager::Get().DeleteDirectory(*Dir,false,true);
    return Ok;
}
#endif
