#include "GreyboxCareerAccess.h"
#include "CareerRaceSession.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGreyboxCareerAccessTest,"RagingRacer.Career.GreyboxWorlds",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FGreyboxCareerAccessTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress Career;
    const auto Player=FGuid::NewGuid();
    TestTrue(TEXT("Starter"),CanEnterGreyboxCareer(Career,TEXT("P01"),TEXT("V01")));
    TestFalse(TEXT("Glacies locked"),CanEnterGreyboxCareer(Career,TEXT("P02"),TEXT("V01")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("P01 start"),Race.Begin(Career,TEXT("P01"),TEXT("V01"),Player))) return false;
        TestTrue(TEXT("P01 win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("No forced purchase"),CanEnterGreyboxCareer(Career,TEXT("P02"),TEXT("V01")));
    TestFalse(TEXT("Unowned V02"),CanEnterGreyboxCareer(Career,TEXT("P02"),TEXT("V02")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("P02 start"),Race.Begin(Career,TEXT("P02"),TEXT("V01"),Player))) return false;
        TestTrue(TEXT("P02 win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestEqual(TEXT("P01 unchanged"),Career.GetPoints(TEXT("P01")),int64(50));
    TestEqual(TEXT("P02 separate"),Career.GetPoints(TEXT("P02")),int64(50));
    TestTrue(TEXT("P03 qualified"),Career.IsUnlocked(TEXT("P03")));
    TestFalse(TEXT("Unimplemented world rejected"),CanEnterGreyboxCareer(Career,TEXT("P03"),TEXT("V01")));
    TestEqual(TEXT("No rank credits"),Career.GetCredits(),int64(0));
    return true;
}
#endif
