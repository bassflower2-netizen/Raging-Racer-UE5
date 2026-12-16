#include "CareerTransactions.h"
#include "CareerDefinedTrack.h"
#include "CareerRaceSetup.h"
#include "CareerAdvanceNotice.h"
#include "CareerOverview.h"
#include "RivalRoster.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerCampaignTest,"RagingRacer.Career.FullCampaignPersistence",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerCampaignTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FString Dir=FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("Automation"),FGuid::NewGuid().ToString());
    const FString Path=FPaths::Combine(Dir,TEXT("career.bin"));
    const auto Run=[&]()->bool
    {
        FCareerTransactions Initial(Path);
        if(!TestTrue(TEXT("Create isolated test profile"),Initial.CreateNew()==ESaveStatus::Valid))return false;
        const FGuid Profile=Initial.GetProgress().GetProfileId();
        const FGuid Player=FGuid::NewGuid();
        int64 Balance=0;
        for(int32 I=1;I<=12;++I)
        {
            // Reload from disk at each world rather than retaining in-memory progress.
            FCareerTransactions Owner(Path);
            if(!TestTrue(TEXT("Reload world entry"),Owner.Load()==ESaveStatus::Valid))return false;
            const FString W=FString::Printf(TEXT("P%02d"),I);
            const FString V=FString::Printf(TEXT("V%02d"),I);
            const FString D=FString::Printf(TEXT("D%02d"),13-I);
            const auto Allowed=[&](const FString& World,const FString& Vehicle)
            {return CanEnterGreyboxCareer(Owner.GetProgress(),World,Vehicle);};
            TestEqual(TEXT("Profile retained"),Owner.GetProgress().GetProfileId(),Profile);
            TestEqual(TEXT("Persisted balance"),Owner.GetProgress().GetCredits(),Balance);
            TestEqual(TEXT("Qualified count before race"),Owner.GetProgress().GetQualifiedWorldCount(),I-1);
            FCareerRaceSetup Setup;Setup.EnableOverview();
            if(!TestTrue(TEXT("Open selection"),Setup.Initialize(Allowed)))return false;
            TestEqual(TEXT("Latest unlocked world"),Setup.WorldId(),W);
            if(I>1)
            {
                TestFalse(TEXT("Not owned until purchased"),Allowed(W,V));
                const int64 Price=Owner.GetProgress().GetOfferPrice(W,V);
                if(!TestTrue(TEXT("Affordable earned offer"),Price>0&&Price<=Balance))return false;
                if(!TestTrue(TEXT("Persist chassis purchase"),Owner.PurchaseVehicle(W,V)==ESaveStatus::Valid))return false;
                Balance-=Price;
                TestTrue(TEXT("Duplicate purchase blocked"),Owner.PurchaseVehicle(W,V)==ESaveStatus::Invalid);
            }
            if(!TestTrue(TEXT("Choose independent driver"),Owner.SelectDriver(D)==ESaveStatus::Valid))return false;
            if(!TestTrue(TEXT("Choose authorized pair"),Setup.Resume(W,V,Allowed)))return false;
            TestEqual(TEXT("Vehicle selected"),Setup.VehicleId(),V);
            FTrackDefinition Track;
            if(!TestTrue(TEXT("Resolve authorized track"),ResolveCareerDefinedTrack(Owner.GetProgress(),W,V,Track)))return false;
            if(I<12)
            {
                const FString Locked=FString::Printf(TEXT("P%02d"),I+1);
                TestFalse(TEXT("Next world remains locked"),Allowed(Locked,V));
                TestFalse(TEXT("Locked track cannot resolve"),ResolveCareerDefinedTrack(Owner.GetProgress(),Locked,V,Track));
            }
            TArray<FRivalRosterEntry> Rivals;
            if(!TestTrue(TEXT("Build distinct opponents"),BuildRivalRoster(W,V,D,Rivals)))return false;
            TestEqual(TEXT("Three opponents"),Rivals.Num(),3);
            // An abandoned attempt may not contribute either points or credits.
            FCareerRaceSession Aborted;
            if(!TestTrue(TEXT("Start abandoned attempt"),Aborted.Begin(Owner.GetProgress(),W,V,Player)))return false;
            TestTrue(TEXT("Collect before abort"),Aborted.RecordValuePickup(Aborted.GetRaceId(),Player,FGuid::NewGuid(),15));
            Aborted.Abort();
            TestTrue(TEXT("Aborted settlement refused"),Owner.FinishRace(Aborted,Aborted.GetRaceId(),1)==ESaveStatus::Invalid);
            TestEqual(TEXT("Abort balance unchanged"),Owner.GetProgress().GetCredits(),Balance);
            for(int32 RaceIndex=0;RaceIndex<5;++RaceIndex)
            {
                FCareerRaceSession Race;
                if(!TestTrue(TEXT("Begin career race"),Race.Begin(Owner.GetProgress(),W,V,Player)))return false;
                TestEqual(TEXT("Driver frozen"),Race.GetDriver(),D);
                // Simulated confirmed value events, not physical racing.
                // 10*15 credits per finish funds every existing dealer offer.
                for(int32 J=0;J<10;++J)
                    if(!TestTrue(TEXT("Confirmed value pickup"),Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15)))return false;
                if(!TestTrue(TEXT("Durable finish"),Owner.FinishRace(Race,Race.GetRaceId(),1)==ESaveStatus::Valid))return false;
                Balance+=150;
                TestTrue(TEXT("Duplicate settlement blocked"),Owner.FinishRace(Race,Race.GetRaceId(),1)==ESaveStatus::Invalid);
                TestEqual(TEXT("Exact balance"),Owner.GetProgress().GetCredits(),Balance);
                TestEqual(TEXT("World points"),Owner.GetProgress().GetPoints(W),int64((RaceIndex+1)*10));
                const int32 Qualified=Owner.GetProgress().GetQualifiedWorldCount();
                TestEqual(TEXT("No early qualification"),Qualified,I-1+(RaceIndex==4?1:0));
                const FString New=NewlyUnlockedWorld(I-1,Qualified,true);
                if(RaceIndex==4&&I<12)TestEqual(TEXT("New world notification"),New,FString::Printf(TEXT("P%02d"),I+1));
                else TestTrue(TEXT("No spurious unlock"),New.IsEmpty());
            }
            if(!TestTrue(TEXT("Upgrade current chassis"),Owner.PurchaseUpgrade(W,V,EUpgradeCategory::Engine)==ESaveStatus::Valid))return false;
            Balance-=UpgradePrices[0];
            TestEqual(TEXT("Upgrade exact debit"),Owner.GetProgress().GetCredits(),Balance);
            const auto Row=MakeCareerOverviewRow(Owner.GetProgress().GetPoints(W),Owner.GetProgress().IsUnlocked(W),Owner.GetProgress().OwnsVehicle(V));
            TestTrue(TEXT("Qualified owned row"),Row.Status==EWorldProgressStatus::Qualified&&Row.Owned&&Row.Fraction==1);
        }
        FCareerTransactions Final(Path);
        if(!TestTrue(TEXT("Reload completed campaign"),Final.Load()==ESaveStatus::Valid))return false;
        const auto& C=Final.GetProgress();
        TestTrue(TEXT("Campaign complete"),C.IsCareerComplete());
        TestEqual(TEXT("Final balance"),C.GetCredits(),Balance);
        TestEqual(TEXT("Exactly 60 settled races"),C.ExportSnapshot().SettledRaces.Num(),60);
        for(int32 I=1;I<=12;++I)
        {
            const FString W=FString::Printf(TEXT("P%02d"),I),V=FString::Printf(TEXT("V%02d"),I);
            TestEqual(TEXT("World progress persisted"),C.GetPoints(W),int64(50));
            TestTrue(TEXT("Owned chassis persisted"),C.OwnsVehicle(V));
            TestEqual(TEXT("Chassis upgrade persisted"),int32(C.GetUpgrades(V).GetLevel(EUpgradeCategory::Engine)),1);
        }
        return true;
    };
    const bool Ok=Run();
    IFileManager::Get().DeleteDirectory(*Dir,false,true);
    return Ok;
}
#endif
