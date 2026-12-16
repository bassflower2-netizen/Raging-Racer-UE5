#include "RaceDirectorState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceSplitTimingTest,"RagingRacer.Race.SplitTiming",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FRaceSplitTimingTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto Player=FGuid::NewGuid();
    FRaceDirectorState Race;
    if(!TestTrue(TEXT("Begin"),Race.Begin({Player},Player,3,3,0)))return false;
    Race.Advance(2);Race.Cross(Player,0,true,true);
    Race.Advance(4);
    TestFalse(TEXT("Wrong checkpoint"),Race.Cross(Player,2,true,true));
    TestTrue(TEXT("No split yet"),Race.Find(Player)->Splits.Current.IsEmpty());
    Race.Cross(Player,1,true,true);
    TestEqual(TEXT("Grid approach excluded"),Race.Find(Player)->Splits.LastTime,4.);
    Race.Advance(3);Race.Cross(Player,2,true,true);
    Race.Advance(3);Race.Cross(Player,0,true,true);
    TestEqual(TEXT("Reference full lap"),Race.Find(Player)->Splits.Best.Last(),10.);
    Race.Advance(3);Race.Cross(Player,1,true,true);
    TestTrue(TEXT("Reference available"),Race.Find(Player)->Splits.HasDelta);
    TestEqual(TEXT("One second faster"),Race.Find(Player)->Splits.Delta,-1.);
    Race.Advance(5);Race.Cross(Player,2,true,true);
    TestEqual(TEXT("One second slower"),Race.Find(Player)->Splits.Delta,1.);
    Race.Advance(1);Race.Cross(Player,0,true,true);
    TestEqual(TEXT("New fastest complete lap"),Race.Find(Player)->Splits.Best.Last(),9.);
    Race.Abort();Race.Begin({Player},Player,3,3,0);
    TestTrue(TEXT("New race clears reference"),Race.Find(Player)->Splits.Best.IsEmpty());
    return true;
}
#endif
