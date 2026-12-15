#include "TrackCenterline.h"
#include "RivalRouteRecovery.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTrackCenterlineTest,"RagingRacer.AI.Centerline",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FTrackCenterlineTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FVector Out;
    TestTrue(TEXT("Polyline lookahead"),TryCenterlineLookAhead({FVector(0,0,120),FVector(1000,0,120),FVector(1000,1000,120)},FVector(800,0,120),500,Out));
    TestTrue(TEXT("Across corner"),Out.Equals(FVector(1000,300,120)));
    TestFalse(TEXT("Degenerate rejected"),TryCenterlineLookAhead({FVector::ZeroVector,FVector::ZeroVector},FVector::ZeroVector,500,Out));
    for(int32 I=1;I<=12;++I)
    {
        FGreyboxCourse C;
        if(!FGreyboxCourse::Resolve(FString::Printf(TEXT("P%02d"),I),C)) return false;
        const auto Near=ResolveRivalRoute(C,1,FVector(C.Width-100,0,120),0,1000);
        TestTrue(TEXT("Look past corner"),Near.Point.Y>0);
        TestTrue(TEXT("Target clear"),C.IsClearRoadPosition(Near.Point,130));
        const auto Miss=ResolveRivalRoute(C,0,FVector(1950,0,120),0,0,true);
        TestTrue(TEXT("Recovery stays latched"),Miss.bRecovering&&Miss.Point.X<1950);
        TestFalse(TEXT("Approach restored"),ResolveRivalRoute(C,0,FVector(1550,0,120),0,0,true).bRecovering);
    }
    return true;
}
#endif
