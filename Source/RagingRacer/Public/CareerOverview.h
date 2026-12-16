#pragma once
#include "CareerPoints.h"
#include "CareerUpgrades.h"
namespace RagingRacer
{
    enum class EWorldProgressStatus : uint8 { Locked, Available, Qualified };
    struct FCareerOverviewRow
    {
        int64 Points=0;
        double Fraction=0;
        EWorldProgressStatus Status=EWorldProgressStatus::Locked;
        bool Owned=false;
        int32 UpgradeTiers=0;
    };
    inline FCareerOverviewRow MakeCareerOverviewRow(int64 Points,bool Unlocked,bool Owned,const FVehicleUpgrades& Upgrades={})
    {
        FCareerOverviewRow R;
        R.Points=FMath::Max(int64(0),Points);
        R.Fraction=FMath::Clamp(double(R.Points)/QualificationThreshold,0.0,1.0);
        R.Status=!Unlocked?EWorldProgressStatus::Locked:
            R.Points>=QualificationThreshold?EWorldProgressStatus::Qualified:EWorldProgressStatus::Available;
        R.Owned=Owned;
        R.UpgradeTiers=Owned?SummarizeUpgrades(Upgrades).Installed:0;
        return R;
    }
    // Read-only page. Require release both on entry and when returning.
    class FCareerOverviewMenu
    {
        bool Armed=false;
    public:
        void Open(){Armed=false;}
        bool Update(bool Confirm,bool Back)
        {
            if(!Confirm&&!Back){Armed=true;return false;}
            if(!Armed)return false;
            Armed=false;
            return Confirm!=Back;
        }
    };
}
