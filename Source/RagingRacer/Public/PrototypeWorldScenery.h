#pragma once
#include "TrackRoadGeometry.h"
namespace RagingRacer
{
    enum class ESceneryShape:uint8 { Box, Sphere, Cone };
    enum class ESceneryTheme:uint8 { Dunes, Ice, Swamp, Volcano, Ocean, Islands, Acid, Gravity, Fungi, Canyon, Moon, City };
    struct FSceneryPart
    {
        ESceneryShape Shape;
        int32 Tint;
        FVector Center,Size;
        double Yaw;
        bool Landmark=false;
    };
    struct FWorldScenery
    {
        ESceneryTheme Theme=ESceneryTheme::Dunes;
        FVector Ground,Road,Wall,Colors[3];
        TArray<FSceneryPart> Parts;
    };
    inline constexpr int32 SceneryPartLimit=192;
    inline constexpr int32 LandmarkPartLimit=48;
    // Conservative disc footprint outside the entire road polygon, not merely
    // the nearest centreline segment. Keep distant scenery clear of wall and
    // camera sightlines. No scenery can supply collision or race events.
    inline bool ClearsSceneryRoad(const FTrackRoadPlan& Road,const FSceneryPart& P)
    {
        if(P.Center.ContainsNaN()||P.Size.ContainsNaN()||P.Size.X<=0||P.Size.Y<=0||P.Size.Z<=0||
            Road.LeftEdge.Num()<3||Road.RightEdge.Num()!=Road.LeftEdge.Num())return false;
        const double Radius=.5*FMath::Sqrt(P.Size.X*P.Size.X+P.Size.Y*P.Size.Y)+350;
        if(IsInsideRoad(Road,P.Center,0))return false;
        for(const auto* Edge:{&Road.LeftEdge,&Road.RightEdge})
            for(int32 I=0;I<Edge->Num();++I)
            {
                const FVector A=(*Edge)[I],D=(*Edge)[(I+1)%Edge->Num()]-A;
                const double L=D.SizeSquared2D();
                if(L<=0)return false;
                const double T=FMath::Clamp(FVector::DotProduct(P.Center-A,D)/L,0.0,1.0);
                if(FVector::DistSquared2D(P.Center,A+D*T)<Radius*Radius)return false;
            }
        return true;
    }
    inline bool BuildPrototypeWorldScenery(const FString& World,const FTrackDefinition& D,
        const FTrackRoadPlan& Road,FWorldScenery& Out)
    {
        int32 I=INDEX_NONE;
        for(int32 K=0;K<12;++K)if(World==FString::Printf(TEXT("P%02d"),K+1))I=K;
        if(I==INDEX_NONE||D.GetLength()<=0||Road.Vertices.IsEmpty())return false;
        FWorldScenery R;R.Theme=static_cast<ESceneryTheme>(I);
        const FVector Grounds[]={{.50,.30,.13},{.54,.70,.80},{.13,.19,.09},{.10,.075,.065},{.025,.22,.33},{.15,.22,.31},
            {.30,.37,.09},{.22,.19,.18},{.09,.16,.11},{.49,.22,.10},{.26,.28,.32},{.09,.12,.17}};
        const FVector Roads[]={{.22,.16,.10},{.25,.36,.48},{.18,.13,.08},{.16,.14,.13},{.16,.24,.25},{.27,.31,.36},
            {.20,.24,.13},{.27,.24,.23},{.15,.20,.14},{.36,.25,.16},{.35,.37,.41},{.12,.15,.20}};
        const FVector Accents[]={{.83,.48,.19},{.70,.95,1},{.29,.40,.12},{1,.14,.025},{.16,.75,.70},{.48,.76,.95},
            {.69,.92,.07},{.66,.35,.15},{.69,.20,.58},{.78,.39,.19},{.61,.64,.70},{.95,.07,.61}};
        R.Ground=Grounds[I];R.Road=Roads[I];R.Wall=Accents[I]*.65;
        R.Colors[0]=Grounds[I]*.72;R.Colors[1]=Accents[I];R.Colors[2]={.33,.36,.39};
        using S=ESceneryShape;
        const auto Add=[&](S Shape,int32 Tint,FVector P,FVector Size,double Yaw,bool Landmark=false)
        {
            FSceneryPart Part{Shape,Tint,P,Size,Yaw,Landmark};
            if(R.Parts.Num()<SceneryPartLimit&&ClearsSceneryRoad(Road,Part))R.Parts.Add(Part);
        };
        const double Spacing=D.GetLength()/32.0;
        for(int32 K=0;K<32;++K)
        {
            FVector P,F;double W;
            if(!D.Sample((K+.5)*Spacing,P,F,W))continue;
            const FVector Side=FVector::CrossProduct(FVector::UpVector,F);
            for(double Sign:{-1.,1.})
            {
                const double Jitter=double((K*37+I*19)%7)*85;
                const FVector C=P+Side*(Sign*(W+1450+Jitter));
                const double Yaw=double((K*47+I*23)%180);
                const auto Place=[&](S Shape,int32 Tint,FVector Offset,FVector Size,double Lift=0.)
                {
                    FVector Pos=C+Offset;
                    Pos.Z=P.Z-120+Size.Z*.5+Lift;
                    Add(Shape,Tint,Pos,Size,Yaw);
                };
                switch(R.Theme)
                {
                    case ESceneryTheme::Dunes: Place(S::Sphere,1,{0,0,0},{1050,680,250});break;
                    case ESceneryTheme::Ice: Place(S::Cone,1,{0,0,0},{390,390,490});Place(S::Cone,2,F*290,{200,200,290});break;
                    case ESceneryTheme::Swamp: Place(S::Sphere,0,{0,0,0},{800,580,22});Place(S::Box,1,F*180,{80,80,330});break;
                    case ESceneryTheme::Volcano: Place(S::Cone,0,{0,0,0},{680,680,460});Place(S::Sphere,1,F*250,{350,270,25});break;
                    case ESceneryTheme::Ocean: Place(S::Sphere,1,{0,0,0},{620,420,65});Place(S::Cone,2,F*250,{190,190,280});break;
                    case ESceneryTheme::Islands: Place(S::Sphere,2,{0,0,0},{760,620,340},-170);Place(S::Box,1,{0,0,0},{420,310,30},25);break;
                    case ESceneryTheme::Acid: Place(S::Sphere,1,{0,0,0},{800,560,26});Place(S::Cone,0,F*260,{180,180,270});break;
                    case ESceneryTheme::Gravity: Place(S::Box,2,{0,0,0},{540,380,200});Place(S::Box,1,F*120,{210,180,140},190);break;
                    case ESceneryTheme::Fungi: Place(S::Box,2,{0,0,0},{110,110,320});Place(S::Sphere,1,{0,0,0},{480,460,150},300);break;
                    case ESceneryTheme::Canyon: Place(S::Box,0,{0,0,0},{900,570,360});Place(S::Box,1,{0,0,0},{700,440,120},350);break;
                    case ESceneryTheme::Moon: Place(S::Sphere,0,{0,0,0},{810,690,32});Place(S::Sphere,2,F*290,{300,250,230});break;
                    case ESceneryTheme::City: Place(S::Box,2,{0,0,0},{480,390,480});Place(S::Box,1,{0,0,0},{430,340,20},480);break;
                }
            }
        }
        // A second, sparser layer creates recognizable silhouettes at
        // different points of the circuit. Same mesh groups and clearance rule.
        for(int32 K=0;K<8;++K)
        {
            FVector P,F;double W;
            if(!D.Sample((K+.5)*D.GetLength()/8.,P,F,W))continue;
            const FVector Side=FVector::CrossProduct(FVector::UpVector,F);
            for(double Sign:{-1.,1.})
            {
                const double Variation=.85+.1*((K+I)%4);
                const FVector C=P+Side*(Sign*(W+3100+100*((K+I)%3)));
                const double Yaw=double((K*37+I*29)%180);
                const auto Place=[&](S Shape,int32 Tint,FVector Offset,FVector Size,double Lift=0.)
                {
                    Size=Size*Variation;
                    FVector Pos=C+Offset;
                    Pos.Z=P.Z-120+Size.Z*.5+Lift*Variation;
                    Add(Shape,Tint,Pos,Size,Yaw,true);
                };
                switch(R.Theme)
                {
                    case ESceneryTheme::Dunes: // Wind-shaped dune ridges.
                        Place(S::Sphere,0,{0,0,0},{1500,1000,460});
                        Place(S::Sphere,1,F*430,{850,550,340});break;
                    case ESceneryTheme::Ice: // Clustered glacial spires.
                        Place(S::Cone,1,{0,0,0},{650,650,1020});
                        Place(S::Cone,2,F*430,{360,360,610});break;
                    case ESceneryTheme::Swamp: // Flooded roots and reed clumps.
                        Place(S::Sphere,0,{0,0,0},{1120,830,35});
                        Place(S::Box,2,F*160,{130,130,620});
                        Place(S::Box,1,F*(-180.),{95,95,440});break;
                    case ESceneryTheme::Volcano: // Basalt cone and lava apron.
                        Place(S::Cone,0,{0,0,0},{1250,1250,950});
                        Place(S::Sphere,1,F*360,{900,600,45});break;
                    case ESceneryTheme::Ocean: // Low coral island with reef spires.
                        Place(S::Sphere,0,{0,0,0},{1300,890,110});
                        Place(S::Cone,1,F*200,{300,300,390});
                        Place(S::Cone,2,F*(-250.),{260,260,280});break;
                    case ESceneryTheme::Islands: // Raised rock island with a suspended shelf.
                        Place(S::Sphere,2,{0,0,0},{1050,760,560},330);
                        Place(S::Box,1,{0,0,0},{720,550,45},840);break;
                    case ESceneryTheme::Acid: // Broad acidic pool and mineral chimneys.
                        Place(S::Sphere,1,{0,0,0},{1300,880,35});
                        Place(S::Cone,0,F*220,{310,310,670});
                        Place(S::Cone,2,F*(-260.),{240,240,470});break;
                    case ESceneryTheme::Gravity: // Low, dense boulder formations.
                        Place(S::Box,2,{0,0,0},{1150,770,340});
                        Place(S::Box,0,F*300,{550,460,260},220);break;
                    case ESceneryTheme::Fungi: // Giant fungal stalk and cap.
                        Place(S::Box,2,{0,0,0},{180,180,850});
                        Place(S::Sphere,1,{0,0,0},{950,920,240},800);
                        Place(S::Sphere,0,F*330,{430,390,150});break;
                    case ESceneryTheme::Canyon: // Layered sandstone mesa.
                        Place(S::Box,0,{0,0,0},{1200,850,590});
                        Place(S::Box,1,{0,0,0},{950,680,200},570);
                        Place(S::Box,0,{0,0,0},{720,510,140},760);break;
                    case ESceneryTheme::Moon: // Crater field and meteor fragments.
                        Place(S::Sphere,0,{0,0,0},{1450,1150,55});
                        Place(S::Sphere,2,F*380,{510,410,330});break;
                    case ESceneryTheme::City: // Damaged tower silhouettes and colored roof trim.
                        Place(S::Box,2,{0,0,0},{690,610,1080});
                        Place(S::Box,1,{0,0,0},{650,570,35},1080);
                        Place(S::Box,0,F*490,{420,380,650});break;
                }
            }
        }
        Out=MoveTemp(R);return true;
    }
}
