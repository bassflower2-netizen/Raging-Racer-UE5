#include "DesertPrototype.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDefinedPickupLayoutTest,"RagingRacer.Track.DefinedPickups",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDefinedPickupLayoutTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto D=MakeDesertPrototype();
    FTrackRoadPlan Road;
    if(!TestTrue(TEXT("Variable Desert road"),BuildTrackRoadPlan(D,Road)))return false;
    TestTrue(TEXT("Wide straight"),D.PhysicalHalfWidth(4000)>800);
    TestTrue(TEXT("Narrow leg"),D.PhysicalHalfWidth(18000)<500);
    bool Different=false;
    const auto First=MakeDesertPickups(D,0);
    for(int32 Seed=0;Seed<256;++Seed)
    {
        const auto Slots=MakeDesertPickups(D,Seed);
        if(!TestEqual(TEXT("Twelve pickups"),Slots.Num(),12))return false;
        int32 Counts[3]={};
        for(int32 I=0;I<Slots.Num();++I)
        {
            const auto& Slot=Slots[I];
            ++Counts[static_cast<int32>(Slot.Kind)];
            TestTrue(TEXT("Clearance"),IsInsideRoad(Road,Slot.Position,240));
            double S=0,Offset=0;
            D.ProjectNearest(Slot.Position,S,Offset);
            const double FromStart=FMath::Fmod(S-D.GetGateDistances()[0]+D.GetLength(),D.GetLength());
            TestTrue(TEXT("Grid clear"),FromStart>=1900&&FromStart<=D.GetLength()-2900);
            for(int32 J=0;J<I;++J)
                TestTrue(TEXT("Spacing"),FVector::Dist2D(Slot.Position,Slots[J].Position)>=500);
            if(First.IsValidIndex(I)&&!Slot.Position.Equals(First[I].Position))Different=true;
        }
        for(int32 Count:Counts)TestEqual(TEXT("Four of each kind"),Count,4);
    }
    TestTrue(TEXT("Seeds change placement"),Different);
    return true;
}
#endif
