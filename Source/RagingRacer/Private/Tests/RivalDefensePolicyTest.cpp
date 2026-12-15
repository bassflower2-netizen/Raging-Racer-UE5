#include "RivalDefensePolicy.h"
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
    return true;
}
#endif
