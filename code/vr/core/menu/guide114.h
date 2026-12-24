#pragma once
#include <cstdio>
#include <cstring>
namespace gx_guide114 {
static const char* const texts[][3]={
 {"Controllers","Mandos","Controles"},
 {"Push sticks in for L3 and R3","Presiona los sticks para L3 y R3","Pressione os sticks para L3 e R3"},
 {"Left stick moves, right turns","Izquierdo mueve, derecho gira","Esquerdo move, direito gira"},
 {"Menu, recenter and resume","Abrir, recentrar y volver","Abrir, recentralizar e voltar"},
 {"Adjust height and snap turn in Settings","Ajustes de altura y giro por pasos","Ajustes de altura e giro em etapas"},
 {"Actions and movement","Acciones y movimiento","A\303\247\303\265es e movimento"},
 {"Interact at a prompt, then release both","Interact\303\272a al ver el aviso y suelta ambos","Interaja ao ver o aviso e solte os dois"},
 {"Use the secondary action","Usa la acci\303\263n secundaria","Use a a\303\247\303\243o secund\303\241ria"},
 {"Right stick shortcuts are optional","Atajos opcionales del stick derecho","Atalhos opcionais do stick direito"},
 {"Virtual D-pad and Story Character","Cruceta virtual y Personaje Story","Direcional virtual e personagem"},
 {"Phone and activities","Tel\303\251fono y actividades","Telefone e atividades"},
 {"Open the phone on release","Abrir el tel\303\251fono al soltar","Abrir o telefone ao soltar"},
 {"Navigate with the right stick","Navega con el stick derecho","Navegue com o anal\303\263gico direito"},
 {"Phone camera zoom on foot, left stick up or down","Zoom del m\303\263vil a pie con el stick izquierdo vertical","Zoom a p\303\251 com o stick esquerdo vertical"},
 {"Choose an item in a shop","Elige un art\303\255culo en una tienda","Escolha um item na loja"},
 {"Shoulder holsters","Fundas de hombro","Coldre no ombro"},
 {"Hand to same shoulder, then grip","Mano al mismo hombro y despu\303\251s grip","M\303\243o no mesmo ombro, depois grip"},
 {"Quick tap to stow or draw on foot","Toque r\303\241pido para guardar o sacar a pie","Toque breve para guardar ou sacar a p\303\251"},
 {"Hold grip, tilt stick to a category","Mant\303\251n grip y apunta el stick a un grupo","Segure grip e incline o stick at\303\251 um grupo"},
 {"Click same stick to cycle, release grip","Clic en el mismo stick para cambiar, suelta grip","Clique no mesmo stick para trocar, solte grip"},
 {"Aim and support","Punter\303\255a y apoyo","Mira e apoio"},
 {"On foot, line up the sights with the marker","A pie, alinea la mira con la marca","A p\303\251, alinhe a mira com a marca"},
 {"Bring the other hand to the support point","Acerca la mano libre al apoyo","Aproxime a m\303\243o livre do apoio"},
 {"Release the trigger after a weapon change","Suelta el gatillo despu\303\251s de cambiar de arma","Solte o gatilho ap\303\263s trocar de arma"},
 {"Scope zoom uses the right stick","Zoom de la mira con el stick derecho","Zoom da mira com o stick direito"},
 {"Reload and mechanisms","Recarga y mecanismos","Recarga e mecanismos"},
 {"Check the weapon and remaining ammo","Revisa el arma y la reserva","Confira a arma e a reserva"},
 {"Magazine out, take a spare from your chest","Expulsa y toma un cargador del torso","Ejete e pegue outro carregador no peito"},
 {"Unlock moving parts before pulling","Desbloquea las piezas antes de tirar","Destrave as pe\303\247as antes de puxar"},
 {"Pump all the way back and forward","Corredera hasta atr\303\241s y adelante","Puxe tudo para tr\303\241s e para frente"},
 {"Objects and combat","Objetos y combate","Objetos e combate"},
 {"Unarmed, squeeze triggers to close fists","Sin arma, cierra los pu\303\261os con los gatillos","Sem arma, feche os punhos com os gatilhos"},
 {"Move the fist to strike","Mueve el pu\303\261o para golpear","Mova o punho para golpear"},
 {"Grab a supported object with grip","Toma un objeto compatible con grip","Pegue um objeto compat\303\255vel com grip"},
 {"Release while moving to throw an object","Suelta en movimiento para lanzar el objeto","Solte em movimento para lan\303\247ar o objeto"},
 {"Driving","Conducci\303\263n","Dire\303\247\303\243o"},
 {"Enter or leave when allowed","Entra o sal cuando est\303\251 permitido","Entre ou saia quando permitido"},
 {"Right trigger for gas, left for brake","Gatillo derecho acelera, izquierdo frena","Gatilho direito acelera, esquerdo freia"},
 {"Steer with the stick or grab the wheel","Gira con el stick o toma el volante","Vire com o anal\303\263gico ou pegue o volante"},
 {"Right shoulder for guns, left for radio","Hombro derecho para armas, izquierdo para radio","Ombro direito para armas, esquerdo para r\303\241dio"},
 {"Doors, bikes and camera","Puertas, motos y c\303\241mara","Portas, motos e c\303\242mera"},
 {"Hold a door handle and pull","Sujeta el tirador y tira","Segure a ma\303\247aneta e puxe"},
 {"Hold the inside panel and move that stick vertically","Sujeta el panel y mueve ese stick en vertical","Segure o painel e mova esse stick na vertical"},
 {"Grip near the handlebar","Grip cerca del manillar","Grip junto ao guid\303\243o"},
 {"Change the driving camera","Cambia la c\303\241mara al conducir","Troque a c\303\242mera ao dirigir"},
 {"Flight and parachutes","Vuelo y paraca\303\255das","Voo e paraquedas"},
 {"Aircraft weapons have separate controls","Controles propios para armamento a\303\251reo","Controles pr\303\263prios para armas a\303\251reas"},
 {"Switch aircraft weapon","Cambiar de arma a\303\251rea","Trocar de arma a\303\251rea"},
 {"Check pitch inversion in Settings","Revisa la inversi\303\263n de cabeceo en Ajustes","Confira a invers\303\243o de inclina\303\247\303\243o em Ajustes"},
 {"Immersive mode uses the canopy grips","Modo inmersivo con mandos del paraca\303\255das","Modo imersivo com al\303\247as do paraquedas"},
 {"Comfort and HUD","Comodidad e interfaz","Conforto e interface"},
 {"Recenter facing forward","Mira al frente para recentrar","Olhe em frente para recentralizar"},
 {"Adjust height, turn and body view","Ajusta altura, giro y vista del cuerpo","Ajuste altura, giro e vis\303\243o do corpo"},
 {"Enable GTA subtitles, then Settings > Subtitles","Activa subt\303\255tulos en GTA y en Ajustes > Subt\303\255tulos","Ative legendas no GTA e em Ajustes > Legendas"},
 {"Move the panel with grip","Mueve el panel con grip","Mova o painel com grip"},
 {"Bindings and tools","Asignaciones y ayuda","Mapeamento e ajuda"},
 {"Separate maps for foot, vehicle and aircraft","Mapas separados a pie, veh\303\255culo y aeronave","Mapas separados a p\303\251, ve\303\255culo e aeronave"},
 {"Cover near a wall","Cobertura junto a una pared","Cobertura junto a uma parede"},
 {"Stealth on foot","Sigilo a pie","Furtividade a p\303\251"},
 {"Special ability needs a charged meter","Habilidad especial con barra disponible","Habilidade especial com carga dispon\303\255vel"}
};
static const char* const ui[][3]={
 {"Start the tutorial","Empezar el tutorial","Come\303\247ar o tutorial"},
 {"Short version","Versi\303\263n corta","Vers\303\243o curta"},
 {"Pause the tutorial","Pausar el tutorial","Pausar o tutorial"},
 {"Turn off the tutorial","Apagar el tutorial","Desligar o tutorial"},
 {"What do I do now?","\302\277Qu\303\251 hago ahora?","O que fa\303\247o agora?"},
 {"Keep practicing","Seguir practicando","Continuar praticando"},
 {"Choose a topic","Elegir tema","Escolher tema"},
 {"Comfort and controls","Comodidad y controles","Conforto e controles"},
 {"Start from zero","Empezar desde cero","Recome\303\247ar do zero"},
 {"How to interact","C\303\263mo interactuar","Como interagir"},
 {"Back","Volver","Voltar"},
 {"Learn to play in VR","Aprender a jugar en VR","Aprender a jogar em VR"},
 {"Confirm reset","Confirmar reinicio","Confirmar rein\303\255cio"},
 {"Practice in game","Practicar en el juego","Praticar no jogo"},
 {"Next step","Siguiente paso","Pr\303\263ximo passo"},
 {"Skip chapter","Saltar cap\303\255tulo","Pular cap\303\255tulo"},
 {"Previous step","Paso anterior","Passo anterior"},
 {"Settings","Ajustes","Ajustes"},
 {"All topics","Inicio de la gu\303\255a","In\303\255cio do guia"},
 {"Select a tip for an example. Practice only when safe.","Selecciona una pista para ver el ejemplo. Practica en un lugar seguro.","Selecione a dica para ver o exemplo. Pratique em local seguro."},
 {"Help","Ayuda","Ajuda"},
 {"Trigger","Gatillo","Gatilho"},
 {"See example","Ver ejemplo","Ver exemplo"},
 {"Quick reload","Recarga r\303\241pida","Recarga r\303\241pida"},
 {"Physical reload","Recarga f\303\255sica","Recarga f\303\255sica"},
 {"Grip to grab or release","Grip para agarrar o soltar","Grip para pegar ou soltar"},
 {"Hold grip","Mant\303\251n grip","Segure grip"},
 {"VR Menu > Recenter","Men\303\272 VR > Recentrar","Menu VR > Recentralizar"},
 {"Open menu. B goes back. Your settings stay yours.","Abrir men\303\272. B vuelve. Tus ajustes se conservan.","Abrir menu. B volta. Seus ajustes s\303\243o mantidos."},
 {"Keeps saves and other settings.","Conserva partidas y dem\303\241s ajustes.","Mant\303\251m jogos salvos e outros ajustes."},
 {"Movement options. Tilt up to jump or down for stealth, then center. All three start off.","Movimiento. Arriba salta, abajo sigilo. Centra sin pulsar. Los tres vienen apagados.","Movimento. Para cima salta, para baixo furtivo. Centralize sem clicar. Os tr\303\252s come\303\247am desligados."},
 {"Click left stick, add one button immediately and release. Use at a prompt.","Haz clic en el izquierdo, a\303\261ade enseguida un bot\303\263n y suelta. Busca un aviso de acci\303\263n.","Clique no esquerdo, aperte logo um bot\303\243o e solte. Procure um aviso de a\303\247\303\243o."},
 {"Revolver, unlock the cylinder. Magazine, eject and insert. Tube, feed one shell at a time.","Rev\303\263lver, desbloquea el tambor. Cargador, expulsa e inserta. Tubo, un cartucho por vez.","Rev\303\263lver, destrave o tambor. Pente, ejete e insira. Tubo, um cartucho por vez."},
 {"Gesture detected","Gesto detectado","Gesto detectado"},
 {"First time in VR?","\302\277Primera vez en VR?","Primeira vez em VR?"},
 {"Move with left stick","Mu\303\251vete con el izquierdo","Mova com o esquerdo"},
 {"Aim, keep trigger free","Apunta sin disparar","Mire sem disparar"},
 {"Follow the vault marker","Sigue la marca de la b\303\263veda","Siga a marca do cofre"},
 {"Wait for the automatic switch","Espera el cambio autom\303\241tico","Aguarde a troca autom\303\241tica"},
 {"Follow your team","Sigue a tu equipo","Siga sua equipe"},
 {"Take cover","Ponte a cubierto","Entre em cobertura"},
 {"Ammo depleted","Sin munici\303\263n","Sem muni\303\247\303\243o"},
 {"Follow GTA prompt","Sigue el aviso de GTA","Siga o aviso do GTA"},
 {"Turn with right stick","Gira con el derecho","Gire com o direito"},
 {"Learn more in VR Menu","M\303\241s ayuda en Men\303\272 VR","Mais ajuda no Menu VR"},
 {"Aim with the gun hand","Apunta con el arma","Mire com a arma"},
 {"Support with free hand","Apoya con mano libre","Apoie com m\303\243o livre"},
 {"Steer with the left stick","Conduce con el stick izquierdo","Dirija com o anal\303\263gico esquerdo"},
 {"Look forward","Mira al frente","Olhe em frente"},
 {"Front guide","Gu\303\255a frontal","Guia frontal"},
 {"Open the phone","Abre el tel\303\251fono","Abra o telefone"},
 {"Select a contact","Elige un contacto","Escolha um contato"},
 {"Reload your weapon","Recarga el arma","Recarregue a arma"},
 {"Right trigger for gas, left for brake","Gatillo derecho acelera, izquierdo frena","Gatilho direito acelera, esquerdo freia"},
 {"Follow the mission marker","Sigue el marcador de misi\303\263n","Siga o marcador da miss\303\243o"},
 {"Turn story tips back on","Reactivar ayuda de historia","Reativar dicas da hist\303\263ria"},
 {"Cancel","Cancelar","Cancelar"},
 {"Guide off. To return, open VR Menu > Learn to play.","Para volver, abre Men\303\272 VR > Aprender a jugar.","Para voltar, abra Menu VR > Aprender a jogar."},
 {"Keeps your step. VR Menu > Learn to play > Continue.","Se guarda el paso. Men\303\272 VR > Aprender a jugar > Continuar.","Salva a etapa. Menu VR > Aprender a jogar > Continuar."},
 {"Tips follow the mission. You control your character.","Consejos durante la misi\303\263n. T\303\272 controlas al personaje.","Dicas durante a miss\303\243o. Voc\303\252 controla o personagem."},
 {"Short guide to movement, weapons, driving and comfort.","Gu\303\255a breve de movimiento, armas, conducci\303\263n y comodidad.","Guia breve de movimento, armas, dire\303\247\303\243o e conforto."},
 {"Practice one topic at a time. Your game keeps running.","Practica un tema a la vez. La partida contin\303\272a.","Pratique um tema por vez. O jogo continua."},
 {"Start story tips","Activar ayuda de historia","Ativar dicas da hist\303\263ria"},
 {"Press the button shown by GTA","Usa el bot\303\263n que indica GTA","Use o bot\303\243o indicado pelo GTA"},
 {"Watch the objective","Mira el objetivo","Veja o objetivo"},
 {"Get ready to switch characters","Prep\303\241rate para cambiar de personaje","Prepare-se para trocar de personagem"},
 {"Recenter if the view is off","Recentra si la vista est\303\241 desviada","Recentralize se a vis\303\243o estiver errada"},
 {"Start practice","Iniciar pr\303\241ctica","Iniciar pr\303\241tica"},
 {"Read the tip","Lee el consejo","Leia a dica"},
 {"Look for the next objective","Busca el siguiente objetivo","Procure o pr\303\263ximo objetivo"},
 {"Use another weapon","Elige otra arma","Escolha outra arma"},
 {"Left stick","Stick izquierdo","Anal\303\263gico esquerdo"},
 {"Right stick","Stick derecho","Anal\303\263gico direito"},
 {"Right hand","Mano derecha","M\303\243o direita"},
 {"Left hand","Mano izquierda","M\303\243o esquerda"},
 {"Open the guide","Abrir la gu\303\255a","Abrir o guia"},
 {"Select","Elegir","Escolher"},
 {"Controls and comfort","Controles y comodidad","Controles e conforto"},
 {"This restarts the tutorial only. Your saves and settings stay intact.","Solo reinicia el tutorial. Conserva partidas y ajustes.","Reinicia apenas o tutorial. Mant\303\251m jogos e ajustes."},
 {"Turn off automatic tips. Manual practice stays available.","Desactiva las pistas autom\303\241ticas. Podr\303\241s practicar cuando quieras.","Desativa as dicas autom\303\241ticas. Voc\303\252 pode praticar quando quiser."},
 {"48 short steps while you play. Each card says what to do and waits for you.","48 pasos cortos mientras juegas. Cada ficha dice qu\303\251 hacer y te espera.","48 etapas curtas enquanto joga. Cada ficha diz o que fazer e espera por voc\303\252."},
 {"Stop practice and return to the guide.","Termina la pr\303\241ctica y vuelve a la gu\303\255a.","Encerre a pr\303\241tica e volte ao guia."},
 {"Brief tips during the mission. Resume later from Learn to play.","Pistas breves de misi\303\263n. Vuelve desde Aprender a jugar.","Dicas breves da miss\303\243o. Volte em Aprender a jogar."},
 {"Tutorial off","Tutorial apagado","Tutorial desligado"},
 {"Tutorial paused","Tutorial en pausa","Tutorial pausado"},
 {"Resume from VR Menu > Learn to play.","Vuelve desde Men\303\272 VR > Aprender a jugar.","Volte pelo Menu VR > Aprender a jogar."},
 {"Use the phone","Usa el tel\303\251fono","Use o telefone"},
 {"Wait for the phone prompt","Espera el aviso del tel\303\251fono","Aguarde o aviso do telefone"},
 {"Detonate the charges","Detona las cargas","Detone as cargas"},
 {"Open Contacts","Abre Contactos","Abra Contatos"},
 {"Call the detonator","Llama al detonador","Ligue para o detonador"},
 {"Continue the tutorial","Continuar el tutorial","Continuar o tutorial"},
 {"Topic complete","Tema completado","Tema conclu\303\255do"},
 {"Tutorial complete","Tutorial completado","Tutorial conclu\303\255do"},
 {"You left the tutorial halfway","Dejaste el tutorial a medias","O tutorial ficou pela metade"},
 {"Tutorial on","Tutorial activado","Tutorial ligado"},
 {"Start the tutorial any time","Empieza el tutorial cuando quieras","Comece o tutorial quando quiser"}
};

// Prologue titles are separate from menu row numbers. Keep the IDs named at the caller.
enum StoryTitle116 {
    FirstOffer=34, Walk=35, AimSafe=36, Vault=37, AutoSwitch=38, Team=39,
    CoverTip=40, NoAmmo=41, GamePrompt=42, TurnTip=43, MoreHelp=44, AimGun=45,
    SupportTip=46, DriveTip=47, OpenPhone=50, Contact=51, ReloadTip=52,
    ManualSwitch=65, FaceForward=66, GeneralPhone=86, Detonation=88, PhoneList117=89, PhoneDial117=90,
    ContinueTutorial=91, TopicDone=92, AllDone=93, HalfWay=94, TutorialOn=95, AnyTime=96, UiCount
};
static_assert(sizeof(ui)/sizeof(ui[0])==UiCount,"Guide translation table changed");
// mode: 0 undecided, 1 full, 2 short, 3 paused, 4 off, 5 finished. card: the step on screen.
// place: where the tutorial itself stands, card + 1, or 0 before the first step. Reading other topics never moves it.
struct Progress {
 enum { Undecided, Full, Short, Paused, Off, Finished };
 unsigned mode,card,done,place;bool brief;
 Progress():mode(0),card(0),done(0),place(0),brief(false){}
 void load(int v){*this=Progress();
    if(v<0||(v&7)>5||((v>>3)&63)>=48||((v>>21)&63)>48||v>=1<<28)return;
    mode=v&7;card=(v>>3)&63;done=(v>>9)&4095;place=(v>>21)&63;brief=(v>>27)!=0;
    if(!place&&card&&mode>=1&&mode<=3){place=card+1;brief=mode==2;}   // saved before the place had its own field
 }
 int pack()const{return int(mode|(card<<3)|(done<<9)|(place<<21)|(unsigned(brief)<<27));}
 bool halfway()const{return place&&mode<=Paused;}
};
// This recognizer observes the tracked pose only. Never take a button from the game.
struct Flow115{
 unsigned since,last,flash,fill;
 bool armed,holding,waiting,chapter;
 Flow115():since(0),last(0),flash(0),fill(0),armed(false),holding(false),waiting(false),chapter(false){}
 void interrupt(){holding=armed=false;fill=0;last=0;}
 bool advance(unsigned now,bool tracked,bool neutral,float height,float reach,bool success){
    if(!tracked){interrupt();return false;}
    if(!last||now-last>200)interrupt();
    last=now;
    if(success&&!waiting){waiting=true;flash=now;}
    if(height<-.10f&&neutral)armed=true;
    if(waiting){
        if(now-flash<850||!neutral)return false;
    }else{
        if(!armed||!neutral||height<.04f||reach<.20f){holding=false;fill=0;return false;}
        if(!holding){holding=true;since=now;}
        fill=(now-since)/100;
        if(now-since<900)return false;
    }
    waiting=false;interrupt();return true;
 }
};
struct Guide{
 // InputGuard-owned proof, issued only after a valid rigid solve for this actor and weapon.
 struct SupportProof{
    const void *actor,*weapon; unsigned side,tick,completed;
    SupportProof():actor(NULL),weapon(NULL),side(2),tick(0),completed(0){}
    void mark(const void* a,const void* w,unsigned h,unsigned now){
        actor=a;weapon=w;side=h;tick=now;
    }
    bool solved(const void* a,const void* w,unsigned h,unsigned now)const{
        return w && h<2 && actor==a && weapon==w && side==h && unsigned(now-tick)<=120u;
    }
 } supportXR;
 Flow115 flow;
 unsigned notice116,noticeEnd116,weapon116;
 int ammo116,side116;
 unsigned long long actor116;
 unsigned baseline115; unsigned badge; bool seated115,airDriver115,dual115;
 unsigned observe115(unsigned current){unsigned changed=baseline115^current;baseline115=current;return changed;}
 void begin115(){reminded=true;ammo116=-1;actor116=0;practice=true;seen=false;started=0;oldButtons=~0u;flow.interrupt();flow.waiting=false;hint[0]=0;}
 void next115(Progress& p,bool completed){
    unsigned c=p.card;
    if(completed&&c%4==3)p.done|=1u<<(c/4);
    const unsigned n=flow.chapter||!p.brief?c+1:after(c);
    begin115();
    if(flow.chapter){
        if(c%4==3){practice=false;home();notice116=TopicEnd;}else p.card=n;
        return;
    }
    if(n>=48){practice=false;home();p.place=0;p.mode=Progress::Finished;notice116=TutorialEnd;return;}
    p.card=n;p.place=n+1;
 }
 // The short version leaves whole topics out.
 static unsigned after(unsigned c){const unsigned n=c+1;return n==8?12:n==16?28:n==32?40:n==44?48:n;}
 static unsigned before(unsigned c){return c<=4?4:c==12?7:c==28?15:c==40?31:c-1;}
 // Starts the tutorial, or continues it where it was. In the prologue the tips follow the mission.
 void start(Progress& p,bool only=false){
    if(only){p.brief=true;p.place=5;}
    else if(!p.place){p.brief=false;p.place=1;}
    p.mode=p.brief?Progress::Short:Progress::Full;p.card=p.place-1;
    flow.chapter=false;stage=0;notice116=noticeEnd116=0;practice=seen=false;hint[0]=0;offered=true;invite=false;
    if(prologue){notice116=Started;reminded=true;}else begin115();
 }
 void pause(Progress& p){practice=false;home();p.mode=Progress::Paused;notice116=Stopped;}
 // The menu closed on this page without a decision: say how to come back, once.
 void left(Progress& p){
    if(practice||notice116)return;
    if(!p.mode)notice116=Later;
    else if(!prologue&&p.place&&p.mode<Progress::Paused){p.mode=Progress::Paused;notice116=Stopped;}
 }
 enum Notice{Stopped=3,TurnedOff,TopicEnd=6,TutorialEnd,Reminder,Started,Later};
 enum Page{HOME,CHAPTERS,LESSON,EXAMPLE,RESET,QUICK115};
 Page view;
 bool invite,offered,reminded,returning,steam,sense,thumb,prologue,practice,seen,driver,phone,bike,armed,cycle;
 unsigned context,stage,until,started,oldButtons,prevThread;
 int family,gun;
 char topic[64],hint[96];
 Guide():notice116(0),noticeEnd116(0),weapon116(0),ammo116(-1),side116(-1),actor116(0),baseline115(0),badge(0),seated115(false),airDriver115(false),dual115(false),view(HOME),invite(false),offered(false),reminded(false),returning(false),steam(false),sense(false),thumb(false),prologue(false),
 practice(false),seen(false),driver(false),phone(false),bike(false),armed(false),cycle(false),context(0),stage(0),until(0),started(0),
 oldButtons(0),prevThread(0),family(-1),gun(-1){topic[0]=hint[0]=0;}
 void home(){view=HOME;returning=false;}
 bool back(){if(view==QUICK115){practice=false;home();return false;}if(view==HOME)return true;view=view==EXAMPLE?LESSON:HOME;return false;}
 unsigned rows(const Progress&)const{return view==QUICK115?6:view==HOME?7:view==CHAPTERS?12:view==RESET?2:view==EXAMPLE?3:8;}
 // One page. The first row is always the next thing to do: start, continue or pause.
 enum Entry{Main=0,Brief=1,TurnOff=3,Now=4,Topics=6,FromZero=8,Dashboard=10};
 static unsigned order(unsigned i){static const unsigned char id[]={Main,Brief,Topics,Now,Dashboard,TurnOff,FromZero};return i<7?id[i]:0;}
 static unsigned at(unsigned id){unsigned i=0;while(i<6&&order(i)!=id)++i;return i;}
 bool following(const Progress& p)const{return prologue&&(p.mode==Progress::Full||p.mode==Progress::Short);}
 int choose(unsigned i,Progress& p){
    if(i>=rows(p))return 0;
    practice=seen=false;hint[0]=0;notice116=noticeEnd116=0;
    if(view==QUICK115){
        if(i==0){begin115();return 1;}
        if(i==1){next115(p,true);return 1;}
        if(i==2){
            if(flow.chapter){if(p.card)--p.card;}
            else{p.card=p.brief?before(p.card):p.card?p.card-1:0;p.place=p.card+1;}
            begin115();return 1;
        }
        if(i==3){pause(p);return 1;}
        if(i==4){p.mode=Progress::Off;notice116=TurnedOff;home();return 1;}
        home();return 0;
    }
    if(view==RESET){if(i==1){p=Progress();stage=0;}home();return 0;}
    if(view==EXAMPLE){view=LESSON;if(i==2){begin115();return 1;}return 0;}
    if(view==CHAPTERS){p.card=i*4;flow.chapter=true;view=LESSON;return 0;}
    if(view==HOME){
        i=order(i);
        if(i==Main&&following(p)){pause(p);return 1;}
        if(i==Main||i==Brief){start(p,i==Brief);return 1;}
        if(i==TurnOff){p.mode=Progress::Off;notice116=TurnedOff;offered=true;invite=false;stage=0;return 1;}
        if(i==Now){flow.chapter=true;p.card=context;view=LESSON;}
        if(i==Topics)view=CHAPTERS;
        if(i==FromZero)view=RESET;
        return 0;
    }
    if(i==0||i==1){view=EXAMPLE;return 0;}
    if(i==2){begin115();return 1;}
    if(i==3||i==4){
        if(i==3&&p.card%4==3)p.done|=1u<<(p.card/4);
        unsigned next=i==4?(p.card/4+1)*4:p.card+1;
        if(next>=48){home();p.card=0;}else p.card=next;
    }
    if(i==5&&p.card)--p.card;
    if(i==6){returning=true;return 2;}
    if(i==7)home();
    return 0;
 }
 template<class S>const char* title(const S& s)const{
    unsigned l=s.appearance.language;
    return view==QUICK115||view==LESSON||view==EXAMPLE?texts[(s.learn114.card/4)*5][l]:ui[view==RESET?12:view==CHAPTERS?6:11][l];
 }
 const char* openKey()const{return (sense||steam)?"[L3] + [R3]":"[Menu L]";}
 const char* source(unsigned k)const{
    static const char* n[]={"A","B","X","Y","L3","R3","--"};
    static const char* ps[]={"Cross","Circle","Square","Triangle","L3","R3","--"};
    return (sense?ps:n)[k<6?k:6];
 }
 template<class S>const char* mapped(const S& s,int ctx,int t)const{
    for(unsigned j=0;j<6;++j){int v=s.buttonMap[ctx][j];if((v?v:int(j+1))==t)return source(j);}
    return "--";
 }
 template<class S>void key(const S& s,unsigned c,char (&b)[80])const{
    const unsigned l=s.appearance.language;
    b[0]=0;
    int a=c==8?3:c==35?4:c==36?5:c==37?6:c==45?1:c==46?2:c==47?0:-1;
    if(a>=0){
        gx_action_bindings::Binding r=s.actionBindings.get(a);
        sprintf_s(b,"%s %s",source(r.button),r.gesture==gx_action_bindings::HOLD?"0.5 s":r.gesture==gx_action_bindings::DOUBLE?"x2":"x1");return;
    }
    const char* k="";
    switch(c){
    case 3:k=l==1?"Men\303\272 VR > Ajustes":l==2?"Menu VR > Ajustes":"VR Menu > Settings";break;
    case 10:k=l==1?"Sube o baja el stick":l==2?"Mova para cima ou para baixo":"Move up or down";break;
    case 19:k=l==1?"Sube o baja el stick":l==2?"Mova para cima ou para baixo":"Move up or down";break;
    case 23:k=l==1?"Tira y empuja hasta el tope":l==2?"Puxe e empurre at\303\251 o fim":"Pull back, then push forward";break;
    case 24:k=l==1?"Aprieta con los \303\255ndices":l==2?"Aperte com os indicadores":"Squeeze with your index fingers";break;
    case 25:k=l==1?"Grip + gatillo al golpear":l==2?"Grip + gatilho ao socar":"Hold grip + trigger and strike";break;
    case 26:k=l==1?"Mant\303\251n grip junto al objeto":l==2?"Segure grip perto do objeto":"Hold grip near the object";break;
    case 27:k=l==1?"Suelta grip al lanzar":l==2?"Solte grip ao lan\303\247ar":"Let go of grip as you throw";break;
    case 29:k=l==1?"Suelta uno antes de usar el otro":l==2?"Solte um antes de usar o outro":"Release one before the other";break;
    case 31:if(armed&&driver&&s.stickDrive){k=l==1?"Al apuntar, acelera con stick izquierdo":l==2?"Ao mirar, acelere no anal\303\263gico esquerdo":"While aiming, gas on the left stick";break;}
        k=l==1?"Lleva la mano sobre el hombro":l==2?"Leve a m\303\243o ao ombro":"Reach back over your shoulder";break;
    case 32:k=l==1?"Mant\303\251n grip y tira hacia ti":l==2?"Segure grip e puxe para si":"Hold grip and pull toward you";break;
    case 33:k=l==1?"Sube para cerrar, baja para abrir":l==2?"Suba para fechar, des\303\247a para abrir":"Up to close, down to open";break;
    case 38:k=l==1?"Men\303\272 VR > Ajustes":l==2?"Menu VR > Ajustes":"VR Menu > Settings";break;
    case 39:k=l==1?"Sube las dos manos":l==2?"Levante as duas m\303\243os":"Reach up with both hands";break;
    case 41:k=l==1?"Men\303\272 VR > Ajustes":l==2?"Menu VR > Ajustes":"VR Menu > Settings";break;
    case 42:k=l==1?"Revisa ambos ajustes":l==2?"Confira os dois ajustes":"Check both settings";break;
    case 43:sprintf_s(b,l==1?"Suelta grip y guarda con %s":l==2?"Solte grip e salve com %s":"Release grip and save with %s",source(1));return;
    case 44:k=l==1?"Comprueba el modo actual":l==2?"Confira o contexto atual":"Check the current context";break;
    case 0:k="L3 / R3";break;
    case 2:k=openKey();break;
    case 16:k=l==1?"No dispares":l==2?"N\303\243o atire":"Keep trigger free";break;
    case 18:sprintf_s(b,"%s  %s",gun==0?"[ L ]":gun==1?"[ R ]":"",ui[21][l]);return;
    case 1:sprintf_s(b,"%s / %s",ui[71][l],ui[72][l]);return;
    case 4:case 5:sprintf_s(b,"[L3] + [%s]",source(c-4));return;
    case 6:sprintf_s(b,l==1?"Salto %s  Sigilo %s  Sprint %s":l==2?"Pulo %s  Furtivo %s  Sprint %s":"Jump %s  Sneak %s  Sprint %s",s.stickJump108?"ON":"OFF",s.extra.stealthDown?"ON":"OFF",s.extra.autoSprint?"ON":"OFF");return;
    case 7:k=!sense&&thumb&&s.extra.touchPad?"Thumbrest L + stick R":"L3 + R3 + stick R";break;
    case 9:case 11:sprintf_s(b,"%s %s   %s %s",source(0),ui[76][l],source(1),ui[10][l]);return;
    case 12:k=l==1?"Aprieta el grip lateral":l==2?"Aperte o grip lateral":"Squeeze the side grip";break;
    case 13:k=l==1?"Pulsa y suelta el grip":l==2?"Aperte e solte o grip":"Tap and release grip";break;
    case 14:k=l==1?"Inclina el stick de esa mano":l==2?"Incline o anal\303\263gico dessa m\303\243o":"Tilt that hand's stick";break;
    case 15:k=l==1?"Pulsa sin soltar el grip":l==2?"Aperte sem soltar o grip":"Click while holding grip";break;
    case 17:case 21:case 22:
        sprintf_s(b,"%s  %s",gun==0?"[ R ]":gun==1?"[ L ]":"", (c==17)==!!s.swapWeaponHandButtons?"Grip":ui[21][l]);return;
    case 20:
        if(family<0||family>=gx_reload::FAMILY_COUNT){k="--";break;}
        sprintf_s(b,"%s   %s",mapped(s,0,gx_button_map::T_B),(s.reloadModes[family]==gx_reload::QUICK||dual115||(gun==0&&!s.leftRealistic)||seated115)?ui[23][l]:ui[24][l]);return;

    case 28:k=mapped(s,gx_button_map::context(seated115,airDriver115),gx_button_map::T_Y);break;
    case 30:case 34:k=(c==30?s.extra.carGrip:cycle?s.extra.bikeGrip:s.extra.motoGrip)?ui[25][l]:ui[26][l];break;
    case 40:k=(steam||sense)?ui[27][l]:"L3 + R3";break;
    default:k=ui[22][l];break;
    }
    strcpy_s(b,k);
 }
 template<class S>void describe(const S& s,unsigned i,char (&b)[80],char (&h)[384])const{
    const Progress& p=s.learn114;
    const unsigned l=s.appearance.language,c=p.card;
    const char* text=texts[(c/4)*5+1+c%4][l];
    char keys[80];key(s,c,keys);h[0]=0;
    if(view==QUICK115){
        const int items[]={5,14,16,2,3,18};
        strcpy_s(b,ui[items[i]][l]);
        if(i>=3)strcpy_s(h,ui[i==3?58:i==4?57:81][l]);
        else sprintf_s(h,"%s. %s",text,keys);
    }else if(view==HOME){
        i=order(i);
        if(i==10){
            strcpy_s(b,l==1?"HUD y mapa del veh\303\255culo":l==2?"HUD e mapa do ve\303\255culo":"HUD & vehicle map");
            strcpy_s(h,l==1?"Practica con el auto detenido. Mueve solo el mapa.":l==2?"Com o carro parado, mova apenas o mapa.":"Practice while parked. Move only the map.");return;
        }
        const bool on=i==Main&&following(p),half=i==Main&&!prologue&&p.place;
        strcpy_s(b,ui[on?2:half?ContinueTutorial:i==Main&&prologue?(p.mode>=3?55:62):i][l]);
        if(on)strcpy_s(h,ui[58][l]);
        else if(half)sprintf_s(h,l==1?"Paso %u de 48: %s.":l==2?"Etapa %u de 48: %s.":"Step %u of 48: %s.",p.place,texts[(p.place-1)/4*5+1+(p.place-1)%4][l]);
        else if(i==Main||i==Brief)strcpy_s(h,ui[prologue?(i?82:59):(i?60:80)][l]);
        else if(i==3)strcpy_s(h,ui[57][l]);
        else if(i==6)strcpy_s(h,ui[61][l]);
        else if(i==8)strcpy_s(h,ui[78][l]);
        else if(i==4)strcpy_s(h,texts[(context/4)*5][l]);
        else strcpy_s(h,l==1?"Giro, altura, vibraci\303\263n, botones y todo lo dem\303\241s.":l==2?"Giro, altura, vibra\303\247\303\243o, bot\303\265es e todo o resto.":"Turning, height, vibration, buttons and everything else.");
    }else if(view==RESET){strcpy_s(b,ui[i?12:56][l]);strcpy_s(h,ui[78][l]);}
    else if(view==CHAPTERS){
        strcpy_s(b,texts[i*5][l]);strcpy_s(h,texts[i*5+1][l]);
    }else{
        if(view==EXAMPLE){
            strcpy_s(b,i==0?text:i==1?keys:ui[13][l]);
            strcpy_s(h,i==0?(l==1?"Lo que vas a hacer.":l==2?"O que voc\303\252 vai fazer.":"What you will do."):i==1?(l==1?"Lo que tocas en los mandos. Se ilumina en el dibujo.":l==2?"O que voc\303\252 toca nos controles. Acende no desenho.":"What you touch on the controllers. It lights up in the drawing."):(l==1?"Se cierra el men\303\272 y la gu\303\255a te acompa\303\261a en el juego.":l==2?"O menu fecha e o guia acompanha voc\303\252 no jogo.":"The menu closes and the guide stays with you in the game."));return;
        }else if(i==0)strcpy_s(b,text);
        else if(i==1)strcpy_s(b,keys);
        else strcpy_s(b,ui[11+i][l]);
        sprintf_s(h,"%u/48  %s   %s   %s",c+1,text,keys,c==6?ui[30][l]:c==4||c==5?ui[31][l]:c==20?ui[32][l]:c==31&&s.stickDrive?(l==1?"Mientras apuntas, el stick izquierdo acelera arriba y frena abajo.":l==2?"Enquanto mira, o anal\303\263gico esquerdo acelera para cima e freia para baixo.":"While you aim, the left stick accelerates up and brakes down."):seen?ui[33][l]:ui[19][l]);
    }
 }
};
}
