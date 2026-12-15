#include "CorrosiaRules.h"
#include "VehicleDamageRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCorrosiaRulesTest,"RagingRacer.World.Corrosion",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCorrosiaRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P07"),Course)) return false;
    const auto Zones=Course.CorrosionZones();
    if (Zones.Num()!=2) return false;
    const FVector Pool=Zones[0].GetCenter(), Mist=Zones[1].GetCenter();
    TestEqual(TEXT("Pool rate"),CorrosionRate(Course,Pool,1),16.0);
    TestEqual(TEXT("Mist rate"),CorrosionRate(Course,Mist,1),6.0);
    TestEqual(TEXT("Dry start"),CorrosionRate(Course,FVector(1600,0,120),1),0.0);
    TestEqual(TEXT("Lift above pool"),CorrosionRate(Course,FVector(Pool.X,Pool.Y,320),1),0.0);
    TestEqual(TEXT("Other world"),CorrosionRate({},Pool,1),0.0);
    TestEqual(TEXT("Invalid delta"),CorrosionDamage(Course,Pool,1,0.1),0.0);
    const double Damage=CorrosionDamage(Course,Pool,1,0.01);
    TestTrue(TEXT("Acid passive resistance"),FMath::IsNearlyEqual(CorrosionDamage(Course,Pool,0.2,0.01),Damage*0.2));
    FVehicleEffectState State;
    State.Initialize(TEXT("V07"));
    State.Start(EActionSlot::Defense,{});
    TestEqual(TEXT("Active armor halves corrosion"),ResolveVehicleDamage(State,{Damage,EDamageKind::Corrosion}),Damage*0.5);
    return true;
}
#endif
