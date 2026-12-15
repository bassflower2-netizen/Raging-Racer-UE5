#include "CareerSaveCodec.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"
#include "Misc/Crc.h"

namespace RagingRacer
{
    namespace
    {
        constexpr uint32 Magic = 0x52524331;
        bool Transfer(FArchive& Ar, FCareerSnapshot& S)
        {
            uint32 Header = Magic;
            Ar << Header << S.SchemaVersion;
            if (Ar.IsError() || Header != Magic || (S.SchemaVersion != 1 && S.SchemaVersion != CareerSchemaVersion)) return false;
            Ar << S.ProfileId << S.Credits;
            const int32 Slots = S.SchemaVersion == 1 ? LegacyCareerWorldCount : CareerWorldCount;
            for (int32 I=0; I<Slots; ++I) Ar << S.Points[I];
            int32 Count = S.SettledRaces.Num();
            Ar << Count;
            if (Ar.IsError() || Count < 0 || Count > FCareerSaveCodec::MaxRaces) return false;
            if (Ar.IsSaving())
            {
                for (auto Id : S.SettledRaces) Ar << Id;
            }
            else
            {
                for (int32 I=0; I<Count; ++I)
                {
                    FGuid Id;
                    Ar << Id;
                    if (Ar.IsError() || !Id.IsValid() || S.SettledRaces.Contains(Id)) return false;
                    S.SettledRaces.Add(Id);
                }
            }
            // Fixed canonical test-car slots avoid untrusted variable-length strings.
            for (int32 I=1; I<=Slots; ++I)
            {
                const FString Id = FString::Printf(TEXT("V%02d"), I);
                uint8 Owned = S.OwnedVehicles.Contains(Id) ? 1 : 0;
                FVehicleUpgrades U;
                if (const auto* Found = S.InstalledUpgrades.Find(Id)) U = *Found;
                Ar << Owned;
                for (auto& Level : U.Levels) Ar << Level;
                if (Ar.IsError() || Owned > 1) return false;
                bool bAny = false;
                for (uint8 Level : U.Levels)
                {
                    if (Level > 1 || (!Owned && Level)) return false;
                    bAny |= Level != 0;
                }
                if (Ar.IsLoading() && Owned)
                {
                    S.OwnedVehicles.Add(Id);
                    if (bAny) S.InstalledUpgrades.Add(Id, U);
                }
            }
            return !Ar.IsError();
        }
    }

    bool FCareerSaveCodec::Encode(const FCareerProgress& Career, TArray<uint8>& Out)
    {
        auto Snapshot = Career.ExportSnapshot();
        FCareerProgress Validated;
        if (!Validated.ImportSnapshot(Snapshot)) return false;
        TArray<uint8> Candidate;
        FMemoryWriter Writer(Candidate, true);
        if (!Transfer(Writer, Snapshot)) return false;
        uint32 Checksum = FCrc::MemCrc32(Candidate.GetData(), Candidate.Num());
        Writer << Checksum;
        if (Writer.IsError() || Candidate.Num() > MaxBytes) return false;
        Out = MoveTemp(Candidate);
        return true;
    }

    bool FCareerSaveCodec::Decode(const TArray<uint8>& Bytes, FCareerProgress& Out)
    {
        if (Bytes.Num() < 4 || Bytes.Num() > MaxBytes) return false;
        FMemoryReader Reader(Bytes, true);
        FCareerSnapshot Snapshot;
        if (!Transfer(Reader, Snapshot) || Reader.Tell() != Bytes.Num() - 4) return false;
        uint32 Stored = 0;
        Reader << Stored;
        if (Reader.IsError() || Stored != FCrc::MemCrc32(Bytes.GetData(), Bytes.Num() - 4)) return false;
        return Out.ImportSnapshot(Snapshot);
    }
}
