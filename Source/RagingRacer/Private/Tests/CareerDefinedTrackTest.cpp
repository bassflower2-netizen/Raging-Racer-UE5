#include "CareerDefinedTrack.h"
#include "DefinedStartGrid.h"
#include "DefinedPickupLayout.h"
#include "CareerRaceSession.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerDefinedTrackTest,"RagingRacer.Career.DefinedTracks",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerDefinedTrackTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress Career;
    FTrackDefinition D;
    const auto Player=FGuid::NewGuid();
    TestTrue(TEXT("Starter geometry"),ResolveCareerDefinedTrack(Career,TEXT("P01"),TEXT("V01"),D));
    const double StarterLength=D.GetLength();
    TestFalse(TEXT("Locked world denied"),ResolveCareerDefinedTrack(Career,TEXT("P12"),TEXT("V01"),D));
    TestEqual(TEXT("Failure preserves geometry"),D.GetLength(),StarterLength);
    TestFalse(TEXT("Unowned chassis denied"),ResolveCareerDefinedTrack(Career,TEXT("P01"),TEXT("V12"),D));
    TestFalse(TEXT("Unknown world denied"),ResolveCareerDefinedTrack(Career,TEXT("P99"),TEXT("V01"),D));
    TestTrue(TEXT("Career ignores external world override"),ResolveLaunchWorld(TEXT("?CareerPrototype=1?DefinedWorld=P12"),true,TEXT("/Game/Maps/FirstPlayableGenerated")).IsEmpty());
    TestTrue(TEXT("Independent saved driver"),Career.SelectDriver(TEXT("D12")));
    for(int32 I=1;I<=12;++I)
    {
        const FString World=FString::Printf(TEXT("P%02d"),I);
        const FString Next=FString::Printf(TEXT("P%02d"),I+1);
        FTrackDefinition Expected;
        if(!TestTrue(TEXT("Authorized geometry"),ResolveCareerDefinedTrack(Career,World,TEXT("V01"),D)))return false;
        if(!TestTrue(TEXT("Matches development geometry"),ResolveDefinedWorld(World,Expected)))return false;
        TestEqual(TEXT("Identical length"),D.GetLength(),Expected.GetLength());
        TestEqual(TEXT("Identical gates"),D.GetGateCount(),Expected.GetGateCount());
        FTrackRoadPlan Road;TArray<FVector> Grid;
        if(!TestTrue(TEXT("Road valid"),BuildTrackRoadPlan(D,Road)))return false;
        if(!TestTrue(TEXT("Grid valid"),BuildDefinedStartGrid(D,Road,Grid)))return false;
        TestEqual(TEXT("Four racers"),Grid.Num(),4);
        TestEqual(TEXT("Twelve pickups"),MakeDefinedPickupLayout(D,173,DefinedWorldZones(World)).Num(),12);
        if(I>1)TestFalse(TEXT("No forced purchase or free ownership"),Career.OwnsVehicle(FString::Printf(TEXT("V%02d"),I)));
        for(int32 Win=0;Win<5;++Win)
        {
            if(I<12)TestFalse(TEXT("Next remains locked before qualification"),ResolveCareerDefinedTrack(Career,Next,TEXT("V01"),D));
            FCareerRaceSession Race;
            if(!TestTrue(TEXT("Start authorized session"),Race.Begin(Career,World,TEXT("V01"),Player)))return false;
            TestEqual(TEXT("Session world matches geometry"),Race.GetWorld(),World);
            TestEqual(TEXT("Saved driver retained"),Race.GetDriver(),FString(TEXT("D12")));
            if(!TestTrue(TEXT("Settle win"),Race.Finish(Career,Race.GetRaceId(),1)))return false;
        }
        TestEqual(TEXT("Exactly fifty points"),Career.GetPoints(World),int64(50));
        if(I<12)TestTrue(TEXT("Next unlocked after fifth win"),ResolveCareerDefinedTrack(Career,Next,TEXT("V01"),D));
    }
    TestTrue(TEXT("All worlds qualified"),Career.IsCareerComplete());
    TestEqual(TEXT("No credits from rank"),Career.GetCredits(),int64(0));
    TestTrue(TEXT("Replay starter"),ResolveCareerDefinedTrack(Career,TEXT("P01"),TEXT("V01"),D));
    TestEqual(TEXT("Starter geometry restored"),D.GetLength(),StarterLength);
    return true;
}
#endif
