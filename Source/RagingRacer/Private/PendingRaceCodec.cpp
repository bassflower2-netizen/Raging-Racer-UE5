#include "PendingRaceCodec.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"
#include "Misc/Crc.h"

namespace RagingRacer
{
    namespace
    {
        constexpr uint32 Magic = 0x52525031;
        // Fixed-width encoding, no untrusted variable-length allocation.
        constexpr int32 LegacyRecordBytes = 56, TimedRecordBytes = 64, SplitRecordBytes=64+8+4*MaxSavedSplitGates, SummaryRecordBytes=SplitRecordBytes+28;
        bool Transfer(FArchive& Ar, FPendingRaceRecord& R)
        {
            uint32 Header = Magic;
            // Keep the historical format for untimed results; v4 adds two fixed timing fields.
            uint32 Schema = R.bHasRewardSummary?6:R.Timing.IsValid()?(R.Timing.Split.GateCount>0?5:4):3;
            Ar << Header << Schema;
            if (Ar.IsError() || Header != Magic || (Schema>6 || CareerSlotsForSchema(Schema)==0)) return false;
            Ar << R.Race << R.Profile << R.Rank << R.Credits;
            uint8 World = 0, Vehicle = 0;
            uint16 Reserved = 0;
            if (Ar.IsSaving())
            {
                World = static_cast<uint8>(FCString::Atoi(*R.World.Mid(1)));
                Vehicle = static_cast<uint8>(FCString::Atoi(*R.Vehicle.Mid(1)));
            }
            Ar << World << Vehicle << Reserved;
            const uint8 MaxSlot = CareerSlotsForSchema(Schema);
            if (Ar.IsError() || World < 1 || World > MaxSlot || Vehicle < 1 || Vehicle > MaxSlot || Reserved != 0) return false;
            if (Ar.IsLoading())
            {
                R.World = FString::Printf(TEXT("P%02d"), int32(World));
                R.Vehicle = FString::Printf(TEXT("V%02d"), int32(Vehicle));
            }
            if(Schema>=4)
            {
                Ar << R.Timing.RaceMs << R.Timing.BestLapMs;
                R.Timing.Rank=Schema==6&&R.Timing.RaceMs==0&&R.Timing.BestLapMs==0?0:R.Rank;
                if(Schema>=5)
                {
                    auto& Split=R.Timing.Split;
                    Ar << Split.LayoutRevision << Split.GateCount;
                    for(auto& Ms:Split.CumulativeMs)Ar << Ms;
                    if(Schema==5&&Split.GateCount==0)return false;
                }
                if(Schema<6&&!R.Timing.IsValid())return false;
            }
            if(Schema==6)
            {
                R.bHasRewardSummary=true;
                auto& S=R.RewardSummary;
                Ar << S.Destructions << S.DestructionCredits << S.Pickups << S.PickupCredits;
                if(Ar.IsLoading())S.Total=R.Credits;
            }
            return !Ar.IsError()&&R.IsValid();
        }
    }

    bool FPendingRaceCodec::Encode(const FPendingRaceRecord& Record, TArray<uint8>& Out)
    {
        if (!Record.IsValid()) return false;
        auto Copy = Record;
        TArray<uint8> Bytes;
        FMemoryWriter Writer(Bytes, true);
        if (!Transfer(Writer, Copy) || Bytes.Num() != (Record.bHasRewardSummary?SummaryRecordBytes:Record.Timing.IsValid()?(Record.Timing.Split.GateCount>0?SplitRecordBytes:TimedRecordBytes):LegacyRecordBytes)) return false;
        uint32 CRC = FCrc::MemCrc32(Bytes.GetData(), Bytes.Num());
        Writer << CRC;
        if (Writer.IsError()) return false;
        Out = MoveTemp(Bytes);
        return true;
    }

    bool FPendingRaceCodec::Decode(const TArray<uint8>& Bytes, FPendingRaceRecord& Out)
    {
        if (Bytes.Num()!=LegacyRecordBytes+4&&Bytes.Num()!=TimedRecordBytes+4&&Bytes.Num()!=SplitRecordBytes+4&&Bytes.Num()!=SummaryRecordBytes+4)return false;
        const int32 RecordBytes=Bytes.Num()-4;
        FMemoryReader Reader(Bytes, true);
        FPendingRaceRecord Candidate;
        if (!Transfer(Reader, Candidate) || Reader.Tell() != RecordBytes) return false;
        uint32 CRC = 0;
        Reader << CRC;
        if (Reader.IsError() || CRC != FCrc::MemCrc32(Bytes.GetData(), RecordBytes)) return false;
        Out = MoveTemp(Candidate);
        return true;
    }
}
