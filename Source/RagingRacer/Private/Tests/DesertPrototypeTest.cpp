#include "DesertPrototype.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDesertPrototypeTest,"RagingRacer.Track.DesertPrototype",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDesertPrototypeTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto D=MakeDesertPrototype();
    TestEqual(TEXT("Five gates"),D.GetGateCount(),5);
    FTrackRoadPlan Plan;
    TestTrue(TEXT("Road plan"),BuildTrackRoadPlan(D,Plan));
    TestEqual(TEXT("Six segments"),Plan.LeftEdge.Num(),6);
    FVector Aim;
    TestTrue(TEXT("Grid approach"),DesertRouteAim(D,0,0,FVector(1600,0,120),1000,Aim));
    TestTrue(TEXT("Forward aim"),Aim.X>1600);
    for(int32 Seed=0;Seed<32;++Seed)
    {
        const auto Picks=MakeDesertPickups(D,Seed);
        TestEqual(TEXT("Twelve pickups"),Picks.Num(),12);
    }
    return true;
}
#endif
