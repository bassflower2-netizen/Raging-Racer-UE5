#pragma once
#include "GreyboxPickupLayout.h"
namespace RagingRacer
{
    struct FPickupVisualPose
    {
        FVector MarkerPosition,AccentPosition,MarkerScale,AccentScale;
        double Yaw;
    };
    inline bool SamplePickupVisual(EPickupKind Kind,double Time,FPickupVisualPose& Out)
    {
        if(!FMath::IsFinite(Time)||Time<0)return false;
        const double Phase=2*PI*FMath::Fmod(Time,2.4)/2.4;
        const double Lift=10.+8.*FMath::Sin(Phase);
        const double Pulse=1.+.06*FMath::Sin(Phase);
        FPickupVisualPose P;
        P.Yaw=FMath::Fmod(Time,6.)*60.;
        const FVector Center(0,0,Lift);
        P.MarkerPosition=P.AccentPosition=Center;
        switch(Kind)
        {
            case EPickupKind::Value:
                P.MarkerScale={.90,.90,.30};
                P.AccentScale={.58,.16,.08};
                P.AccentPosition.Z+=18.;
                break;
            case EPickupKind::Repair:
                P.MarkerScale={1.2,.38,.35};
                P.AccentScale={.38,1.2,.35};
                P.Yaw=0.; // keep recognizable cross
                break;
            case EPickupKind::Recharge:
                P.MarkerScale=P.AccentScale={.90,.35,.55};
                P.MarkerPosition.Y=-29.;
                P.AccentPosition.Y=29.;
                P.Yaw=0.; // keep parallel ammunition blocks
                break;
            default:return false;
        }
        P.MarkerScale=P.MarkerScale*Pulse;
        P.AccentScale=P.AccentScale*Pulse;
        Out=P;return true;
    }
    inline FVector PickupVisualColor(EPickupKind Kind)
    {
        switch(Kind)
        {
            case EPickupKind::Repair:return {.05,.85,.18};
            case EPickupKind::Recharge:return {.05,.40,1.};
            case EPickupKind::Value:return {1.,.65,.025};
            default:return {1.,1.,1.};
        }
    }
    inline const TCHAR* PickupNoticeText(EPickupKind Kind)
    {
        switch(Kind)
        {
            case EPickupKind::Repair:return TEXT("REPAIR COLLECTED");
            case EPickupKind::Recharge:return TEXT("AMMUNITION RECHARGED");
            case EPickupKind::Value:return TEXT("CREDITS COLLECTED");
            default:return TEXT("");
        }
    }
    class FPickupNotice
    {
        EPickupKind Kind=EPickupKind::Value;
        double At=-1.;
    public:
        void Reset(){At=-1.;}
        void Record(EPickupKind K,double Elapsed)
        {
            if(!FMath::IsFinite(Elapsed)||Elapsed<0||
                (K!=EPickupKind::Value&&K!=EPickupKind::Repair&&K!=EPickupKind::Recharge))return;
            Kind=K;At=Elapsed;
        }
        bool Read(double Elapsed,EPickupKind& Out)const
        {
            if(!FMath::IsFinite(Elapsed)||At<0||Elapsed<At||Elapsed-At>=2.)return false;
            Out=Kind;return true;
        }
    };
}
