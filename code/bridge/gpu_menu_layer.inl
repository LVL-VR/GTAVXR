// Inside Session AFTER native_ui_layer. Reuses session-owned panel storage. Never sends menu pixels to a wrist or copies whole HUD.
UiPanel nativeMenuPanel;
unsigned fruitFlags123=0;bool fruitReady123=false;
bool fruitPin123=false;
GxPose fruitBase123{};
// The menu plane this frame, for the hands, and what the game says about them.
GxPose menuPlane{};double menuHalf[2]={};GxMenuLook menuLook{};
GxPose hudAim[2]{};uint64_t hudAimFrame=0;unsigned hudAimMask=0;float menuPull[2]={},menuHold[2]={};
uint64_t menuLastFrame=0;XrTime menuSince=0;uint32_t menuScene=0;double menuFrom=1;
// A short settle when the menu opens or changes app. Placement never moves, so touch stays exact.
double menu_settle(){
 const XrTime now=timing.predictedDisplayTime;
 if(!menuLastFrame||frame-menuLastFrame>2){menuSince=now;menuFrom=.93;menuScene=menuLook.scene;}
 else if(menuScene!=menuLook.scene){menuSince=now;menuFrom=.982;menuScene=menuLook.scene;}
 menuLastFrame=frame;
 if((menuLook.flags&GxMenuLook::Calm)||now<=menuSince)return (menuLook.flags&GxMenuLook::Calm)?1:menuFrom;
 const double t=double(now-menuSince)/(menuFrom<.95?190e6:130e6);if(t>=1)return 1;
 const double k=1-t;return 1-(1-menuFrom)*k*k*k;
}
bool native_menu_layer(XrCompositionLayerQuad&q){
 fruitReady123=false;fruitPin123=false;
 if(panel||!overlayState.visible||overlayState.version!=3||!head_space)return false;
 UiPixels*p=nullptr;for(auto&item:uiPixels)if(item.texture&&item.captured==frame&&gx_menyoo_route::belongs(item.item)){p=&item;break;}
 if(!p)return false;const auto&item=p->item;float physicalWidth=0,physicalHeight=0;
 if(!gx_menyoo_route::physicalSize(item.width,item.height,physicalWidth,physicalHeight)||
    item.width>uiMaxWidth||item.height>uiMaxHeight)return false;
 if(!publish_ui_panel(q.subImage,nativeMenuPanel,*p,1024,512,"menu_copy"))return false;
 q.space=head_space;q.eyeVisibility=XR_EYE_VISIBILITY_BOTH;
 q.layerFlags=XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT|XR_COMPOSITION_LAYER_UNPREMULTIPLIED_ALPHA_BIT;
 // v3 has no text rows. A paired host can request a touch plane or larger type.
 const unsigned mode118=overlayState.selected;
 const float distance118=(mode118&3)==1?.48f:(mode118&3)==2?.60f:1.4f;
 const float factor118=distance118/1.4f*((mode118&4)?1.15f:1.f);
 if(item.width==1280&&item.height==896&&item.priority>=800&&item.priority<896){
    fruitReady123=true;fruitFlags123=item.priority-800;
    physicalWidth*=float(gx_menu_look::scale());
    physicalHeight=physicalWidth*896.f/1280.f;
    memcpy(&menuLook,overlayState.rows[GxMenuLook::Row],sizeof(menuLook));
    if(menuLook.magic!=GxMenuLook::Magic){menuLook=GxMenuLook();menuLook.accent=0x55edff;}
 }
 q.pose.orientation.w=1;q.pose.position={0,0,-distance118};q.size={physicalWidth*factor118,physicalHeight*factor118};
 if((mode118&32u)&&space){
    memcpy(&fruitBase123,overlayState.rows[0],sizeof(fruitBase123));
    if(gx_panel::finitePose(fruitBase123,1000.)){
        const GxPose pos=gx_panel::compose(fruitBase123,{0,0,-distance118,0,0,0,1});
        q.space=space;fruitPin123=true;
        q.pose.position={float(pos.x),float(pos.y),float(pos.z)};
        q.pose.orientation={float(pos.qx),float(pos.qy),float(pos.qz),float(pos.qw)};
    }
 }
 if(fruitReady123){
    menuPlane=gx_panel::compose(fruitPin123?fruitBase123:panelHead,{0,0,-distance118,0,0,0,1});
    menuHalf[0]=q.size.width*.5;menuHalf[1]=q.size.height*.5;
    const float settle=float(menu_settle());q.size.width*=settle;q.size.height*=settle;
 }
 return true;
}
void close_native_menu_layer(){close_ui_panel(nativeMenuPanel);}
