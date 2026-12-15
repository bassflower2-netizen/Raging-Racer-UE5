#include "GreyboxCourse.h"
#include "GreyboxPickupLayout.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGreyboxCourseTest,"RagingRacer.Race.Course",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FGreyboxCourseTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse A,B;
    TestTrue(TEXT("P01"),FGreyboxCourse::Resolve(TEXT("P01"),A));
    TestTrue(TEXT("P02"),FGreyboxCourse::Resolve(TEXT("P02"),B));
    TestFalse(TEXT("Unknown"),FGreyboxCourse::Resolve(TEXT("P03"),B));
    TestEqual(TEXT("P01 square"),A.Width,A.Height);
    TestTrue(TEXT("P02 distinct"),B.Width != B.Height);
    TestEqual(TEXT("Four gates"),B.Gates().Num(),4);
    TestTrue(TEXT("Far corner"),B.Corner(1,0)==FVector(7000,4000,120));
    const auto Slots=MakeGreyboxPickupLayout(42,B);
    TestEqual(TEXT("Twelve pickups"),Slots.Num(),12);
    for (const auto& Slot : Slots)
    {
        const auto P=Slot.Position;
        const double Edge=FMath::Min(FMath::Min(FMath::Abs(P.X),FMath::Abs(P.X-B.Width)),
            FMath::Min(FMath::Abs(P.Y),FMath::Abs(P.Y-B.Height)));
        TestTrue(TEXT("Within drive corridor"),Edge<=250 && P.X>=-250 && P.X<=B.Width+250 && P.Y>=-250 && P.Y<=B.Height+250);
    }
    return true;
}
#endif
