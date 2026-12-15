#pragma once
#include "CareerProgress.h"

namespace RagingRacer
{
    // Bounded binary encoding for local saves. Not an authentication mechanism.
    class RAGINGRACER_API FCareerSaveCodec
    {
    public:
        static constexpr int32 MaxBytes = 8 * 1024 * 1024;
        static constexpr int32 MaxRaces = 200000;
        static bool Encode(const FCareerProgress& Career, TArray<uint8>& Out);
        static bool Decode(const TArray<uint8>& Bytes, FCareerProgress& Out);
    };
}
