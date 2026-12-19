#include "RivalDefensePolicy.h"
#include "PrototypeCombatGeometry.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRivalDefensePolicyTest,"RagingRacer.AI.DefensiveLine",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRivalDefensePolicyTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestTrue(TEXT("Leader early move"),CanDefendLine(1,1,1000,200,3500));
    TestFalse(TEXT("Not leader"),CanDefendLine(2,1,1000,200,3500));
    TestFalse(TEXT("Too close"),CanDefendLine(1,1,300,200,3500));
    TestFalse(TEXT("No closing"),CanDefendLine(1,1,1000,0,3500));
    TestFalse(TEXT("Corner close"),CanDefendLine(1,1,1000,200,1500));
    TestFalse(TEXT("Critical health"),CanDefendLine(1,.2,1000,200,3500));
    FGreyboxCourse C;
    FVector Target;
    TestTrue(TEXT("Clear defensive line"),MakeDefensiveTarget(C,FVector(2500,0,120),FVector(5000,0,120),-1,Target));
    TestTrue(TEXT("Bounded left"),Target.Y==-180);
    TestFalse(TEXT("Wall rejected"),MakeDefensiveTarget(C,FVector(2500,450,120),FVector(5000,450,120),1,Target));
    TestFalse(TEXT("Gate diversion rejected"),MakeDefensiveTarget(C,FVector(1500,0,120),FVector(5000,0,120),1,Target));
    FRivalDefenseState S;
    S.Start(-1); S.Start(1);
    TestEqual(TEXT("One side only"),S.GetSide(),-1);
    for(int32 I=0;I<14;++I) S.Advance(.05);
    TestEqual(TEXT("Move expires"),S.GetSide(),0);
    TestFalse(TEXT("Cannot weave"),S.CanStart());
    for(int32 I=0;I<41;++I) S.Advance(.05);
    TestTrue(TEXT("Cooldown expires"),S.CanStart());
    const FVector Start(0.,0.,120.),Forward(1.,0.,0.),Entry(650.,-450.,120.),Exit(1700.,-450.,120.);
    const FVector Mine(950.,-450.,120.);
    const FHazardRouteLeg Second(Start,Entry,Exit,2200.),Direct(Entry,Entry,Exit,2200.);
    TestTrue(TEXT("Mine arms during entry"),Second.BlockedBy(Mine,170.,0.));
    TestFalse(TEXT("Direct approach precedes arming"),Direct.BlockedBy(Mine,170.,0.));
    TestFalse(TEXT("Mine expires before second leg"),Second.BlockedBy(Mine,170.,11.8));
    const FVector FarStart(4100.,0.,120.),FarEnd(5100.,0.,120.);
    const FHazardRouteLeg Landing(Start,FarStart,FarEnd,2200.);
    TestTrue(TEXT("Far touchdown hazard"),Landing.BlockedBy(FarEnd,170.,0.));
    TestFalse(TEXT("Far hazard expired by touchdown"),Landing.BlockedBy(FarEnd,170.,11.));
    TestFalse(TEXT("Outside landing lane"),Landing.BlockedBy(FarEnd+FVector(0.,221.,0.),170.,1.));
    FRivalHazardDetourState Detour;
    const auto Clear=[&](const FVector& A,const FVector& B)
    {
        return !FHazardRouteLeg(Start,A,B,2200.).BlockedBy(Mine,170.,0.);
    };
    TestTrue(TEXT("Use clear right lane"),Detour.Update(Start,Forward,3000.,2000.,2000.,.02,true,true,Clear)&&Detour.Target().Y>0.);
    TestFalse(TEXT("No diversion past required gate"),Detour.Update(Start,Forward,1500.,2000.,2000.,.02,true,true,Clear));
    return true;
}
#endif
