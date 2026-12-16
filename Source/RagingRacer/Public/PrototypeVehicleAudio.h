#pragma once
#include "RaceAudioSynthesis.h"
#include "VehicleEffectCatalog.h"
namespace RagingRacer
{
    struct FVehicleAudioProfile
    {
        double BaseHz,Harmonic,Sub,PitchRange;
    };
    inline bool ResolveVehicleAudio(const FString& Vehicle,FVehicleAudioProfile& Out)
    {
        const FVehicleAudioProfile Profiles[]={
            {82,.26,.18,1.55},{112,.12,.08,1.30},{54,.32,.24,1.10},
            {46,.38,.28,1.00},{146,.15,.06,1.35},{198,.08,.04,.95},
            {66,.30,.22,1.20},{38,.36,.30,.90},{94,.22,.12,1.50},
            {72,.35,.18,1.70},{174,.10,.08,1.10},{124,.19,.08,1.60}
        };
        for(int32 I=0;I<12;++I)
            if(Vehicle==VehicleLoadouts[I].VehicleId){Out=Profiles[I];return true;}
        return false;
    }
    // Even base frequencies ensure an integer number of cycles in 0.5 seconds,
    // including the subharmonic (all values are multiples of two).
    inline bool MakeVehicleEngineSound(const FString& Vehicle,TArray<int16>& Out)
    {
        FVehicleAudioProfile P;
        if(!ResolveVehicleAudio(Vehicle,P))return false;
        TArray<int16> Samples;Samples.Reserve(RaceAudioSampleRate/2);
        // Use the third and fifth harmonic for differentiated engine texture.
        // All oscillators complete a whole number of cycles at the buffer seam.
        for(int32 I=0;I<RaceAudioSampleRate/2;++I)
        {
            const double A=2*PI*P.BaseHz*I/RaceAudioSampleRate;
            const double V=.48*FMath::Sin(A)+P.Harmonic*FMath::Sin(3*A)+P.Sub*FMath::Sin(5*A);
            Samples.Add(static_cast<int16>(FMath::RoundToInt(FMath::Clamp(V*.32,-1.,1.)*32767)));
        }
        Out=MoveTemp(Samples);return true;
    }
    struct FActionAudioProfile { double Hz,Sweep,Duration,Noise; };
    inline bool ResolveActionAudio(const FString& Vehicle,EActionSlot Slot,FActionAudioProfile& Out)
    {
        const auto* E=FindEffect(Vehicle,Slot);
        if(!E)return false;
        using K=EEffectKind;
        FActionAudioProfile P{180,-100,.20,.35};
        switch(E->Kind)
        {
            case K::GuidedProjectile: case K::ProjectileSalvo: P={160,-110,.22,.60};break;
            case K::PulseBeam: case K::CuttingBeam: P={820,-440,.15,.05};break;
            case K::PlasmaProjectile: case K::RotaryPlasma: P={340,-200,.20,.18};break;
            case K::CorrosiveProjectile: P={280,90,.24,.25};break;
            case K::RearKineticProjectile: case K::SpikeHazard: P={120,-60,.12,.65};break;
            case K::FreezeMine: P={640,-160,.20,.12};break;
            case K::OilHazard: case K::CorrosiveHazard: case K::SporeHazard: P={145,-80,.24,.55};break;
            case K::ProximityMine: case K::GravityMine: case K::AdhesiveMine: case K::FireHazard: P={90,-30,.18,.42};break;
            case K::EMPMine: P={660,-380,.23,.08};break;
            default:
                if(Slot==EActionSlot::Special)P={260,360,.32,.10};
                if(Slot==EActionSlot::Defense)P={460,-120,.28,.08};
                break;
        }
        // Small deterministic chassis-specific variation within each family.
        for(int32 I=0;I<12;++I)if(Vehicle==VehicleLoadouts[I].VehicleId)P.Hz+=I*7;
        Out=P;return true;
    }
    inline bool MakeVehicleActionSound(const FString& Vehicle,EActionSlot Slot,TArray<int16>& Out)
    {
        FActionAudioProfile P;
        if(!ResolveActionAudio(Vehicle,Slot,P))return false;
        const int32 Count=FMath::RoundToInt(P.Duration*RaceAudioSampleRate);
        TArray<int16> Samples;Samples.Reserve(Count);
        FRandomStream Noise(731+static_cast<int32>(Slot));
        for(int32 I=0;I<Count;++I)
        {
            const double T=double(I)/RaceAudioSampleRate,F=T/P.Duration;
            const double A=2*PI*(P.Hz*T+.5*P.Sweep*T*F);
            const double Tone=.72*FMath::Sin(A)+.18*FMath::Sin(2*A);
            const double Envelope=FMath::Min(1.,T/.008)*FMath::Square(1-F);
            const double V=((1-P.Noise)*Tone+P.Noise*Noise.FRandRange(-1,1))*Envelope*.38;
            Samples.Add(static_cast<int16>(FMath::RoundToInt(FMath::Clamp(V,-1.,1.)*32767)));
        }
        Out=MoveTemp(Samples);return true;
    }
}
