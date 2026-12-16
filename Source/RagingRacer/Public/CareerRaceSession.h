#pragma once
#include "CareerProgress.h"

namespace RagingRacer
{
    // One instance per race. A trusted race director supplies confirmed events and rank.
    // Career selection is frozen at start; no cross-mode settlement.
    class FCareerRaceSession
    {
        FRaceLedger Ledger;
        FGuid RaceId;
        FGuid ProfileId;
        FString World;
        FString Vehicle;
        FString Driver;
        FVehicleUpgrades Upgrades;
        bool bActive = false;
        bool bPendingFinish = false;
    public:
        bool Begin(const FCareerProgress& Career, const FString& InWorld,
                   const FString& InVehicle, const FGuid& Recipient)
        {
            if (RaceId.IsValid() || !Recipient.IsValid() || !Career.CanEnterRace(InWorld, InVehicle))
                return false;
            const FGuid NewId = FGuid::NewGuid();
            if (!Ledger.Begin(NewId, Recipient, ERaceMode::Career)) return false;
            RaceId = NewId;
            ProfileId = Career.GetProfileId();
            World = InWorld;
            Vehicle = InVehicle;
            Driver = Career.GetDriverId();
            Upgrades = Career.GetUpgrades(Vehicle);
            bActive = true;
            return true;
        }
        FGuid GetRaceId() const { return RaceId; }
        const FString& GetWorld() const { return World; }
        const FString& GetVehicle() const { return Vehicle; }
        const FString& GetDriver() const { return Driver; }
        FVehicleUpgrades GetUpgrades() const { return Upgrades; }
        int64 GetCredits() const { return Ledger.GetCredits(); }
        FRaceRewardSummary GetRewardSummary() const { return Ledger.GetSummary(); }
        bool RecordDestruction(const FGuid& EventRace, const FGuid& Source,
                               const FGuid& Target, uint64 LifeId, int32 Value)
        {
            return bActive && !bPendingFinish && Ledger.RecordDestruction(EventRace, Source, Target, LifeId, Value);
        }
        bool RecordValuePickup(const FGuid& EventRace, const FGuid& Collector,
                               const FGuid& PickupId, int32 Value)
        {
            return bActive && !bPendingFinish && Ledger.RecordValuePickup(EventRace, Collector, PickupId, Value);
        }
        bool Finish(FCareerProgress& Career, const FGuid& EventRace, int32 Rank,const FRecordedRaceTiming& Timing={})
        {
            if (!bActive || EventRace != RaceId || Rank < 1 || Career.GetProfileId() != ProfileId) return false;
            // Prepare both changes in copies. A failed settlement leaves the session
            // open and the original career unchanged. Disk transactions follow later.
            FRaceLedger CandidateLedger = Ledger;
            FRaceReward Reward;
            if (!CandidateLedger.Finish(RaceId, Rank, Reward)) return false;
            const auto Summary=CandidateLedger.GetSummary();
            FCareerProgress CandidateCareer = Career;
            if (!CandidateCareer.CanEnterRace(World, Vehicle) ||
                !CandidateCareer.Settle(RaceId, World, Reward,Timing.Rank==Rank?Timing:FRecordedRaceTiming{},&Summary)) return false;
            Career = MoveTemp(CandidateCareer);
            Ledger = MoveTemp(CandidateLedger);
            bActive = false;
            return true;
        }
        void SealPendingFinish() { bPendingFinish = true; }
        void Abort()
        {
            Ledger.Abort();
            bActive = false;
        }
    };
}
