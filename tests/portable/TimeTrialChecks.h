#pragma once
#include "TimeTrialGhost.h"

void CheckTimeTrialGhost()
{
    const FTrialKey Choice{11,8,7,1};
    const FGuid Id=FGuid::NewGuid();
    const TArray<FRaceGateGeometry> Gates={FRaceGateGeometry{},{{1000.,0.,0.}}};
    FRaceDirectorState Race;
    FTimeTrialGhost Ghost;
    Ghost.Begin(Choice);
    CHECK(Choice.Valid()&&Race.Begin({Id},Id,2,3,1.));
    FVector At;
    double Delta=0.;
    const auto Move=[&](double X,double Seconds,bool Enabled=true,double Fraction=1.)
    {
        const FRacerMotion M{Id,{X-10.,0.,0.},{X+10.,0.,0.},Enabled,Enabled,Fraction};
        CHECK(FRaceMotionBatch::Advance(Race,Gates,{M},Seconds));
        Ghost.Observe(Race,M,Gates[0]);
    };
    Move(0.,1.); // Countdown motion cannot start the clock.
    Move(1000.,1.);Move(0.,.1,false);
    CHECK(Ghost.ReferenceTime()==0.&&!Ghost.Project(Race.GetElapsed(),At));
    Move(0.,.2);
    Move(0.,.2); // Wrong gate.
    Move(100.,.1,false);
    Move(1000.,.8);
    CHECK(!Ghost.GetLastDelta(Delta)&&Ghost.ReferenceTime()==0.);
    Move(0.,1.2);
    CHECK(Ghost.ImprovedOnLap()==1&&Ghost.BestAtStart()==0.);
    const auto Close=[](double A,double B){return FMath::Abs(A-B)<1.e-7;};
    CHECK(Close(Ghost.ReferenceTime(),1.8));
    const auto* Player=Race.Find(Id);
    CHECK(Ghost.Project(Player->LapStartedAt,At)&&Close(At.X,0.));
    CHECK(Ghost.Project(Player->LapStartedAt+.05,At)&&Close(At.X,5.));
    CHECK(!Ghost.Project(Player->LapStartedAt+.45,At));
    CHECK(!Ghost.Project(Player->LapStartedAt+2.,At));
    Move(1000.,1.);
    CHECK(Ghost.GetLastDelta(Delta)&&Close(Delta,.3));
    Move(0.,.6);
    CHECK(Ghost.GetLastDelta(Delta)&&Close(Delta,.1));
    CHECK(Ghost.ImprovedOnLap()==1&&Close(Ghost.ReferenceTime(),1.8));
    Move(1000.,.6);
    CHECK(Ghost.GetLastDelta(Delta)&&Close(Delta,-.2));
    Move(0.,1.,true,.5); // Collision shortens the final movement.
    CHECK(Race.GetPhase()==ERacePhase::Finished&&Player->LapTimes.Num()==3);
    CHECK(Close(Player->LapTimes.Last(),1.15));
    CHECK(Ghost.GetLastDelta(Delta)&&Close(Delta,-.65));
    CHECK(Ghost.ImprovedOnLap()==3&&Close(Ghost.ReferenceTime(),1.15));
    CHECK(!Ghost.Project(Race.GetElapsed(),At));
    Ghost.Begin(Choice);
    CHECK(Close(Ghost.BestAtStart(),1.15)&&Ghost.ImprovedOnLap()==0&&!Ghost.GetLastDelta(Delta));
    CHECK(Race.Begin({Id},Id,2,3,0.));
    Move(0.,.2);Move(1000.,.6);
    CHECK(Ghost.GetLastDelta(Delta)&&Close(Delta,-.2));
    Race.Abort();
    Ghost.Begin(Choice);
    CHECK(Close(Ghost.ReferenceTime(),1.15)&&!Ghost.Project(.2,At));
    for(auto Replacement:{FTrialKey{10,8,7,1},FTrialKey{11,9,7,1},FTrialKey{11,8,8,1},FTrialKey{11,8,7,2}})
        CHECK(!Choice.Matches(Replacement));
    Ghost.Begin({11,8,7,2});
    CHECK(Ghost.ReferenceTime()==0.);
    Ghost.Begin({12,8,7,2});
    CHECK(Race.Begin({Id},Id,2,1,0.));
    Move(0.,.2);Move(1000.,.6);Move(0.,1.);
    CHECK(Ghost.ReferenceTime()==0.);
    FTrialLap Lap;
    Lap.Add(0.,{},true,true);
    Lap.Add(.1,{5000.,0.,0.},true,false);
    CHECK(!Lap.Sample(.05,At)); // Do not interpolate a warp.
    CHECK(!Lap.Sample(-1.,At)&&!Lap.Sample(NAN,At));
    for(int32 I=2;I<=50000;++I)
        Lap.Add(.1*I,{double(I),0.,0.},true,I==50000);
    CHECK(Lap.Count()<=FTrialLap::Capacity&&Lap.Sample(0.,At)&&Close(At.X,0.));
    CHECK(Lap.Sample(5000.,At)&&Close(At.X,50000.));
}
