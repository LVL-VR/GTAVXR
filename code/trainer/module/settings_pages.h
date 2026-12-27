#pragma once
#include "menu_transport.h"
namespace menyoo_vr {
enum SharedSettingsRoute { SettingsLanguage=1,SettingsResetToggles,SettingsResetAll };
struct SettingsPageResult {int route;bool changed;SettingsPageResult():route(0),changed(false){}};
inline SettingsPageResult sharedAppearancePage(Transport&menu,Appearance&appearance){
 SettingsPageResult result;menu.language(appearance.language);menu.setTitle("Settings");
 const bool selected=menu.add("Language",ChoiceRow,appearance.language==Spanish?"Spanish":appearance.language==Portuguese?"Portuguese":"English",-1,0,Language);
 if(selected&&(menu.event()==Accept||menu.event()==Left||menu.event()==Right)){
  // English -> Spanish -> Portuguese -> English.
  appearance.language=appearance.language==English?Spanish:appearance.language==Spanish?Portuguese:English;result.changed=true;
 }
 if(menu.add("Reset Toggles",ActionRow,"",-1,0,ResetToggles)&&menu.event()==Accept)result.route=SettingsResetToggles;
 menu.description("Disables ongoing toggle effects. Does not undo cash, stats, spawns or progress.");
 if(menu.add("Reset All Cheats",ActionRow,"",-1,0,ResetAllCheats)&&menu.event()==Accept)result.route=SettingsResetAll;
 menu.description("Also restores reversible values changed by Cheat Menu. Other owners' changes are preserved.");
 return result;
}
}
