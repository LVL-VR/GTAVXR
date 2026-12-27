// Inside native_xr::Session. Called under the existing native context mutex.
GxOverlay overlayState{};
bool missingMenu115=false;
void set_overlay(const GxOverlay&s){
    demand(gx_ui::valid(s),"OVERLAY_ABI");
    if(!s.visible||s.version!=3)missingMenu115=false;
    overlayState=s;
}
