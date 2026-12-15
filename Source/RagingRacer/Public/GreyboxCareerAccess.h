#pragma once
#include "CareerProgress.h"
#include "GreyboxCourse.h"

namespace RagingRacer
{
    // Only worlds and chassis with implemented fixture consumers are selectable.
    inline bool CanEnterGreyboxCareer(const FCareerProgress& Career, const FString& World, const FString& Vehicle)
    {
        FGreyboxCourse Course;
        return World != TEXT("P03") && FGreyboxCourse::Resolve(World,Course) &&
            (Vehicle == TEXT("V01") || Vehicle == TEXT("V02")) &&
            Career.CanEnterRace(World,Vehicle);
    }
}
