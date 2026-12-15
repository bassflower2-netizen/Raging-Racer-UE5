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
        constexpr int32 RecordBytes = 56;
        bool Transfer(FArchive& Ar, FPendingRaceRecord& R)
        {
            uint32 Header = Magic;
            // Journal format unchanged; driver choice does not affect settled rewards.
            uint32 Schema = 3;
            Ar << Header << Schema;
            if (Ar.IsError() || Header != Magic || (Schema>3 || CareerSlotsForSchema(Schema)==0)) return false;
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
            return R.IsValid();
        }
    }

    bool FPendingRaceCodec::Encode(const FPendingRaceRecord& Record, TArray<uint8>& Out)
    {
        if (!Record.IsValid()) return false;
        auto Copy = Record;
        TArray<uint8> Bytes;
        FMemoryWriter Writer(Bytes, true);
        if (!Transfer(Writer, Copy) || Bytes.Num() != RecordBytes) return false;
        uint32 CRC = FCrc::MemCrc32(Bytes.GetData(), Bytes.Num());
        Writer << CRC;
        if (Writer.IsError()) return false;
        Out = MoveTemp(Bytes);
        return true;
    }

    bool FPendingRaceCodec::Decode(const TArray<uint8>& Bytes, FPendingRaceRecord& Out)
    {
        if (Bytes.Num() != RecordBytes + 4) return false;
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
