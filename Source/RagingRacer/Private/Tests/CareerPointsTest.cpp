#include "CareerPoints.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerPointsTest, "RagingRacer.Career.Points", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerPointsTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestEqual(TEXT("First"), PointsForRank(1), 10);
    TestEqual(TEXT("Second"), PointsForRank(2), 9);
    TestEqual(TEXT("Third"), PointsForRank(3), 8);
    TestEqual(TEXT("Fourth"), PointsForRank(4), 0);
    TestEqual(TEXT("Invalid"), PointsForRank(-1), 0);
    TestFalse(TEXT("49"), IsQualified(49));
    TestTrue(TEXT("50"), IsQualified(50));
    return true;
}
#endif
