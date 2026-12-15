#pragma once
#include "PendingRaceRecord.h"

namespace RagingRacer
{
    class RAGINGRACER_API FPendingRaceCodec
    {
    public:
        static bool Encode(const FPendingRaceRecord& Record, TArray<uint8>& Out);
        static bool Decode(const TArray<uint8>& Bytes, FPendingRaceRecord& Out);
    };
}
