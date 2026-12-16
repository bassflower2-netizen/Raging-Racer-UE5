#pragma once
#include "RaceLedger.h"
#include "CareerSnapshot.h"

namespace RagingRacer
{
    // Provisional sequential twelve-world progression. Fixture access is separate.
    class FCareerProgress
    {
        FGuid ProfileId = FGuid::NewGuid();
        int64 Credits = 0;
        FString DriverId = TEXT("D01");
        int64 Points[CareerWorldCount] = {};
        FCareerTrackRecords TrackRecords[CareerWorldCount] = {};
        FCareerCombatRecords CombatRecords[CareerWorldCount] = {};
        TSet<FGuid> SettledRaces;
        TSet<FString> OwnedVehicles = { TEXT("V01") };
        TMap<FString, FVehicleUpgrades> InstalledUpgrades;
        static int32 WorldIndex(const FString& World)
        {
            return CanonicalCareerIndex(World,TEXT('P'));
        }
    public:
        const FString& GetDriverId() const { return DriverId; }
        bool SelectDriver(const FString& Id)
        {
            if(CanonicalCareerIndex(Id,TEXT('D'))==INDEX_NONE) return false;
            DriverId=Id;
            return true;
        }
        FGuid GetProfileId() const { return ProfileId; }
        bool HasSettledRace(const FGuid& Race) const { return SettledRaces.Contains(Race); }
        int64 GetCredits() const { return Credits; }
        int64 GetPoints(const FString& World) const
        {
            const int32 Index = WorldIndex(World);
            return Index == INDEX_NONE ? 0 : Points[Index];
        }
        FCareerTrackRecords GetTrackRecords(const FString& World) const
        {
            const int32 Index=WorldIndex(World);
            return Index==INDEX_NONE?FCareerTrackRecords{}:TrackRecords[Index];
        }
        FCareerCombatRecords GetCombatRecords(const FString& World)const
        {
            const int32 Index=WorldIndex(World);
            return Index==INDEX_NONE?FCareerCombatRecords{}:CombatRecords[Index];
        }
        FCareerCombatTotals GetCombatTotals()const
        {
            return SummarizeCareerCombat(CombatRecords,CareerWorldCount,SettledRaces.Num());
        }
        bool IsUnlocked(const FString& World) const
        {
            const int32 Index = WorldIndex(World);
            if (Index == INDEX_NONE) return false;
            for (int32 I = 0; I < Index; ++I)
                if (Points[I] < QualificationThreshold) return false;
            return true;
        }
        int32 GetQualifiedWorldCount() const
        {
            int32 Count=0;
            for (int32 I=0; I<CareerWorldCount; ++I)
            {
                if (Points[I]<QualificationThreshold) break;
                ++Count;
            }
            return Count;
        }
        bool IsCareerComplete() const { return GetQualifiedWorldCount()==CareerWorldCount; }
        bool OwnsVehicle(const FString& Vehicle) const { return OwnedVehicles.Contains(Vehicle); }
        // Provisional dealer offers from the pinned Godot test career.
        int64 GetOfferPrice(const FString& World, const FString& Vehicle) const
        {
            if (!IsUnlocked(World) || OwnsVehicle(Vehicle)) return 0;
            const int32 Index=WorldIndex(World);
            // All twelve prototype chassis represented; starter is free.
            return Index>=1 && Index<CareerWorldCount && CanonicalCareerIndex(Vehicle,TEXT('V'))==Index ? 50*(Index+1) : 0;
        }
        bool PurchaseVehicle(const FString& World, const FString& Vehicle)
        {
            const int64 Price = GetOfferPrice(World, Vehicle);
            if (Price <= 0 || Credits < Price) return false;
            Credits -= Price;
            OwnedVehicles.Add(Vehicle);
            return true;
        }
        bool CanEnterRace(const FString& World, const FString& Vehicle) const
        {
            // All owned test chassis are allowed on unlocked test worlds.
            return IsUnlocked(World) && OwnsVehicle(Vehicle);
        }
        FVehicleUpgrades GetUpgrades(const FString& Vehicle) const
        {
            if (const auto* Found = InstalledUpgrades.Find(Vehicle)) return *Found;
            return {};
        }
        int32 GetUpgradePrice(const FString& World, const FString& Vehicle, EUpgradeCategory Category) const
        {
            const uint8 I = static_cast<uint8>(Category);
            if (I >= 4 || !CanEnterRace(World, Vehicle)) return 0;
            return NextUpgradePrice(Category,GetUpgrades(Vehicle).GetLevel(Category));
        }
        bool PurchaseUpgrade(const FString& World, const FString& Vehicle, EUpgradeCategory Category)
        {
            const int32 Price = GetUpgradePrice(World, Vehicle, Category);
            if (Price <= 0 || Credits < Price) return false;
            Credits -= Price;
            ++InstalledUpgrades.FindOrAdd(Vehicle).Levels[static_cast<uint8>(Category)];
            return true;
        }
        FCareerSnapshot ExportSnapshot() const
        {
            FCareerSnapshot S;
            S.ProfileId = ProfileId;
            S.Credits = Credits;
            S.DriverId = DriverId;
            for (int32 I=0; I<CareerWorldCount; ++I){S.Points[I]=Points[I];S.TrackRecords[I]=TrackRecords[I];S.CombatRecords[I]=CombatRecords[I];}
            S.SettledRaces = SettledRaces;
            S.OwnedVehicles = OwnedVehicles;
            S.InstalledUpgrades = InstalledUpgrades;
            return S;
        }
        bool ImportSnapshot(const FCareerSnapshot& S)
        {
            if (CareerSlotsForSchema(S.SchemaVersion)==0 || !S.ProfileId.IsValid() || S.Credits < 0 ||
                !S.OwnedVehicles.Contains(TEXT("V01")) || CanonicalCareerIndex(S.DriverId,TEXT('D'))==INDEX_NONE ||
                (S.SchemaVersion<4 && S.DriverId!=TEXT("D01"))) return false;
            const int32 Slots=CareerSlotsForSchema(S.SchemaVersion);
            for (int32 I=0; I<CareerWorldCount; ++I)
            {
                if (I>=Slots && S.Points[I]!=0) return false;
                if (S.Points[I] < 0) return false;
                if (I > 0 && S.Points[I] > 0 && S.Points[I-1] < QualificationThreshold) return false;
            }
            int64 RecordedFinishes=0;
            for(int32 I=0;I<CareerWorldCount;++I)
            {
                const auto& R=S.TrackRecords[I];
                if(!R.IsValid()||(S.SchemaVersion<7&&R.Split.GateCount!=0)||((S.SchemaVersion<6||I>=Slots)&&R.Finishes!=0)||
                    (I>0&&R.Finishes>0&&S.Points[I-1]<QualificationThreshold)||
                    int64(R.Wins)*10+int64(R.Podiums-R.Wins)*8>S.Points[I])return false;
                RecordedFinishes+=R.Finishes;
            }
            if(RecordedFinishes>S.SettledRaces.Num())return false;
            int64 Captured=0;
            for(int32 I=0;I<CareerWorldCount;++I)
            {
                const auto& R=S.CombatRecords[I];
                if(!R.IsValid()||((S.SchemaVersion<8||I>=Slots)&&R.CapturedRaces!=0)||
                    (I>0&&R.CapturedRaces>0&&S.Points[I-1]<QualificationThreshold))return false;
                Captured+=R.CapturedRaces;
            }
            if(Captured>S.SettledRaces.Num())return false;
            for (const auto& Id : S.SettledRaces) if (!Id.IsValid()) return false;
            for (const auto& Id : S.OwnedVehicles)
            {
                const int32 Index=CanonicalCareerIndex(Id,TEXT('V'));
                if (Index<0 || Index>=Slots) return false;
                for (int32 I=0; I<Index; ++I)
                    if (S.Points[I]<QualificationThreshold) return false;
            }
            for (const auto& Entry : S.InstalledUpgrades)
            {
                if (!S.OwnedVehicles.Contains(Entry.Key)) return false;
                for (uint8 Level : Entry.Value.Levels) if (Level > CareerUpgradeLimitForSchema(S.SchemaVersion)) return false;
            }
            ProfileId = S.ProfileId;
            Credits = S.Credits;
            DriverId = S.DriverId;
            for (int32 I=0; I<CareerWorldCount; ++I){Points[I]=S.Points[I];TrackRecords[I]=S.TrackRecords[I];CombatRecords[I]=S.CombatRecords[I];}
            SettledRaces = S.SettledRaces;
            OwnedVehicles = S.OwnedVehicles;
            InstalledUpgrades = S.InstalledUpgrades;
            return true;
        }
        // Only a trusted, successfully finished career ledger may supply this reward.
        // Race/world binding and durable atomic settlement belong to the session/save layer.
        bool Settle(const FGuid& Race, const FString& World, const FRaceReward& Reward,const FRecordedRaceTiming& Timing={},const FRaceRewardSummary* Summary=nullptr)
        {
            const int32 Index = WorldIndex(World);
            const int32 P = Reward.CareerPoints;
            if (!Race.IsValid() || SettledRaces.Contains(Race) || !IsUnlocked(World)
                || Reward.Credits < 0 || (P != 0 && P != 8 && P != 9 && P != 10)
                || Credits > MAX_int64 - Reward.Credits || Points[Index] > MAX_int64 - P)
                return false;
            Credits += Reward.Credits;
            Points[Index] += P;
            SettledRaces.Add(Race);
            if(Timing.IsValid()&&PointsForRank(Timing.Rank)==P)TrackRecords[Index].Record(Timing);
            // Optional statistics cannot block valid rewards.
            if(Summary)CombatRecords[Index].Record(*Summary,Reward.Credits);
            return true;
        }
    };
}
