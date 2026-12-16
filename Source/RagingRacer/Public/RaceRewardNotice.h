#pragma once
#include "CoreMinimal.h"
#include <limits>
namespace RagingRacer
{
    enum class ERewardNoticeKind:uint8 { Destruction, ValuePickup };
    struct FRewardNoticeReadout
    {
        int64 Destruction=0,Pickup=0;
        bool Visible()const{return Destruction>0||Pickup>0;}
    };
    // Read-only notification window. Only call after a successful ledger
    // transaction; never use this state to settle or grant rewards.
    class FRaceRewardNotice
    {
        int64 Amounts[2]={};
        double Times[2]={-1.,-1.};
        static constexpr double Window=1.8;
    public:
        void Reset(){*this=FRaceRewardNotice{};}
        bool Record(ERewardNoticeKind Kind,int64 Before,int64 After,double Now)
        {
            const uint8 I=static_cast<uint8>(Kind);
            if(I>=2||Before<0||After<=Before||!FMath::IsFinite(Now)||Now<0)return false;
            const int64 Delta=After-Before;
            if(Times[I]<0||Now<Times[I]||Now-Times[I]>=Window)Amounts[I]=0;
            // Presentation cannot overflow even with malformed caller values.
            if(Amounts[I]>std::numeric_limits<int64>::max()-Delta)Amounts[I]=0;
            Amounts[I]+=Delta;Times[I]=Now;return true;
        }
        FRewardNoticeReadout Read(double Now)const
        {
            if(!FMath::IsFinite(Now)||Now<0)return {};
            const auto Value=[&](int32 I)
            {return Times[I]>=0&&Now>=Times[I]&&Now-Times[I]<Window?Amounts[I]:int64(0);};
            return {Value(0),Value(1)};
        }
    };
}
