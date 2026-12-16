#pragma once
#include "VehicleEffectCatalog.h"
namespace RagingRacer
{
    enum class EActionVisualShape:uint8 { Box, Sphere, Cylinder };
    struct FActionVisualProfile
    {
        EActionVisualShape Shape=EActionVisualShape::Box;
        FVector Color,Location,Size;
        double Seconds=0;
        bool FollowEffect=false;
    };
    inline bool ResolveActionVisual(const FString& Vehicle,EActionSlot Slot,FActionVisualProfile& Out)
    {
        const auto* Effect=FindEffect(Vehicle,Slot);
        if(!Effect)return false;
        using S=EActionVisualShape;using K=EEffectKind;
        const auto Kind=Effect->Kind;
        FActionVisualProfile P;
        P.FollowEffect=Effect->DurationSeconds>0;
        P.Seconds=P.FollowEffect?Effect->DurationSeconds:.25;
        switch(Slot)
        {
            case EActionSlot::Forward:
                P={S::Sphere,{1,.57,.15},{110,0,20},{36,36,36},.14,false};
                if(Kind==K::PulseBeam||Kind==K::CuttingBeam)
                    P={S::Box,Kind==K::CuttingBeam?FVector(.18,1,.30):FVector(.28,.78,1),{118,0,28},{55,18,14},.14,false};
                else if(Kind==K::PlasmaProjectile||Kind==K::RotaryPlasma)
                    P.Color={.50,.65,1};
                else if(Kind==K::CorrosiveProjectile)P.Color={.50,1,.14};
                else if(Kind==K::ProjectileSalvo)P.Size={44,75,30};
                if(Vehicle==TEXT("V12"))P.Color={1,.12,.76};
                break;
            case EActionSlot::Rear:
                P={S::Box,{.82,.77,.55},{-112,0,12},{32,68,16},.22,false};
                if(Kind==K::FreezeMine)P.Color={.52,.88,1};
                if(Kind==K::OilHazard)P.Color={.45,.31,.16};
                if(Kind==K::EMPMine||Kind==K::GravityMine)P.Color={.48,.24,1};
                if(Kind==K::CorrosiveHazard||Kind==K::SporeHazard)P.Color={.38,.95,.20};
                if(Kind==K::FireHazard)P.Color={1,.22,.06};
                if(Kind==K::AdhesiveMine)P.Color={.75,.88,1};
                break;
            case EActionSlot::Special:
                P.Shape=S::Box;P.Color={1,.45,.12};P.Location={-112,0,-12};P.Size={70,54,18};
                if(Kind==K::GripBoost||Kind==K::MudResistance||Kind==K::GravityStability)
                {P.Shape=S::Cylinder;P.Color={.45,.80,1};P.Location={0,0,-103};P.Size={184,152,8};}
                else if(Kind==K::WaterPropulsion||Kind==K::VerticalLift||Kind==K::AirborneReturn)
                {P.Color={.14,.72,1};P.Location={-85,0,-48};P.Size={70,100,14};}
                else if(Kind==K::ClearSlow||Kind==K::TargetCloak)
                {P.Shape=S::Sphere;P.Color={.39,.94,.33};P.Location={0,0,-95};P.Size={150,135,12};}
                else if(Kind==K::GroundedJump)
                {P.Color={.90,.74,.36};P.Location={0,0,-92};P.Size={140,94,12};}
                if(Vehicle==TEXT("V12"))P.Color={1,.12,.76};
                break;
            case EActionSlot::Defense:
                // Mark the protected region without obscuring the entire vehicle.
                P.Shape=S::Box;P.Color={.25,.78,1};P.Location={0,0,-85};P.Size={180,155,8};
                if(Kind==K::RearGuard){P.Location={-108,0,12};P.Size={14,148,52};P.Color={1,.52,.18};}
                else if(Kind==K::FrontalShield){P.Location={108,0,12};P.Size={14,148,52};}
                else if(Kind==K::SideGuard||Kind==K::LateralShield){P.Location={0,0,-75};P.Size={150,182,12};}
                else if(Kind==K::SingleHitGuard){P.Shape=S::Cylinder;P.Color={.60,.87,1};P.Size={184,164,9};}
                else if(Kind==K::LockDisruption){P.Shape=S::Cylinder;P.Color={.72,.38,1};P.Size={172,172,7};}
                else if(Kind==K::BlastGuard){P.Shape=S::Cylinder;P.Color={.92,.62,.27};P.Size={188,172,10};}
                else if(Kind==K::ThermalGuard)P.Color={1,.24,.08};
                else if(Kind==K::CorrosionGuard||Kind==K::ObstacleGuard)P.Color={.40,.95,.24};
                else if(Kind==K::LandingGuard||Kind==K::CollisionGuard)P.Color={.95,.76,.35};
                break;
            default:return false;
        }
        Out=P;return true;
    }
    struct FActionVisualPose
    {
        FVector Location,Size;
    };
    // Cosmetic envelopes only: the action state remains the visibility and
    // duration authority. No hit volume or gameplay effect uses this pose.
    inline bool SampleActionVisualPose(EActionSlot Slot,const FActionVisualProfile& P,
        double Remaining,FActionVisualPose& Out)
    {
        if(static_cast<uint8>(Slot)>=4||!FMath::IsFinite(P.Seconds)||P.Seconds<=0||
            !FMath::IsFinite(Remaining)||Remaining<=0||Remaining>P.Seconds||
            P.Location.ContainsNaN()||P.Size.ContainsNaN()||
            P.Size.X<=0||P.Size.Y<=0||P.Size.Z<=0)return false;
        const double Age=P.Seconds-Remaining;
        const double T=FMath::Clamp(Age/P.Seconds,0.,1.);
        const double Wave=FMath::Sin(2*PI*FMath::Fmod(Age,1.) );
        FActionVisualPose Pose{P.Location,P.Size};
        switch(Slot)
        {
            case EActionSlot::Forward:
                Pose.Size=Pose.Size*(1.15-.70*T);
                Pose.Location.X+=30.*T;
                break;
            case EActionSlot::Rear:
                Pose.Size=Pose.Size*(1.-.55*T);
                Pose.Location.X-=25.*T;
                break;
            case EActionSlot::Special:
                if(P.FollowEffect)
                {
                    Pose.Size.X*=1.+.14*Wave;
                    Pose.Size.Z*=1.+.10*Wave;
                }
                else Pose.Size=Pose.Size*(.75+.40*FMath::Sin(PI*T));
                break;
            case EActionSlot::Defense:
            {
                const double Deploy=.75+.25*FMath::Clamp(Age/.15,0.,1.);
                Pose.Size=Pose.Size*(Deploy*(1.+.06*Wave));
                break;
            }
            default:return false;
        }
        Out=Pose;return true;
    }
    class FActionVisualState
    {
        double Remaining[4]={};
    public:
        void Clear(){for(double& T:Remaining)T=0;}
        bool Begin(EActionSlot Slot,const FActionVisualProfile& Profile)
        {
            const auto I=static_cast<uint8>(Slot);
            if(I>=4||!FMath::IsFinite(Profile.Seconds)||Profile.Seconds<=0||Profile.Seconds>5)return false;
            Remaining[I]=Profile.Seconds;return true;
        }
        void Advance(double Seconds)
        {
            if(!FMath::IsFinite(Seconds)||Seconds<=0)return;
            for(double& T:Remaining)T=FMath::Max(0.,T-Seconds);
        }
        double GetRemaining(EActionSlot Slot)const
        {
            const auto I=static_cast<uint8>(Slot);
            return I<4?Remaining[I]:0.;
        }
        bool IsVisible(EActionSlot Slot,const FActionVisualProfile& Profile,bool EffectActive,bool BodyVisible)const
        {
            const auto I=static_cast<uint8>(Slot);
            return I<4&&BodyVisible&&Remaining[I]>0&&(!Profile.FollowEffect||EffectActive);
        }
    };
}
