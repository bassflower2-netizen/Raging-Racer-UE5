#include "RaceAudioSynthesis.h"
#include "RaceAnnouncementState.h"
#include "PrototypeDrivingAudio.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceAudioSynthesisTest,"RagingRacer.Audio.OriginalPCM",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRaceAudioSynthesisTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TArray<int16> A,B;
    TestFalse(TEXT("Unknown sound rejected"),MakeRaceSound(static_cast<ERaceSound>(255),A));
    for(int32 I=0;I<RaceSoundCount;++I)
    {
        const auto Sound=static_cast<ERaceSound>(I);
        if(!TestTrue(TEXT("Sound generated"),MakeRaceSound(Sound,A)))return false;
        TestTrue(TEXT("Short bounded buffer"),A.Num()>0&&A.Num()<=RaceAudioSampleRate);
        TestTrue(TEXT("Deterministic"),MakeRaceSound(Sound,B)&&A==B);
        int32 Peak=0;
        for(int16 Sample:A)Peak=FMath::Max(Peak,FMath::Abs(static_cast<int32>(Sample)));
        TestTrue(TEXT("Audible and headroom retained"),Peak>100&&Peak<16384);
        if(Sound!=ERaceSound::Engine)
            TestTrue(TEXT("Faded endpoints"),FMath::Abs(static_cast<int32>(A[0]))<10&&FMath::Abs(static_cast<int32>(A.Last()))<10);
        else
            TestEqual(TEXT("Half-second engine loop"),A.Num(),RaceAudioSampleRate/2);
    }
    FDriveAudioLoad Load;
    for(int32 I=0;I<10;++I)AdvanceDriveAudioLoad(Load,{1,0,0},.02);
    TestTrue(TEXT("Throttle changes engine pitch"),DriveEnginePitch(.5,1.5,Load)>DriveEnginePitch(.5,1.5,{}));
    ERaceSound SurfaceCue;double Strength=0;
    TestTrue(TEXT("Water cue"),SelectSurfaceSound(TEXT("P05"),TEXT("V05"),false,false,2,true,1200,0,0,SurfaceCue,Strength)&&SurfaceCue==ERaceSound::Water);
    TestFalse(TEXT("No lunar exterior contact cue"),SelectSurfaceSound(TEXT("P11"),TEXT("V11"),false,false,0,true,1200,300,1,SurfaceCue,Strength));
    FRaceDirectorState Race;
    const auto Player=FGuid::NewGuid(),Rival=FGuid::NewGuid();
    FRaceAnnouncementState State;
    ERaceSound Cue=ERaceSound::Engine;
    TestTrue(TEXT("Begin"),Race.Begin({Player,Rival},Player,2,2,0));
    TestFalse(TEXT("No false initial rank cue"),State.Sample(Race,Player,2,2,Cue));
    Race.Advance(2);Race.Cross(Player,0,true,true);
    Race.Advance(2);Race.Cross(Player,1,true,true);
    Race.Advance(2);Race.Cross(Player,0,true,true);
    TestTrue(TEXT("Final lap announcement"),State.Sample(Race,Player,2,2,Cue)&&Cue==ERaceSound::FinalLap);
    TestFalse(TEXT("Final lap once"),State.Sample(Race,Player,2,2,Cue));
    Race.Advance(2);Race.Cross(Player,1,true,true);
    Race.Advance(2);Race.Cross(Player,0,true,true);
    TestTrue(TEXT("Victory only after confirmed finish"),ReadFinishAnnouncement(Race,Player,Cue)&&Cue==ERaceSound::Victory);
    return true;
}
#endif
