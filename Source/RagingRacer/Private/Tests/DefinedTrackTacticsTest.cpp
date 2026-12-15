#include "DefinedTrackTactics.h"
#include "DesertPrototype.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDefinedTrackTacticsTest,"RagingRacer.AI.DefinedTrackTactics",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDefinedTrackTacticsTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto D=MakeDesertPrototype();
    FTrackRoadPlan Road;
    if(!BuildTrackRoadPlan(D,Road))return false;
    FVector F,T;
    double R=0;
    const FVector P(4000,0,120);
    TestTrue(TEXT("Straight horizon"),DefinedStraightHorizon(D,1,1,P,F,R));
    TestTrue(TEXT("Long enough"),R>=2600);
    TestTrue(TEXT("Repair diversion"),DefinedPickupScore(Road,P,F,R,FVector(4800,200,120),1)>0);
    TestEqual(TEXT("Offroad rejected"),DefinedPickupScore(Road,P,F,R,FVector(4800,1000,120),1),0.0);
    TestTrue(TEXT("Pass target"),DefinedPassTarget(Road,P,F,R,FVector(4800,0,120),1,T));
    TestTrue(TEXT("Defensive target"),DefinedDefenseTarget(Road,P,F,R,-1,T));
    TestFalse(TEXT("Wall side rejected"),DefinedPassTarget(Road,P,F,R,FVector(4800,350,120),1,T));
    TestTrue(TEXT("Near bend horizon"),DefinedStraightHorizon(D,1,1,FVector(8800,0,120),F,R));
    TestTrue(TEXT("Bend limits maneuvers"),R<1600);
    TestTrue(TEXT("Near gate horizon"),DefinedStraightHorizon(D,0,0,FVector(1600,0,120),F,R));
    TestTrue(TEXT("Gate limits maneuvers"),R<=400);
    return true;
}
#endif
