#include "GreyboxCourse.h"
#include "GreyboxPickupLayout.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGreyboxCourseTest,"RagingRacer.Race.Course",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FGreyboxCourseTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse A,B,C,D,E,F,G,H,J,K,L,M;
    TestTrue(TEXT("P01"),FGreyboxCourse::Resolve(TEXT("P01"),A));
    TestTrue(TEXT("P02"),FGreyboxCourse::Resolve(TEXT("P02"),B));
    TestTrue(TEXT("P03"),FGreyboxCourse::Resolve(TEXT("P03"),C));
    TestTrue(TEXT("P04"),FGreyboxCourse::Resolve(TEXT("P04"),D));
    TestTrue(TEXT("P05"),FGreyboxCourse::Resolve(TEXT("P05"),E));
    TestTrue(TEXT("P06"),FGreyboxCourse::Resolve(TEXT("P06"),F));
    TestTrue(TEXT("P07"),FGreyboxCourse::Resolve(TEXT("P07"),G));
    TestTrue(TEXT("P08"),FGreyboxCourse::Resolve(TEXT("P08"),H));
    TestTrue(TEXT("P09"),FGreyboxCourse::Resolve(TEXT("P09"),J));
    TestTrue(TEXT("P10"),FGreyboxCourse::Resolve(TEXT("P10"),K));
    TestTrue(TEXT("P11"),FGreyboxCourse::Resolve(TEXT("P11"),L));
    TestTrue(TEXT("P12"),FGreyboxCourse::Resolve(TEXT("P12"),M));
    TestFalse(TEXT("Unknown"),FGreyboxCourse::Resolve(TEXT("P13"),B));
    TestEqual(TEXT("Two urban zones"),M.UrbanZones().Num(),2);
    TestEqual(TEXT("Four barriers"),M.UrbanBarriers().Num(),4);
    TestEqual(TEXT("Two lunar zones"),L.LunarZones().Num(),2);
    TestEqual(TEXT("Two meteor obstacles"),L.MeteorObstacles().Num(),2);
    TestEqual(TEXT("Two gravel zones"),K.GravelZones().Num(),2);
    TestEqual(TEXT("Two rocks"),K.CanyonRocks().Num(),2);
    TestEqual(TEXT("Two organic zones"),J.OrganicZones().Num(),2);
    TestEqual(TEXT("Two roots"),J.RootObstacles().Num(),2);
    TestEqual(TEXT("Two gravity zones"),H.GravityZones().Num(),2);
    TestEqual(TEXT("Two corrosion zones"),G.CorrosionZones().Num(),2);
    TestEqual(TEXT("Two wind zones"),F.WindZones().Num(),2);
    TestEqual(TEXT("Two water zones"),E.WaterZones().Num(),2);
    TestEqual(TEXT("Dry start"),E.WaterDepthAt(FVector(1600,0,120)),0);
    for (int32 I=0; I<E.WaterZones().Num(); ++I) TestEqual(TEXT("Water depth"),E.WaterDepthAt(E.WaterZones()[I].GetCenter()),I+1);
    TestEqual(TEXT("Heat strips"),D.HeatZones().Num(),2);
    TestEqual(TEXT("No heat on Bog"),C.HeatZones().Num(),0);
    TestTrue(TEXT("Bog distinct"),C.Width==6000 && C.Height==8000);
    TestEqual(TEXT("Bog pickups"),MakeGreyboxPickupLayout(42,C).Num(),12);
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
    for (int32 W=1; W<=12; ++W)
    {
        FGreyboxCourse Course;
        if (!FGreyboxCourse::Resolve(FString::Printf(TEXT("P%02d"),W),Course)) return false;
        for (const auto& Gate:Course.Gates())
        {
            TestTrue(TEXT("Valid gate"),Gate.IsValid());
            TestTrue(TEXT("Clear gate centre"),Course.IsClearRoadPosition(Gate.Center));
        }
        for (int32 Seed=0; Seed<32; ++Seed)
        {
            const auto Layout=MakeGreyboxPickupLayout(Seed,Course);
            TestEqual(TEXT("Twelve safe slots"),Layout.Num(),12);
            int32 Counts[3]={};
            TSet<FVector> Seen;
            for (const auto& Slot:Layout)
            {
                TestTrue(TEXT("Obstacle clearance"),Course.IsClearRoadPosition(Slot.Position,170));
                TestFalse(TEXT("Unique position"),Seen.Contains(Slot.Position));
                Seen.Add(Slot.Position);
                ++Counts[static_cast<uint8>(Slot.Kind)];
            }
            for (int32 Count:Counts) TestEqual(TEXT("Four of each pickup"),Count,4);
        }
    }
    return true;
}
#endif
