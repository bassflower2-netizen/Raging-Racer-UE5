#pragma once
#include "VehicleLoadouts.h"
namespace RagingRacer
{
    enum class EChassisShape:uint8 { Box, Cylinder, Sphere };
    enum class EChassisColor:uint8 { Body, Accent, Dark, Glass, Metal, RaceMarker, Headlamp, Taillamp };
    enum class EChassisRole:uint8 { Hull, Cabin, Wheel, Track, Skid, Thruster, Equipment, Marker, WheelStripe, TrackStripe, WheelHub, TrackPlate, Headlamp, Taillamp };
    struct FChassisPart
    {
        EChassisShape Shape;
        EChassisColor Color;
        EChassisRole Role;
        FVector Location,Size; // centimetres, +X forward, +Z up
        double Pitch=0,Yaw=0,Roll=0;
        FVector Pivot=FVector::ZeroVector;
        double TravelRadius=0;
        bool Steerable=false;
    };
    struct FPrototypeChassis
    {
        FVector MainColor,AccentColor;
        TArray<FChassisPart> Parts;
    };
    inline constexpr int32 PrototypeChassisPartLimit=40;
    // Original primitive greybox silhouettes, not the approved final art.
    // No collision, physics, weapon origin or tuning is derived from these.
    inline bool BuildPrototypeChassis(const FString& Vehicle,FPrototypeChassis& Out)
    {
        int32 Index=INDEX_NONE;
        for(int32 I=0;I<12;++I)if(Vehicle==VehicleLoadouts[I].VehicleId)Index=I;
        if(Index==INDEX_NONE)return false;
        using S=EChassisShape;using C=EChassisColor;using R=EChassisRole;
        const FVector Main[]={{.50,.22,.07},{.48,.78,.96},{.18,.27,.09},{.07,.06,.065},{.03,.37,.38},{.52,.59,.65},
            {.82,.64,.04},{.30,.32,.35},{.19,.06,.29},{.60,.19,.09},{.80,.72,.44},{.035,.07,.17}};
        const FVector Accent[]={{.85,.38,.12},{1,.35,.04},{.40,.48,.12},{.92,.08,.025},{.85,.90,.04},{.08,.54,.95},
            {.15,.85,.19},{.70,.31,.12},{.13,.91,.24},{.21,.22,.24},{.92,.94,.96},{.92,.06,.65}};
        FPrototypeChassis P;P.MainColor=Main[Index];P.AccentColor=Accent[Index];
        const auto Add=[&](S Shape,C Color,R Role,FVector Pos,FVector Size,double Pitch=0,double Yaw=0,double Roll=0)
        {P.Parts.Add({Shape,Color,Role,Pos,Size,Pitch,Yaw,Roll});};
        const auto Hull=[&](FVector Size,double Z=-36){Add(S::Box,C::Body,R::Hull,{0,0,Z},Size);};
        const auto Cabin=[&](FVector Pos,FVector Size){Add(S::Box,C::Glass,R::Cabin,Pos,Size);};
        const auto Wheel=[&](double X,double Y,double Diameter,double Width)
        {
            const bool Steerable=X>40;
            const double Radius=Diameter*.5;
            const FVector Pivot(X,Y,-85);
            const double Outside=Y+(Y<0?-1.:1.)*(Width*.5+1);
            P.Parts.Add({S::Cylinder,C::Dark,R::Wheel,Pivot,{Diameter,Diameter,Width},0,0,90,Pivot,Radius,Steerable});
            P.Parts.Add({S::Cylinder,C::Metal,R::WheelHub,{X,Outside,-85},{Diameter*.48,Diameter*.48,4},0,0,90,Pivot,Radius,Steerable});
            const FVector Stripe(X+Radius*.65,Outside,-85+Radius*.65);
            P.Parts.Add({S::Box,C::Metal,R::WheelStripe,Stripe,{5,5,5},0,0,0,Pivot,Radius,Steerable});
        };
        const auto Wheels=[&](int32 Axles,double Extent,double Side,double Diameter,double Width)
        {for(int32 A=0;A<Axles;++A)for(double Sign:{-1.,1.})Wheel(-Extent+2*Extent*A/(Axles-1),Sign*Side,Diameter,Width);};
        const auto Track=[&](FVector Pos,FVector Size)
        {
            Add(S::Box,C::Dark,R::Track,Pos,Size);
            Add(S::Box,C::Metal,R::TrackPlate,
                Pos+FVector(0,(Pos.Y<0?-1.:1.)*(Size.Y*.5+1),0),
                {Size.X*.66,4,Size.Z*.52});
            const FVector Top=Pos+FVector(0,0,Size.Z*.5+2);
            P.Parts.Add({S::Box,C::Metal,R::TrackStripe,Top,{7,Size.Y*.85,4},0,0,0,Top,Size.X*.5-5});
        };
        const auto Box=[&](FVector Pos,FVector Size,C Color=C::Accent,double Pitch=0,double Yaw=0)
        {Add(S::Box,Color,R::Equipment,Pos,Size,Pitch,Yaw);};
        const auto Pod=[&](FVector Pos,FVector Size,C Color=C::Metal)
        {Add(S::Cylinder,Color,R::Equipment,Pos,Size,90);};
        switch(Index)
        {
            case 0: // Low sand buggy, four paddle wheels and exposed rear engine.
                Hull({166,86,32},-48);Cabin({-8,0,-15},{54,64,33});Wheels(2,65,58,68,34);
                Box({77,0,-51},{52,78,18},C::Body,-12);Box({-61,0,-17},{51,48,36},C::Metal);
                for(double Y:{-42.,42.})Pod({66,Y,-24},{18,18,42});
                Box({-96,0,-38},{17,74,26});break;
            case 1: // Front spiked wheels, rear magnetic skis, roof twin laser.
                Hull({170,85,40});Cabin({-12,0,4},{70,70,42});
                for(double Y:{-58.,58.})
                {Wheel(65,Y,60,28);Add(S::Box,C::Metal,R::Skid,{-57,Y,-95},{84,25,12});Pod({21,Y*.33,31},{12,12,76},C::Accent);}
                Box({89,0,-52},{25,119,35},C::Body,-18);Box({-95,0,-30},{18,66,34});break;
            case 2: // Eight independent balloon tires, high cab, side plasma pods.
                Hull({174,80,49},-22);Cabin({14,0,31},{62,58,49});Wheels(4,77,59,64,37);
                for(double Y:{-51.,51.}){Pod({5,Y,20},{24,24,66});Box({-28,Y,8},{74,9,65},C::Metal);}
                Box({-43,0,37},{13,13,78},C::Dark);Box({90,0,-15},{19,54,18},C::Metal);break;
            case 3: // Broad continuous tracks, wedge shield, roof salvo rack.
                Hull({175,94,58},-27);Cabin({-15,0,18},{64,60,32});
                for(double Y:{-61.,61.}){Track({0,Y,-81},{182,34,43});Box({0,Y,-46},{144,15,12});}
                Box({94,0,-44},{29,132,49},C::Metal,-19);
                for(double Y:{-28.,0.,28.})Pod({9,Y,47},{22,22,72});
                Box({-88,0,-17},{21,72,35});break;
            case 4: // Catamaran hulls, retractable wheel placeholders and twin jets.
                Hull({110,66,22},-35);Cabin({3,0,-6},{63,52,30});
                for(double Y:{-49.,49.}){Add(S::Box,C::Body,R::Hull,{8,Y,-64},{185,37,35});Wheel(49,Y,38,14);Wheel(-57,Y,38,14);
                    Add(S::Cylinder,C::Accent,R::Thruster,{-87,Y,-55},{28,28,44},90);Pod({83,Y,-35},{12,12,48});}
                Box({-70,0,36},{20,125,13});Box({-70,0,5},{12,12,52},C::Metal);break;
            case 5: // Skeleton hover chassis with four outrigger thrusters.
                Hull({145,49,32},-26);Cabin({16,0,2},{55,42,24});
                for(double X:{-56.,56.})for(double Y:{-67.,67.})
                {Box({X,Y*.50,-26},{24,72,12},C::Metal);Add(S::Cylinder,C::Accent,R::Thruster,{X,Y,-48},{47,47,38});}
                Pod({36,0,-55},{26,26,60},C::Dark);Box({-83,0,-30},{36,30,20});break;
            case 6: // Tall sealed six-wheel crawler, pressure tanks and side launchers.
                Hull({172,81,48},-22);Cabin({20,0,24},{77,65,53});Wheels(3,68,58,56,28);
                for(double Y:{-41.,41.}){Pod({-47,Y,14},{27,27,69},C::Accent);Pod({37,Y,4},{17,17,60});}
                Box({-72,0,36},{16,16,47},C::Metal);Box({-92,0,-43},{19,69,20},C::Dark);break;
            case 7: // Six heavy track modules, low armored wedge, shoulder pods.
                Hull({177,98,57},-25);Cabin({8,0,12},{60,60,27});
                for(double X:{-64.,0.,64.})for(double Y:{-63.,63.})
                    Track({X,Y,-81},{56,39,45});
                for(double Y:{-49.,49.}){Pod({20,Y,26},{27,27,77});Box({72,Y,-25},{38,25,36});}
                Box({94,0,-40},{30,130,38},C::Metal);break;
            case 8: // Articulated buggy, long arms, front cutters, turret.
                Hull({120,70,33},-30);Cabin({-8,0,6},{52,50,37});Wheels(2,72,61,65,24);
                for(double X:{-58.,58.})for(double Y:{-46.,46.})Box({X,Y,-48},{30,47,12},C::Metal);
                for(double Y:{-65.,65.})Add(S::Cylinder,C::Accent,R::Equipment,{90,Y,-48},{37,37,7});
                Add(S::Cylinder,C::Metal,R::Equipment,{0,0,34},{38,38,18});Pod({24,0,44},{12,12,63},C::Accent);
                Box({-76,0,-15},{36,52,27});break;
            case 9: // Trophy truck, exposed rear frame and two spare tires.
                Hull({180,94,40},-26);Cabin({29,0,20},{66,68,42});Wheels(2,70,63,70,32);
                for(double Y:{-29.,29.})
                {Add(S::Cylinder,C::Dark,R::Equipment,{-62,Y,17},{54,54,18});Box({-45,Y,-3},{78,9,30},C::Metal);}
                for(double Y:{-30.,-10.,10.,30.})Pod({87,Y,-18},{10,10,26});
                Box({93,0,-45},{23,111,17},C::Metal);break;
            case 10: // Lunar rover, solar cooling wings and twelve RCS nozzles.
                Hull({151,72,35},-36);Cabin({8,0,1},{64,53,33});Wheels(2,65,58,53,24);
                for(double Y:{-51.,51.}){Box({-25,Y,-9},{70,31,9},C::Dark);Pod({47,Y*.35,22},{14,14,59},C::Accent);}
                for(int32 A=0;A<6;++A)for(double Y:{-37.,37.})
                    Add(S::Cylinder,C::Metal,R::Thruster,{-65+26.*A,Y,4},{10,10,15});
                break;
            case 11: // Low interceptor, broad slicks, side batteries and ramming plates.
                Hull({188,101,32},-48);Cabin({-7,0,-13},{77,70,34});Wheels(2,65,65,58,38);
                Box({96,0,-51},{25,119,23},C::Metal);Box({-89,0,-49},{26,116,22},C::Dark);
                for(double Y:{-56.,56.}){Box({0,Y,-34},{90,11,26});Pod({20,Y,-13},{14,14,56});}
                Box({-78,0,3},{20,113,9});break;
        }
        // Chassis-specific navigation lamp geometry; tinted, not emissive.
        // No real lights or additional actors are created.
        const FVector Front[]={{91,31,-37},{96,40,-37},{90,28,5},{96,41,-20},
            {93,49,-43},{70,22,-9},{87,30,1},{99,43,-17},{59,26,-9},{98,37,-12},{72,24,-15},{101,42,-39}};
        const FVector Rear[]={{-88,28,-24},{-93,29,-17},{-84,29,-6},{-91,36,-9},
            {-82,49,-43},{-72,22,-12},{-89,29,-26},{-87,34,-8},{-77,24,-1},{-87,37,-11},{-73,24,-15},{-99,43,-35}};
        for(double Sign:{-1.,1.})
        {
            const FVector F=Front[Index],B=Rear[Index];
            Add(S::Box,C::Headlamp,R::Headlamp,{F.X,Sign*F.Y,F.Z},{7,15,7});
            Add(S::Box,C::Taillamp,R::Taillamp,{B.X,Sign*B.Y,B.Z},{7,13,7});
        }
        // High-contrast grid-slot identifier independent of chassis livery.
        Add(S::Box,C::RaceMarker,R::Marker,{-26,0,65},{26,29,6});
        if(P.Parts.Num()<1||P.Parts.Num()>PrototypeChassisPartLimit)return false;
        Out=MoveTemp(P);return true;
    }
}
