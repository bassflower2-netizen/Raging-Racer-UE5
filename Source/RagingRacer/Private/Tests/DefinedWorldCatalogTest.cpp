#include "DefinedWorldCatalog.h"
#include "WorldDriveTuning.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDefinedWorldCatalogTest,"RagingRacer.Track.WorldCatalog",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDefinedWorldCatalogTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestEqual(TEXT("Legacy alias"),ResolveDefinedWorldOption(TEXT("?DesertPrototype=1"),false),FString(TEXT("P01")));
    TestEqual(TEXT("Glacies selection"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P02"),false),FString(TEXT("P02")));
    TestTrue(TEXT("Career isolated"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P02"),true).IsEmpty());
    TestTrue(TEXT("Conflicting options rejected"),ResolveDefinedWorldOption(TEXT("?DesertPrototype=1?DefinedWorld=P02"),false).IsEmpty());
    const FString DemoMap=TEXT("/Game/Maps/FirstPlayableGenerated");
    TestEqual(TEXT("Default demo map starts Desert"),ResolveLaunchWorld(TEXT(""),false,DemoMap),FString(TEXT("P01")));
    TestEqual(TEXT("Explicit selection takes priority"),ResolveLaunchWorld(TEXT("?DefinedWorld=P02"),false,DemoMap),FString(TEXT("P02")));
    TestTrue(TEXT("Demo map career isolated"),ResolveLaunchWorld(TEXT("?CareerPrototype=1"),true,DemoMap).IsEmpty());
    TestTrue(TEXT("Other maps unchanged"),ResolveLaunchWorld(TEXT(""),false,TEXT("/Game/Maps/Development")).IsEmpty());
    TestTrue(TEXT("Conflict does not default"),ResolveLaunchWorld(TEXT("?DesertPrototype=1?DefinedWorld=P02"),false,DemoMap).IsEmpty());
    TestTrue(TEXT("Unknown explicit world does not default"),ResolveLaunchWorld(TEXT("?DefinedWorld=P99"),false,DemoMap).IsEmpty());
    FTrackDefinition D;
    if(!TestTrue(TEXT("Glacies geometry"),ResolveDefinedWorld(TEXT("P02"),D)))return false;
    TestEqual(TEXT("Eight legs"),D.GetNodes().Num(),8);
    TestEqual(TEXT("Seven gates"),D.GetGateCount(),7);
    TestTrue(TEXT("Unknown world rejected"),!ResolveDefinedWorld(TEXT("P04"),D));
    FTrackRoadPlan Road;
    if(!BuildTrackRoadPlan(D,Road))return false;
    for(int32 Seed=0;Seed<64;++Seed)
    {
        const auto Slots=MakeDefinedPickupLayout(D,Seed);
        if(!TestEqual(TEXT("Twelve pickups"),Slots.Num(),12))return false;
        for(const auto& Slot:Slots)TestTrue(TEXT("Safe placement"),IsInsideRoad(Road,Slot.Position,240));
    }
    FWorldDriveProfile Ice,Native;
    TestTrue(TEXT("Ice profile"),ResolveWorldDrive(TEXT("P02"),TEXT("V01"),Ice));
    TestTrue(TEXT("Native profile"),ResolveWorldDrive(TEXT("P02"),TEXT("V02"),Native));
    TestTrue(TEXT("Native grip advantage"),Native.Grip>Ice.Grip);
    return true;
}
#endif
