#pragma once
#include "CareerProgress.h"
#include "GreyboxCourse.h"

namespace RagingRacer
{
    // Only worlds and chassis with implemented fixture consumers are selectable.
    inline bool CanEnterGreyboxCareer(const FCareerProgress& Career, const FString& World, const FString& Vehicle)
    {
        FGreyboxCourse Course;
        return FGreyboxCourse::Resolve(World,Course) &&
            (Vehicle == TEXT("V01") || Vehicle == TEXT("V02") || Vehicle == TEXT("V03") || Vehicle == TEXT("V04") || Vehicle == TEXT("V05") || Vehicle == TEXT("V06") || Vehicle == TEXT("V07") || Vehicle == TEXT("V08") || Vehicle == TEXT("V09") || Vehicle == TEXT("V10") || Vehicle == TEXT("V11") || Vehicle == TEXT("V12")) &&
            Career.CanEnterRace(World,Vehicle);
    }
    inline FString NextGreyboxSelection(const FCareerProgress& Career, const FString& World,
        const FString& Vehicle, bool bWorld)
    {
        const TCHAR* Worlds[] = {TEXT("P01"),TEXT("P02"),TEXT("P03"),TEXT("P04"),TEXT("P05"),TEXT("P06"),TEXT("P07"),TEXT("P08"),TEXT("P09"),TEXT("P10"),TEXT("P11"),TEXT("P12")};
        const TCHAR* Vehicles[] = {TEXT("V01"),TEXT("V02"),TEXT("V03"),TEXT("V04"),TEXT("V05"),TEXT("V06"),TEXT("V07"),TEXT("V08"),TEXT("V09"),TEXT("V10"),TEXT("V11"),TEXT("V12")};
        const auto* Options = bWorld ? Worlds : Vehicles;
        const FString& Current = bWorld ? World : Vehicle;
        int32 Index = INDEX_NONE;
        for (int32 I=0; I<12; ++I) if (Current == Options[I]) Index=I;
        if (Index == INDEX_NONE) return Current;
        for (int32 Offset=1; Offset<12; ++Offset)
        {
            const FString Candidate=Options[(Index+Offset)%12];
            if (CanEnterGreyboxCareer(Career,bWorld ? Candidate : World,bWorld ? Vehicle : Candidate))
                return Candidate;
        }
        return Current;
    }
}
