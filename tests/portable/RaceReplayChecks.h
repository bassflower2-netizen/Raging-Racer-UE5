#pragma once
#include "ReplayMapLayout.h"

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
    int Segments[4]={};
    FReplayTrail::Draw(Tape,Out,[&](const FReplayTrail::FStroke& Line)
    {
        CHECK(Line.Slot>=0&&Line.Slot<4&&Line.From.X<Line.To.X);
        CHECK(Line.Age>=0&&Line.Age<FReplayTrail::Steps);
        ++Segments[Line.Slot];
    });
    CHECK(Segments[0]==2&&Segments[1]==2&&Segments[2]==0&&Segments[3]==0);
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

void CheckReplayMoments()
{
    FRaceMapReplay Tape;
    CHECK(!Tape.AtOrBefore(0.)&&Tape.GetMoments().IsEmpty());
    FMapReplayFrame Frame;
    for(int I=0;I<=150;++I)
    {
        Frame.Time=I/10.;
        const bool Second=(I>=2&&I<=4)||(I>=10&&I<30);
        for(int J=0;J<4;++J)
        {
            auto& C=Frame.Cars[J];
            C.Rank=Second&&J<2?2-J:J+1;
            C.Lap=I<50?1:I<100?2:3;
        }
        Frame.Cars[0].State=I==150?EMapCarState::Finished:
            I>=64&&I<74?EMapCarState::Offline:EMapCarState::Racing;
        CHECK(Tape.Record(Frame,I==150));
    }
    const auto& Marks=Tape.GetMoments();
    CHECK(Marks.Num()==7);
    CHECK(Marks[0].Kind==EMapMoment::Start&&Marks[0].Time==0.);
    CHECK(Marks[1].Kind==EMapMoment::Loss&&Marks[1].Rank==2&&Marks[1].Time==1.5);
    CHECK(Marks[2].Kind==EMapMoment::Gain&&Marks[2].Rank==1&&Marks[2].Time==3.5);
    CHECK(Marks[3].Kind==EMapMoment::Lap&&Marks[3].Lap==2);
    CHECK(Marks[4].Kind==EMapMoment::Outage&&Marks[4].Time==6.4);
    CHECK(Marks[5].Kind==EMapMoment::Lap&&Marks[5].Lap==3);
    CHECK(Marks[6].Kind==EMapMoment::Finish&&Marks[6].Time==Tape.Duration());
    CHECK(Tape.AtOrBefore(1.49)==&Marks[0]&&Tape.AtOrBefore(1.5)==&Marks[1]);
    CHECK(!Tape.AtOrBefore(-1.)&&!Tape.AtOrBefore(16.));
    CHECK(Tape.Jump(0.,false)==0.&&Tape.Jump(15.,true)==15.);
    FMapReplayPlayback Controls;
    Controls.Poll({true},15.,0.,&Tape);
    FMapReplayKeys Keys;
    Keys.NextMoment=true;
    for(int I=1;I<Marks.Num();++I)
    {
        Controls.Poll({},15.,0.,&Tape);
        Controls.Poll(Keys,15.,.5,&Tape);
        Controls.Poll(Keys,15.,.5,&Tape);
        CHECK(Controls.IsPaused()&&Controls.Time()==Marks[I].Time);
    }
    Keys={};Keys.PreviousMoment=true;
    Controls.Poll(Keys,15.,.5,&Tape);
    CHECK(Controls.IsPaused()&&Controls.Time()==10.);
    Tape.Reset();
    CHECK(Tape.GetMoments().IsEmpty());
}


void CheckReplayMarkerLayout()
{
    FMinimapProjection Map;
    Map.Scale=1.;Map.ScreenCenter={320.,270.};Map.HalfExtent={277.,175.};
    for(int X=-175;X<=175;X+=25)
        for(int Y=-277;Y<=277;Y+=277)
            for(int Variant=0;Variant<100;++Variant)
            {
                FMapReplayFrame Frame;
                for(int I=0;I<4;++I)
                    Frame.Cars[I].Position={FMath::Clamp(double(X)+((I*Variant)%21),-175.,175.),
                        FMath::Clamp(double(Y)-((I*Variant)%17),-277.,277.),0.};
                const auto Plot=FReplayMapLayout::Build(Frame,Map);
                CHECK(!Plot.Cars[0].Offset);
                for(int I=0;I<4;++I)
                {
                    const auto& M=Plot.Cars[I];
                    CHECK(M.Visible&&M.Label.X>=34.&&M.Label.X<=606.&&M.Label.Y>=80.&&M.Label.Y<=460.);
                    CHECK(M.Anchor.X==320.+Frame.Cars[I].Position.Y&&M.Anchor.Y==270.-Frame.Cars[I].Position.X);
                    for(int J=0;J<I;++J)
                    {
                        const auto D=M.Label-Plot.Cars[J].Label;
                        CHECK(FMath::Abs(D.X)>=26.||FMath::Abs(D.Y)>=26.);
                    }
                }
            }
    FMapReplayFrame Frame;
    Frame.Cars[0].State=EMapCarState::Offline;
    Frame.Cars[1].State=EMapCarState::Hidden;
    Frame.Cars[2].State=EMapCarState::Finished;
    Frame.Cars[3].Position.Y=278.;
    for(const auto& M:FReplayMapLayout::Build(Frame,Map).Cars)CHECK(!M.Visible);
}
