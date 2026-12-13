"GameMenu"
{
	"1"  { "label" "#GameUI_GameMenu_ResumeGame"   "command" "ResumeGame"                        "OnlyInGame" "1" }
	"2"  { "label" "PLAY GAME (SELECT MAP)"         "command" "OpenBonusMapsDialog"               "notmulti" "1" }
	"3"  { "label" "QUICK PLAY: MAINCITY2"          "command" "engine map gm_bigcity_improved" }
	"4"  { "label" "QUICK PLAY: MAINCITY2 RP"       "command" "engine map gm_bigcity_improved_rp" }
	"5"  { "label" "QUICK PLAY: FLATGRASS"          "command" "engine map gm_flatgrass" }
	"6"  { "label" "RESTART MAP"                    "command" "engine restart"                    "OnlyInGame" "1" }
	"7"  { "label" "UNFREEZE NPCs  (F9)"            "command" "engine tbmg_unfreeze"              "OnlyInGame" "1" }
	"8"  { "label" "SPAWN REBEL SQUAD  (F11)"       "command" "engine spawn_rebel_squad"          "OnlyInGame" "1" }
	"9"  { "label" "SPAWN COMBINE SQUAD  (F12)"     "command" "engine spawn_combine_squad"        "OnlyInGame" "1" }
	"10" { "label" "SPAWN ZOMBIE HORDE"             "command" "engine spawn_zombie_horde"         "OnlyInGame" "1" }
	"11" { "label" "SPAWN SCOUT BUGGY  (F6)"        "command" "engine ch_createjeep"              "OnlyInGame" "1" }
	"12" { "label" "SPAWN AIRBOAT  (F7)"            "command" "engine ch_createairboat"           "OnlyInGame" "1" }
	"13" { "label" "FULL ARSENAL & HEV SUIT  (F1)"  "command" "engine arsenal"                    "OnlyInGame" "1" }
	"14" { "label" "HEAL UP"                        "command" "engine tbmg_heal"                  "OnlyInGame" "1" }
	"15" { "label" "GOD MODE ON / OFF  (F8)"        "command" "engine god"                        "OnlyInGame" "1" }
	"16" { "label" "SLOW MOTION ON / OFF  (F10)"    "command" "engine slowmo"                     "OnlyInGame" "1" }
	"17" { "label" "REMOVE ALL NPCs"                "command" "engine tbmg_clear_npcs"            "OnlyInGame" "1" }
	"18" { "label" "SETTING: NATURAL SPAWNING ON/OFF" "command" "engine tbmg_toggle_spawning" }
	"19" { "label" "SETTING: NPC AMOUNT (LOW > MED > HIGH)" "command" "engine tbmg_cycle_npcs" }
	"20" { "label" "SETTING: DIFFICULTY (EASY > NORMAL > HARD)" "command" "engine tbmg_cycle_difficulty" }
	"21" { "label" "SETTING: GRAPHICS (FAST / QUALITY)" "command" "engine tbmg_cycle_graphics" }
	"22" { "label" "DEVELOPER CONSOLE (~)"          "command" "engine showconsole" }
	"23" { "label" "LEAVE MAP (MAIN MENU)"          "command" "DisconnectNoConfirm"               "OnlyInGame" "1" }
	"24" { "label" "#GameUI_GameMenu_Options"       "command" "OpenOptionsDialog" }
	"25" { "label" "#GameUI_GameMenu_Quit"          "command" "QuitNoConfirm" }
}
