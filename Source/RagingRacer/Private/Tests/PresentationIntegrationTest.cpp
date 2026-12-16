#include "RaceHUDPresentation.h"
#include "PrototypeCameraState.h"
#include "MenuChassisPreview.h"
#include "MenuLoadoutDetails.h"
#include "MenuCatalogStrip.h"
#include "MenuVehiclePerformance.h"
#include "PrototypeVehicleAudio.h"
#include "PrototypeWorldAudio.h"
#include "PrototypeSpatialAudio.h"
#include "PrototypeCombatVisual.h"
#include "PrototypeGroundVisual.h"
#include "PrototypeWeather.h"
#include "DefinedWorldCatalog.h"
#include "PrototypeWorldScenery.h"
#include "PrototypeSceneryMotion.h"
#include "PrototypeWorldLighting.h"
#include "PrototypeTrackFinish.h"
#include "LocalMusicPlaylist.h"
#include "DemoMenuState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPresentationIntegrationTest,"RagingRacer.Presentation.NativeValueTypes",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FPresentationIntegrationTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FMenuVehiclePerformance Stock,Improved;
    FVehicleUpgrades Current,Next;
    TestTrue(TEXT("Stock menu values"),ReadMenuVehiclePerformance(TEXT("P02"),TEXT("V02"),TEXT("D02"),Current,Stock));
    TestTrue(TEXT("Preview next engine tier"),PreviewNextUpgrade(Current,EUpgradeCategory::Engine,Next));
    TestTrue(TEXT("Next tier menu values"),ReadMenuVehiclePerformance(TEXT("P02"),TEXT("V02"),TEXT("D02"),Next,Improved));
    TestTrue(TEXT("Engine preview matches simulation"),FMath::IsNearlyEqual(Improved.SpeedKmh,Stock.SpeedKmh*1.1,.000001));
    TestEqual(TEXT("Preview does not mutate levels"),int32(Current.Levels[0]),0);
    const auto Goal=ReadQualificationGoal(24);
    TestTrue(TEXT("Qualification goal"),Goal.Remaining==26&&Goal.Races[0]==3&&Goal.Races[1]==3&&Goal.Races[2]==4);
    TestEqual(TEXT("Qualified goal"),ReadQualificationGoal(55).Remaining,0);
    TArray<FCareerOverviewRow> CatalogRows;
    for(int32 I=0;I<12;++I)CatalogRows.Add(MakeCareerOverviewRow(I==0?50:0,I<3,I<2));
    TArray<FMenuCatalogCell> CatalogCells;
    if(TestTrue(TEXT("Catalog strip"),BuildMenuCatalogStrip(CatalogRows,EMenuCatalogKind::Vehicle,2,CatalogCells)))
    {
        TestTrue(TEXT("Ownership and purchase availability"),CatalogCells.Num()==12&&
            CatalogCells[0].State==EMenuCatalogState::Owned&&CatalogCells[2].State==EMenuCatalogState::Available&&
            CatalogCells[2].Selected&&CatalogCells[3].State==EMenuCatalogState::Locked);
    }
    const FIntPoint Sizes[]={FIntPoint(960,540),FIntPoint(1280,720),FIntPoint(1920,1080),FIntPoint(3440,1440),FIntPoint(1024,768),FIntPoint(3840,2160)};
    for(const auto& Size:Sizes)
    {
        const auto L=FGreyboxHUDLayout::Resolve(Size.X,Size.Y,0);
        const auto R=FRaceHUDPresentation::Build(L);
        const FRaceHUDRect Rects[]={R.Race,R.Map,R.Checkpoint,R.Conditions,R.Timing,R.Standings,R.Credits,R.Banner,R.Actions[0],R.Actions[1],R.Actions[2],R.Actions[3]};
        for(int32 I=0;I<12;++I)
        {
            TestTrue(TEXT("HUD fits viewport"),Rects[I].Fits(L.Width,L.Height));
            for(int32 J=0;J<I;++J)TestFalse(TEXT("HUD panels do not overlap"),Rects[I].Overlaps(Rects[J]));
        }
    }
    for(int32 I=0;I<12;++I)
    {
        const FString V=VehicleLoadouts[I].VehicleId,W=FString::Printf(TEXT("P%02d"),I+1);
        TArray<FMenuChassisPart> Parts;
        TestTrue(TEXT("Catalog chassis preview"),BuildMenuChassisPreview(V,Parts));
        TestTrue(TEXT("Preview bounded"),Parts.Num()>0&&Parts.Num()<=PrototypeChassisPartLimit);
        FPrototypeChassis Chassis;
        TestTrue(TEXT("Chassis geometry"),BuildPrototypeChassis(V,Chassis));
        FChassisFinishProfile Finish;
        TestTrue(TEXT("Vehicle finish profile"),ResolveChassisFinishProfile(V,Finish));
        int32 Heads=0,Tails=0,Wheels=0,Hubs=0,Tracks=0,Plates=0;
        for(const auto& P:Chassis.Parts)
        {
            const auto Material=ChassisPartFinish(Chassis,Finish,P.Color);
            TestTrue(TEXT("Bounded finish"),!Material.Tint.ContainsNaN()&&Material.Roughness>=0&&Material.Roughness<=1&&Material.Metallic>=0&&Material.Metallic<=1);
            Heads+=P.Role==EChassisRole::Headlamp;Tails+=P.Role==EChassisRole::Taillamp;
            Wheels+=P.Role==EChassisRole::Wheel;Hubs+=P.Role==EChassisRole::WheelHub;
            Tracks+=P.Role==EChassisRole::Track;Plates+=P.Role==EChassisRole::TrackPlate;
        }
        TestTrue(TEXT("Detail geometry parity"),Heads==2&&Tails==2&&Wheels==Hubs&&Tracks==Plates);
        for(int32 K=0;K<6;++K)
        {
            FDriverAttributeBar B;
            TestTrue(TEXT("Driver attribute"),DriverAttributeAt(DriverProfiles[I],K,B));
            TestTrue(TEXT("Signed bar fits"),B.Start>=0&&B.Start+B.Width<=1);
        }
        FTrackDefinition Definition;
        FTrackRoadPlan Road;
        FWorldScenery Scenery;
        if(!TestTrue(TEXT("Defined world"),ResolveDefinedWorld(W,Definition)) ||
            !TestTrue(TEXT("Road geometry"),BuildTrackRoadPlan(Definition,Road)) ||
            !TestTrue(TEXT("World scenery"),BuildPrototypeWorldScenery(W,Definition,Road,Scenery)))return false;
        FWorldLightProfile Light;
        FWorldLightAccent Accent;
        if(TestTrue(TEXT("World light accent"),ResolveWorldLighting(W,Light)&&ResolveWorldLightAccent(W,Accent)))
        {
            for(int32 J=0;J<WorldFillCount;++J)
            {
                const double Intensity=WorldFillIntensity(Light,Accent,J,5.);
                TestTrue(TEXT("Bounded accent intensity"),Intensity>=Light.FillIntensity*.92-.00001&&Intensity<=Light.FillIntensity*1.08+.00001);
                TestTrue(TEXT("Valid accent tint"),!WorldFillTint(Light,Accent,J).ContainsNaN());
                if(I==10)TestEqual(TEXT("Static lunar lighting"),Intensity,Light.FillIntensity);
            }
        }
        FWeatherProfile Weather;
        if(TestTrue(TEXT("World weather profile"),ResolvePrototypeWeather(W,Weather)))
        {
            for(int32 J=0;J<Weather.Count;++J)
            {
                FWeatherParticlePose Pose;
                if(TestTrue(TEXT("Weather pose"),SampleWeatherPose(Weather,J,12.5,FVector(1000,2000,120),Pose)))
                    TestTrue(TEXT("Finite bounded weather shape"),!Pose.Direction.ContainsNaN()&&!Pose.Size.ContainsNaN()&&
                        Pose.Size.X>0&&Pose.Size.X<=55&&Pose.Size.Y>0&&Pose.Size.Z>0);
            }
            if(I==10)TestEqual(TEXT("No lunar weather"),Weather.Count,0);
        }
        FTrackFinishProfile TrackFinish;
        TArray<FSurfaceAccent> SurfaceAccents;
        TestTrue(TEXT("World surface profile"),ResolveTrackFinish(W,TrackFinish));
        TestTrue(TEXT("Bounded surface details"),BuildSurfaceAccents(Definition,Road,DefinedWorldZones(W),TrackFinish,SurfaceAccents)&&
            SurfaceAccents.Num()>0&&SurfaceAccents.Num()<=SurfaceAccentLimit);
        TArray<FSceneryMotion> SceneryMotion;
        TestTrue(TEXT("Scenery motion plan"),BuildSceneryMotionPlan(Scenery,SceneryMotion));
        TestTrue(TEXT("Bounded animated scenery"),SceneryMotion.Num()<=SceneryMotionLimit);
        for(const auto& Motion:SceneryMotion)
        {
            FSceneryPart Pose;
            if(TestTrue(TEXT("Animated scenery pose"),SampleSceneryMotion(Motion,4.,Pose)))
                TestTrue(TEXT("Animated footprint remains clear"),ClearsSceneryRoad(Road,Pose));
        }
        int32 Landmarks=0;
        for(const auto& P:Scenery.Parts)
        {
            if(P.Landmark)++Landmarks;
            TestTrue(TEXT("Scenery clears road"),ClearsSceneryRoad(Road,P));
        }
        TestTrue(TEXT("Landmark budget"),Landmarks>0&&Landmarks<=LandmarkPartLimit&&Scenery.Parts.Num()<=SceneryPartLimit);
        TArray<int16> PCM;
        TestTrue(TEXT("Engine PCM"),MakeVehicleEngineSound(V,PCM));
        TestEqual(TEXT("Engine sample count"),PCM.Num(),RaceAudioSampleRate/2);
        for(int32 K=0;K<4;++K)
        {
            const auto Slot=static_cast<EActionSlot>(K);
            FMenuActionDetail D;
            TestTrue(TEXT("Loadout details"),ResolveMenuActionDetail(V,Slot,D));
            TestEqual(TEXT("Catalog action identity"),FString(D.Name),FString(ActionId(VehicleLoadouts[I],Slot)));
            TestTrue(TEXT("Action PCM"),MakeVehicleActionSound(V,Slot,PCM));
            TestTrue(TEXT("Action PCM bounded"),PCM.Num()>0&&PCM.Num()<=RaceAudioSampleRate);
        }
        TestTrue(TEXT("World ambient PCM"),MakeWorldAmbientSound(W,PCM));
        TestEqual(TEXT("World sample count"),PCM.Num(),I==10?0:WorldAudioSamples);
    }
    FRacerProgress TimingProgress;
    TimingProgress.LapStartedAt=20;
    TimingProgress.LapTimes={11.,9.};
    const auto Timing=ReadLapHUDTiming(&TimingProgress,23.);
    TestTrue(TEXT("Live and historical lap timing"),Timing.Current==3&&Timing.Last==9&&Timing.Best==9&&Timing.HasDelta&&Timing.Delta==-2);
    FRaceHUDRankCue Cue;
    const auto RaceKey=FGuid::NewGuid();
    TestEqual(TEXT("Initial rank is neutral"),Cue.Sample(RaceKey,4,4,0,true),0);
    TestEqual(TEXT("Gained positions"),Cue.Sample(RaceKey,2,4,1,true),2);
    TestEqual(TEXT("Cue expires"),Cue.Sample(RaceKey,2,4,3,true),0);
    FRaceDirectorState StandingsRace;
    const auto A=FGuid::NewGuid(),B=FGuid::NewGuid(),C=FGuid::NewGuid(),D=FGuid::NewGuid();
    const TArray<FGuid> Grid={A,B,C,D};
    TArray<FRaceStandingRow> Rows;
    TestTrue(TEXT("Standings fixture"),StandingsRace.Begin(Grid,A,2,3,3));
    TestTrue(TEXT("Countdown signal"),ReadRaceHUDSignal(StandingsRace,StandingsRace.Find(A),3)==ERaceHUDSignal::Countdown);
    StandingsRace.Advance(3);
    TestTrue(TEXT("Green signal"),ReadRaceHUDSignal(StandingsRace,StandingsRace.Find(A),3)==ERaceHUDSignal::Go);
    TestTrue(TEXT("Rival crosses first"),StandingsRace.Cross(B,0,true,true));
    TestTrue(TEXT("Authoritative standings"),BuildHUDStandings(StandingsRace,Grid,3,Rows)&&Rows.Num()==4&&Rows[0].Slot==1);
    FPrototypeCameraState CameraState;
    for(int32 I=0;I<100;++I)CameraState.Advance(FVector(3000,0,0),.02);
    TestTrue(TEXT("Bounded high speed FOV"),CameraState.GetFieldOfView()>95.99&&CameraState.GetFieldOfView()<=96.000001);
    CameraState.NotifyImpact(.25);
    TestTrue(TEXT("Impact accent bounded"),CameraState.GetImpact()>.7&&CameraState.GetImpact()<=1);
    for(int32 I=0;I<20;++I)CameraState.Advance(FVector::ZeroVector,.02);
    TestEqual(TEXT("Impact accent expires"),CameraState.GetImpact(),0.);
    CameraState.Reset();
    TestEqual(TEXT("Reset FOV"),CameraState.GetFieldOfView(),90.);
    FDemoMenuState Menu;
    TestTrue(TEXT("Legacy mixer migration"),Menu.DecodeSettings(TEXT("1,1,60,0,1,0")));
    Menu.AudioMix.Set(0,30);
    FDemoMenuState Reloaded;
    TestTrue(TEXT("Mixer round trip"),Reloaded.DecodeSettings(Menu.EncodeSettings()));
    TestEqual(TEXT("Engine channel retained"),Reloaded.AudioMix.Get(0),30);
    TestEqual(TEXT("Effects unaffected"),Reloaded.AudioMix.Get(1),100);
    FMusicWaveInfo Music;
    TArray<uint8> Invalid;
    TestFalse(TEXT("Empty wave rejected"),ParseLocalMusicWave(Invalid,Music));
    TestEqual(TEXT("Playlist wrap"),NextLocalMusicIndex(5,6),0);
    return true;
}
#endif
