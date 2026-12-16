#pragma once
#include "RaceLedger.h"
#include "CareerTrackRecords.h"
namespace RagingRacer
{
    // Statistics only for settled races with captured source breakdowns.
    // Zero captured races means unknown history, not zero lifetime kills.
    struct FCareerCombatRecords
    {
        int32 CapturedRaces=0;
        int64 Destructions=0,DestructionCredits=0,Pickups=0,PickupCredits=0;
        bool IsValid()const
        {
            if(CapturedRaces<0||CapturedRaces>MaxRecordedRaces||Destructions<0||Pickups<0||
                DestructionCredits<Destructions||PickupCredits<Pickups||
                DestructionCredits>MAX_int64-PickupCredits)return false;
            if((Destructions==0)!=(DestructionCredits==0)||(Pickups==0)!=(PickupCredits==0))return false;
            return CapturedRaces>0||(Destructions==0&&Pickups==0);
        }
        bool Record(const FRaceRewardSummary& R,int64 Expected)
        {
            if(!IsValid()||!R.IsConsistent()||R.Total!=Expected||
                R.DestructionCredits<R.Destructions||R.PickupCredits<R.Pickups||
                CapturedRaces>=MaxRecordedRaces||
                Destructions>MAX_int64-R.Destructions||Pickups>MAX_int64-R.Pickups||
                DestructionCredits>MAX_int64-R.DestructionCredits||PickupCredits>MAX_int64-R.PickupCredits)return false;
            auto Next=*this;
            ++Next.CapturedRaces;Next.Destructions+=R.Destructions;Next.Pickups+=R.Pickups;
            Next.DestructionCredits+=R.DestructionCredits;Next.PickupCredits+=R.PickupCredits;
            if(!Next.IsValid())return false;
            *this=Next;return true;
        }
    };
}
