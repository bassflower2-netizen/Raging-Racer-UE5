#include "CombatCueState.h"
#include "PlayerHazardWarning.h"
#include "IncomingProjectile.h"
#include "PrototypeCombatVisual.h"
#include "PrototypeHazardVisual.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatCueStateTest,"RagingRacer.UI.CombatCueState",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCombatCueStateTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FPlayerHazardWarning Warning;
    const auto Clear=[](const FVector&){return true;};
    const FVector Player(0.,0.,GaleDeckZ),Speed(1000.,0.,0.),Mine(900.,0.,GaleDeckZ);
    TestFalse(TEXT("No stale threat"),Warning.IsVisible());
    TestTrue(TEXT("Approaching mine"),Warning.Consider(Mine,200.,1.,Player,Speed,Clear));
    TestTrue(TEXT("Unhurried warning"),FMath::IsNearlyEqual(Warning.ContactSeconds,.7)&&!Warning.IsUrgent());
    TestFalse(TEXT("Closer behind wall"),Warning.Consider(Mine,200.,1.,Player,Speed*3.,
        [](const FVector&){return false;}));
    TestTrue(TEXT("Soonest visible contact"),Warning.Consider(Mine,200.,1.,Player,Speed*3.,Clear)&&Warning.IsUrgent());
    Warning={};
    TestFalse(TEXT("Turn away"),Warning.Consider(Mine,200.,1.,Player,-Speed,Clear));
    TestFalse(TEXT("Gone before arrival"),Warning.Consider(Mine,200.,HazardLifetime-.5,Player,Speed,Clear));
    TestFalse(TEXT("New sample cleared"),Warning.IsVisible());
    FProjectileThreatPath Path{};
    FIncomingProjectile Shot;
    const FVector East(1.,0.,0.);
    Path.Points[0]=Player;
    Path.Points[1]=Mine;
    Path.ImpactForward=East;
    Path.ContactSeconds=.2;
    Path.Count=1;
    TestFalse(TEXT("Blocked rocket"),Shot.Consider(Path,East,EDamageKind::Projectile,true,
        [](const FVector&,const FVector&){return false;}));
    TestTrue(TEXT("Clear guided shot"),Shot.Consider(Path,East,EDamageKind::Projectile,true,
        [](const FVector&,const FVector&){return true;}));
    TestTrue(TEXT("Incoming from behind"),Shot.IsVisible()&&Shot.Guided&&Shot.Direction==EHitDirection::Rear);
    FIncomingVolley Volley;
    const auto Unblocked=[](const FVector&,const FVector&){return true;};
    TestTrue(TEXT("Volley rear"),Volley.Consider(Path,East,EDamageKind::Projectile,true,Unblocked));
    Path.ImpactForward=-East;
    Path.ContactSeconds=.1;
    Path.Points[0]=Mine;
    Path.Points[1]=Player;
    TestTrue(TEXT("Volley front"),Volley.Consider(Path,East,EDamageKind::Projectile,false,Unblocked));
    int32 Indices[2];
    FVector Points[2];
    const auto Project=[](const FVector& Side,FVector& Screen){Screen=Side*100.;return true;};
    if(TestEqual(TEXT("Two opposite warning markers"),Volley.Select(FVector::ZeroVector,Project,Indices,Points),2))
        TestTrue(TEXT("Rear lock retained"),Points[0].X>0.&&Points[1].X<0.&&Volley.Sectors[Indices[1]].Guided);
    FIncomingMarker Marker;
    TestTrue(TEXT("Screen projection"),MakeIncomingMarker(FVector(500.,500.,0.),FVector(300.,500.,0.),1.,.2,Marker));
    TestTrue(TEXT("Left impact marker points inward"),Marker.Left.X<Marker.Tip.X&&Marker.Tip.X<500.);
    FCombatCueState Cue;
    double Progress=0;
    TestFalse(TEXT("Initially inactive"),Cue.Sample(0,Progress));
    TestTrue(TEXT("Hit begins"),Cue.Begin(ECombatCue::Hit,FVector(1,2,3),1));
    TestFalse(TEXT("Continuous damage does not refresh cue"),Cue.Begin(ECombatCue::Hit,FVector(4,5,6),1.1));
    TestTrue(TEXT("Original position retained"),Cue.Position.Equals(FVector(1,2,3)));
    TestTrue(TEXT("Halfway through hit"),Cue.Sample(1.11,Progress)&&FMath::IsNearlyEqual(Progress,.5));
    TestTrue(TEXT("Destruction supersedes hit"),Cue.Begin(ECombatCue::Destruction,FVector(7,8,9),1.15));
    TestFalse(TEXT("Damage cannot overwrite destruction"),Cue.Begin(ECombatCue::Hit,FVector::ZeroVector,1.2));
    TestFalse(TEXT("Expired destruction"),Cue.Sample(2,Progress));
    TestTrue(TEXT("Respawn at new cue time"),Cue.Begin(ECombatCue::Respawn,FVector(7,8,9),2.15));
    TestFalse(TEXT("Invalid time rejected"),Cue.Begin(ECombatCue::Hit,FVector::ZeroVector,-1));
    TestTrue(TEXT("Respawn retained"),Cue.Kind==ECombatCue::Respawn);
    Cue.Clear();
    TestFalse(TEXT("Race reset clears presentation"),Cue.Sample(2.2,Progress));
    FDestructionWave Early,Late;
    TestTrue(TEXT("First wave starts"),SampleDestructionWave(0.,0,Early));
    TestFalse(TEXT("Second wave delayed"),SampleDestructionWave(.1,1,Late));
    TestTrue(TEXT("Second wave expands"),SampleDestructionWave(.6,1,Late)&&Late.Radius>35.);
    TestFalse(TEXT("Waves expire"),SampleDestructionWave(1.,0,Early));
    for(int32 I=0;I<9;++I)
    {
        FProjectileVisualProfile P;
        if(TestTrue(TEXT("Projectile profile"),ResolveProjectileVisual(static_cast<EProjectileProfile>(I),P)))
        {
            const double Pulse=ProjectileVisualPulse(P,.11);
            TestTrue(TEXT("Bounded core pulse"),Pulse>=.82-.000001&&Pulse<=1.18+.000001);
        }
    }
    for(int32 I=0;I<11;++I)
    {
        FHazardVisualProfile P;
        if(TestTrue(TEXT("Hazard profile"),ResolveHazardVisual(static_cast<EHazardProfile>(I),P)))
        {
            FHazardVisualPose Before,After;
            TestTrue(TEXT("Arming cue"),SampleHazardVisual(P,0.,.5,Before)&&SampleHazardVisual(P,.5,.5,After)&&Before.AccentSize.X<After.AccentSize.X);
            TestTrue(TEXT("Finite cosmetic pose"),!After.AccentSize.ContainsNaN()&&!After.AccentOffset.ContainsNaN());
        }
    }
    return true;
}
#endif
