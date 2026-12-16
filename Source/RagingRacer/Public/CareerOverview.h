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
    struct FCareerQualificationGoal
    {
        int32 Remaining=0;
        int32 Races[3]={};
        double Fraction=0.;
    };
    inline FCareerQualificationGoal ReadQualificationGoal(int64 Points)
    {
        FCareerQualificationGoal G;
        const int32 Earned=int32(FMath::Clamp(Points,int64(0),int64(QualificationThreshold)));
        G.Remaining=QualificationThreshold-Earned;
        G.Fraction=double(Earned)/QualificationThreshold;
        for(int32 I=0;I<3;++I)
        {
            const int32 Reward=PointsForRank(I+1);
            G.Races[I]=(G.Remaining+Reward-1)/Reward;
        }
        return G;
    }
    // Read-only page. Require release both on entry and when returning.
    class FCareerOverviewMenu
    {
        bool Armed=false,CombatPage=false;
    public:
        void Open(){Armed=false;CombatPage=false;}
        bool IsCombatPage()const{return CombatPage;}
        bool Update(bool Confirm,bool Back,bool SwitchPage=false)
        {
            if(!Confirm&&!Back&&!SwitchPage){Armed=true;return false;}
            if(!Armed)return false;
            Armed=false;
            if(Confirm||Back)return Confirm!=Back&&!SwitchPage;
            if(SwitchPage)CombatPage=!CombatPage;
            return false;
        }
    };
}
