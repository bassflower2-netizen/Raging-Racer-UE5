#pragma once
#include "RaceMapReplay.h"

void CheckRaceMapReplay()
{
    const FGuid Ids[]={FGuid::NewGuid(),FGuid::NewGuid(),FGuid::NewGuid(),FGuid::NewGuid()};
    FRaceDirectorState Race;
    CHECK(Race.Begin({Ids[0],Ids[1],Ids[2],Ids[3]},Ids[0],2,3,3.));
    FRaceMapReplay Tape;
    FMapReplayFrame Frame,Out;
    const auto Capture=[&](double X)
    {
        Frame.Time=Race.GetElapsed();
        for(int32 I=0;I<4;++I)
            CHECK(Frame.ReadCar(I,Race,Ids[I],{X,100.*I,0.},I!=2||X!=100.,I!=3||X!=100.));
    };
    CHECK(!Frame.ReadCar(4,Race,Ids[0],{},true,true));
    CHECK(!Frame.ReadCar(0,Race,FGuid::NewGuid(),{},true,true));
    CHECK(!Tape.Sample(0.,Out)&&!Tape.Due(.1,false)&&!Tape.Due(0.,true));
    Race.Advance(3.);
    Capture(0.);
    CHECK(Tape.Record(Frame,false)&&!Tape.Record(Frame,false));
    CHECK(!Tape.Due(.09,false)&&!Tape.Due(-1.,false));
    Race.Advance(.1);
    CHECK(Race.Cross(Ids[1],0,true,true));
    Capture(100.);
    auto Broken=Frame;
    Broken.Cars[3].Rank=Broken.Cars[1].Rank;
    CHECK(!Tape.Record(Broken,false));
    Broken=Frame;
    Broken.Cars[2].Position.X=std::numeric_limits<double>::quiet_NaN();
    CHECK(!Tape.Record(Broken,false));
    CHECK(Tape.Record(Frame,false)&&!Tape.Ready());
    CHECK(Frame.Cars[3].Position.SizeSquared()==0.);
    CHECK(Race.Cross(Ids[0],0,true,true));
    Race.Advance(.1);
    Capture(200.);
    CHECK(Tape.Record(Frame,false));
    for(int32 Lap=0;Lap<3;++Lap)
        for(int32 Gate:{1,0})
        {
            Race.Advance(.1);
            CHECK(Race.Cross(Ids[1],Gate,true,true));
            Capture(300.);
            CHECK(Tape.Record(Frame,false));
            Race.Advance(.01);
            CHECK(Race.Cross(Ids[0],Gate,true,true));
        }
    Capture(320.);
    CHECK(!Tape.Record(Frame,false)&&Tape.Record(Frame,true));
    CHECK(Tape.Ready()&&Tape.Duration()==Race.GetElapsed()&&!Tape.Due(100.,true));
    CHECK(!Tape.Sample(-.01,Out)&&!Tape.Sample(Tape.Duration()+.01,Out));
    CHECK(!Tape.Sample(std::numeric_limits<double>::quiet_NaN(),Out));
    CHECK(Tape.Sample(.05,Out)&&Out.Cars[0].Rank==1&&Out.Cars[0].Position.X==50.);
    CHECK(Out.Cars[3].Position.Y==300.);
    CHECK(Tape.Sample(.1,Out)&&Out.Cars[0].Rank==2&&Out.Cars[1].Rank==1);
    CHECK(Out.Cars[2].State==EMapCarState::Offline&&Out.Cars[3].State==EMapCarState::Hidden);
    CHECK(Tape.Sample(.15,Out)&&Out.Cars[2].State==EMapCarState::Offline);
    CHECK(Tape.Sample(.2,Out)&&Out.Cars[2].State==EMapCarState::Racing);
    CHECK(Tape.Sample(Tape.Duration()-.005,Out)&&Out.Cars[1].State==EMapCarState::Finished);
    CHECK(Out.Cars[0].State==EMapCarState::Racing&&Out.Cars[0].Lap==3);
    CHECK(Tape.Sample(Tape.Duration(),Out)&&Out.Cars[0].State==EMapCarState::Finished);
    CHECK(Out.Cars[2].State==EMapCarState::Racing&&Out.Cars[2].Lap==1);
    CHECK(Race.GetPhase()==ERacePhase::Finished&&Race.GetRank(Ids[0])==2);
    Tape.Reset();
    CHECK(!Tape.Ready()&&!Tape.Sample(0.,Out)&&Tape.Count()==0);
    Frame.Cars[0].State=EMapCarState::Racing;
    for(int32 I=0;I<40000;++I)
    {
        Frame.Time=.1*I;
        Frame.Cars[0].Position.X=Frame.Time;
        if(Tape.Due(Frame.Time,false))CHECK(Tape.Record(Frame,false));
        CHECK(Tape.Count()<=FRaceMapReplay::Capacity);
    }
    Frame.Time=4000.;
    Frame.Cars[0].State=EMapCarState::Finished;
    CHECK(Tape.Record(Frame,true)&&Tape.Duration()==4000.);
    CHECK(Tape.Sample(0.,Out)&&Out.Cars[0].Position.X==0.);
    CHECK(Tape.Sample(3700.,Out)&&FMath::Abs(Out.Cars[0].Position.X-3700.)<1.);

    FMapReplayPlayback Panel;
    FMapReplayKeys Keys;
    Keys.Toggle=true;
    Panel.Poll(Keys,0.,.1);
    Panel.Poll(Keys,60.,.1);
    CHECK(!Panel.IsOpen()); // The player held X to fire over the line.
    Panel.Poll({},60.,0.);
    Panel.Poll(Keys,60.,.1);
    CHECK(Panel.IsOpen()&&!Panel.IsPaused()&&Panel.Time()==0.);
    Panel.Poll(Keys,60.,.25);
    CHECK(Panel.Time()==1.&&Panel.Speed()==4.);
    Keys={};Keys.Pause=true;
    Panel.Poll(Keys,60.,1.);Panel.Poll(Keys,60.,1.);
    CHECK(Panel.Time()==1.&&Panel.IsPaused());
    Keys={};Keys.Forward=true;
    Panel.Poll(Keys,60.,1.);Panel.Poll(Keys,60.,1.);
    CHECK(Panel.Time()==6.&&Panel.IsPaused());
    Keys={};Keys.Back=true;
    Panel.Poll(Keys,60.,1.);
    CHECK(Panel.Time()==1.);
    for(bool Up:{false,true})
    {
        Keys={};Keys.Faster=Up;Keys.Slower=!Up;
        for(int32 I=0;I<10;++I){Panel.Poll(Keys,60.,.1);Panel.Poll({},60.,.1);}
        CHECK(Panel.Speed()==(Up?16.:.5));
    }
    Keys={};Keys.Pause=true;
    Panel.Poll(Keys,60.,1.);
    Panel.Poll({},60.,std::numeric_limits<double>::quiet_NaN());
    CHECK(!Panel.IsPaused()&&Panel.Time()==1.);
    Panel.Poll({},60.,5.);
    CHECK(Panel.IsPaused()&&Panel.Time()==60.);
    Panel.Poll(Keys,60.,1.);
    CHECK(Panel.Time()==0.&&!Panel.IsPaused());
    Panel.Poll({true},60.,.1);
    CHECK(!Panel.IsOpen());
    Panel.Poll({},60.,.1);Panel.Poll({true},60.,.1);
    Panel.Poll({},0.,.1);
    CHECK(!Panel.IsOpen()&&Panel.Time()==0.);
}
