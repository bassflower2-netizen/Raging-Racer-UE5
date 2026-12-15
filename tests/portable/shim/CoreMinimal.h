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
#include <map>
#include <set>
#include <limits>
using int32=std::int32_t;
using int64=std::int64_t;
using uint8=std::uint8_t;
using uint64=std::uint64_t;
inline constexpr int64 MAX_int64=std::numeric_limits<int64>::max();
template<class T> constexpr auto MoveTemp(T& V){return std::move(V); }
using TCHAR=char;
#define TEXT(x) x
template<class T> struct TArray : std::vector<T> {
    using std::vector<T>::vector;
    int32 Num() const { return static_cast<int32>(this->size()); }
    bool IsEmpty() const { return this->empty(); }
    void Add(const T& V) { this->push_back(V); }
    bool Contains(const T& V) const { return IndexOfByKey(V)>=0; }
    int32 IndexOfByKey(const T& V) const {
        const auto It=std::find(this->begin(),this->end(),V);
        return It==this->end()?-1:static_cast<int32>(It-this->begin());
    }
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

struct FGuid {
    uint64 Value=0;
    bool IsValid() const { return Value!=0; }
    bool operator==(const FGuid&) const=default;
    bool operator<(const FGuid& Other) const {return Value<Other.Value;}
    static FGuid NewGuid(){static uint64 Next=0;return {++Next};}
};
template<class T> struct TSet {
    std::set<T> Values;
    bool Contains(const T& V) const {return Values.contains(V);}
    void Add(const T& V){Values.insert(V);}
    int32 Num() const {return static_cast<int32>(Values.size());}
};
template<class K,class V> struct TMap {
    std::map<K,V> Values;
    bool Contains(const K& Key) const {return Values.contains(Key);}
    void Add(const K& Key,const V& Value){Values.insert_or_assign(Key,Value);}
    V& FindOrAdd(const K& Key){return Values[Key];}
    V* Find(const K& Key){auto I=Values.find(Key);return I==Values.end()?nullptr:&I->second;}
    const V* Find(const K& Key) const {auto I=Values.find(Key);return I==Values.end()?nullptr:&I->second;}
    const V& FindChecked(const K& Key) const {return Values.at(Key);}
};
struct FTransform {
    double X=0,Y=0,Z=0,Yaw=0;
    static const FTransform Identity;
    bool ContainsNaN() const {return !std::isfinite(X)||!std::isfinite(Y)||!std::isfinite(Z)||!std::isfinite(Yaw);}
    bool operator==(const FTransform&) const=default;
};
inline const FTransform FTransform::Identity{};
