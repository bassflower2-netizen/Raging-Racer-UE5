#pragma once
#include "CareerProgress.h"
#include "GreyboxCourse.h"

namespace RagingRacer
{
    // Only worlds and chassis with implemented fixture consumers are selectable.
    inline bool CanEnterGreyboxCareer(const FCareerProgress& Career, const FString& World, const FString& Vehicle)
    {
        FGreyboxCourse Course;
        return World != TEXT("P04") && FGreyboxCourse::Resolve(World,Course) &&
            (Vehicle == TEXT("V01") || Vehicle == TEXT("V02") || Vehicle == TEXT("V03")) &&
            Career.CanEnterRace(World,Vehicle);
    }
    inline FString NextGreyboxSelection(const FCareerProgress& Career, const FString& World,
        const FString& Vehicle, bool bWorld)
    {
        const TCHAR* Worlds[] = {TEXT("P01"),TEXT("P02"),TEXT("P03")};
        const TCHAR* Vehicles[] = {TEXT("V01"),TEXT("V02"),TEXT("V03")};
        const auto* Options = bWorld ? Worlds : Vehicles;
        const FString& Current = bWorld ? World : Vehicle;
        int32 Index = INDEX_NONE;
        for (int32 I=0; I<3; ++I) if (Current == Options[I]) Index=I;
        if (Index == INDEX_NONE) return Current;
        for (int32 Offset=1; Offset<3; ++Offset)
        {
            const FString Candidate=Options[(Index+Offset)%3];
            if (CanEnterGreyboxCareer(Career,bWorld ? Candidate : World,bWorld ? Vehicle : Candidate))
                return Candidate;
        }
        return Current;
    }
}
