Copperwick_MapScripts::
	.byte 0

Copperwick_EventScript_Gardener::
	lock
	faceplayer
	goto_if_eq VAR_COPPERWICK_BELL_STATE, 2, Copperwick_EventScript_GardenerAfterBell
	msgbox Copperwick_Text_GardenerQuiet, MSGBOX_DEFAULT
	release
	end

Copperwick_EventScript_GardenerAfterBell:
	msgbox Copperwick_Text_GardenerBell, MSGBOX_DEFAULT
	release
	end

Copperwick_EventScript_Boy::
	lock
	faceplayer
	goto_if_eq VAR_COPPERWICK_BELL_STATE, 2, Copperwick_EventScript_BoyAfterBell
	msgbox Copperwick_Text_BoyQuiet, MSGBOX_DEFAULT
	release
	end

Copperwick_EventScript_BoyAfterBell:
	msgbox Copperwick_Text_BoyBell, MSGBOX_DEFAULT
	release
	end

Copperwick_EventScript_Elder::
	msgbox Copperwick_Text_Elder, MSGBOX_NPC
	end

Copperwick_EventScript_TownSign::
	msgbox Copperwick_Text_TownSign, MSGBOX_SIGN
	end

Copperwick_EventScript_FoundrySign::
	msgbox Copperwick_Text_FoundrySign, MSGBOX_SIGN
	end

Copperwick_EventScript_RouteSign::
	msgbox Copperwick_Text_RouteSign, MSGBOX_SIGN
	end

Copperwick_EventScript_HouseSign::
	msgbox Copperwick_Text_HouseSign, MSGBOX_SIGN
	end

Copperwick_Text_GardenerQuiet:
	.string "I water these flowers when the bell\n"
	.string "rings at noon.\p"
	.string "It’s been so quiet that I watered\n"
	.string "them four times today.$"

Copperwick_Text_GardenerBell:
	.string "There’s the bell again!\n"
	.string "The flowers and I thank you.$"

Copperwick_Text_BoyQuiet:
	.string "Pip at the foundry lost something\n"
	.string "big, and now nobody will say what.$"

Copperwick_Text_BoyBell:
	.string "Ding, dong! Ding, dong!\n"
	.string "I can do it louder than the bell!$"

Copperwick_Text_Elder:
	.string "Copperwick was a camp of copper\n"
	.string "smiths once.\p"
	.string "They hung a bell so that nobody\n"
	.string "got lost in the briars at night.$"

Copperwick_Text_TownSign:
	.string "Copperwick\n"
	.string "The town that keeps its own time$"

Copperwick_Text_FoundrySign:
	.string "Copperwick Bell Foundry\n"
	.string "Bells cast, tuned and mended$"

Copperwick_Text_RouteSign:
	.string "South: Briar Lane\n"
	.string "Mind the thorns!$"

Copperwick_Text_HouseSign:
	.string "A note is pinned to the sign.\p"
	.string "“Nap in progress.\n"
	.string "Please ring quietly.”$"
