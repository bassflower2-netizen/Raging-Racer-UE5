#include "GreyboxSectorProgress.h"
#include "RaceDirectorState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGreyboxSectorProgressTest,"RagingRacer.Race.SectorProgress",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FGreyboxSectorProgressTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse C;
    double A=0,B=0;
    TestTrue(TEXT("Start approach"),TrySectorFraction(C,0,0,FVector(1600,0,120),A));
    TestTrue(TEXT("Later approach"),TrySectorFraction(C,0,0,FVector(1800,0,120),B));
    TestTrue(TEXT("Order"),B>A);
    TestTrue(TEXT("Before corner"),TrySectorFraction(C,1,1,FVector(4800,0,120),A));
    TestTrue(TEXT("After corner"),TrySectorFraction(C,1,1,FVector(5000,1000,120),B));
    TestTrue(TEXT("Corner order"),B>A);
    TestFalse(TEXT("Interior shortcut"),TrySectorFraction(C,1,1,FVector(2500,2500,120),B));
    TestFalse(TEXT("Wrong sector"),TrySectorFraction(C,1,1,FVector(2500,5000,120),B));
    TestTrue(TEXT("Wrapped sector"),TrySectorFraction(C,4,0,FVector(1000,0,120),B));
    const auto P=FGuid::NewGuid(),R=FGuid::NewGuid();
    FRaceDirectorState D;
    D.Begin({P,R},P,4,3,0);
    D.UpdateSectorFraction(P,.2,true,true);
    D.UpdateSectorFraction(R,.8,true,true);
    TestEqual(TEXT("Overtake within sector"),D.GetRank(R),1);
    TestFalse(TEXT("Respawn cannot update"),D.UpdateSectorFraction(P,.9,false,true));
    TestEqual(TEXT("Rank remains"),D.GetRank(R),1);
    D.Cross(P,0,true,true);
    TestEqual(TEXT("Gate priority"),D.GetRank(P),1);
    TestEqual(TEXT("Fraction reset"),D.Find(P)->SectorFraction,0.0);
    TestFalse(TEXT("Cannot credit full gate"),D.UpdateSectorFraction(R,1,true,true));
    TestEqual(TEXT("No lap credit"),D.Find(R)->Checkpoints.GetProgress(),int64(0));
    return true;
}
#endif
