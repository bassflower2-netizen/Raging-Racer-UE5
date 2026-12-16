#include "CombatHUDReadout.h"
#include "VehicleEffectState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FActionHUDStateTest,"RagingRacer.Combat.ActionHUDState",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FActionHUDStateTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FVehicleEffectState Effects;
    TestTrue(TEXT("Initialize"),Effects.Initialize(TEXT("V02")));
    TestTrue(TEXT("Activate defense"),Effects.Start(EActionSlot::Defense,FEffectContext{}));
    Effects.Advance(1.);
    const double Remaining=Effects.GetRemaining(EActionSlot::Defense);
    TestEqual(TEXT("Actual effect seconds"),Remaining,2.);
    TestTrue(TEXT("Active despite final charge spent"),FCombatHUDReadout::Status(true,false,0,5.,Remaining)==EActionHUDStatus::EffectActive);
    TestTrue(TEXT("EMP priority"),FCombatHUDReadout::Status(true,true,0,5.,Remaining)==EActionHUDStatus::Disabled);
    Effects.ConsumeSingleHitGuard();
    TestEqual(TEXT("Guard consumed"),Effects.GetRemaining(EActionSlot::Defense),0.);
    TestTrue(TEXT("No false active"),FCombatHUDReadout::Status(true,false,0,5.,0.)==EActionHUDStatus::Empty);
    TestTrue(TEXT("Context blocked"),FCombatHUDReadout::Status(true,false,1,0.,0.,false)==EActionHUDStatus::ContextBlocked);
    TestTrue(TEXT("Cooldown priority"),FCombatHUDReadout::Status(true,false,1,2.,0.,false)==EActionHUDStatus::Cooling);
    FActionRejectAudioCadence Cadence;
    ERaceSound Cue=ERaceSound::Engine;
    TestFalse(TEXT("Accepted has own audio"),Cadence.TryCue(EActionAttemptNotice::Accepted,0.,Cue));
    TestTrue(TEXT("Empty cue"),Cadence.TryCue(EActionAttemptNotice::Empty,0.,Cue)&&Cue==ERaceSound::ActionEmpty);
    TestFalse(TEXT("Simultaneous rejection suppressed"),Cadence.TryCue(EActionAttemptNotice::Placement,0.,Cue));
    TestTrue(TEXT("Blocked cue"),Cadence.TryCue(EActionAttemptNotice::EMP,.25,Cue)&&Cue==ERaceSound::ActionBlocked);
    Cadence.Clear();
    TestTrue(TEXT("Lifecycle reset"),Cadence.TryCue(EActionAttemptNotice::Context,.25,Cue));
    TArray<int16> Empty,Blocked;
    TestTrue(TEXT("Synthesize both"),MakeRaceSound(ERaceSound::ActionEmpty,Empty)&&MakeRaceSound(ERaceSound::ActionBlocked,Blocked));
    TestTrue(TEXT("Distinct finite-length PCM"),Empty.Num()==2400&&Blocked.Num()==3360);
    FActionAttemptNotices Attempts;
    Attempts.Record(EActionSlot::Forward,EActionAttemptNotice::Accepted,2.);
    Attempts.Record(EActionSlot::Rear,EActionAttemptNotice::Placement,2.25);
    TestTrue(TEXT("Independent notices"),Attempts.Read(EActionSlot::Forward,2.5)==EActionAttemptNotice::Accepted&&
        Attempts.Read(EActionSlot::Rear,2.5)==EActionAttemptNotice::Placement);
    TestTrue(TEXT("Expiry"),Attempts.Read(EActionSlot::Forward,3.)==EActionAttemptNotice::None);
    TestTrue(TEXT("Placement rejection"),ReadRejectedActionNotice(EActionHUDStatus::Available,true)==EActionAttemptNotice::Placement);
    TestTrue(TEXT("Unknown rejection"),ReadRejectedActionNotice(EActionHUDStatus::Available,false)==EActionAttemptNotice::Rejected);
    Attempts.Clear();
    TestTrue(TEXT("Clear"),Attempts.Read(EActionSlot::Rear,3.)==EActionAttemptNotice::None);
    return true;
}
#endif
