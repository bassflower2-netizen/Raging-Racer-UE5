#pragma once
#include "CoreMinimal.h"
#include "VehicleLoadouts.h"
#include "RaceAudioSynthesis.h"

namespace RagingRacer
{
    enum class EActionHUDStatus : uint8 { Inactive, Disabled, Empty, Cooling, Available, EffectActive, ContextBlocked };
    enum class EActionAttemptNotice:uint8 { None, Accepted, EMP, Empty, Cooling, Active, Context, Placement, Rejected };
    // Presentation only; never authorizes or consumes an action.
    inline EActionAttemptNotice ReadRejectedActionNotice(EActionHUDStatus Status,bool PlacementBlocked)
    {
        switch(Status)
        {
            case EActionHUDStatus::Disabled:return EActionAttemptNotice::EMP;
            case EActionHUDStatus::Empty:return EActionAttemptNotice::Empty;
            case EActionHUDStatus::Cooling:return EActionAttemptNotice::Cooling;
            case EActionHUDStatus::EffectActive:return EActionAttemptNotice::Active;
            case EActionHUDStatus::ContextBlocked:return EActionAttemptNotice::Context;
            default:return PlacementBlocked?EActionAttemptNotice::Placement:EActionAttemptNotice::Rejected;
        }
    }
    class FActionRejectAudioCadence
    {
        double Last=-1.;
    public:
        void Clear(){Last=-1.;}
        bool TryCue(EActionAttemptNotice Notice,double Now,ERaceSound& Out)
        {
            if(Notice==EActionAttemptNotice::None||Notice==EActionAttemptNotice::Accepted||
                !FMath::IsFinite(Now)||Now<0)return false;
            if(Last>=0&&Now>=Last&&Now-Last<.25)return false;
            Last=Now;
            Out=Notice==EActionAttemptNotice::Empty?ERaceSound::ActionEmpty:ERaceSound::ActionBlocked;
            return true;
        }
    };
    class FActionAttemptNotices
    {
        EActionAttemptNotice Notices[4]={};
        double Started[4]={};
    public:
        void Clear(){*this=FActionAttemptNotices{};}
        void Record(EActionSlot Slot,EActionAttemptNotice Notice,double Now)
        {
            const uint8 I=static_cast<uint8>(Slot);
            if(I>=4||!FMath::IsFinite(Now)||Now<0)return;
            Notices[I]=Notice;Started[I]=Now;
        }
        EActionAttemptNotice Read(EActionSlot Slot,double Now)const
        {
            const uint8 I=static_cast<uint8>(Slot);
            if(I>=4||!FMath::IsFinite(Now)||Now<Started[I]||Now-Started[I]>=1.)
                return EActionAttemptNotice::None;
            return Notices[I];
        }
    };
    struct FCombatHUDReadout
    {
        // Round up to avoid displaying 0.0 s while an impairment is active.
        static int32 RemainingTenths(double Seconds)
        {
            if(!FMath::IsFinite(Seconds)||Seconds<=UE_SMALL_NUMBER)return 0;
            return FMath::Max(1,FMath::CeilToInt(FMath::Min(Seconds,99.9)*10.-UE_SMALL_NUMBER));
        }
        static double Fraction(double Value,double Maximum)
        {
            if(!FMath::IsFinite(Value)||!FMath::IsFinite(Maximum)||Maximum<=0)return 0;
            return FMath::Clamp(Value/Maximum,0.0,1.0);
        }
        static EActionHUDStatus Status(bool bActive,bool bEMP,int32 Charges,double Remaining,
            double EffectRemaining=0.,bool ContextReady=true)
        {
            if(!bActive)return EActionHUDStatus::Inactive;
            if(bEMP)return EActionHUDStatus::Disabled;
            if(FMath::IsFinite(EffectRemaining)&&EffectRemaining>0.)return EActionHUDStatus::EffectActive;
            if(Charges<=0)return EActionHUDStatus::Empty;
            if(!FMath::IsFinite(Remaining)||Remaining>0)return EActionHUDStatus::Cooling;
            if(!ContextReady)return EActionHUDStatus::ContextBlocked;
            return EActionHUDStatus::Available;
        }
    };
}
