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
    const double Direct=DefinedPickupScore(Road,P,F,R,FVector(4800,0,120),1.);
    const double Left=DefinedPickupScore(Road,P,F,R,FVector(4800,-200,120),1.);
    const double Right=DefinedPickupScore(Road,P,F,R,FVector(4800,200,120),1.);
    TestTrue(TEXT("Direct pickup preferred"),Direct>Left&&Direct>Right);
    TestTrue(TEXT("Symmetric safe diversions"),Left>0&&Right>0&&FMath::IsNearlyEqual(Left,Right,1.e-9));
    TestTrue(TEXT("Maximum chord length permitted on straight"),DefinedTacticalChord(Road,P,P+FVector(3200,0,0),150.));
    TestFalse(TEXT("Chord over maximum length rejected"),DefinedTacticalChord(Road,P,P+FVector(3200.01,0,0),150.));
    TestFalse(TEXT("Negative clearance rejected"),DefinedTacticalChord(Road,P,P+FVector(800,0,0),-1.));
    TestFalse(TEXT("Excessive elevation change rejected"),DefinedTacticalChord(Road,P,P+FVector(800,0,101),150.));
    TestEqual(TEXT("Offroad rejected"),DefinedPickupScore(Road,P,F,R,FVector(4800,1000,120),1),0.0);
    TestTrue(TEXT("Pass target"),DefinedPassTarget(Road,P,F,R,FVector(4800,0,120),1,T));
    TestTrue(TEXT("Defensive target"),DefinedDefenseTarget(Road,P,F,R,-1,T));
    TestFalse(TEXT("Wall side rejected"),DefinedPassTarget(Road,P,F,R,FVector(4800,350,120),1,T));
    TestTrue(TEXT("Near bend horizon"),DefinedStraightHorizon(D,1,1,FVector(8800,0,120),F,R));
    TestTrue(TEXT("Bend limits maneuvers"),R<1600);
    TestTrue(TEXT("Near gate horizon"),DefinedStraightHorizon(D,0,0,FVector(1600,0,120),F,R));
    TestTrue(TEXT("Gate limits maneuvers"),R<=400);
    double S=0,Start=0,End=0,W=0;
    FVector Near,Along;
    D.Sample(D.GetGateDistances()[0]+.5,Near,Along,W);
    TestTrue(TEXT("Tolerated gate projection"),D.ProjectExpectedSector(0,0,Near,S,Start,End));
    TestTrue(TEXT("Clamped to required gate"),FMath::IsNearlyEqual(S,End,.001));
    TestFalse(TEXT("No optional maneuver beyond required gate"),DefinedStraightHorizon(D,0,0,Near,F,R));
    TestTrue(TEXT("Zero remaining"),FMath::IsNearlyEqual(R,0.,.001));
    D.Sample(D.GetLength()+D.GetGateDistances()[0]+.5,Near,Along,W);
    TestFalse(TEXT("Closing sector cannot wrap another lap"),DefinedStraightHorizon(D,0,D.GetGateCount(),Near,F,R));
    FUpcomingBend Bend;
    TestFalse(TEXT("No bend within horizon"),FindUpcomingBend(D,1,1,FVector(4000,0,120),Bend));
    TestTrue(TEXT("Approaching bend"),FindUpcomingBend(D,1,1,FVector(8600,0,120),Bend));
    TestTrue(TEXT("Conservative distance"),Bend.Distance>=250&&Bend.Distance<=500);
    FArcadeDriveTuning Normal,Slippery;
    Slippery.Grip=2;Slippery.Brake=1600;
    TestTrue(TEXT("Slippery surface reduces advisory"),BendApproachSpeed(Bend,Slippery,1)<BendApproachSpeed(Bend,Normal,1));
    TestTrue(TEXT("Larger braking margin reduces advisory"),BendApproachSpeed(Bend,Normal,1.25)<BendApproachSpeed(Bend,Normal,1));
    return true;
}
#endif
