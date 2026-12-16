#include "CareerRaceSession.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerAbortTest,"RagingRacer.Career.AbortWithoutRewards",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerAbortTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress C;
    const auto Player=FGuid::NewGuid();
    FCareerRaceSession Old;
    if(!TestTrue(TEXT("Begin"),Old.Begin(C,TEXT("P01"),TEXT("V01"),Player)))return false;
    const auto Race=Old.GetRaceId();
    TestTrue(TEXT("Pickup before abort"),Old.RecordValuePickup(Race,Player,FGuid::NewGuid(),15));
    Old.Abort();
    TestFalse(TEXT("Aborted race cannot finish"),Old.Finish(C,Race,1));
    TestFalse(TEXT("Late pickup rejected"),Old.RecordValuePickup(Race,Player,FGuid::NewGuid(),15));
    TestEqual(TEXT("No points"),C.GetPoints(TEXT("P01")),int64(0));
    TestEqual(TEXT("No credits"),C.GetCredits(),int64(0));
    TestFalse(TEXT("No settlement"),C.HasSettledRace(Race));
    FCareerRaceSession Next;
    if(!TestTrue(TEXT("Restart"),Next.Begin(C,TEXT("P01"),TEXT("V01"),Player)))return false;
    TestTrue(TEXT("Fresh race identity"),Next.GetRaceId()!=Race);
    TestEqual(TEXT("Fresh ledger"),Next.GetCredits(),int64(0));
    TestFalse(TEXT("Old event rejected"),Next.RecordValuePickup(Race,Player,FGuid::NewGuid(),15));
    TestTrue(TEXT("New finish"),Next.Finish(C,Next.GetRaceId(),2));
    TestEqual(TEXT("New rank points only"),C.GetPoints(TEXT("P01")),int64(9));
    TestEqual(TEXT("No aborted credits"),C.GetCredits(),int64(0));
    return true;
}
#endif
