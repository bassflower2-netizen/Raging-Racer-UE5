#include "PickupContact.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPickupContactTest,"RagingRacer.Race.PickupContact",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FPickupContactTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FRacerMotion M;
    M.bEligible = M.bContinuous = true;
    M.Previous = FVector(-400,0,0);
    M.Current = FVector(400,0,0);
    double Time = 0;
    TestTrue(TEXT("Cross sphere"),FindPickupContact(M,FVector::ZeroVector,100,Time));
    TestTrue(TEXT("First entry not closest point"),FMath::IsNearlyEqual(Time,0.375));
    M.MotionFraction = 0.5;
    TestTrue(TEXT("Shortened segment"),FindPickupContact(M,FVector::ZeroVector,100,Time));
    TestTrue(TEXT("Correct normalized time"),FMath::IsNearlyEqual(Time,0.1875));
    M.Previous = M.Current = FVector::ZeroVector;
    TestTrue(TEXT("Stationary inside"),FindPickupContact(M,FVector::ZeroVector,100,Time) && Time == 0);
    M.Previous = FVector(-400,150,0);
    M.Current = FVector(400,150,0);
    TestFalse(TEXT("Near miss"),FindPickupContact(M,FVector::ZeroVector,100,Time));
    M.bContinuous = false;
    TestFalse(TEXT("Teleport excluded"),FindPickupContact(M,FVector::ZeroVector,200,Time));
    return true;
}
#endif
