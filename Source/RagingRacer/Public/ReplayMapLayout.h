#pragma once
#include "MinimapProjection.h"
#include "RaceMapReplay.h"

namespace RagingRacer
{
    struct FReplayMarker
    {
        FVector2D Anchor=FVector2D::ZeroVector,Label=FVector2D::ZeroVector;
        bool Visible=false,Offset=false;
    };
    struct FReplayTrail
    {
        static constexpr int32 Steps=12;
        struct FStroke
        {
            FVector From=FVector::ZeroVector,To=FVector::ZeroVector;
            int32 Slot=0,Age=0;
        };
        // One backwards lookup per time slice, shared across all cars.
        // Never bridge an outage or draw an invisible rival's past path.
        template<class DrawStroke>
        static void Draw(const FRaceMapReplay& Tape,const FMapReplayFrame& Now,DrawStroke DrawLine)
        {
            bool Active[4]={true,true,true,true};
            FMapReplayFrame Recent=Now;
            for(int32 Age=0;Age<Steps;++Age)
            {
                FMapReplayFrame Past;
                if(!Tape.Sample(Now.Time-.1*(Age+1),Past))break;
                bool Any=false;
                for(int32 Slot=0;Slot<4;++Slot)
                {
                    if(!Active[Slot])continue;
                    const auto& A=Past.Cars[Slot];
                    const auto& B=Recent.Cars[Slot];
                    if(A.State!=EMapCarState::Racing||B.State!=EMapCarState::Racing||
                        FVector::Dist2D(A.Position,B.Position)>600.)
                    {Active[Slot]=false;continue;}
                    if(FVector::Dist2D(A.Position,B.Position)>.01)
                        DrawLine(FStroke{A.Position,B.Position,Slot,Age});
                    Any=true;
                }
                if(!Any)break;
                Recent=Past;
            }
        }
    };
    struct FReplayMapLayout
    {
        FReplayMarker Cars[4];

        // The map's local plot is 600 x 408 with padding for a 24 px
        // number. Keep the player anchored and displace labels only.
        static FReplayMapLayout Build(const FMapReplayFrame& Frame,const FMinimapProjection& Map)
        {
            FReplayMapLayout Out;
            for(int32 I=0;I<4;++I)
            {
                auto& Mark=Out.Cars[I];
                const auto& Car=Frame.Cars[I];
                if(Car.State!=EMapCarState::Racing||!Map.Project(Car.Position,Mark.Anchor))continue;
                double Best=MAX_dbl;
                for(int32 Ring=0;Ring<=3&&Best==MAX_dbl;++Ring)
                    for(int32 U=-Ring;U<=Ring;++U)
                        for(int32 V=-Ring;V<=Ring;++V)
                        {
                            if(FMath::Max(FMath::Abs(U),FMath::Abs(V))!=Ring)continue;
                            const FVector2D Candidate=Mark.Anchor+FVector2D(28.*U,28.*V);
                            if(Candidate.X<34.||Candidate.X>606.||Candidate.Y<80.||Candidate.Y>460.)continue;
                            bool Clear=true;
                            double Separation=10000.;
                            for(int32 J=0;J<I;++J)
                            {
                                if(!Out.Cars[J].Visible)continue;
                                const auto D=Candidate-Out.Cars[J].Label;
                                if(FMath::Abs(D.X)<26.&&FMath::Abs(D.Y)<26.){Clear=false;break;}
                                Separation=FMath::Min(Separation,D.X*D.X+D.Y*D.Y);
                            }
                            if(!Clear)continue;
                            // Among equally short leaders, point away from
                            // the other cars instead of back into the group.
                            const double Score=double(U*U+V*V)*20000.-Separation;
                            if(Score>=Best)continue;
                            Mark.Label=Candidate;
                            Mark.Visible=true;
                            Mark.Offset=Ring>0;
                            Best=Score;
                        }
            }
            return Out;
        }
    };
}
