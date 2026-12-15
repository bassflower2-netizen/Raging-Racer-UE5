#include "WorldDriveTuning.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWorldDriveTuningTest,"RagingRacer.Drive.WorldSurface",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FWorldDriveTuningTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FWorldDriveProfile Sand, Ice, Cryo, CryoSand;
    TestTrue(TEXT("Sand V01"),ResolveWorldDrive(TEXT("P01"),TEXT("V01"),Sand));
    TestTrue(TEXT("Sand V02"),ResolveWorldDrive(TEXT("P01"),TEXT("V02"),CryoSand));
    TestTrue(TEXT("Ice V01"),ResolveWorldDrive(TEXT("P02"),TEXT("V01"),Ice));
    TestTrue(TEXT("Ice V02"),ResolveWorldDrive(TEXT("P02"),TEXT("V02"),Cryo));
    TestFalse(TEXT("Unknown world"),ResolveWorldDrive(TEXT("P13"),TEXT("V01"),Ice));
    TestFalse(TEXT("Unknown chassis"),ResolveWorldDrive(TEXT("P02"),TEXT("V13"),Ice));
    const FArcadeDriveTuning Base;
    const auto A=ComposeDriveTuning(Base,Sand,{});
    const auto B=ComposeDriveTuning(Base,Ice,{});
    const auto C=ComposeDriveTuning(Base,Cryo,{});
    TestEqual(TEXT("Starter baseline preserved"),A.Grip,Base.Grip);
    TestTrue(TEXT("Cryo advantage on ice"),C.Grip>B.Grip && C.Brake>B.Brake && C.Acceleration>B.Acceleration);
    TestTrue(TEXT("Sand specialist advantage"),Sand.Grip>CryoSand.Grip);
    FVehicleUpgrades Upgrades;
    Upgrades.Levels[0]=1; Upgrades.Levels[1]=1;
    const auto U=ComposeDriveTuning(Base,Ice,Upgrades);
    const auto U2=ComposeDriveTuning(Base,Ice,Upgrades);
    TestTrue(TEXT("Upgrade once"),FMath::IsNearlyEqual(U.Grip,B.Grip*1.1) && FMath::IsNearlyEqual(U.Acceleration,B.Acceleration*1.1));
    TestEqual(TEXT("Repeat no accumulation"),U.Grip,U2.Grip);
    FArcadeDriveState D1,D2,D3;
    for (int32 I=0; I<200; ++I)
    {
        D1.Step({1,0,0},A,0.01); D2.Step({1,0,0},B,0.01); D3.Step({1,0,0},C,0.01);
    }
    for (int32 I=0; I<50; ++I)
    {
        D1.Step({0,0,1},A,0.01); D2.Step({0,0,1},B,0.01); D3.Step({0,0,1},C,0.01);
    }
    TestTrue(TEXT("Ice longer braking"),D2.GetVelocity().Size()>D1.GetVelocity().Size());
    TestTrue(TEXT("Cryo brakes better on ice"),D3.GetVelocity().Size()<D2.GetVelocity().Size());
    FWorldDriveProfile BogViper,BogCryo,BogMire;
    TestTrue(TEXT("Bog V01"),ResolveWorldDrive(TEXT("P03"),TEXT("V01"),BogViper));
    TestTrue(TEXT("Bog V02"),ResolveWorldDrive(TEXT("P03"),TEXT("V02"),BogCryo));
    TestTrue(TEXT("Bog V03"),ResolveWorldDrive(TEXT("P03"),TEXT("V03"),BogMire));
    const auto M=ComposeDriveTuning(Base,BogMire,{});
    const auto V=ComposeDriveTuning(Base,BogViper,{});
    const auto K=ComposeDriveTuning(Base,BogCryo,{});
    TestTrue(TEXT("Mire traction advantage"),M.Grip>V.Grip && M.Grip>K.Grip);
    TestTrue(TEXT("Mire speed advantage"),M.MaxSpeed>V.MaxSpeed && M.MaxSpeed>K.MaxSpeed);
    TestTrue(TEXT("Mud drag"),V.Coast>Base.Coast && V.Acceleration<Base.Acceleration);
    const auto Boost=ComposeDriveTuning(Base,ApplyMudResistance(BogMire,true),{});
    TestTrue(TEXT("MudSurge restores mobility"),Boost.MaxSpeed>M.MaxSpeed && Boost.Coast<M.Coast);
    TestEqual(TEXT("Base profile not mutated"),BogMire.MaxSpeed,0.90);
    TestEqual(TEXT("No effect off mud"),ApplyMudResistance(Ice,true).Grip,Ice.Grip);
    FWorldDriveProfile Magma,HotViper,HotCryo,HotMire;
    TestTrue(TEXT("Vulcanis Magma"),ResolveWorldDrive(TEXT("P04"),TEXT("V04"),Magma));
    TestTrue(TEXT("Vulcanis Viper"),ResolveWorldDrive(TEXT("P04"),TEXT("V01"),HotViper));
    TestTrue(TEXT("Vulcanis Cryo"),ResolveWorldDrive(TEXT("P04"),TEXT("V02"),HotCryo));
    TestTrue(TEXT("Vulcanis Mire"),ResolveWorldDrive(TEXT("P04"),TEXT("V03"),HotMire));
    TestTrue(TEXT("Magma grip advantage"),Magma.Grip>HotViper.Grip && Magma.Grip>HotCryo.Grip && Magma.Grip>HotMire.Grip);
    TestTrue(TEXT("Magma heat resistance"),Magma.HeatExposure<HotViper.HeatExposure && Magma.HeatExposure<HotCryo.HeatExposure && Magma.HeatExposure<HotMire.HeatExposure);
    for (int32 W=1; W<=12; ++W)
        for (int32 Car=1; Car<=12; ++Car)
        {
            FWorldDriveProfile Pair;
            TestTrue(TEXT("All 144 pairs"),ResolveWorldDrive(FString::Printf(TEXT("P%02d"),W),FString::Printf(TEXT("V%02d"),Car),Pair));
            TestTrue(TEXT("Positive finite tuning"),FMath::IsFinite(Pair.Grip) && Pair.Grip>0 && Pair.Brake>0 && Pair.Acceleration>0 && Pair.MaxSpeed>0 && Pair.Coast>0);
        }
    FWorldDriveProfile Hydro,Land;
    ResolveWorldDrive(TEXT("P05"),TEXT("V05"),Hydro);
    ResolveWorldDrive(TEXT("P05"),TEXT("V01"),Land);
    const auto Shallow=ApplyWaterSurface(Land,TEXT("V01"),1);
    const auto Deep=ApplyWaterSurface(Land,TEXT("V01"),2);
    const auto HydroDeep=ApplyWaterSurface(Hydro,TEXT("V05"),2);
    TestTrue(TEXT("Deep water slower"),Deep.MaxSpeed<Shallow.MaxSpeed);
    TestTrue(TEXT("Hydro advantage"),HydroDeep.MaxSpeed>Deep.MaxSpeed && HydroDeep.Grip>Deep.Grip);
    TestEqual(TEXT("Dry profile restored"),ApplyWaterSurface(Land,TEXT("V01"),0).MaxSpeed,Land.MaxSpeed);
    FWorldDriveProfile Gale,Viper;
    ResolveWorldDrive(TEXT("P06"),TEXT("V06"),Gale);
    ResolveWorldDrive(TEXT("P06"),TEXT("V01"),Viper);
    TestTrue(TEXT("Gale wind advantage"),Gale.WindExposure<Viper.WindExposure);
    TestTrue(TEXT("Gale grip advantage"),Gale.Grip>Viper.Grip);
    FWorldDriveProfile Acid,Standard;
    ResolveWorldDrive(TEXT("P07"),TEXT("V07"),Acid);
    ResolveWorldDrive(TEXT("P07"),TEXT("V01"),Standard);
    TestTrue(TEXT("Acid resistance"),Acid.CorrosionExposure<Standard.CorrosionExposure);
    TestTrue(TEXT("Acid grip"),Acid.Grip>Standard.Grip);
    FWorldDriveProfile Titan,Ordinary;
    ResolveWorldDrive(TEXT("P08"),TEXT("V08"),Titan);
    ResolveWorldDrive(TEXT("P08"),TEXT("V01"),Ordinary);
    TestTrue(TEXT("Titan gravity stability"),Titan.GravityExposure<Ordinary.GravityExposure);
    return true;
}
#endif
