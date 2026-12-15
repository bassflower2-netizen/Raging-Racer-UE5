#include "GreyboxPickupLayout.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGreyboxPickupLayoutTest,"RagingRacer.Race.PickupLayout",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FGreyboxPickupLayoutTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto A = MakeGreyboxPickupLayout(42);
    const auto B = MakeGreyboxPickupLayout(42);
    const auto C = MakeGreyboxPickupLayout(43);
    TestEqual(TEXT("Count"),A.Num(),12);
    int32 Counts[3] = {};
    bool Different = false;
    for (int32 I=0; I<A.Num(); ++I)
    {
        ++Counts[static_cast<uint8>(A[I].Kind)];
        TestTrue(TEXT("Repeatable seed"),A[I].Position == B[I].Position);
        Different |= A[I].Position != C[I].Position;
        for (int32 J=0; J<I; ++J)
            TestTrue(TEXT("Unique slot"),A[I].Position != A[J].Position);
    }
    TestTrue(TEXT("New seed changes layout"),Different);
    for (int32 Count : Counts) TestEqual(TEXT("Four per category"),Count,4);
    return true;
}
#endif
