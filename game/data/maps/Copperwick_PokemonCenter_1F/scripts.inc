Copperwick_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Copperwick_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Copperwick_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_COPPERWICK
	end

Copperwick_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_COPPERWICK_POKEMON_CENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Copperwick_PokemonCenter_1F_EventScript_Hiker::
	msgbox Copperwick_PokemonCenter_1F_Text_Hiker, MSGBOX_NPC
	end

Copperwick_PokemonCenter_1F_EventScript_Lass::
	msgbox Copperwick_PokemonCenter_1F_Text_Lass, MSGBOX_NPC
	end

Copperwick_PokemonCenter_1F_Text_Hiker:
	.string "Steel Pokémon like Bronzor shrug off\n"
	.string "most attacks.\p"
	.string "Fire moves get through. Ground moves\n"
	.string "miss it, because it floats.$"

Copperwick_PokemonCenter_1F_Text_Lass:
	.string "Briar Lane is easy on the way down.\n"
	.string "You can hop off the ledge.$"
