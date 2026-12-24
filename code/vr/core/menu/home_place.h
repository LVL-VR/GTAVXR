#pragma once
// Home card of iFruit XR: which illustration goes behind the time and place.
// The picture never decides the name, the hour or any control. Los Santos is the main view and the fallback.
namespace gx_home {
enum { Width=452,Height=636 };
enum Region { City,Coast,Hills,Airport,Desert,North,Yankton,Regions };
enum Light { Day,Sunset,Night };
// Same value as the engine's string hash.
inline unsigned label(const char* text){
    unsigned h=0;
    for(;*text;++text){const unsigned c=*text>='A'&&*text<='Z'?*text+32u:unsigned(*text);h+=c;h+=h<<10;h^=h>>6;}
    h+=h<<3;h^=h>>11;h+=h<<15;return h;
}
// zone: hash of the map zone's text label. North Yankton is also known by where it is on the map.
inline unsigned region(unsigned zone,float x,float y){
    static const struct { const char* name; unsigned char area; } all[]={
        {"BEACH",Coast},{"VCANA",Coast},{"VESP",Coast},{"DELBE",Coast},{"DELPE",Coast},{"PBLUFF",Coast},{"BANHAMC",Coast},{"CHU",Coast},{"NCHU",Coast},
        {"VINE",Hills},{"WVINE",Hills},{"DTVINE",Hills},{"EAST_V",Hills},{"CHIL",Hills},{"GALLI",Hills},{"OBSERV",Hills},{"HORS",Hills},{"TONGVAH",Hills},{"TONGVAV",Hills},
        {"AIRP",Airport},
        {"SANDY",Desert},{"DESRT",Desert},{"HARMO",Desert},{"ALAMO",Desert},{"SLAB",Desert},{"RTRAK",Desert},{"HUMLAB",Desert},{"JAIL",Desert},{"ZQ_UAR",Desert},
        {"SANCHIA",Desert},{"WINDF",Desert},{"PALMPOW",Desert},{"MTJOSE",Desert},{"ARMYB",Desert},{"LAGO",Desert},{"ZANCUDO",Desert},{"BAYTRE",Desert},{"GREATC",Desert},{"TATAMO",Desert},{"GALFISH",Desert},
        {"MTCHIL",North},{"CMSW",North},{"PALETO",North},{"PALFOR",North},{"PALCOV",North},{"PROCOB",North},{"MTGORDO",North},{"ELGORL",North},{"CANNY",North},{"CCREAK",North},{"BRADP",North},{"BRADT",North},{"GRAPES",North},
        {"PROL",Yankton}};
    if(x>2000.f&&y<-4300.f)return Yankton;
    if(zone==label("OCEANA"))return y>4000.f?North:x<-1000.f&&y>-2000.f?Coast:City;
    for(unsigned k=0;k<sizeof(all)/sizeof(all[0]);++k)if(label(all[k].name)==zone)return all[k].area;
    return City;
}
inline unsigned light(unsigned minute){return minute<6*60||minute>=20*60?Night:minute<17*60?Day:Sunset;}
// The place itself, then its region at this hour, then Los Santos at this hour.
inline unsigned picture(unsigned area,unsigned when){
    enum { SkyDay,SkySunset,SkyNight,Vespucci,PierSunset,PierNight,Vinewood,Lsia,SandyDay,SandySunset,Route68,Chiliad,PaletoSunset,PaletoNight,Ludendorff };
    static const unsigned char all[Regions][3]={{SkyDay,SkySunset,SkyNight},{Vespucci,PierSunset,PierNight},{Vinewood,SkySunset,SkyNight},{SkyDay,SkySunset,Lsia},
        {SandyDay,SandySunset,Route68},{Chiliad,PaletoSunset,PaletoNight},{Ludendorff,Ludendorff,Ludendorff}};
    return all[area<Regions?area:unsigned(City)][when<3?when:unsigned(Night)];
}
}
