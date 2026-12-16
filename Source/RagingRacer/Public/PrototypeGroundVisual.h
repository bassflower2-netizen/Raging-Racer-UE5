#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    enum class EGroundVisualKind:uint8 { None, Skid, Dust, Mud, Snow, Spray, Ash, Spore, Mist, DamageSmoke };
    struct FGroundVisualProfile
    {
        EGroundVisualKind Kind=EGroundVisualKind::None;
        FVector Color=FVector::ZeroVector;
        double Lifetime=0;
        bool Rising=false;
    };
    // Presentation only; thresholds follow the normalized health readout.
    inline int32 DamageVisualBand(double Health,double Maximum)
    {
        if(!FMath::IsFinite(Health)||!FMath::IsFinite(Maximum)||Maximum<=0||Health<=0)return 0;
        const double Fraction=Health/Maximum;
        return Fraction<=.25?2:Fraction<=.50?1:0;
    }
    inline FVector DamageLiveryColor(const FVector& Base,int32 Band)
    {
        return Base*(Band==2?.48:Band==1?.76:1.);
    }
    inline FGroundVisualProfile DamageSmokeProfile(int32 Band)
    {
        using K=EGroundVisualKind;
        if(Band==2)return {K::DamageSmoke,{.19,.18,.17},.8,true};
        if(Band==1)return {K::DamageSmoke,{.46,.44,.42},.6,true};
        return {};
    }
    inline FGroundVisualProfile GroundVisualProfile(const FString& World,const FString& Vehicle,
        bool Ice,bool Mud,int32 Water,bool Braking,double Speed,bool Grounded)
    {
        using K=EGroundVisualKind;
        if(!Grounded||!FMath::IsFinite(Speed)||Speed<160||Vehicle==TEXT("V06"))return {};
        if(Water>0)return {K::Spray,{.38,.75,.86},.45,true};
        if(Mud)return {K::Mud,{.29,.19,.09},.6,true};
        if(Ice)return {K::Snow,{.73,.86,.96},.55,true};
        if(Braking)return {K::Skid,{.035,.035,.04},1.2,false};
        if(Speed<500)return {};
        if(World==TEXT("P01")||World==TEXT("P10")||World==TEXT("P08")||World==TEXT("P11"))
            return {K::Dust,{.48,.33,.23},.6,true};
        if(World==TEXT("P04"))return {K::Ash,{.21,.17,.15},.6,true};
        if(World==TEXT("P09"))return {K::Spore,{.52,.38,.57},.55,true};
        if(World==TEXT("P07"))return {K::Mist,{.54,.65,.20},.45,true};
        if(World==TEXT("P12"))return {K::Spray,{.35,.44,.53},.4,true};
        return {};
    }
    inline constexpr int32 GroundVisualLimit=12;
    struct FGroundVisualMark
    {
        FGroundVisualProfile Profile;
        FVector Position=FVector::ZeroVector;
        double Yaw=0,Age=0;
    };
    class FGroundVisualState
    {
        FGroundVisualMark Marks[GroundVisualLimit]{};
        int32 Next=0;
    public:
        void Clear(){for(auto& M:Marks)M=FGroundVisualMark{};Next=0;}
        void Advance(double Seconds)
        {
            if(!FMath::IsFinite(Seconds)||Seconds<=0)return;
            for(auto& M:Marks)if(M.Profile.Kind!=EGroundVisualKind::None)
            {
                M.Age+=Seconds;
                if(M.Age>=M.Profile.Lifetime)M=FGroundVisualMark{};
            }
        }
        int32 Emit(const FGroundVisualProfile& P,const FVector& Position,double Yaw)
        {
            if(P.Kind==EGroundVisualKind::None||!FMath::IsFinite(P.Lifetime)||P.Lifetime<=0||
                P.Lifetime>2||Position.ContainsNaN()||!FMath::IsFinite(Yaw))return INDEX_NONE;
            const int32 I=Next;
            Marks[I]={P,Position,Yaw,0};
            Next=(Next+1)%GroundVisualLimit;return I;
        }
        const FGroundVisualMark* Get(int32 I)const
        {
            if(I<0||I>=GroundVisualLimit||Marks[I].Profile.Kind==EGroundVisualKind::None)return nullptr;
            return &Marks[I];
        }
    };
    inline bool SampleGroundVisual(const FGroundVisualMark& M,FVector& Position,FVector& Size)
    {
        if(M.Profile.Kind==EGroundVisualKind::None||M.Profile.Lifetime<=0||
            !FMath::IsFinite(M.Age)||M.Age<0||M.Age>=M.Profile.Lifetime)return false;
        const double T=M.Age/M.Profile.Lifetime;
        Position=M.Position;
        if(M.Profile.Kind==EGroundVisualKind::DamageSmoke)
        {
            Position.Z+=T*105;
            Size={18+44*T,18+44*T,22+36*T};
        }
        else if(M.Profile.Rising)
        {
            Position.Z+=T*65;
            Size={22*(1+T),22*(1+T),14*(1-T)+3};
        }
        else Size={36,12,2};
        return true;
    }
}
