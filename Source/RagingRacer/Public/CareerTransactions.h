#pragma once
#include "CareerSaveStore.h"
#include "CareerRaceSession.h"
#include "PendingRaceStore.h"

namespace RagingRacer
{
    // Single-process career owner. Publish purchases and results only after
    // validated persistence succeeds. No mutable external progress access.
    class RAGINGRACER_API FCareerTransactions
    {
        FCareerSaveStore Store;
        FPendingRaceStore Journal;
        ESaveStatus ReplayJournal();
        FCareerProgress Progress;
        TArray<uint8> Revision;
        bool bLoaded = false;
        bool bBlocked = false;
        TArray<uint8> InspectedBackup;
        FGuid PendingRace;
        FGuid PendingProfile;
        int32 PendingRank = 0;
        FRecordedRaceTiming PendingTiming;
        FCareerRaceSession PendingSession;
        ESaveStatus Commit(FCareerProgress& Candidate);
    public:
        explicit FCareerTransactions(const FString& Path) : Store(Path), Journal(Path) {}
        ESaveStatus Load();
        ESaveStatus CreateNew();
        ESaveStatus InspectBackup(FCareerProgress& Out);
        ESaveStatus RecoverInspectedBackup();
        ESaveStatus SelectDriver(const FString& Driver);
        ESaveStatus PurchaseVehicle(const FString& World, const FString& Vehicle);
        ESaveStatus PurchaseUpgrade(const FString& World, const FString& Vehicle, EUpgradeCategory Category);
        ESaveStatus FinishRace(FCareerRaceSession& Session, const FGuid& Race, int32 Rank,const FRecordedRaceTiming& Timing={});
        ESaveStatus RetryPendingFinish(FCareerRaceSession& Session);
        bool HasPendingFinish() const { return PendingRace.IsValid(); }
        const FCareerProgress& GetProgress() const { return Progress; }
        bool IsReady() const { return bLoaded && !bBlocked && !HasPendingFinish(); }
    };
}
