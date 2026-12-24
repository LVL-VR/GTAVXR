#pragma once
// Own-memory GDI bitmap for NEW contextual cues only. Never paints/recreates
 
// v110-compatible; allocation failures return false and retain no selected GDI
// object. Pixels are straight-alpha BGRA, like the existing native XR menu.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "../../../core/ui/hand_context.h"
namespace gx_hand_pixels
{
enum
{
    Width = 640,
    Height = 128
};
struct Key
{
    unsigned epoch, badge;
    gx_hand_context::Owner owner;
    gx_hand_context::Action action;
    gx_hand_context::Input input;
    char label[64], binding[96];
    Key()
    {
        memset(this, 0, sizeof(*this));
    }
    explicit Key(const gx_hand_context::Candidate& c)
        : epoch(c.identityEpoch), badge(c.action==gx_hand_context::GUIDE_CARD114?c.targetRevision:0), owner(c.owner), action(c.action), input(c.input)
    {
        memcpy(label, c.label, sizeof(label));
        memcpy(binding, c.binding, sizeof(binding));
    }
    bool same(const Key& b) const
    {
        return epoch == b.epoch && badge==b.badge && owner == b.owner && action == b.action && input == b.input &&
               !memcmp(label, b.label, sizeof(label)) && !memcmp(binding, b.binding, sizeof(binding));
    }
};
inline bool textContract(const gx_hand_context::Candidate& c)
{
    if (!c.identityEpoch || !c.label[0] || !c.binding[0] || !memchr(c.label, 0, sizeof(c.label)) ||
        !memchr(c.binding, 0, sizeof(c.binding)))
        return false;
    const char* strings[2] = {c.label, c.binding};
    for (unsigned s = 0; s < 2; ++s)
        for (const char* p = strings[s]; *p; ++p)
            if ((unsigned char)*p < 32 || (unsigned char)*p == 127)
                return false;
    return gx_hand_context::knownAction(c.owner, c.action, c.input, c.hand);
}
class Bitmap
{
    HDC dc_;
    HBITMAP dib_;
    HGDIOBJ previous_;
    HFONT title_, binding_;
    unsigned char* bits_;
    Bitmap(const Bitmap&);
    Bitmap& operator=(const Bitmap&);
    bool rectangle(const RECT& r, COLORREF color)
    {
        HBRUSH brush = CreateSolidBrush(color);
        if (!brush)
            return false;
        const bool ok = FillRect(dc_, &r, brush) != 0;
        DeleteObject(brush);
        return ok;
    }
    bool text(const RECT& r, const char* s, HFONT font, COLORREF color, bool& clipped)
    {
        wchar_t words[128]={};
        int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s,-1,words,128);
        if(n<2)return false;
        HGDIOBJ old = SelectObject(dc_, font);
        if (!old || old == HGDI_ERROR)
            return false;
        SIZE extent;
        const bool measured = GetTextExtentPoint32W(dc_, words, n-1, &extent) != 0;
        if (measured && extent.cx > r.right - r.left)
            clipped = true;
        const COLORREF previousColor = SetTextColor(dc_, color);
        const int previousMode = SetBkMode(dc_, TRANSPARENT);
        RECT actual = r;
        const bool ok = DrawTextW(dc_, words, -1, &actual,
                                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX) > 0;
        SetBkMode(dc_, previousMode);
        SetTextColor(dc_, previousColor);
        SelectObject(dc_, old);
        return measured && ok;
    }

  public:
    Bitmap() : dc_(NULL), dib_(NULL), previous_(NULL), title_(NULL), binding_(NULL), bits_(NULL) {}
    ~Bitmap()
    {
        clear();
    }
    void clear()
    {
        if (dc_ && previous_)
            SelectObject(dc_, previous_);
        if (title_)
            DeleteObject(title_);
        if (binding_)
            DeleteObject(binding_);
        if (dib_)
            DeleteObject(dib_);
        if (dc_)
            DeleteDC(dc_);
        dc_ = NULL;
        dib_ = NULL;
        previous_ = NULL;
        title_ = binding_ = NULL;
        bits_ = NULL;
    }
    bool prepare()
    {
        if (dc_ && dib_ && title_ && binding_ && bits_)
            return true;
        clear();
        dc_ = CreateCompatibleDC(NULL);
        if (!dc_)
            return false;
        BITMAPINFO bi;
        memset(&bi, 0, sizeof(bi));
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = Width;
        bi.bmiHeader.biHeight = -Height;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        dib_ = CreateDIBSection(dc_, &bi, DIB_RGB_COLORS, (void**)&bits_, NULL, 0);
        if (!dib_ || !bits_)
        {
            clear();
            return false;
        }
        previous_ = SelectObject(dc_, dib_);
        if (!previous_ || previous_ == HGDI_ERROR)
        {
            previous_ = NULL;
            clear();
            return false;
        }
        title_ = CreateFontW(-32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0,
                             ANTIALIASED_QUALITY, 0, L"Segoe UI");
        binding_ = CreateFontW(-24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0,
                               ANTIALIASED_QUALITY, 0, L"Segoe UI");
        if (!title_ || !binding_)
        {
            clear();
            return false;
        }
        return true;
    }
    bool cardLine(const RECT& box,const char* s,int size,COLORREF ink){
        for(int px=size;px>=15;--px){
            HFONT f=CreateFontW(-px,0,0,0,px>=24?FW_BOLD:FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
            if(!f)return false;
            bool cut=false;bool ok=text(box,s,f,ink,cut);DeleteObject(f);
            if(!ok||!cut)return ok;
            if(!rectangle(box,RGB(16,28,44)))return false;
        }
        return false;
    }
    bool capsule117(int x,int y,int w,int h,int r,COLORREF color){
        HBRUSH brush=CreateSolidBrush(color);
        if(!brush)return false;
        HGDIOBJ old=SelectObject(dc_,brush),pen=SelectObject(dc_,GetStockObject(NULL_PEN));
        bool ok=RoundRect(dc_,x,y,x+w,y+h,r,r)!=0;
        SelectObject(dc_,pen);SelectObject(dc_,old);DeleteObject(brush);return ok;
    }
    bool controller117(const gx_hand_context::Candidate& c,unsigned l,unsigned source,const char* practice){
        const unsigned b=c.targetRevision,gesture=(b>>28)&3;
        const bool left=source==2||source==3||source==4,sense=(b&(1u<<30))!=0,down=(b>>31)!=0;
        const bool high=(b&(1u<<21))!=0;
        const COLORREF ink=RGB(243,248,253),base=RGB(12,25,38),shell=RGB(102,130,153);
        const COLORREF accent=high?RGB(255,240,98):down?RGB(159,251,129):RGB(83,234,213);
        const char* hands[3][2]={{"RIGHT","LEFT"},{"DERECHA","IZQUIERDA"},{"DIREITA","ESQUERDA"}};
        const char* stick[3][2]={{"right stick","left stick"},{"el stick derecho","el stick izquierdo"},{"o anal\303\263gico direito","o anal\303\263gico esquerdo"}};
        const char* labels[2][4]={{"A","B","X","Y"},{"Cross","Circle","Square","Triangle"}};
        const char* symbols[2][4]={{"A","B","X","Y"},{"\303\227","\342\227\213","\342\226\241","\342\226\263"}};
        const char* verb[3][4]={{"Press and release %s","Double press %s","Hold %s for 0.5 s","Press %s"},
            {"Pulsa y suelta %s","Pulsa dos veces %s","Mant\303\251n pulsado %s 0,5 s","Pulsa %s"},
            {"Aperte e solte %s","Aperte %s duas vezes","Segure %s por 0,5 s","Aperte %s"}};
        char instruction[96]={};
        sprintf_s(instruction,verb[l][gesture],source>=4?stick[l][left]:labels[sense][source]);
        const RECT line={155,10,617,46},guide={155,45,625,84},foot={155,86,624,115},tag={33,92,153,119};
        if(!capsule117(left?41:72,56,50,38,32,shell)||!capsule117(24,9,116,80,72,shell)||
           !capsule117(27,12,110,74,68,RGB(41,60,80)))return false;
        for(int i=0;i<3;i++){
            const unsigned button=i==0?(left?4:5):(left?2:0)+i-1;
            const bool on=button==source;
            // Touch Plus, looking down at the controls while holding them.
            // The right stick is outside A/B. X/Y are inside the left stick.
            int x=sense?(i==0?58:i==1?99:111):(i==0?105:i==1?73:48);
            int y=sense?(i==0?41:i==1?62:32):(i==0?37:i==1?66:38);
            if(left)x=164-x;
            int r=(sense?(i==0?20:12):(i==0?17:10))+(on&&!down?int((b>>16)&3):0);
            if(on&&!capsule117(x-r-4,y-r-4,2*r+8,2*r+8,2*r+8,accent))return false;
            if(!capsule117(x-r,y-r,2*r,2*r,2*r,down&&on?accent:base))return false;
            if(!i){
                const int d=on&&down?9:14;
                if(!capsule117(x-d,y-d,2*d,2*d,2*d,on?(down?base:accent):shell))return false;
            }else{
                RECT letter={x-6,y-13,x+11,y+12};
                if(!cardLine(letter,symbols[sense][button],17,down&&on?base:ink))return false;
            }
        }
        const char* cover[]={"Stand next to the marked barrier","Ponte junto a la barrera marcada","Fique junto \303\240 barreira marcada"};
        const char* stickPhone[]={"Press straight in, then release","Presiona hacia dentro y suelta","Pressione para dentro e solte"};
        const char* click[]={"Push straight down without tilting","Presiona hacia dentro sin inclinarlo","Pressione sem inclinar o controle"};
        const char* phone[]={"Release to open your phone","Suelta para abrir el tel\303\251fono","Solte para abrir o telefone"};
        const char* choose[]={"Use the right stick to highlight the entry","Elige con el stick derecho","Escolha com o anal\303\263gico direito"};
        const char* footer=practice?practice:(b&(1u<<19))?cover[l]:(b&(1u<<20))?choose[l]:source>=4?(gesture==0?stickPhone[l]:click[l]):phone[l];
        return cardLine(tag,hands[l][left],17,accent)&&cardLine(line,c.label,31,ink)&&
               cardLine(guide,instruction,28,accent)&&cardLine(foot,footer,19,high?ink:RGB(188,209,230));
    }
    bool combination117(unsigned glyph,unsigned bits,unsigned l,const char* footer){
        const bool chord=glyph<=8,partial=chord&&(bits>>31),both=glyph==10;
        const bool ps=(bits&(1u<<30))!=0;
        const COLORREF ink=RGB(242,248,255),muted=RGB(189,209,229),base=RGB(15,28,41);
        const COLORREF accent=(bits&(1u<<21))?RGB(255,240,98):RGB(83,234,213);
        const char* heading[3][3]={{"Interact","Secondary action","Open the VR menu"},
            {"Interactuar","Acci\303\263n secundaria","Abre el men\303\272 VR"},
            {"Interagir","A\303\247\303\243o alternativa","Abra o menu VR"}};
        const char* action[3][4]={{"Press left stick + %s","Keep it down and press %s","Press both sticks together","Press the left menu button"},
            {"Pulsa el stick izquierdo + %s","Sin soltarlo, pulsa %s","Pulsa los dos sticks a la vez","Pulsa el bot\303\263n de men\303\272 izquierdo"},
            {"Aperte o anal\303\263gico esquerdo + %s","Sem soltar, aperte %s","Aperte os dois anal\303\263gicos juntos","Aperte o menu esquerdo"}};
        const char* names[2][2]={{"A","B"},{"Cross","Circle"}};
        const char* symbols[2][2]={{"A","B"},{"\303\227","\342\227\213"}};
        const char* which[3][2]={{"LEFT","RIGHT"},{"IZQ.","DER."},{"ESQ.","DIR."}};
        char line[80]={};sprintf_s(line,action[l][chord?(partial?1:0):both?2:3],names[ps][glyph==8]);
        for(int h=0;h<2;h++){
            const int x=15+80*h;
            const COLORREF tint=h?(glyph==9?muted:accent):partial?RGB(159,251,129):accent;
            if(!capsule117(x,19,70,61,52,RGB(60,80,100)))return false;
            const int sx=x+(ps?(h?20:50):(h?49:21)),sy=ps?45:39;
            if(!capsule117(sx-14,sy-14,28,28,28,(!h&&glyph!=9)||(h&&both)?tint:base)||
               !capsule117(sx-9,sy-9,18,18,18,base))return false;
            for(int i=0;i<2;i++){
                const int pos=ps?(47+4*i):(28-13*i);
                int cx=x+(h?pos:70-pos),cy=ps?58-24*i:63-23*i;
                bool hit=h&&chord&&glyph==unsigned(i+7);
                if(!capsule117(cx-10,cy-10,20,20,20,hit?tint:base))return false;
                if(hit){RECT r={cx-5,cy-12,cx+11,cy+12};if(!cardLine(r,symbols[ps][i],15,base))return false;}
            }
            if(!h&&glyph==9){
                const int mx=x+(ps?44:16);
                if(!capsule117(mx-10,56,20,20,20,tint))return false;
                for(int i=0;i<3;i++){RECT bar={mx-5,62+3*i,mx+5,63+3*i};if(!rectangle(bar,base))return false;}
            }
            RECT handTag={x+10,81,x+70,110};
            if(!cardLine(handTag,which[l][h],16,tint))return false;
        }
        // Pulse the next required control, retaining both targets on the static card.
        const unsigned step=(bits>>16)&3;
        const int pulseX=chord&&partial?(ps?142:121):glyph==9?(ps?59:31):(ps?65:36);
        if(!capsule117(pulseX-6,11,12+3*step,4,4,accent))return false;
        const RECT title={183,8,622,44},instruction={183,42,622,81},note={181,82,627,113};
        return cardLine(title,heading[l][chord?glyph-7:2],30,ink)&&cardLine(instruction,line,27,accent)&&cardLine(note,footer,18,muted);
    }
    // Four cached phases per exercise. The entire path stays readable with reduced motion.
    bool demo120(unsigned n,unsigned b,bool useRest){
        const int p=(b>>16)&3;
        const bool still=(b&(1u<<18))!=0;
        const COLORREF glow=(b&(1u<<21))?RGB(255,239,100):RGB(81,235,212);
        const COLORREF edge=RGB(112,149,180),fog=RGB(42,65,89),dark=RGB(13,25,40),white=RGB(233,246,255);
        bool ok=true;
        auto box=[&](int x,int y,int w,int h,int r,COLORREF ink){if(!capsule117(x,y,w,h,r,ink))ok=false;};
        auto dot=[&](int x,int y,int r,COLORREF ink){box(x-r,y-r,r*2,r*2,r*2,ink);};
        auto ring=[&](int x,int y,int r,COLORREF ink){dot(x,y,r,ink);dot(x,y,r-3,dark);};
        auto path=[&](int x,int y,int u,int v){
            for(int i=0;i<7;++i)dot(x+(u-x)*i/6,y+(v-y)*i/6,2,edge);
            const int dx=(u>x)-(u<x),dy=(v>y)-(v<y);
            for(int j=0;j<6;++j){
                dot(u-j*dx+j*dy,v-j*dy-j*dx,2,white);dot(u-j*dx-j*dy,v-j*dy+j*dx,2,white);
            }
        };
        auto palm=[&](int x,int y,int fist){
            box(x-11,y-3,22,18,11,glow);
            for(int i=0;i<4;++i){int h=fist?5:11+(i==1?5:i==3?0:3);box(x-11+i*6,y-h,5,h+3,5,glow);}
            box(x-16,y-2,7,12,6,glow);
        };
        auto move=[&](int x,int y,int u,int v,int fist){
            path(x,y,u,v);int step=still?1:p;
            palm(x+(u-x)*step/3,y+(v-y)*step/3,fist);
        };
        auto panel=[&](int x,int y,int w,int h){
            box(x,y,w,h,10,edge);box(x+3,y+3,w-6,h-6,6,dark);
        };
        box(15,10,126,98,24,RGB(24,43,65));
        switch(n){ // one-based exercise id
        case 8:{
            // The left control stays held or touched. Only the right stick tilts.
            const bool thumb=useRest;
            ring(49,59,20,edge);
            if(thumb){dot(49,59,10,fog);box(38,86,22,9,9,glow);}
            else {ring(49,59,18,white);dot(49,59,13,glow);}
            ring(107,59,18,edge);
            path(107,43,107,25);path(107,75,107,93);
            path(91,59,78,59);path(123,59,136,59);
            const int dx[4]={0,7,0,-7},dy[4]={-7,0,7,0};
            dot(107+(still?0:dx[p]),59+(still?0:dy[p]),9,glow);break;
        }
        case 1:case 2:case 7:case 10:case 11:case 12:case 20:case 34:case 41:{
            const bool left=n==11||n==2||n==1||n==34||n==41;
            const bool right=n!=11;
            const bool click=n==1||n==41;
            for(int i=0;i<2;++i){
                const int x=i?107:49;
                const bool active=i?right:left;
                ring(x,59,21,active?edge:fog);
                if(active&&!click){
                    bool horiz=i&&n==2;
                    int d=still?0:(p==0?-8:p==2?8:0);
                    if(horiz)path(x-19,29,x+19,29);
                    else {path(x,43,x,25);path(x,75,x,93);}
                    dot(x+(horiz?d:0),59+(horiz?0:d),11,glow);
                }else dot(x,59,active?14-p:10,active?glow:fog);
            }
            break;
        }
        case 4:case 29:case 39:case 42:case 43:case 45:{
            panel(31,22,94,72);
            const int line=n==43?2:n==39?1:n==45?0:1;
            for(int row=0;row<3;++row){
                int y=37+row*20;box(41,y-2,72,4,4,row==line?edge:fog);
                dot(51+((row==line?(still?2:p):row)*16),y,6,row==line?glow:edge);
            }
            break;
        }
        case 13:case 14:case 32:{
            ring(71,35,13,edge);box(43,53,56,41,26,fog);
            box(108,42,15,23,5,edge);
            move(66,85,109,51,n==14);break;
        }
        case 15:case 16:{
            for(int i=0;i<8;++i){int x[]={0,25,35,25,0,-25,-35,-25},y[]={-34,-24,0,24,34,24,0,-24};
                dot(78+x[i],59+y[i],8,i==(n==15?1:2)?glow:edge);}
            ring(78,59,14,white);dot(78+(n==15?4:0),59-(n==15?4:0),5+p,glow);break;
        }
        case 17:case 19:{
            ring(79,58,28,edge);ring(79,58,14,fog);
            box(77,19,4,21,4,white);box(77,76,4,21,4,white);
            box(39,56,21,4,4,white);box(98,56,21,4,4,white);
            dot(79-(still?0:3-p)*5,58,5,glow);break;
        }
        case 18:case 21:case 22:case 23:case 24:{
            box(36,30,84,15,6,edge);box(42,43,18,26,5,edge);
            box(63,46,15,9,4,dark);box(85,43,29,8,4,white);
            if(n==21){for(int i=0;i<5;++i)box(42+i*15,76,9,14+p,5,i<3?glow:fog);}
            else if(n==22){path(70,90,70,53);box(63,79-p*9,14,21,3,glow);}
            else if(n==24){path(64,88,116,88);path(116,94,64,94);palm(72+(p==0?0:p==2?34:17),65,1);}
            else move(n==18?43:110,87,n==18?98:58,55,0);
            break;
        }
        case 25:case 30:case 40:{
            for(int i=0;i<2;++i){
                int x=i?107:49;
                if(n==40){box(x-3,20,6,22,4,edge);box(x-18,39,36,7,4,white);}
                else {panel(x-14,24,28,25);box(x-7,29,14,10+p*2,5,n==30&&i==0?edge:glow);}
                palm(x,79-(n==40?p*8:p*2),n==25&&p>=2);
            }break;
        }
        case 26: ring(93,39,18,edge);move(46,84,90,44,1);break;
        case 27: panel(87,25,31,31);move(41,84,92,49,p==3);break;
        case 28: path(49,82,110,30);dot(49+p*20,82-p*17,9,white);palm(46,79,p==0);break;
        case 31:case 35:{
            if(n==31){ring(80,59,36,edge);dot(80,59,9,edge);box(46,56,68,6,5,edge);box(77,60,6,31,5,edge);}
            else {box(29,45,100,8,6,edge);box(73,48,9,42,6,fog);box(22,41,30,16,6,white);box(105,41,30,16,6,white);}
            move(67,86,111,51,1);break;
        }
        case 33:panel(45,24,80,68);box(67,39,42,8,6,white);move(89,44,37,84,1);break;
        case 44:panel(82,20,46,40);dot(105,40,8,edge);move(39,83,102,43,0);break;
        default: panel(31,22,94,72);box(41,35,72,5,4,edge);box(41,54,52,5,4,glow);box(41,73,67,5,4,edge);break; // Missing mapping. Preserve text without guessing the button.
        }
        return ok;
    }
    bool lesson(const gx_hand_context::Candidate& c){
        unsigned b=c.targetRevision,l=((b>>8)&3)%3,n=b&255;
        bool active=(b&1024)!=0;
        COLORREF mint=(b&2048)?RGB(137,248,113):RGB(77,234,213);
        const bool contrast116=(b&(1u<<21))!=0;
        HBRUSH back=CreateSolidBrush(contrast116?RGB(2,3,5):RGB(16,28,44));
        if(!back)return false;
        HGDIOBJ prev=SelectObject(dc_,back),pen=SelectObject(dc_,GetStockObject(NULL_PEN));
        RoundRect(dc_,2,2,638,126,32,32);
        SelectObject(dc_,prev);SelectObject(dc_,pen);DeleteObject(back);
        const char* practice[]={"PRACTICE","PR\303\201CTICA","PR\303\201TICA"};
        const char* invite[]={"VR GUIDE","GU\303\215A VR","GUIA VR"};
        const char* next[]={"Next: right hand forward, above eye level for 1 s",
            "Avanza: mano derecha al frente, sobre los ojos 1 s",
            "Avance: m\303\243o direita \303\240 frente, acima dos olhos por 1 s"};
        const char* intro[]={"Open the VR Menu to start or skip the tutorial",
            "Abre el men\303\272 VR para iniciar u omitir el tutorial",
            "Abra o menu VR para iniciar ou pular o tutorial"};
        const char* phoneHint[]={"Move through the list with the right stick",
            "Recorre la lista con el stick derecho","Navegue pela lista com o controle direito"};
        const char* story[]={"VR Menu  >  Learn to play  >  Turn off",
            "Men\303\272 VR  >  Aprender a jugar  >  Apagar",
            "Menu VR  >  Aprender a jogar  >  Desligar"};
        const char* more[]={"VR Menu  >  Learn to play  >  Choose a topic",
            "Men\303\272 VR  >  Aprender a jugar  >  Elegir tema",
            "Menu VR  >  Aprender a jogar  >  Escolher tema"};
        const char* reenable[]={"It is in VR Menu  >  Learn to play",
            "Est\303\241 en Men\303\272 VR  >  Aprender a jugar",
            "Est\303\241 em Menu VR  >  Aprender a jogar"};
        const char* resume[]={"VR Menu  >  Learn to play  >  Continue",
            "Men\303\272 VR  >  Aprender a jugar  >  Continuar",
            "Menu VR  >  Aprender a jogar  >  Continuar"};
        const char* done[]={"Release the controls to continue","Suelta los controles para avanzar","Solte os controles para continuar"};
        char stage[48]={};
        if(active && n && n<=48)sprintf_s(stage,"%s   %02u / 48",practice[l],n);
        else strcpy_s(stage,n==2?"NORTH YANKTON":invite[l]);
        const bool seen=active&&(b&2048);
        const char* left116[]={"Left hand forward, above eye level for 1 s","Mano izquierda al frente, sobre los ojos 1 s","Mao esquerda a frente, acima dos olhos 1 s"};
        const char* lowL116[]={"Extend left hand at chest level for 1 s","Extiende la izquierda a la altura del pecho 1 s","Estenda a esquerda na altura do peito por 1 s"};
        const char* lowR116[]={"Extend right hand at chest level for 1 s","Extiende la derecha a la altura del pecho 1 s","Estenda a direita na altura do peito por 1 s"};
        if(b&(1u<<23))next[l]=(b&(1u<<22))?lowL116[l]:lowR116[l];else if(b&(1u<<22))next[l]=left116[l];
        const char* helpText=active?(seen?done[l]:next[l]):n==2?((b&(1u<<20))?phoneHint[l]:story[l]):n==3?more[l]:n==4?reenable[l]:n==5?resume[l]:intro[l];
        unsigned glyph=(b>>24)&15;
        const bool gps=!active&&(n==6||n==7);
        if(active&&!seen&&!glyph&&n&&n<=48){
            const RECT a={155,7,627,46},detail={155,46,627,79},foot={155,81,627,112};
            const char* pad[3][2]={{"Hold both clicks, tilt the right stick","Rest left thumb, tilt right stick"},
                {"Pulsa ambos sticks e inclina el derecho","Apoya el pulgar izq. e inclina el derecho"},
                {"Aperte os dois e incline o direito","Apoie o polegar esq. e incline o direito"}};
            const char* instruction=n==8?pad[l][(b&(1u<<20))!=0]:c.binding;
            if(!demo120(n,b,(b&(1u<<20))!=0)||!cardLine(a,c.label,27,RGB(241,247,255))||
               !cardLine(detail,instruction,24,mint)||!cardLine(foot,helpText,19,RGB(204,224,241)))return false;
        }else if(gps){
            const int phase=(b>>16)&3;
            const COLORREF steel=RGB(62,93,120),ink=RGB(242,248,255);
            const RECT a={157,8,625,42},detail={157,42,625,78},foot={157,80,625,113};
            const char* confirm[]={"A saves   /   B cancels","A guarda   /   B cancela","A salva   /   B cancela"};
            const char* sense[]={"Cross saves   /   Circle cancels","Cruz guarda   /   C\303\255rculo cancela","Cruz salva   /   C\303\255rculo cancela"};
            const char* park[]={"Practice while parked","Practica con el auto detenido","Pratique com o carro parado"};
            const char* footer=gps?(n==6?((b&(1u<<30))?sense[l]:confirm[l]):park[l]):helpText;
            if(!cardLine(a,c.label,28,ink)||!cardLine(detail,c.binding,24,mint)||!cardLine(foot,footer,19,ink))return false;
            const int tx=n==33?42:104,ty=n==13||n==22?25:50;
            if(!capsule117(tx-29,ty-14,58,38,12,steel)||!capsule117(tx-22,ty-9,44,27,6,RGB(22,44,60)))return false;
            for(int j=0;j<=3;++j){
                int x=32+(tx-32)*j/3,y=94+(ty-94)*j/3;
                if(!capsule117(x-3,y-3,6,6,6,j==phase?ink:mint))return false;
            }
            int x=32+(tx-32)*phase/3,y=94+(ty-94)*phase/3;
            if(!capsule117(x-9,y,22,19,11,mint)||!capsule117(x-9,y-11,6,20,5,mint)||
               !capsule117(x-15,y+6,11,6,5,mint))return false;
        }else if(glyph>=7&&glyph<=10){
            if(!combination117(glyph,b,l,helpText))return false;
        }else if(glyph&&glyph<=6){
            if(!controller117(c,l,glyph-1,active?helpText:NULL))return false;
        }else{
        const RECT title={26,39,617,81},tag={26,7,242,37},key={270,7,618,37},help={26,82,616,111};
        const RECT accent={8,20,13,106},divider={250,11,252,33};
        if(!rectangle(accent,mint)||!rectangle(divider,RGB(64,90,118))||
           !cardLine(tag,stage,20,RGB(163,193,219))||!cardLine(key,c.binding,24,mint)||
           !cardLine(title,c.label,32,RGB(248,250,255))||!cardLine(help,helpText,21,contrast116?RGB(255,255,255):RGB(190,213,234)))return false;
        }
        if(active){
            for(unsigned i=0;i<4;++i){
                RECT bar={26+LONG(149*i),115,167+LONG(149*i),120};
                if(!rectangle(bar,i<=((n-1)&3)?mint:RGB(48,70,90)))return false;
            }
            const unsigned hold=(b>>12)&15;
            if(hold&&hold<=9){RECT fill={26,115,26+int(hold)*65,120};if(!rectangle(fill,RGB(255,185,74)))return false;}
        }
        return true;
    }
    bool paint(const gx_hand_context::Candidate& c, bool& clipped)
    {
        clipped = false;
        if (!textContract(c) || !prepare())
            return false;
        memset(bits_, 0, Width * Height * 4);
        const RECT background = {8, 8, Width - 8, Height - 8}, stripe = {8, 8, Width - 8, 12};
        const RECT label = {24, 19, Width - 24, 62}, binding = {24, 66, Width - 24, 106};
        const bool ok = c.action==gx_hand_context::GUIDE_CARD114 ? lesson(c) : rectangle(background, RGB(18, 24, 23)) && rectangle(stripe, RGB(106, 207, 130)) &&
                        text(label, c.label, title_, RGB(242, 245, 242), clipped) &&
                        text(binding, c.binding, binding_, RGB(207, 214, 209), clipped);
        // Synchronize GDI before reading a DIB section. No screen/user input is involved.
        if (!GdiFlush() || !ok)
            return false;
        for (unsigned n = 0; n < Width * Height * 4; n += 4)
        {
            const bool ink = bits_[n] || bits_[n + 1] || bits_[n + 2];
            const bool bg = bits_[n] == 23 && bits_[n + 1] == 24 && bits_[n + 2] == 18;
            bits_[n + 3] = ink ? (bg ? 208 : 255) : 0;
        }
        return !clipped; // Never advertise an unreadable/ellipsized required input.
    }
    const unsigned char* pixels() const
    {
        return bits_;
    }
};
}
