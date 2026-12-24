#pragma once
// Draws one hand for one eye into an owned image. Pure geometry here, no OpenXR and no game state.
#include "scope_crop_gpu.h"
#include "panel_placement.h"
#include "menu_look.h"
#include "menu_pointer.h"
#include "menu_hand_vs_bytes.h"
#include "menu_hand_ps_bytes.h"
#include <math.h>
#include <string.h>
namespace gx_menu_hand {
struct V { double x,y,z; };
inline V v(double x,double y,double z){V a={x,y,z};return a;}
inline V operator+(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);}
inline V operator-(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);}
inline V operator*(V a,double k){return v(a.x*k,a.y*k,a.z*k);}
inline double dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
inline V unit(V a){const double n=sqrt(dot(a,a));return n>1e-9?a*(1/n):v(0,0,0);}
inline V place(const GxPose& p){return v(p.x,p.y,p.z);}
inline V turn(const GxPose& p,V a){
    const V q=v(p.qx,p.qy,p.qz),t=cross(q,a)*2;return a+t*p.qw+cross(q,t);
}
inline double ramp(double x,double a,double b){double t=(x-a)/(b-a);t=t<0?0:t>1?1:t;return t*t*(3-2*t);}
struct Constants {
    float eye[4],center[4],across[4],upward[4],plane[4],ring[4],accent[4],lamp[4],size[4],start[4],from[16][4],to[16][4];
};
// Everything known about one hand this frame, in tracking space.
struct Input {
    GxPose grip,aim,panel;      // panel: middle of the menu, +Z toward the player
    double tip,halfWidth,halfHeight,trigger,squeeze;
    unsigned accent;
    bool right,touch,hover,pressed,grab,drag,contrast;
    double ray,finger;          // 0..1, how much of each pointer to draw: see Blend
};
struct Shot {
    V tip,fwd,thumb,back,middle,from;
    double show,beam,ring,gap,reach;
};
inline double linear(unsigned c){const double s=c/255.;return s<=.04045?s/12.92:pow((s+.055)/1.055,2.4);}
// Resolves placement and opacity. False when nothing of this hand would be visible.
inline bool aimShot(const Input& in,Shot& s){
    const V normal=turn(in.panel,v(0,0,1)),px=turn(in.panel,v(1,0,0)),py=turn(in.panel,v(0,1,0)),origin=place(in.panel);
    s.tip=place(gx_menu_look::fingertip(in.grip,&in.aim,in.tip));
    s.fwd=unit(turn(in.aim,v(0,0,-1)));
    V n=turn(in.grip,v(in.right?1:-1,0,0));n=unit(n-s.fwd*dot(n,s.fwd));
    if(dot(n,n)<.5||dot(s.fwd,s.fwd)<.5)return false;
    s.back=n;s.thumb=in.right?cross(n,s.fwd):cross(s.fwd,n);
    s.gap=dot(s.tip-origin,normal);
    const double x=fabs(dot(s.tip-origin,px)),y=fabs(dot(s.tip-origin,py));
    const double out=sqrt(pow(x>in.halfWidth?x-in.halfWidth:0,2)+pow(y>in.halfHeight?y-in.halfHeight:0,2));
    const bool holding=in.drag;
    // The finger rests on the glass: a hand pushed through it is drawn at the surface.
    if(s.gap<.0008&&s.gap>-.12&&out<.02&&!holding){s.tip=s.tip+normal*(.0008-s.gap);}
    const double closeness=(1-ramp(s.gap,.15,.27))*(1-ramp(out,.03,.12))*(s.gap<-.12?0:1);
    s.show=in.touch?(holding?1:closeness):0;
    s.ring=in.touch&&!holding&&out<.01&&s.gap>-.12?in.finger*(1-.45*ramp(s.gap,.05,.14)):0;
    // Pointer: along the real aiming ray, only while it meets the menu.
    s.beam=0;s.reach=.16;s.from=place(in.aim)+s.fwd*.02;
    const double down=dot(s.fwd,normal),rise=dot(s.from-origin,normal);
    if(down<-.05&&rise>.05){
        const double t=-rise/down;const V at=s.from+s.fwd*t-origin;
        if(t<3&&fabs(dot(at,px))<in.halfWidth&&fabs(dot(at,py))<in.halfHeight){
            s.beam=in.ray;if(t<s.reach)s.reach=t;
        }
    }
    s.middle=s.show>.004?s.tip+s.fwd*-.10+s.thumb*-.012:s.from+s.fwd*(s.reach*.5);
    return s.show>.004||s.beam>.004;
}
inline void set(float (&o)[4],V a,double w){o[0]=float(a.x);o[1]=float(a.y);o[2]=float(a.z);o[3]=float(w);}
inline void joint(Constants& c,int k,V a,double ra,V b,double rb){set(c.from[k],a,ra);set(c.to[k],b,rb);}
inline double mix(double a,double b,double t){return a+(b-a)*t;}
// Finger bones in hand space from how far trigger and grip are squeezed.
inline void pose(Constants& c,const Input& in,double show){
    const double rad=.017453292519943;
    const double pull=in.touch&&show>.5?0:in.trigger;                 // touching keeps the finger straight
    if(!in.drag){
        const V knuckle=v(-.0925,0,-.002),base=v(-.0083,0,0);
        const V bend=v(0,0,-.010*pull);
        joint(c,0,v(-.0495,0,.0045)+bend*-.25,.0099,knuckle,.0114);
        joint(c,1,v(-.0265,0,.0025),.0091,v(-.0495,0,.0045)+bend*-.25,.0098);
        joint(c,2,base,.0083,v(-.0265,0,.0025),.0089);
    }
    static const double side[4]={0,-.0212,-.0412,-.0592},root[4]={-.0925,-.0905,-.0965,-.1055},
                        bone[4][3]={{.043,.025,.019},{.045,.028,.020},{.041,.026,.019},{.033,.020,.017}},thick[4]={.0110,.0112,.0105,.0093};
    for(int f=in.drag?0:1;f<4;++f){
        const double k=in.drag?1:mix(.62,1,in.squeeze),a=mix(18,76,k)*rad,b=a+mix(30,96,k)*rad,d=b+mix(18,52,k)*rad;
        const V p0=v(root[f],side[f],-.002),p1=p0+v(cos(a),0,-sin(a))*bone[f][0],p2=p1+v(cos(b),0,-sin(b))*bone[f][1],p3=p2+v(cos(d),0,-sin(d))*bone[f][2];
        joint(c,f*3,p0,thick[f],p1,thick[f]*.92);joint(c,f*3+1,p1,thick[f]*.92,p2,thick[f]*.84);joint(c,f*3+2,p2,thick[f]*.84,p3,thick[f]*.76);
    }
    const double t=in.drag?1:mix(.30,.90,pull>in.squeeze*.7?pull:in.squeeze*.7);
    const V r0=v(-.168,.000,-.015),r1=v(-.134,mix(.022,.015,t),mix(-.022,-.030,t)),r2=v(mix(-.106,-.106,t),mix(.026,.012,t),mix(-.025,-.036,t)),r3=v(mix(-.084,-.087,t),mix(.022,.000,t),mix(-.024,-.037,t));
    joint(c,12,r0,.0155,r1,.0126);joint(c,13,r1,.0126,r2,.0108);joint(c,14,r2,.0108,r3,.0094);joint(c,15,r3,.0094,r3,.0094);
}
// Window around the hand for one eye: placement, size in metres and size in pixels.
struct View { GxPose quad; double wide,high; unsigned px,py; Constants data; };
enum { Width=640, Height=400 };
// The window faces the eye, sits at the depth of the hand and follows the finger, so few pixels are empty.
inline bool frameShot(const Input& in,const Shot& s,V eye,bool encode,View& out){
    const V away=eye-s.middle,look=unit(away);const double far_=sqrt(dot(away,away));
    if(far_<.05)return false;
    V side=s.fwd-look*dot(s.fwd,look);
    if(dot(side,side)<.06){const V up0=turn(in.panel,v(0,1,0));side=cross(up0,look);}
    side=unit(side);if(dot(side,side)<.5)return false;
    const V up=cross(look,side),normal=turn(in.panel,v(0,0,1));
    const double gap=dot(s.tip-place(in.panel),normal);
    Constants& c=out.data;memset(&c,0,sizeof(c));pose(c,in,s.show);
    // Bounds of everything visible, as seen from this eye.
    double lo[2]={1e9,1e9},hi[2]={-1e9,-1e9};
    struct Grow {V eye,middle,look,side,up;double* lo;double* hi;double far_;
        void operator()(V p,double r)const{
            const V d=p-eye;const double depth=-dot(d,look);if(depth<.03)return;
            const double k=far_/depth;const V q=eye+d*k-middle;const double a=dot(q,side),b=dot(q,up);r=r*k+.004;
            if(a-r<lo[0])lo[0]=a-r;if(a+r>hi[0])hi[0]=a+r;if(b-r<lo[1])lo[1]=b-r;if(b+r>hi[1])hi[1]=b+r;
        }} grow={eye,s.middle,look,side,up,lo,hi,far_};
    const V base=s.tip;
    if(s.show>.004){
        for(int k=0;k<16;++k){
            grow(base+s.fwd*c.from[k][0]+s.thumb*c.from[k][1]+s.back*c.from[k][2],c.from[k][3]);
            grow(base+s.fwd*c.to[k][0]+s.thumb*c.to[k][1]+s.back*c.to[k][2],c.to[k][3]);
        }
        grow(base+s.fwd*-.137+s.thumb*-.029+s.back*-.009,.060);
        grow(base+s.fwd*-.262+s.thumb*-.029+s.back*-.009,.026);
    }
    const double ring=.0055+(gap<0?0:gap)*.13;
    if(s.ring>.004)grow(base-normal*gap,ring*2.9);
    if(s.beam>.004){grow(s.from,.008);grow(s.from+s.fwd*s.reach,.006);}
    const double wide=hi[0]-lo[0],high=hi[1]-lo[1];
    if(!(wide>.002&&high>.002&&wide<1.5&&high<1.5))return false;
    const V center=s.middle+side*((lo[0]+hi[0])*.5)+up*((lo[1]+hi[1])*.5);
    const double px=Width,py=Height;double density=3000;if(px/wide<density)density=px/wide;if(py/high<density)density=py/high;
    out.wide=wide;out.high=high;out.px=unsigned(wide*density);out.py=unsigned(high*density);
    if(out.px<8)out.px=8;if(out.py<8)out.py=8;
    // rotation with columns side, up, look
    const double m00=side.x,m11=up.y,m22=look.z,tr=m00+m11+m22;double q[4];
    if(tr>0){const double k=sqrt(tr+1)*2;q[3]=k/4;q[0]=(up.z-look.y)/k;q[1]=(look.x-side.z)/k;q[2]=(side.y-up.x)/k;}
    else if(m00>m11&&m00>m22){const double k=sqrt(1+m00-m11-m22)*2;q[3]=(up.z-look.y)/k;q[0]=k/4;q[1]=(up.x+side.y)/k;q[2]=(look.x+side.z)/k;}
    else if(m11>m22){const double k=sqrt(1+m11-m00-m22)*2;q[3]=(look.x-side.z)/k;q[0]=(up.x+side.y)/k;q[1]=k/4;q[2]=(look.y+up.z)/k;}
    else{const double k=sqrt(1+m22-m00-m11)*2;q[3]=(side.y-up.x)/k;q[0]=(look.x+side.z)/k;q[1]=(look.y+up.z)/k;q[2]=k/4;}
    out.quad.x=center.x;out.quad.y=center.y;out.quad.z=center.z;out.quad.qx=q[0];out.quad.qy=q[1];out.quad.qz=q[2];out.quad.qw=q[3];
    if(!gx_panel::finitePose(out.quad,1000.))return false;
    struct Local {V o,a,b,c;V at(V p)const{return dir(p-o);}V dir(V d)const{return v(dot(d,a),dot(d,b),dot(d,c));}} l={s.tip,s.fwd,s.thumb,s.back};
    set(c.eye,l.at(eye),s.show);set(c.center,l.at(center),s.beam);
    set(c.across,l.dir(side*(wide*.5)),0);set(c.upward,l.dir(up*(high*.5)),0);
    set(c.plane,l.dir(normal),-gap);set(c.ring,l.dir(normal*-gap),s.ring);
    const V tone=v(linear((in.accent>>16)&255),linear((in.accent>>8)&255),linear(in.accent&255));
    set(c.accent,tone,in.pressed?1:0);
    const V lamp=unit(turn(in.panel,v(-.35,.80,.62)));set(c.lamp,l.dir(lamp),in.contrast?1:0);
    c.size[0]=float(ring);c.size[1]=float(s.reach);c.size[2]=in.hover||in.pressed?1.f:0.f;c.size[3]=float(1/density);
    set(c.start,l.at(s.from),encode?1:0);
    return true;
}
class Renderer {
    ID3D11Device* device_;ID3DDeviceContextState* state_;ID3D11VertexShader* vs_;ID3D11PixelShader* ps_;ID3D11Buffer* constants_;
    ID3D11RasterizerState* raster_;ID3D11DepthStencilState* depth_;ID3D11Texture2D* image_;ID3D11RenderTargetView* target_;
    Renderer(const Renderer&);Renderer& operator=(const Renderer&);
public:
    Renderer():device_(NULL),state_(NULL),vs_(NULL),ps_(NULL),constants_(NULL),raster_(NULL),depth_(NULL),image_(NULL),target_(NULL){}
    ~Renderer(){close();}
    void close(){
        using gx_scope_crop::release;
        release(target_);release(image_);release(depth_);release(raster_);release(constants_);release(ps_);release(vs_);release(state_);release(device_);
    }
    bool ready()const{return device_!=NULL;}
    ID3D11Texture2D* image()const{return image_;}
    bool initialize(ID3D11Device* device,DXGI_FORMAT format){
        if(device_||!device)return false;
        ID3D11Device1* one=NULL;if(FAILED(device->QueryInterface(__uuidof(ID3D11Device1),(void**)&one)))return false;
        const D3D_FEATURE_LEVEL level=device->GetFeatureLevel();
        const HRESULT made=one->CreateDeviceContextState(0,&level,1,D3D11_SDK_VERSION,__uuidof(ID3D11Device1),NULL,&state_);
        one->Release();if(FAILED(made))return false;
        device_=device;device_->AddRef();
        bool ok=SUCCEEDED(device->CreateVertexShader(GxMenuHandVs,sizeof(GxMenuHandVs),NULL,&vs_))&&
                SUCCEEDED(device->CreatePixelShader(GxMenuHandPs,sizeof(GxMenuHandPs),NULL,&ps_));
        D3D11_BUFFER_DESC b={};b.ByteWidth=sizeof(Constants);b.Usage=D3D11_USAGE_DEFAULT;b.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
        ok=ok&&SUCCEEDED(device->CreateBuffer(&b,NULL,&constants_));
        D3D11_RASTERIZER_DESC r={};r.FillMode=D3D11_FILL_SOLID;r.CullMode=D3D11_CULL_NONE;r.DepthClipEnable=TRUE;
        ok=ok&&SUCCEEDED(device->CreateRasterizerState(&r,&raster_));
        D3D11_DEPTH_STENCIL_DESC d={};d.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ZERO;
        ok=ok&&SUCCEEDED(device->CreateDepthStencilState(&d,&depth_));
        D3D11_TEXTURE2D_DESC t={};t.Width=Width;t.Height=Height;t.MipLevels=t.ArraySize=1;t.Format=format;t.SampleDesc.Count=1;t.BindFlags=D3D11_BIND_RENDER_TARGET;
        ok=ok&&SUCCEEDED(device->CreateTexture2D(&t,NULL,&image_))&&SUCCEEDED(device->CreateRenderTargetView(image_,NULL,&target_));
        if(!ok)close();
        return ok;
    }
    bool draw(ID3D11DeviceContext* context,const Constants& data,unsigned w,unsigned h){
        if(!device_||!context||!w||!h||w>Width||h>Height)return false;
        ID3D11DeviceContext1* one=NULL;if(FAILED(context->QueryInterface(__uuidof(ID3D11DeviceContext1),(void**)&one)))return false;
        bool ok=false;
        {
            gx_scope_crop::StateScope saved(one,state_);
            if(saved.valid()){
                one->ClearState();one->UpdateSubresource(constants_,0,NULL,&data,0,0);
                D3D11_VIEWPORT port={};port.Width=float(w);port.Height=float(h);port.MaxDepth=1;
                one->RSSetViewports(1,&port);one->RSSetState(raster_);
                one->OMSetRenderTargets(1,&target_,NULL);one->OMSetDepthStencilState(depth_,0);
                const float zero[4]={0,0,0,0};one->ClearRenderTargetView(target_,zero);
                one->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
                one->VSSetShader(vs_,NULL,0);one->PSSetShader(ps_,NULL,0);one->PSSetConstantBuffers(0,1,&constants_);
                one->Draw(3,0);one->ClearState();ok=true;
            }
        }
        one->Release();return ok;
    }
};
}
