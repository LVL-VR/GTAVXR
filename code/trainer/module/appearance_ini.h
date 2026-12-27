#pragma once
#include "appearance.h"
#include <windows.h>
#include <stdio.h>
namespace menyoo_vr {
// Only the language of the menu. Calibrations and gameplay settings of the same file stay intact.
inline Appearance loadAppearance(const char*path){
 Appearance appearance=defaultAppearance();if(!path||!*path)return appearance;
 const unsigned language=GetPrivateProfileIntA("MenuAppearance","language",English,path);
 if(language<=Portuguese)appearance.language=language;
 return appearance;
}
inline bool saveAppearance(const char*path,const Appearance&appearance){
 if(!path||!*path||!validAppearance(appearance))return false;
 char language[12]={};sprintf_s(language,"%u",appearance.language);
 return WritePrivateProfileStringA("MenuAppearance","language",language,path)!=0;
}
}
