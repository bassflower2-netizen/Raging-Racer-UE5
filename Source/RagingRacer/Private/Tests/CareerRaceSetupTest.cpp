#include "CareerRaceSetup.h"
#include "GreyboxCareerAccess.h"
#include "CareerRaceSession.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerRaceSetupTest,"RagingRacer.Career.PreRaceSelection",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerRaceSetupTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress Career;
    const auto Allowed=[&](const FString& W,const FString& V){return CanEnterGreyboxCareer(Career,W,V);};
    FCareerRaceSetup S;
    const auto Press=[&](bool U,bool D,bool L,bool R,bool A,bool B)
    {S.Update(false,false,false,false,false,false,Allowed);return S.Update(U,D,L,R,A,B,Allowed);};
    TestTrue(TEXT("Starter menu"),S.Initialize(Allowed));
    Press(false,false,false,true,false,false);
    TestEqual(TEXT("Locked skipped"),S.WorldId(),FString(TEXT("P01")));
    const auto Player=FGuid::NewGuid();
    for(int32 W=1;W<=11;++W)
    {
        const auto World=FString::Printf(TEXT("P%02d"),W);
        for(int32 I=0;I<5;++I)
        {
            FCareerRaceSession Race;
            if(!TestTrue(TEXT("Start"),Race.Begin(Career,World,TEXT("V01"),Player)))return false;
            if(!TestTrue(TEXT("Earn credits"),Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),150)))return false;
            if(!TestTrue(TEXT("Finish"),Race.Finish(Career,Race.GetRaceId(),1)))return false;
        }
        TestTrue(TEXT("Reopen selection"),S.Initialize(Allowed));
        TestEqual(TEXT("Latest unlocked"),S.WorldIndex(),W);
    }
    TestTrue(TEXT("Buy V03"),Career.PurchaseVehicle(TEXT("P03"),TEXT("V03")));
    const int64 Balance=Career.GetCredits();
    TestTrue(TEXT("Reopen after purchase"),S.Initialize(Allowed));
    Press(false,true,false,false,false,false);
    Press(false,false,false,true,false,false);
    TestEqual(TEXT("Skip unowned V02"),S.VehicleId(),FString(TEXT("V03")));
    Press(false,true,false,false,false,false);
    TestTrue(TEXT("Confirm authorized pair"),Press(false,false,false,false,true,false)==ECareerSetupCommand::Start);
    TestEqual(TEXT("Selection does not spend credits"),Career.GetCredits(),Balance);
    TestEqual(TEXT("Selection does not grant ownership"),Career.OwnsVehicle(TEXT("V02")),false);
    return true;
}
#endif
