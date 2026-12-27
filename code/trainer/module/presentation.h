#pragma once
#include "menu_transport.h"
#include "navigation.h"
#include <stdio.h>
namespace menyoo_vr {
// What a page says, in the fixed order and places iFruit XR reads: a title, up to
// fourteen rows with their value or icon, the help of the selected row and, for
// vehicles, the name of the game's own picture. Nothing here is painted as is.
enum PrimitiveKind { RectanglePrimitive,SpritePrimitive,TextPrimitive };
struct Primitive {
 PrimitiveKind kind;float x,y,width,height,rotation,scale;Colour colour;
 uint32_t font;bool centered,rightAligned,outline;std::string text,dict,texture;
 Primitive():kind(RectanglePrimitive),x(0),y(0),width(0),height(0),rotation(0),scale(0),font(0),centered(false),rightAligned(false),outline(false){}
};
struct Presentation {
 std::vector<Primitive> commands;unsigned selected,total,offset;
 float cropLeft,cropTop,cropRight,cropBottom;
 Presentation():selected(0),total(0),offset(0),cropLeft(.058f),cropTop(.075f),cropRight(.262f),cropBottom(.20f){}
};
inline Primitive&sprite(Presentation&p,float x,float y,float w,float h,const Colour&colour,const std::string&dict,const std::string&texture){
 p.commands.push_back(Primitive());Primitive&c=p.commands.back();c.kind=SpritePrimitive;c.x=x;c.y=y;c.width=w;c.height=h;c.colour=colour;c.dict=dict;c.texture=texture;return c;
}
inline Primitive&label(Presentation&p,const std::string&text,float x,float y,float scale,bool center=false,bool outline=false){
 p.commands.push_back(Primitive());Primitive&c=p.commands.back();c.kind=TextPrimitive;c.text=text;c.x=x;c.y=y;c.scale=scale;
 const Colour white={255,255,255,255};c.colour=white;c.centered=center;c.outline=outline;return c;
}
inline const char*iconName(Icon icon){
 switch(icon){
  case TickIcon:return "tick";
  case CrossIcon:return "cross";
  case BoxTickIcon:return "box_tick";
  case BoxCrossIcon:return "box_cross";
  case BoxBlankIcon:return "box_blank";
  case CarIcon:return "car";
  case BikeIcon:return "bike";
  case WeaponIcon:return "weapon";
  case TattooIcon:return "tattoo";
  case MakeupIcon:return "makeup";
  case MaskIcon:return "mask";
  case NewStarIcon:return "star";
  default:return "dot";
 }
}
// rows: how many fit. pages: a submenu row also carries the page it opens, so its icon can match.
inline Presentation present(const Transport&menu,unsigned selected,unsigned offset,unsigned rows,bool pages){
 Presentation p;if(menu.rows.empty())return p;
 if(!repairSelection(menu.rows,selected)||selected<offset||selected-offset>=rows)return p;
 p.selected=selected;p.total=static_cast<unsigned>(menu.rows.size());p.offset=offset;
 const unsigned visible=p.total<rows?p.total:rows;
 label(p,menu.title,.167f,.111f,.47f,true);
 for(unsigned i=0;i<visible;++i){const unsigned index=p.offset+i;const Row&r=menu.rows[index];
  const float y=(i+1)*.035f+.125f;
  Primitive&name=label(p,r.label+(r.submenu>=0?"  ~b~>":""),r.kind==BreakRow?.16f:.066f,y,.40f,r.kind==BreakRow);
  if(r.swatch){char tone[16];sprintf_s(tone,"icon:#%06x",r.swatch&0xffffffu);name.texture=tone;}
  else if(r.glyph){name.texture="icon:";name.texture+=r.glyph;}
  if(pages&&r.submenu>=0){char page[24];sprintf_s(page,"page:%d",r.submenu);name.texture=page;}
  if(r.iconTrue!=NoIcon||r.iconFalse!=NoIcon){
   const Icon icon=r.iconCondition?r.iconTrue:r.iconFalse;const Colour white={255,255,255,255};
   // A row that always wears the cross is an order (clear, reset), not a state.
   if(icon!=NoIcon&&!(r.iconTrue==CrossIcon&&(r.iconFalse==CrossIcon||r.iconFalse==NoIcon)))sprite(p,.247f,y+.016f,.022f,.03f,white,"ifruit",iconName(icon));
  }else if(r.kind==ToggleRow){
   const bool on=r.value=="ON"||r.value=="Enabled"||r.value=="Activado";
   const Colour enabled={102,255,102,250},disabled={255,102,102,250};
   sprite(p,.247f,y+.0166f,.022f,.03f,on?enabled:disabled,"ifruit","switch");
  }else if(!r.value.empty()){
   Primitive&value=label(p,r.value,.244f,y+.0056f,.40f);value.width=.14f;value.rightAligned=true;
   if(r.kind==NumberRow||r.kind==ChoiceRow)value.texture="adjust";
  }
 }
 const float footer=(visible+1)*.035f+.1415f;p.cropBottom=footer+.02f;
 const Row&chosen=menu.rows[selected];
 if(!chosen.help.empty()){
  Primitive&help=label(p,chosen.help,.066f,footer+.02325f,.3f,false,true);help.width=.188f;help.height=.09f;
  p.cropBottom=footer+.10925f;
 }
 if(chosen.preview){
  // The game's own shop picture of this vehicle, or its absence.
  const float h=.0889f,y=p.cropBottom+.004f+h*.5f;const Colour white={255,255,255,255};
  if(!chosen.previewDict.empty())sprite(p,.16f,y,.1f,h,white,chosen.previewDict,chosen.previewTexture);
  else label(p,chosen.previewTexture,.16f,y,.185f,true,true).texture="nopreview";
  p.cropBottom=y+h*.5f+.004f;
 }
 return p;
}
}
