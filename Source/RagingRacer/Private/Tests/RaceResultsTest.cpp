#include "RaceDirectorState.h"
#include "RaceHUDPresentation.h"
#include "RaceMotionBatch.h"
#include "RaceLedger.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceResultsTest,"RagingRacer.UI.RaceResults",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRaceResultsTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FGuid Player=FGuid::NewGuid(),Rival=FGuid::NewGuid(),Race=FGuid::NewGuid(),Pickup=FGuid::NewGuid();
    FRaceDirectorState D;
    if(!TestTrue(TEXT("Begin"),D.Begin({Player,Rival},Player,2,3,3)))return false;
    D.Advance(3);
    D.Advance(2);
    TestFalse(TEXT("Wrong first gate"),D.Cross(Player,1,true,true));
    TestTrue(TEXT("Start line"),D.Cross(Player,0,true,true));
    TestEqual(TEXT("Grid approach is not a lap"),D.Find(Player)->LapTimes.Num(),0);
    for(double Lap:{10.0,12.0,9.0})
    {
        D.Advance(Lap*.5);
        TestTrue(TEXT("Sector accepted"),D.Cross(Player,1,true,true));
        D.Advance(Lap*.5);
        TestTrue(TEXT("Lap completed"),D.Cross(Player,0,true,true));
    }
    const auto* P=D.Find(Player);
    if(!TestNotNull(TEXT("Result"),P))return false;
    TestTrue(TEXT("Finished"),D.GetPhase()==ERacePhase::Finished);
    TestEqual(TEXT("Rank"),P->FinishRank,1);
    TestEqual(TEXT("Three actual laps"),P->LapTimes.Num(),3);
    TestTrue(TEXT("Lap durations"),P->LapTimes==TArray<double>({10.,12.,9.}));
    TestTrue(TEXT("Finish time includes grid approach"),FMath::IsNearlyEqual(P->FinishTime,33.0));
    D.Advance(100);
    TestTrue(TEXT("Frozen result"),FMath::IsNearlyEqual(P->FinishTime,33.0));
    TestFalse(TEXT("Extra gate rejected"),D.Cross(Player,0,true,true));
    FRaceLedger L;
    TestTrue(TEXT("Ledger begin"),L.Begin(Race,Player,ERaceMode::Development));
    TestTrue(TEXT("First destruction"),L.RecordDestruction(Race,Player,Rival,1,20));
    TestFalse(TEXT("Duplicate destruction"),L.RecordDestruction(Race,Player,Rival,1,20));
    TestTrue(TEXT("Second life"),L.RecordDestruction(Race,Player,Rival,2,20));
    TestTrue(TEXT("Value pickup"),L.RecordValuePickup(Race,Player,Pickup,15));
    TestFalse(TEXT("Duplicate pickup"),L.RecordValuePickup(Race,Player,Pickup,15));
    FRaceReward Reward;
    TestTrue(TEXT("Finish ledger"),L.Finish(Race,1,Reward));
    TestEqual(TEXT("Confirmed destructions"),L.GetConfirmedDestructions(),int64(2));
    TestEqual(TEXT("Destruction credits"),L.GetDestructionCredits(),int64(40));
    TestEqual(TEXT("Value count"),L.GetValuePickupCount(),1);
    TestEqual(TEXT("Pickup credits"),L.GetPickupCredits(),int64(15));
    TestEqual(TEXT("Total credits"),L.GetCredits(),int64(55));
    TestEqual(TEXT("No persistent career reward"),Reward.Credits,int64(0));
    TestFalse(TEXT("Late destruction rejected"),L.RecordDestruction(Race,Player,Rival,3,20));
    TestEqual(TEXT("Closed total stable"),L.GetCredits(),int64(55));
    const auto Layout=FGreyboxHUDLayout::Resolve(960,540,0);
    const auto ResultLayout=FRaceResultLayout::Build(Layout);
    TestTrue(TEXT("Result frame fits"),ResultLayout.Frame.Fits(Layout.Width,Layout.Height));
    TestFalse(TEXT("Result columns separate"),ResultLayout.Details.Overlaps(ResultLayout.Standings));
    FRaceDirectorState Four;
    const auto OtherA=FGuid::NewGuid(),OtherB=FGuid::NewGuid();
    const TArray<FGuid> Grid={Player,Rival,OtherA,OtherB};
    TestTrue(TEXT("Four entrant result"),Four.Begin(Grid,Player,2,1,0));
    Four.Advance(1);Four.Cross(Rival,0,true,true);Four.Cross(Player,0,true,true);
    Four.Advance(2);Four.Cross(Rival,1,true,true);Four.Cross(Player,1,true,true);
    Four.Advance(3);Four.Cross(Rival,0,true,true);
    double Interval=0.;
    TestTrue(TEXT("Compare only last common gate"),Four.ReadPlayerInterval(Rival,Interval)&&Interval==0.);
    Four.Advance(1);Four.Cross(Player,0,true,true);
    TestFalse(TEXT("Live gap stops at closure"),Four.ReadPlayerInterval(Rival,Interval));
    TArray<FRaceStandingRow> Rows;
    TestTrue(TEXT("Result classification"),BuildHUDStandings(Four,Grid,1,Rows)&&Rows.Num()==4);
    if(Rows.Num()==4)
    {
        TestTrue(TEXT("One second to winner"),ReadWinnerGap(Rows[0],Rows[1],Interval)&&Interval==1.);
        TestFalse(TEXT("No interval for unfinished racer"),ReadWinnerGap(Rows[0],Rows[2],Interval));
        TestTrue(TEXT("Confirmed winner time"),Rows[0].Slot==1&&Rows[0].Finished&&Rows[0].FinishTime==6);
        TestTrue(TEXT("Confirmed player time"),Rows[1].Slot==0&&Rows[1].Finished&&Rows[1].FinishTime==7);
        TestTrue(TEXT("No fabricated finish time"),!Rows[2].Finished&&Rows[2].FinishTime<0&&!Rows[3].Finished&&Rows[3].FinishTime<0);
    }
    TestTrue(TEXT("New director race"),D.Begin({Player,Rival},Player,2,3,0));
    TestEqual(TEXT("No old laps"),D.Find(Player)->LapTimes.Num(),0);
    return true;
}
#endif
