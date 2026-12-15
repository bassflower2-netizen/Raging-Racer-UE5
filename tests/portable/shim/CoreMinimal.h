#pragma once
// Test-only adapter for the small value types used by the selected pure headers.
// Never include this directory in Unreal Build Tool or package it with the game.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <utility>
using int32=std::int32_t;
using int64=std::int64_t;
using uint8=std::uint8_t;
using TCHAR=char;
#define TEXT(x) x
template<class T> struct TArray : std::vector<T> {
    using std::vector<T>::vector;
    int32 Num() const { return static_cast<int32>(this->size()); }
    bool IsEmpty() const { return this->empty(); }
    void Add(const T& V) { this->push_back(V); }
};
struct FString {
    std::string Value;
    FString()=default;
    FString(const char* V):Value(V){}
    const char* operator*() const { return Value.c_str(); }
    bool operator==(const FString& V) const { return Value==V.Value; }
    int32 Len() const { return static_cast<int32>(Value.size()); }
    bool IsEmpty() const { return Value.empty(); }
    auto begin() const { return Value.begin(); }
    auto end() const { return Value.end(); }
    template<class... A> static FString Printf(const char* F,A... Args) {
        char B[256];
        std::snprintf(B,sizeof(B),F,Args...);
        return FString(B);
    }
    void ParseIntoArray(TArray<FString>& Out,const char* Delimiter,bool CullEmpty) const {
        Out.clear();
        const std::string D(Delimiter);
        std::size_t Start=0;
        for(;;) {
            const auto Stop=Value.find(D,Start);
            const auto Token=Value.substr(Start,Stop==std::string::npos?Stop:Stop-Start);
            if(!CullEmpty||!Token.empty())Out.Add(FString(Token.c_str()));
            if(Stop==std::string::npos)break;
            Start=Stop+D.size();
        }
    }
};
struct FCString { static int32 Atoi(const char* S) { return std::atoi(S); } };
struct FIntPoint {
    int32 X,Y;
    bool operator==(const FIntPoint&) const=default;
};
struct FMath {
    template<class T> static T Min(T A,T B){return std::min(A,B);}
    template<class T> static T Max(T A,T B){return std::max(A,B);}
    template<class T> static T Clamp(T V,T A,T B){return std::clamp(V,A,B);}
    static bool IsFinite(double V){return std::isfinite(V);}
};
