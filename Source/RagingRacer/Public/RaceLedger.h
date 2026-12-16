#pragma once
#include "CareerPoints.h"

namespace RagingRacer
{
    enum class ERaceMode : uint8 { Career, Development, Network };
    struct FRaceReward
    {
        int64 Credits = 0;
        int32 CareerPoints = 0;
    };

    struct FRaceRewardSummary
    {
        int64 Destructions=0,DestructionCredits=0;
        int32 Pickups=0;
        int64 PickupCredits=0,Total=0;
        bool IsConsistent()const
        {
            return Destructions>=0&&Pickups>=0&&DestructionCredits>=0&&PickupCredits>=0&&
                Total>=DestructionCredits&&Total-DestructionCredits==PickupCredits&&
                (Destructions==0)==(DestructionCredits==0)&&(Pickups==0)==(PickupCredits==0);
        }
    };
    // One instance per race and local reward recipient. Only trusted, confirmed
    // destruction and pickup events may reach this ledger.
    class FRaceLedger
    {
        FGuid RaceId;
        FGuid Recipient;
        ERaceMode Mode = ERaceMode::Development;
        bool bOpen = false;
        int64 Credits = 0;
        int64 DestructionCredits = 0;
        int64 PickupCredits = 0;
        int64 ConfirmedDestructions = 0;
        TSet<FGuid> Pickups;
        TMap<FGuid, TSet<uint64>> DestroyedLives;
    public:
        bool Begin(const FGuid& InRace, const FGuid& InRecipient, ERaceMode InMode)
        {
            // Use a fresh ledger for a new race. Never reopen an existing race ID.
            if (bOpen || RaceId.IsValid() || !InRace.IsValid() || !InRecipient.IsValid()) return false;
            RaceId = InRace;
            Recipient = InRecipient;
            Mode = InMode;
            bOpen = true;
            return true;
        }
        int64 GetCredits() const { return Credits; }
        int64 GetDestructionCredits() const { return DestructionCredits; }
        int64 GetPickupCredits() const { return PickupCredits; }
        int64 GetConfirmedDestructions() const { return ConfirmedDestructions; }
        int32 GetValuePickupCount() const { return Pickups.Num(); }
        FRaceRewardSummary GetSummary() const
        {
            return {ConfirmedDestructions,DestructionCredits,Pickups.Num(),PickupCredits,Credits};
        }
        bool RecordDestruction(const FGuid& InRace, const FGuid& Source, const FGuid& Target,
                               uint64 LifeId, int32 Value)
        {
            if (!bOpen || InRace != RaceId || Source != Recipient || !Target.IsValid() ||
                Source == Target || LifeId == 0 || Value <= 0 || Credits > MAX_int64 - Value) return false;
            auto& Lives = DestroyedLives.FindOrAdd(Target);
            if (Lives.Contains(LifeId)) return false;
            Lives.Add(LifeId);
            Credits += Value;
            DestructionCredits += Value;
            ++ConfirmedDestructions;
            return true;
        }
        bool RecordValuePickup(const FGuid& InRace, const FGuid& Collector,
                               const FGuid& PickupId, int32 Value)
        {
            if (!bOpen || InRace != RaceId || Collector != Recipient || !PickupId.IsValid() ||
                Value <= 0 || Pickups.Contains(PickupId) || Credits > MAX_int64 - Value) return false;
            Pickups.Add(PickupId);
            Credits += Value;
            PickupCredits += Value;
            return true;
        }
        bool Finish(const FGuid& InRace, int32 Rank, FRaceReward& OutCareerReward)
        {
            OutCareerReward = {};
            if (!bOpen || InRace != RaceId || Rank < 1 || Rank > 4) return false;
            bOpen = false;
            if (Mode == ERaceMode::Career)
            {
                OutCareerReward.Credits = Credits;
                OutCareerReward.CareerPoints = PointsForRank(Rank);
            }
            return true;
        }
        void Abort() { bOpen = false; }
    };
}
