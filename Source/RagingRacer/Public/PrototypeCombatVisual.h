#pragma once
#include "CombatDispatch.h"
#include "CombatCueState.h"
namespace RagingRacer
{
    struct FProjectileVisualProfile { FVector Color; double Width; double Pulse=0,Period=.25; };
    inline bool ResolveProjectileVisual(EProjectileProfile Profile,FProjectileVisualProfile& Out)
    {
        const FProjectileVisualProfile Profiles[]={
            {{1,.57,.18},9,.06,.24},{{.64,.42,1},22,.18,.38},{{1,.30,.08},12,.08,.28},
            {{.20,.68,1},8,.12,.20},{{.83,.88,.95},4,0,.25},{{.40,1,.12},13,.16,.42},
            {{1,.72,.26},18,.08,.32},{{1,.38,.16},7,.06,.22},{{.30,.85,1},15,.15,.30}
        };
        const int32 I=static_cast<int32>(Profile);
        if(I<0||I>=9)return false;
        Out=Profiles[I];return true;
    }
    // Cosmetic envelope only. Neither projectile sweep radius nor travel
    // direction depends on the marker or its trail.
    inline double ProjectileVisualPulse(const FProjectileVisualProfile& P,double Age)
    {
        if(!FMath::IsFinite(Age)||Age<0||!FMath::IsFinite(P.Period)||P.Period<.15||
            !FMath::IsFinite(P.Pulse))return 1.;
        return 1.+FMath::Clamp(P.Pulse,0.,.18)*FMath::Sin(2*PI*FMath::Fmod(Age,P.Period)/P.Period);
    }
    inline constexpr int32 ProjectileTrailSegments=3;
    inline double ProjectileTrailWidth(const FProjectileVisualProfile& P,double Age,int32 Index,double Width)
    {
        if(Index<0||Index>=ProjectileTrailSegments||!FMath::IsFinite(Width)||Width<=0)return 0.;
        return Width*(.85+.15*ProjectileVisualPulse(P,FMath::Max(0.,Age-Index*.025)));
    }
    struct FTrailSegment { FVector A,B; double Width; };
    // Small rolling history of committed samples. Never predicts beyond the
    // projectile, never spawns hit events, and drops history on a discontinuity.
    class FProjectileTrailState
    {
        FVector Points[ProjectileTrailSegments+1]={FVector::ZeroVector,FVector::ZeroVector,FVector::ZeroVector,FVector::ZeroVector};
        int32 Count=0;
        double Accumulator=0;
    public:
        void Reset(const FVector& P)
        {Count=P.ContainsNaN()?0:1;Points[0]=P;Accumulator=0;}
        bool Advance(const FVector& P,double Seconds)
        {
            if(P.ContainsNaN()||!FMath::IsFinite(Seconds)||Seconds<=0||Seconds>.05)return false;
            if(Count==0){Reset(P);return true;}
            if((P-Points[0]).SizeSquared()>1000.*1000.){Reset(P);return true;}
            Accumulator+=Seconds;
            if(Accumulator<.025)return true;
            Accumulator=0;
            for(int32 I=ProjectileTrailSegments;I>0;--I)Points[I]=Points[I-1];
            Points[0]=P;
            Count=FMath::Min(Count+1,ProjectileTrailSegments+1);
            return true;
        }
        bool Segment(int32 Index,double Width,FTrailSegment& Out)const
        {
            if(Index<0||Index>=ProjectileTrailSegments||Index>=Count-1||!FMath::IsFinite(Width)||Width<=0)return false;
            if((Points[Index]-Points[Index+1]).SizeSquared()<1)return false;
            Out={Points[Index+1],Points[Index],Width*(1.-.24*Index)};
            return true;
        }
    };
    struct FCombatBurstProfile { int32 Rays; double StartRadius,EndRadius; FVector Color; };
    inline FCombatBurstProfile CombatBurstProfile(ECombatCue Kind)
    {
        if(Kind==ECombatCue::Destruction)return {12,25,220,{1,.46,.12}};
        if(Kind==ECombatCue::Respawn)return {8,100,24,{.25,.85,1}};
        return {6,12,75,{1,.78,.26}};
    }
    inline constexpr int32 DestructionDebrisCount=8;
    inline constexpr int32 DestructionWaveCount=2,DestructionWaveSides=24;
    struct FDestructionWave { double Radius,Alpha; };
    inline bool SampleDestructionWave(double Progress,int32 Index,FDestructionWave& Out)
    {
        if(!FMath::IsFinite(Progress)||Progress<0||Progress>=1||
            Index<0||Index>=DestructionWaveCount)return false;
        const double Delay=Index==0?0.:.20;
        if(Progress<Delay)return false;
        const double T=(Progress-Delay)/(1.-Delay);
        Out={35.+(Index==0?310.:235.)*T,(1.-T)*(Index==0?.72:.42)};
        return true;
    }
    // Deterministic cosmetic fragments; no physics bodies or damage.
    inline bool SampleDestructionDebris(double Progress,int32 Index,FVector& A,FVector& B)
    {
        if(!FMath::IsFinite(Progress)||Progress<0||Progress>=1||
            Index<0||Index>=DestructionDebrisCount)return false;
        const double Angle=6.283185307179586*Index/DestructionDebrisCount+.23;
        const FVector Dir(FMath::Sin(Angle+1.5707963267948966),FMath::Sin(Angle),0);
        const double Range=(135.+18.*(Index%3))*Progress;
        const double Height=(90.+16.*(Index%3))*4.*Progress*(1.-Progress);
        A=Dir*(25.+Range)+FVector(0,0,Height);
        B=A+Dir*(10.+8.*(1.-Progress))+FVector(0,0,6.*(1.-Progress));
        return true;
    }
    inline bool SampleCombatBurst(ECombatCue Kind,double Progress,int32 Ray,FVector& A,FVector& B)
    {
        const auto P=CombatBurstProfile(Kind);
        if(!FMath::IsFinite(Progress)||Progress<0||Progress>=1||Ray<0||Ray>=P.Rays)return false;
        const double Angle=6.283185307179586*Ray/P.Rays;
        const FVector Dir(FMath::Sin(Angle+1.5707963267948966),FMath::Sin(Angle),0);
        const double Radius=FMath::Lerp(P.StartRadius,P.EndRadius,Progress);
        A=Dir*(Radius*.65);
        B=Dir*Radius;
        return true;
    }
}
