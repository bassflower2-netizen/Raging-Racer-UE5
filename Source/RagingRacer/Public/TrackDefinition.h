#pragma once
#include "RaceGateGeometry.h"
#include <cstdint>

namespace RagingRacer
{
    // Closed planar prototype circuit. Segment widths are nominal upper bounds; gate
    // distances are ordered along the closed centreline, in centimetres.
    // Geometry rendering and collision for nonrectangular layouts are separate.
    class FTrackDefinition
    {
        TArray<FVector> Nodes;
        TArray<double> Widths;
        TArray<double> Prefix;
        TArray<double> GateDistances;
        double Length=0;
    public:
        bool Initialize(const TArray<FVector>& InNodes,const TArray<double>& InWidths,
            const TArray<double>& InGates)
        {
            const int32 N=InNodes.Num();
            if(N<3||N>256||InWidths.Num()!=N||InGates.Num()<2||InGates.Num()>256) return false;
            TArray<double> P;
            double L=0;
            for(int32 I=0;I<N;++I)
            {
                const auto& A=InNodes[I]; const auto& B=InNodes[(I+1)%N];
                if(A.ContainsNaN()||B.ContainsNaN()||!FMath::IsNearlyEqual(A.Z,B.Z)||
                    !FMath::IsFinite(InWidths[I])||InWidths[I]<250||InWidths[I]>3000) return false;
                const double D=FVector::Dist2D(A,B);
                if(!FMath::IsFinite(D)||D<100||D>1000000) return false;
                P.Add(L); L+=D;
            }
            double Last=-1;
            for(double G:InGates)
            {
                if(!FMath::IsFinite(G)||G<=Last||G<0||G>=L) return false;
                // Gates require a defined straight tangent, not a vertex.
                for(double S:P) if(FMath::Abs(G-S)<100) return false;
                if(L-G<100) return false;
                Last=G;
            }
            Nodes=InNodes;Widths=InWidths;Prefix=MoveTemp(P);GateDistances=InGates;Length=L;
            return true;
        }
        const TArray<double>& GetGateDistances() const{return GateDistances;}
        const TArray<FVector>& GetNodes() const{return Nodes;}
        const TArray<double>& GetHalfWidths() const{return Widths;}
        double GetLength() const{return Length;}
        int32 GetGateCount() const{return GateDistances.Num();}
        bool Sample(double S,FVector& Position,FVector& Forward,double& HalfWidth) const
        {
            if(Length<=0||!FMath::IsFinite(S)) return false;
            S=FMath::Fmod(S,Length);if(S<0)S+=Length;
            int32 I=Nodes.Num()-1;
            while(I>0&&Prefix[I]>S)--I;
            const FVector D=Nodes[(I+1)%Nodes.Num()]-Nodes[I];
            const double L=D.Size2D();
            Forward=D/L;Position=Nodes[I]+Forward*(S-Prefix[I]);HalfWidth=Widths[I];
            return true;
        }
        // Conservative symmetric half-width of the actual mitred road at S.
        // Intersect the perpendicular cross-section with both generated edges.
        double PhysicalHalfWidth(double S) const
        {
            if(Length<=0||!FMath::IsFinite(S))return 0;
            S=FMath::Fmod(S,Length);if(S<0)S+=Length;
            int32 I=Nodes.Num()-1;
            while(I>0&&Prefix[I]>S)--I;
            const int32 N=Nodes.Num(),J=(I+1)%N;
            FVector P,F;double W;
            if(!Sample(S,P,F,W))return 0;
            const FVector R=FVector::CrossProduct(FVector::UpVector,F);
            const auto OffsetAt=[&](int32 K)
            {
                const int32 Prev=(K+N-1)%N,Next=(K+1)%N;
                const FVector A=(Nodes[K]-Nodes[Prev]).GetSafeNormal2D(),B=(Nodes[Next]-Nodes[K]).GetSafeNormal2D();
                const FVector M=(FVector::CrossProduct(FVector::UpVector,A)+FVector::CrossProduct(FVector::UpVector,B)).GetSafeNormal2D();
                const double Dot=FVector::DotProduct(M,FVector::CrossProduct(FVector::UpVector,B));
                return Dot>=.5?M*(FMath::Min(Widths[Prev],Widths[K])/Dot):FVector::ZeroVector;
            };
            const FVector A=OffsetAt(I),B=OffsetAt(J);
            if(A.IsNearlyZero()||B.IsNearlyZero())return 0;
            double Result=W;
            for(double Side:{-1.0,1.0})
            {
                const FVector X=Nodes[I]+A*Side,Y=Nodes[J]+B*Side;
                const double Along=FVector::DotProduct(Y-X,F);
                if(Along<=0)return 0;
                const double T=FVector::DotProduct(P-X,F)/Along;
                if(T<0||T>1)return 0;
                Result=FMath::Min(Result,FMath::Abs(FVector::DotProduct(FMath::Lerp(X,Y,T)-P,R)));
            }
            return Result;
        }
        TArray<FRaceGateGeometry> Gates() const
        {
            TArray<FRaceGateGeometry> Result;
            for(double S:GateDistances)
            {
                FVector P,F;double W;
                if(Sample(S,P,F,W))
                {
                    const double Physical=PhysicalHalfWidth(S);
                    if(Physical<=50)return {};
                    Result.Add({P,F,Physical-50,300});
                }
            }
            return Result;
        }
        // Stable quantized geometry fingerprint, not a cryptographic identity.
        // Increment the seed if road/gate interpretation changes.
        int32 SplitLayoutRevision() const
        {
            if(Length<=0||GateDistances.Num()<2||GateDistances.Num()>64)return 0;
            std::uint32_t Hash=2166136261u;
            const auto Mix=[&](std::uint32_t V){for(int32 I=0;I<4;++I){Hash^=(V>>(I*8))&255u;Hash*=16777619u;}};
            const auto Quantize=[&](double V,double Scale)
            {
                const double Q=V*Scale;
                if(!FMath::IsFinite(Q)||FMath::Abs(Q)>2000000000.)return false;
                Mix(std::uint32_t(int32(Q>=0?Q+.5:Q-.5)));return true;
            };
            Mix(1);Mix(std::uint32_t(Nodes.Num()));Mix(std::uint32_t(GateDistances.Num()));
            for(int32 I=0;I<Nodes.Num();++I)
            {
                const auto& N=Nodes[I];
                if(!Quantize(N.X,10)||!Quantize(N.Y,10)||!Quantize(N.Z,10)||!Quantize(Widths[I],10))return 0;
            }
            const auto Actual=Gates();
            if(Actual.Num()!=GateDistances.Num())return 0;
            for(const auto& G:Actual)
            {
                if(!Quantize(G.Center.X,10)||!Quantize(G.Center.Y,10)||!Quantize(G.Center.Z,10)||
                    !Quantize(G.Forward.X,1000000)||!Quantize(G.Forward.Y,1000000)||
                    !Quantize(G.HalfWidth,10)||!Quantize(G.HalfHeight,10))return 0;
            }
            return int32((Hash&0x7fffffffu)|1u);
        }
        bool ProjectNearest(const FVector& Position,double& Distance,double& Offset) const
        {
            if(Length<=0||Position.ContainsNaN())return false;
            double Best=MAX_dbl;
            for(int32 I=0;I<Nodes.Num();++I)
            {
                const FVector D=Nodes[(I+1)%Nodes.Num()]-Nodes[I];
                const double L=D.Size2D();
                const double T=FMath::Clamp(FVector::DotProduct(Position-Nodes[I],D)/(L*L),0.0,1.0);
                const double Dist=FVector::DistSquared2D(Position,Nodes[I]+D*T);
                if(Dist<Best){Best=Dist;Distance=Prefix[I]+T*L;}
            }
            Offset=FMath::Sqrt(Best);
            if(Distance>=Length)Distance=0;
            return true;
        }
        // Shared projection constrained to the accepted checkpoint sector.
        // Return its exact clamped arc coordinate; rank interpolation and
        // tactical lookahead consume this same candidate selection.
        bool ProjectExpectedSector(int64 Progress,int32 NextGate,const FVector& Position,
            double& OutS,double& OutStart,double& OutEnd) const
        {
            if(Length<=0||Position.ContainsNaN()||Progress<0||!GateDistances.IsValidIndex(NextGate)) return false;
            const double Start=Progress==0?0:GateDistances[(NextGate+GateDistances.Num()-1)%GateDistances.Num()];
            double End=GateDistances[NextGate];if(End<=Start)End+=Length;
            double Best=MAX_dbl,BestS=0;
            for(int32 I=0;I<Nodes.Num();++I)
            {
                const FVector D=Nodes[(I+1)%Nodes.Num()]-Nodes[I];
                const double L=D.Size2D();
                const double T=FMath::Clamp(FVector::DotProduct(Position-Nodes[I],D)/(L*L),0.0,1.0);
                const double Dist=FVector::DistSquared2D(Position,Nodes[I]+D*T);
                if(Dist>FMath::Square(Widths[I])) continue;
                for(int32 Wrap=0;Wrap<=1;++Wrap)
                {
                    const double S=Prefix[I]+T*L+Wrap*Length;
                    if(S<Start-1||S>End+1) continue;
                    if(Dist<Best){Best=Dist;BestS=S;}
                }
            }
            if(Best==MAX_dbl)return false;
            OutS=FMath::Clamp(BestS,Start,End);
            OutStart=Start;OutEnd=End;
            return true;
        }
        bool SectorFraction(int64 Progress,int32 NextGate,const FVector& Position,double& Out) const
        {
            double S=0,Start=0,End=0;
            if(!ProjectExpectedSector(Progress,NextGate,Position,S,Start,End))return false;
            Out=FMath::Clamp((S-Start)/(End-Start),0.0,.999999);
            return true;
        }
    };
}
