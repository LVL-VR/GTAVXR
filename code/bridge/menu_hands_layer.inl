// Inside Session, after gpu_menu_layer.inl. The hands of the iFruit XR menu: one small window per hand and eye.
gx_menu_hand::Renderer menuHandGpu;bool menuHandTried=false;
gx_menu_hand::Blend menuPointer;XrTime menuPointerAt=0;
Eye menuHandEye[2][2];
bool menu_hand_input(unsigned h,gx_menu_hand::Input& in){
    if(!fruitReady123||h>1||!panelHeadValid||hudHandFrame!=frame||!(hudHandMask&(1u<<h))||
       hudAimFrame!=frame||!(hudAimMask&(1u<<h))||state!=XR_SESSION_STATE_FOCUSED)return false;
    if(!gx_panel::finitePose(hudGrip[h],1000.)||!gx_panel::finitePose(hudAim[h],1000.))return false;
    in=gx_menu_hand::Input();
    in.grip=hudGrip[h];in.aim=hudAim[h];in.panel=menuPlane;
    const unsigned reach=(fruitFlags123>>2)&3;in.tip=reach==1?.06:reach==2?.08:.07;
    in.halfWidth=menuHalf[0];in.halfHeight=menuHalf[1];
    in.trigger=menuPull[h];in.squeeze=menuHold[h];in.right=h==1;
    in.touch=(fruitFlags123&(1u<<h))!=0;
    in.accent=menuLook.accent;in.contrast=(menuLook.flags&GxMenuLook::Contrast)!=0;
    in.hover=(menuLook.flags&(GxMenuLook::Hover<<h))!=0;in.grab=(menuLook.flags&(GxMenuLook::Grab<<h))!=0;
    in.drag=(menuLook.flags&(GxMenuLook::Drag<<h))!=0;in.pressed=(menuLook.flags&(GxMenuLook::Press<<h))!=0;
    in.ray=menuPointer.ray[h];in.finger=menuPointer.finger[h];
    return true;
}
// Two layers per hand when they fit. With little room, one flat layer per hand; never an incomplete pair.
unsigned menu_hands(XrCompositionLayerQuad* out,unsigned room){
    if(!out||!room||!fruitReady123)return 0;
    if(!menuHandTried){menuHandTried=true;
        if(!menuHandGpu.initialize(device.Get(),static_cast<DXGI_FORMAT>(selected_format)))log("MENU_HAND_UNAVAILABLE");}
    if(!menuHandGpu.ready())return 0;
    const XrTime now=timing.predictedDisplayTime;
    if(now<menuPointerAt||now-menuPointerAt>250000000)menuPointer.clear();
    menuPointer.step(menuPointerAt&&now>menuPointerAt?double(now-menuPointerAt)*1e-9:0,(menuLook.flags/GxMenuLook::Ray)&3u,(menuLook.flags/GxMenuLook::Finger)&3u);
    menuPointerAt=now;
    gx_menu_hand::Input in[2];gx_menu_hand::Shot shot[2];bool use[2]={};unsigned hands=0;
    for(unsigned h=0;h<2;++h)if(menu_hand_input(h,in[h])&&gx_menu_hand::aimShot(in[h],shot[h])){use[h]=true;++hands;}
    if(!hands)return 0;
    if(hands>room){const unsigned drop=shot[0].gap<shot[1].gap?1u:0u;use[drop]=false;hands=1;}
    const bool pair=hands*2<=room;
    const bool encode=selected_format!=DXGI_FORMAT_B8G8R8A8_UNORM_SRGB&&selected_format!=DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    unsigned count=0;
    for(unsigned h=0;h<2;++h){
        if(!use[h])continue;
        gx_menu_hand::View view[2];
        const auto&a=rendered[0].pose.position;const auto&b=rendered[1].pose.position;
        const gx_menu_hand::V eye[2]={gx_menu_hand::v(a.x,a.y,a.z),gx_menu_hand::v(b.x,b.y,b.z)};
        const unsigned eyesUsed=pair?2u:1u;bool good=true;
        for(unsigned e=0;good&&e<eyesUsed;++e)good=gx_menu_hand::frameShot(in[h],shot[h],pair?eye[e]:(eye[0]+eye[1])*.5,encode,view[e]);
        if(!good)continue;
        const unsigned first=count;
        for(unsigned e=0;good&&e<eyesUsed;++e){
            const auto&w=view[e];Eye& image=menuHandEye[h][e];
            good=perf147.gpu(context.Get(),"menu_hand",int(e),int(h),[&](){return menuHandGpu.draw(context.Get(),w.data,w.px,w.py);});
            if(!good){health("menu_hand_draw");break;}
            if(!image.swap)create_ui_eye(image,gx_menu_hand::Width,gx_menu_hand::Height);
            ID3D11Texture2D* target=acquire_ui_eye(image,gx_menu_hand::Width,gx_menu_hand::Height);
            context->CopyResource(target,menuHandGpu.image());release_ui_eye(image);
            XrCompositionLayerQuad&q=out[count++];q={XR_TYPE_COMPOSITION_LAYER_QUAD};q.space=space;
            q.eyeVisibility=!pair?XR_EYE_VISIBILITY_BOTH:e?XR_EYE_VISIBILITY_RIGHT:XR_EYE_VISIBILITY_LEFT;
            q.layerFlags=XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT|XR_COMPOSITION_LAYER_UNPREMULTIPLIED_ALPHA_BIT;
            q.subImage.swapchain=image.swap;q.subImage.imageRect.extent={int32_t(w.px),int32_t(w.py)};
            q.pose.orientation={float(w.quad.qx),float(w.quad.qy),float(w.quad.qz),float(w.quad.qw)};
            q.pose.position={float(w.quad.x),float(w.quad.y),float(w.quad.z)};q.size={float(w.wide),float(w.high)};
        }
        if(!good)count=first;
    }
    return count;
}
bool menu_hands_acquired()const{for(const auto&h:menuHandEye)for(const auto&e:h)if(e.acquired)return true;return false;}
void close_menu_hands(){for(auto&h:menuHandEye)for(auto&e:h)close_ui_eye(e);menuHandGpu.close();menuHandTried=false;}
