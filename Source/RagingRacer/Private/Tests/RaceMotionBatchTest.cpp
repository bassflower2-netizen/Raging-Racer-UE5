#include "RaceMotionBatch.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceMotionBatchTest, "RagingRacer.Race.MotionBatch", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRaceMotionBatchTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto P = FGuid::NewGuid(), R = FGuid::NewGuid();
    FRaceDirectorState D;
    D.Begin({P,R}, P, 2, 1, 0);
    TArray<FRaceGateGeometry> Gates;
    Gates.SetNum(2);
    Gates[1].Center = FVector(1000,0,0);
    TestTrue(TEXT("Start both"), FRaceMotionBatch::Advance(D,Gates,
        {{P,FVector(-100,0,0),FVector(100,0,0),true,true},
         {R,FVector(-100,0,0),FVector(100,0,0),true,true}},1));
    TestTrue(TEXT("Second checkpoint"), FRaceMotionBatch::Advance(D,Gates,
        {{P,FVector(900,0,0),FVector(1100,0,0),true,true},
         {R,FVector(900,0,0),FVector(1100,0,0),true,true}},1));
    TestTrue(TEXT("Discontinuous motion ignored"), FRaceMotionBatch::Advance(D,Gates,
        {{P,FVector(-100,0,0),FVector(100,0,0),false,true}},1));
    TestFalse(TEXT("Not finished"), D.Find(P)->Checkpoints.IsFinished());
    TestTrue(TEXT("Chronological finish despite input order"), FRaceMotionBatch::Advance(D,Gates,
        {{P,FVector(-300,0,0),FVector(100,0,0),true,true},
         {R,FVector(-100,0,0),FVector(300,0,0),true,true}},1));
    TestEqual(TEXT("Rival wins"), D.GetRank(R),1);
    TestEqual(TEXT("Player second"), D.GetRank(P),2);
    TestEqual(TEXT("Exact finish clock"), D.GetElapsed(),3.75);
    TestEqual(TEXT("Rival finish time"), D.Find(R)->FinishTime,3.25);
    FRaceDirectorState C;
    C.Begin({P},P,2,1,0);
    FRaceMotionBatch::Advance(C,Gates,{{P,FVector(-100,0,0),FVector(100,0,0),true,true}},1);
    FRaceMotionBatch::Advance(C,Gates,{{P,FVector(900,0,0),FVector(1100,0,0),true,true}},1);
    TestTrue(TEXT("Collision-truncated motion"), FRaceMotionBatch::Advance(C,Gates,
        {{P,FVector(-100,0,0),FVector(100,0,0),true,true,0.5}},1));
    TestEqual(TEXT("Finish before blocking impact"), C.GetElapsed(),2.25);
    FRaceDirectorState E;
    E.Begin({P},P,2,1,0);
    E.Cross(P,0,true,true);
    E.Cross(P,1,true,true);
    TArray<int32> Applied;
    TestTrue(TEXT("Merge pickups and finish"),FRaceMotionBatch::Advance(E,Gates,
        {{P,FVector(-100,0,0),FVector(100,0,0),true,true}},1,
        {{0.25,0},{0.5,1},{0.75,2}},[&](int32 Index){ Applied.Add(Index); }));
    TestEqual(TEXT("Only pre-finish contact applied"),Applied.Num(),1);
    if (Applied.Num()==1) TestEqual(TEXT("Correct contact"),Applied[0],0);
    TestEqual(TEXT("Finish clock unchanged"),E.GetElapsed(),0.5);
    return true;
}
#endif
