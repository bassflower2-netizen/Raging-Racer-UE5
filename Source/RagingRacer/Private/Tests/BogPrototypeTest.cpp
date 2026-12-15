#include "DefinedWorldCatalog.h"
#include "DefinedSurfaceTuning.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBogPrototypeTest,"RagingRacer.Track.BogPrototype",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FBogPrototypeTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FTrackDefinition D;
    if(!TestTrue(TEXT("Bog geometry"),ResolveDefinedWorld(TEXT("P03"),D)))return false;
    TestEqual(TEXT("Nine segments"),D.GetNodes().Num(),9);
    TestEqual(TEXT("Eight gates"),D.GetGateCount(),8);
    FTrackRoadPlan Road;
    if(!BuildTrackRoadPlan(D,Road))return false;
    const auto Zones=DefinedWorldZones(TEXT("P03"));
    TestTrue(TEXT("Mud intervals valid"),ValidateDefinedZones(D,Zones));
    FVector P,F;double W;
    D.Sample(13000,P,F,W);
    TestTrue(TEXT("Mud membership"),IsDefinedMud(D,Road,Zones,P));
    D.Sample(2000,P,F,W);
    TestFalse(TEXT("Grid clear"),IsDefinedMud(D,Road,Zones,P));
    FWorldDriveProfile Base,Native;
    if(!ResolveWorldDrive(TEXT("P03"),TEXT("V01"),Base)||!ResolveWorldDrive(TEXT("P03"),TEXT("V03"),Native))return false;
    const auto Mud=ApplyDefinedSurface(Base,TEXT("V01"),false,true);
    const auto NativeMud=ApplyDefinedSurface(Native,TEXT("V03"),false,true);
    TestTrue(TEXT("Mud slows"),Mud.Acceleration<Base.Acceleration&&Mud.MaxSpeed<Base.MaxSpeed&&Mud.Coast>Base.Coast);
    TestTrue(TEXT("Native penalty smaller"),NativeMud.Grip/Native.Grip>Mud.Grip/Base.Grip);
    const auto Surge=ApplyMudResistance(NativeMud,true);
    TestTrue(TEXT("MudSurge offsets resistance"),Surge.Grip>=1&&Surge.Acceleration>=1&&Surge.MaxSpeed>=1);
    TestEqual(TEXT("Exit restores base"),ApplyDefinedSurface(Base,TEXT("V01"),false,false).Grip,Base.Grip);
    for(int32 Seed=0;Seed<64;++Seed)
        TestEqual(TEXT("Twelve pickups"),MakeDefinedPickupLayout(D,Seed).Num(),12);
    return true;
}
#endif
