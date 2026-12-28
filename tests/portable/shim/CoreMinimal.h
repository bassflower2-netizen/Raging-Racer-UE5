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
#include <random>
#include <functional>
#include <cctype>
using int16=std::int16_t;
using int32=std::int32_t;
inline constexpr double PI=3.14159265358979323846;
inline constexpr int32 INDEX_NONE=-1;
using int64=std::int64_t;
using uint8=std::uint8_t;
using uint64=std::uint64_t;
inline constexpr int64 MAX_int64=std::numeric_limits<int64>::max();
template<class T> constexpr auto MoveTemp(T& V){return std::move(V); }
using TCHAR=char;
template<class T> using TFunction=std::function<T>;
#define TEXT(x) x
template<class T> struct TArray : std::vector<T> {
    using std::vector<T>::vector;
    int32 Num() const { return static_cast<int32>(this->size()); }
    void Reserve(int32 N){this->reserve(N);}
    bool IsEmpty() const { return this->empty(); }
    void Add(const T& V) { this->push_back(V); }
    const T& Last() const {return this->back();}
    bool IsValidIndex(int32 I) const {return I>=0&&I<Num();}
    void Append(const TArray& V){this->insert(this->end(),V.begin(),V.end());}
    template<class P> void Sort(P Pred){std::sort(this->begin(),this->end(),Pred);}
    void Swap(int32 A,int32 B){std::swap((*this)[A],(*this)[B]);}
    void RemoveAtSwap(int32 I){(*this)[I]=this->back();this->pop_back();}
    bool Contains(const T& V) const { return IndexOfByKey(V)>=0; }
    int32 IndexOfByKey(const T& V) const {
        const auto It=std::find(this->begin(),this->end(),V);
        return It==this->end()?-1:static_cast<int32>(It-this->begin());
    }
};
enum class ESearchCase { IgnoreCase, CaseSensitive };
struct FString {
    std::string Value;
    FString()=default;
    FString(const char* V):Value(V){}
    const char* operator*() const { return Value.c_str(); }
    bool operator==(const FString& V) const { return Value==V.Value; }
    bool Contains(const char* S,ESearchCase Mode) const {
        std::string A=Value,B=S;
        if(Mode==ESearchCase::IgnoreCase) {
            for(char& C:A)C=static_cast<char>(std::tolower(static_cast<unsigned char>(C)));
            for(char& C:B)C=static_cast<char>(std::tolower(static_cast<unsigned char>(C)));
        }
        return A.find(B)!=std::string::npos;
    }
    int32 Len() const { return static_cast<int32>(Value.size()); }
    char operator[](int32 I)const{return Value.at(I);}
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
    static int32 CeilToInt(double V){return static_cast<int32>(std::ceil(V));}
    static int32 FloorToInt(double V){return static_cast<int32>(std::floor(V));}
    static int32 RoundToInt(double V){return static_cast<int32>(std::round(V));}
    static double RoundToDouble(double V){return std::round(V);}
    static double Atan2(double Y,double X){return std::atan2(Y,X);}
    static double RadiansToDegrees(double V){return V*180.0/3.14159265358979323846;}
    static double FindDeltaAngleDegrees(double A,double B){return UnwindDegrees(B-A);}
    static double Abs(double V){return std::abs(V);}
    static double Exp(double V){return std::exp(V);}
    static double Sqrt(double V){return std::sqrt(V);}
    static double Pow(double V,double E){return std::pow(V,E);}
    static double Sin(double V){return std::sin(V);}
    static double Fmod(double V,double M){return std::fmod(V,M);}
    static double Square(double V){return V*V;}
    static bool IsNearlyEqual(double A,double B,double Tol=1.e-8){return Abs(A-B)<=Tol;}
    static double UnwindDegrees(double V){V=std::fmod(V,360.);return V>180?V-360:V< -180?V+360:V;}
    template<class T> static T Lerp(const T& A,const T& B,double F){return A+(B-A)*F;}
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

inline constexpr double UE_SMALL_NUMBER=1.e-8;
inline constexpr double MAX_dbl=std::numeric_limits<double>::max();
struct FVector2D {
    double X=0,Y=0;
    static const FVector2D ZeroVector;
    bool ContainsNaN()const{return !std::isfinite(X)||!std::isfinite(Y);}
    FVector2D operator+(const FVector2D& B)const{return {X+B.X,Y+B.Y};}
    FVector2D operator-(const FVector2D& B)const{return {X-B.X,Y-B.Y};}
    FVector2D operator*(double S)const{return {X*S,Y*S};}
};
inline const FVector2D FVector2D::ZeroVector{};
struct FVector {
    double X=0,Y=0,Z=0;
    static const FVector ZeroVector,ForwardVector,UpVector;
    FVector operator+(const FVector& B) const{return {X+B.X,Y+B.Y,Z+B.Z};}
    FVector operator-(const FVector& B) const{return {X-B.X,Y-B.Y,Z-B.Z};}
    FVector operator*(double S) const{return {X*S,Y*S,Z*S};}
    FVector operator/(double S) const{return *this*(1/S);}
    FVector& operator-=(const FVector& B){*this=*this-B;return *this;}
    bool ContainsNaN() const{return !std::isfinite(X)||!std::isfinite(Y)||!std::isfinite(Z);}
    double SizeSquared2D() const{return X*X+Y*Y;}
    double SizeSquared() const{return SizeSquared2D()+Z*Z;}
    double Size2D() const{return std::sqrt(SizeSquared2D());}
    double Size() const{return std::sqrt(SizeSquared());}
    bool IsNearlyZero(double T=1.e-4) const{return std::abs(X)<=T&&std::abs(Y)<=T&&std::abs(Z)<=T;}
    bool Equals(const FVector& B,double T=1.e-4)const{return (*this-B).IsNearlyZero(T);}
    FVector GetSafeNormal() const{const double S=SizeSquared();return S>=1.e-8?*this/std::sqrt(S):ZeroVector;}
    FVector GetSafeNormal2D()const{return FVector{X,Y,0}.GetSafeNormal();}
    FVector GetClampedToMaxSize(double M)const{return SizeSquared()>M*M?GetSafeNormal()*M:*this;}
    static double DotProduct(const FVector& A,const FVector& B){return A.X*B.X+A.Y*B.Y+A.Z*B.Z;}
    static FVector CrossProduct(const FVector& A,const FVector& B){return {A.Y*B.Z-A.Z*B.Y,A.Z*B.X-A.X*B.Z,A.X*B.Y-A.Y*B.X};}
    static double DistSquared2D(const FVector& A,const FVector& B){return (A-B).SizeSquared2D();}
    static double Dist2D(const FVector& A,const FVector& B){return (A-B).Size2D();}
};
inline const FVector FVector::ZeroVector{},FVector::ForwardVector{1,0,0},FVector::UpVector{0,0,1};
struct FRotator{
    double Pitch,Yaw,Roll;
    FVector Vector()const{constexpr double R=3.14159265358979323846/180;return {std::cos(Pitch*R)*std::cos(Yaw*R),std::cos(Pitch*R)*std::sin(Yaw*R),std::sin(Pitch*R)};}
};
struct FBox{
    FVector Min,Max;
    bool IsInsideOrOn(const FVector& P)const{return P.X>=Min.X&&P.X<=Max.X&&P.Y>=Min.Y&&P.Y<=Max.Y&&P.Z>=Min.Z&&P.Z<=Max.Z;}
    FBox ExpandBy(double D)const{return {Min-FVector{D,D,D},Max+FVector{D,D,D}};}
};
// Independent deterministic generator; not Unreal's random sequence.
struct FRandomStream {
    std::mt19937 R;
    explicit FRandomStream(int32 Seed):R(static_cast<unsigned>(Seed)){}
    double FRand(){return std::generate_canonical<double,24>(R);}
    double FRandRange(double A,double B){return A+(B-A)*FRand();}
    int32 RandRange(int32 A,int32 B){return std::uniform_int_distribution<int32>(A,B)(R);}
};
