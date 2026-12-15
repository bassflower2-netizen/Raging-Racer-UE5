#include "DefinedSurfaceTuning.h"
#include "DefinedWorldCatalog.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDefinedSurfaceTuningTest,"RagingRacer.Drive.DefinedIce",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDefinedSurfaceTuningTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FWorldDriveProfile Base,Native;
    if(!ResolveWorldDrive(TEXT("P02"),TEXT("V01"),Base)||!ResolveWorldDrive(TEXT("P02"),TEXT("V02"),Native))return false;
    const auto Ice=ApplyDefinedSurface(Base,TEXT("V01"),true);
    const auto NativeIce=ApplyDefinedSurface(Native,TEXT("V02"),true);
    TestTrue(TEXT("Ice reduces grip and brake"),Ice.Grip<Base.Grip&&Ice.Brake<Base.Brake);
    TestTrue(TEXT("Native retains more proportional grip"),NativeIce.Grip/Native.Grip>Ice.Grip/Base.Grip);
    TestEqual(TEXT("No speed change"),Ice.MaxSpeed,Base.MaxSpeed);
    TestEqual(TEXT("No acceleration change"),Ice.Acceleration,Base.Acceleration);
    TestEqual(TEXT("No accumulation"),ApplyDefinedSurface(Base,TEXT("V01"),true).Grip,Ice.Grip);
    TestEqual(TEXT("Exit restores base"),ApplyDefinedSurface(Base,TEXT("V01"),false).Grip,Base.Grip);
    const auto D=MakeGlaciesPrototype();
    FTrackRoadPlan Road;
    if(!BuildTrackRoadPlan(D,Road))return false;
    const auto Zones=DefinedWorldZones(TEXT("P02"));
    FVector P,F;double W;
    D.Sample(13000,P,F,W);
    TestTrue(TEXT("Inside ice"),IsDefinedIce(D,Road,Zones,P));
    D.Sample(16000,P,F,W);
    TestFalse(TEXT("Outside ice"),IsDefinedIce(D,Road,Zones,P));
    return true;
}
#endif
