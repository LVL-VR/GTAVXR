#pragma once
#include "../ui/appearance.h"
namespace menyoo_vr
{
enum RootRow
{
    RootReturn,
    RootGuide114,
    RootHud118,
    RootShort116,
    RootSettings,
    RootRecenter,
    RootTrainer,
    RootQuick,
    RootMods,
    RootStoryCharacter,
    RootCharacterMenu,
    RootGameMenu,
    RootRows
};
inline const char* rootLabel(unsigned row, unsigned language)
{
    static const char* const english[RootRows] = {
        "Return to Game",
        "Learn to play  >",
        "HUD & vehicle map  >",
        "My shortcuts  >",
        "Settings  >",
        "Recenter",
        "Cheat Menu  >",
        "Quick actions  >",
        "Mods  >",
        "Story Character  >",
        "Character Menu",
        "Game Menu"};
    static const char* const spanish[RootRows] = {
        "Volver al juego",
        "Aprender a jugar  >",
        "HUD y mapa del veh\303\255culo  >",
        "Mis accesos  >",
        "Ajustes  >",
        "Recentrar",
        "Cheat Menu  >",
        "Acciones r\xc3\xa1pidas  >",
        "Mods  >",
        "Personaje Story  >",
        "Men\xc3\xba de personaje",
        "Men\xc3\xba del juego"};
    static const char* const portuguese[RootRows] = {
        "Voltar ao jogo",
        "Aprender a jogar  >",
        "HUD e mapa do ve\303\255culo  >",
        "Meus atalhos  >",
        "Ajustes  >",
        "Recentralizar",
        "Cheat Menu  >",
        "A\303\247\303\265es r\303\241pidas  >",
        "Mods  >",
        "Personagem da hist\303\263ria  >",
        "Menu do personagem",
        "Menu do jogo"};
    return row < RootRows ? (language == Spanish ? spanish[row] : (language == Portuguese ? portuguese[row] : english[row])) : "";
}
}
