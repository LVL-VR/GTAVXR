#pragma once
namespace gx110 {
struct Prefs {
    int liveXR,walkXR,turnXR,driveXR,handsXR,buzzXR,compactXR,tintXR,reachXR,brightXR,pinXR,audioXR,wallXR;
    int dist118,big118,quiet118;
    int guideBig,contrast,guideRight,lowReach,favA,favB,favC,welcomed,guidePos;
    int motoCenter, bikeCenter, road, landing, landGain, bounce, phoneDrive, emptyEntry, carGrip, carGain, motoGrip, motoGain, bikeGrip, bikeGain, autoSprint, sprintGate, stealthDown, touchPad, quickStory, prologue, darkText, darkAlpha, cinema, cinemaHeight, cinemaScale, cinemaSize, localRumble, motorGain, fistAudio, sharpMode, sharpLevel, clearGlass, zoomAssist;
    Prefs();
    bool operator==(const Prefs& other) const;
};
struct Option { int Prefs::*field; const char *key,*es,*en; int initial,lo,hi,step,group,kind; };
static const Option options[]={
    {&Prefs::phoneDrive,"v11_phoneDrive","Conducir con el tel\303\251fono abierto","Drive with the phone open",1,0,1,1,0,0},
    {&Prefs::emptyEntry,"v11_emptyEntry","Guardar el arma al subir","Put the weapon away when getting in",1,0,1,1,0,0},
    {&Prefs::carGrip,"v11_carGrip","Agarrar el volante","Hold the wheel",0,0,1,1,0,2},
    {&Prefs::carGain,"v11_carGain","Giro del volante","Wheel turn",100,25,200,5,0,1},
    {&Prefs::motoGrip,"v11_motoGrip","Agarrar la moto","Hold the motorbike",0,0,1,1,0,2},
    {&Prefs::motoGain,"v11_motoGain","Giro de la moto","Motorbike turn",100,25,200,5,0,1},
    {&Prefs::bikeGrip,"v11_bikeGrip","Agarrar la bicicleta","Hold the bicycle",0,0,1,1,0,2},
    {&Prefs::bikeGain,"v11_bikeGain","Giro de la bicicleta","Bicycle turn",100,25,200,5,0,1},
    {&Prefs::autoSprint,"v11_autoSprint","Correr autom\303\241tico","Auto sprint",0,0,1,1,1,0},
    {&Prefs::sprintGate,"v11_sprintGate","Cu\303\241nto empujar","How far to push",90,70,100,5,1,1},
    {&Prefs::stealthDown,"v11_stealthDown","Sigilo: stick derecho abajo","Sneak: right stick down",0,0,1,1,1,0},
    {&Prefs::touchPad,"v11_touchPad","Cruceta con el apoyo del pulgar","D-pad with the thumb rest",0,0,1,1,1,0},
    {&Prefs::quickStory,"v11_quickStory","Protagonistas: mantener abajo","Characters: hold down",0,0,1,1,1,0},
    {&Prefs::prologue,"v11_prologue","Cambio autom\303\241tico en el Pr\303\263logo","Automatic switch in the Prologue",1,0,1,1,1,0},
    {&Prefs::darkText,"v11_darkText","Fondo oscuro","Dark background",0,0,1,1,2,0},
    {&Prefs::darkAlpha,"v11_darkAlpha","Qu\303\251 tan oscuro","How dark",60,0,100,5,2,1},
    {&Prefs::cinema,"v11_cinema","En la pantalla de cine","On the cinema screen",1,0,1,1,2,0},
    {&Prefs::cinemaHeight,"v11_cinemaHeight","Altura en la pantalla","Height on the screen",12,5,50,1,2,1},
    {&Prefs::cinemaScale,"v11_cinemaScale","Tama\303\261o propio en el cine","Own size in the cinema",0,0,1,1,2,0},
    {&Prefs::cinemaSize,"v11_cinemaSize","Tama\303\261o en el cine","Size in the cinema",100,30,300,5,2,1},
    {&Prefs::localRumble,"v11_localRumble","Solo la mano en el volante","Only the hand on the wheel",0,0,1,1,3,0},
    {&Prefs::motorGain,"v11_motorGain","Fuerza del motor","Engine strength",100,0,100,5,3,1},
    {&Prefs::fistAudio,"v11_fistAudio","Sonido de los golpes","Punch sounds",1,0,1,1,3,0},
    {&Prefs::sharpMode,"v11_filter","Nitidez","Sharpness",0,0,3,1,4,3},
    {&Prefs::sharpLevel,"v11_sharp","Intensidad","Strength",35,0,100,5,4,1},
    {&Prefs::clearGlass,"v12_clearGlass","Parabrisas m\303\241s n\303\255tido con DLSS","Sharper windscreen with DLSS",0,0,1,1,4,0},
    {&Prefs::motoCenter,"v11_motoCenter","Moto cerca del centro","Motorbike near the center",0,0,100,5,0,1},
    {&Prefs::bikeCenter,"v11_bikeCenter","Bicicleta cerca del centro","Bicycle near the center",0,0,100,5,0,1},
    {&Prefs::road,"v11_road","Sentir el camino","Feel the road",1,0,1,1,3,0},
    {&Prefs::landing,"v11_landing","Sentir los aterrizajes","Feel the landings",1,0,1,1,3,0},
    {&Prefs::landGain,"v11_landGain","Fuerza del aterrizaje","Landing strength",100,0,100,5,3,1},
    {&Prefs::bounce,"v11_bounce","Rebote suave","Soft bounce",1,0,1,1,3,0},
    {&Prefs::zoomAssist,"v11_zoom","M\303\241s firme con zoom","Steadier with zoom",0,0,1,1,5,0},
    {&Prefs::guideBig,"v11_guideBig","guideBig","guideBig",0,0,1,1,9,1},
    {&Prefs::contrast,"v11_contrast","contrast","contrast",0,0,1,1,9,1},
    {&Prefs::guideRight,"v11_guideRight","guideRight","guideRight",0,0,1,1,9,1},
    {&Prefs::lowReach,"v11_lowReach","lowReach","lowReach",0,0,1,1,9,1},
    {&Prefs::favA,"v11_favA","favA","favA",1,0,8,1,9,1},
    {&Prefs::favB,"v11_favB","favB","favB",2,0,8,1,9,1},
    {&Prefs::favC,"v11_favC","favC","favC",3,0,8,1,9,1},
    {&Prefs::welcomed,"v11_welcomed","welcomed","welcomed",0,0,1,1,9,1},
    {&Prefs::dist118,"v11_menuDepth","menuDepth","menuDepth",1,0,2,1,9,1},
    {&Prefs::big118,"v11_menuLarge","menuLarge","menuLarge",0,0,1,1,9,1},
    {&Prefs::quiet118,"v11_reduceMotion","reduceMotion","reduceMotion",0,0,1,1,9,1},
    {&Prefs::liveXR,"v11_liveXR","liveXR","liveXR",0,0,2,1,10,1},
    {&Prefs::walkXR,"v11_walkXR","walkXR","walkXR",1,0,1,1,10,1},
    {&Prefs::turnXR,"v11_turnXR","turnXR","turnXR",0,0,1,1,10,1},
    {&Prefs::driveXR,"v11_driveXR","driveXR","driveXR",1,0,1,1,10,1},
    {&Prefs::handsXR,"v11_handsXR","handsXR","handsXR",0,0,2,1,10,1},
    {&Prefs::buzzXR,"v11_buzzXR","buzzXR","buzzXR",1,0,1,1,10,1},
    {&Prefs::compactXR,"v11_compactXR","compactXR","compactXR",0,0,1,1,10,1},
    {&Prefs::tintXR,"v11_tintXR","tintXR","tintXR",0,0,18368,1,10,1},
    {&Prefs::reachXR,"v11_reachXR","reachXR","reachXR",0,0,2,1,10,1},
    {&Prefs::brightXR,"v11_brightXR","brightXR","brightXR",0,0,1,1,10,1},
    {&Prefs::pinXR,"v11_pinXR","pinXR","pinXR",2,0,2,1,10,1},
    {&Prefs::audioXR,"v11_audioXR","audioXR","audioXR",1,0,1,1,10,1},
    {&Prefs::wallXR,"v11_wallXR","wallXR","wallXR",3,0,3,1,10,1},
    {&Prefs::guidePos,"v11_guidePos","guidePos","guidePos",1,0,2,1,9,1},
};
enum { count=sizeof(options)/sizeof(options[0]) };
inline Prefs::Prefs(){for(int i=0;i<count;++i) this->*options[i].field=options[i].initial;}
inline bool Prefs::operator==(const Prefs& other)const{
    for(int i=0;i<count;++i) if(this->*options[i].field!=other.*options[i].field)return false;
    return true;
}
inline bool visible(const Prefs& p,const Option& x){
    if(x.field==&Prefs::landGain||x.field==&Prefs::bounce)return p.landing!=0;
    if(x.field==&Prefs::sharpLevel)return p.sharpMode!=0;
    if(x.field==&Prefs::sprintGate)return p.autoSprint!=0;
    if(x.field==&Prefs::darkAlpha)return p.darkText!=0;
    if(x.field==&Prefs::cinemaSize)return p.cinema&&p.cinemaScale;
    if(x.field==&Prefs::cinemaHeight||x.field==&Prefs::cinemaScale)return p.cinema!=0;
    return true;
}
// One plain sentence for each option: what changes for the player.
inline const char* help(int Prefs::*field,bool es){
    struct Line { int Prefs::*field; const char *es,*en; };
    static const Line lines[]={
    {&Prefs::phoneDrive,"Sigues conduciendo mientras usas el tel\303\251fono o sus apps.",
     "You keep steering while you use the phone or its apps."},
    {&Prefs::emptyEntry,"Tus manos quedan libres para el volante. Vuelve a sacar el arma desde el hombro.",
     "Your hands are free for the wheel. Take the weapon out again from your shoulder."},
    {&Prefs::carGain,"M\303\241s alto gira m\303\241s con menos movimiento. 100 % es lo normal.",
     "Higher turns more with less movement. 100% is normal."},
    {&Prefs::motoGain,"M\303\241s alto gira m\303\241s con menos movimiento. 100 % es lo normal.",
     "Higher turns more with less movement. 100% is normal."},
    {&Prefs::bikeGain,"M\303\241s alto gira m\303\241s con menos movimiento. 100 % es lo normal.",
     "Higher turns more with less movement. 100% is normal."},
    {&Prefs::autoSprint,"Corres al empujar a fondo el stick izquierdo, sin pulsar A.",
     "You run when you push the left stick all the way, without pressing A."},
    {&Prefs::sprintGate,"Hasta d\303\263nde llega el stick antes de empezar a correr.",
     "How far the stick has to go before you start running."},
    {&Prefs::stealthDown,"Baja el stick derecho para ir en sigilo y otra vez para dejarlo.",
     "Pull the right stick down to sneak and again to stand up."},
    {&Prefs::touchPad,"Apoya el pulgar izquierdo junto al stick y usa el stick derecho como cruceta.",
     "Rest your left thumb beside the stick and use the right stick as the D-pad."},
    {&Prefs::quickStory,"Abre el selector de protagonistas del juego.",
     "Opens the game's character selector."},
    {&Prefs::prologue,"La primera misi\303\263n cambia de personaje por ti cuando lo pide.",
     "The first mission changes character for you when it asks for it."},
    {&Prefs::darkText,"Se leen mejor sobre escenas claras.",
     "Easier to read over bright scenes."},
    {&Prefs::darkAlpha,"0 % no se ve y 100 % es negro.",
     "0% cannot be seen and 100% is black."},
    {&Prefs::cinema,"En Cine 3D, los subt\303\255tulos quedan en la pantalla en vez de seguir tu cabeza.",
     "In 3D cinema, subtitles stay on the screen instead of following your head."},
    {&Prefs::cinemaHeight,"Medida desde el borde de abajo.",
     "Measured from the bottom edge."},
    {&Prefs::cinemaScale,"Usa otro tama\303\261o de subt\303\255tulos en Cine 3D.",
     "Uses a different subtitle size in 3D cinema."},
    {&Prefs::cinemaSize,"Solo para Cine 3D.",
     "Only for 3D cinema."},
    {&Prefs::localRumble,"El motor se siente solo en la mano que sujeta los mandos.",
     "The engine is felt only in the hand that holds the controls."},
    {&Prefs::motorGain,"Qu\303\251 tanto sientes el motor. 0 % lo apaga.",
     "How strongly you feel the engine. 0% turns it off."},
    {&Prefs::fistAudio,"Oyes tus pu\303\261os cuando golpean.",
     "You hear your fists when they hit."},
    {&Prefs::sharpMode,"Marca m\303\241s los bordes. Amplio y M\303\241s amplio llegan al detalle lejano.",
     "Makes edges clearer. Wide and Wider reach finer detail far away."},
    {&Prefs::sharpLevel,"Demasiado puede hacer brillar la imagen.",
     "Too much can make the image shimmer."},
    {&Prefs::clearGlass,"Solo sentado en un veh\303\255culo. Lo lejano se ve m\303\241s claro; manos y tablero pueden dejar m\303\241s estela.",
     "Only while seated in a vehicle. The distance looks clearer; hands and dashboard may leave longer trails."},
    {&Prefs::motoCenter,"M\303\241s alto responde antes a los giros peque\303\261os.",
     "Higher reacts sooner to small turns."},
    {&Prefs::bikeCenter,"M\303\241s alto responde antes a los giros peque\303\261os.",
     "Higher reacts sooner to small turns."},
    {&Prefs::road,"Los baches y el terreno llegan a tus manos.",
     "Bumps and rough ground reach your hands."},
    {&Prefs::landing,"Un golpe en las manos cuando el veh\303\255culo cae.",
     "A knock in your hands when the vehicle lands."},
    {&Prefs::landGain,"Qu\303\251 tan fuerte es ese golpe.",
     "How strong that knock is."},
    {&Prefs::bounce,"Un segundo golpe m\303\241s leve despu\303\251s de caer.",
     "A second, lighter knock after landing."},
    {&Prefs::zoomAssist,"Cuanto m\303\241s aumenta la mira, m\303\241s firme queda tu mano.",
     "The more the scope magnifies, the more it steadies your hand."},
    };
    for(unsigned i=0;i<sizeof(lines)/sizeof(lines[0]);++i)if(lines[i].field==field)return es?lines[i].es:lines[i].en;
    return "";
}
inline const Option* at(const Prefs& p,int group,unsigned index){
    for(int i=0;i<count;++i)if(options[i].group==group&&visible(p,options[i])&&index--==0)return options+i;
    return 0;
}
// The value a slider takes at a position from 0 to 1000 of its track.
inline int along(const Option& o,int level){return o.lo+((level*((o.hi-o.lo)/o.step)+500)/1000)*o.step;}
inline unsigned size(const Prefs& p,int group){unsigned n=0;while(at(p,group,n))++n;return n;}
inline void reset(Prefs& p,int group){for(int i=0;i<count;++i)if(options[i].group==group)p.*options[i].field=options[i].initial;}
inline bool change(Prefs& p,int group,unsigned index,int d,bool wrap){
    const Option* x=at(p,group,index); if(!x||!d)return false;
    int& value=p.*x->field;
    if(x->kind==3)value=(value+(d>0?1:x->hi))%(x->hi+1);
    else if(x->kind!=1)value=!value;
    else { int v=value+x->step*d; value=v>x->hi?(wrap?x->lo:x->hi):v<x->lo?(wrap?x->hi:x->lo):v; }
    return true;
}
}
