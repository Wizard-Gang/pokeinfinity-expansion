Copperwick_Foundry_MapScripts::
	.byte 0

@ The player can find the clapper before or after the founder asks for it.
Copperwick_Foundry_EventScript_Maren::
	lock
	faceplayer
	goto_if_eq VAR_COPPERWICK_BELL_STATE, 2, Copperwick_Foundry_EventScript_MarenThanks
	goto_if_set FLAG_HIDE_BRIAR_LANE_CLAPPER, Copperwick_Foundry_EventScript_ReturnClapper
	msgbox Copperwick_Foundry_Text_BellHasNoClapper, MSGBOX_DEFAULT
	setvar VAR_COPPERWICK_BELL_STATE, 1
	release
	end

Copperwick_Foundry_EventScript_MarenThanks:
	msgbox Copperwick_Foundry_Text_MarenThanks, MSGBOX_DEFAULT
	release
	end

Copperwick_Foundry_EventScript_ReturnClapper:
	call_if_eq VAR_COPPERWICK_BELL_STATE, 0, Copperwick_Foundry_EventScript_MarenSeesClapper
	setvar VAR_COPPERWICK_BELL_STATE, 1
	msgbox Copperwick_Foundry_Text_TakeThisBell, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setvar VAR_COPPERWICK_BELL_STATE, 2
	msgbox Copperwick_Foundry_Text_LetsHangIt, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_M_HEAL_BELL
	waitse
	playse SE_M_HEAL_BELL
	waitse
	fadescreen FADE_FROM_BLACK
	msgbox Copperwick_Foundry_Text_BellRings, MSGBOX_DEFAULT
	release
	end

Copperwick_Foundry_EventScript_MarenSeesClapper:
	msgbox Copperwick_Foundry_Text_IsThatOurClapper, MSGBOX_DEFAULT
	return

Copperwick_Foundry_EventScript_Pip::
	lock
	faceplayer
	goto_if_eq VAR_COPPERWICK_BELL_STATE, 2, Copperwick_Foundry_EventScript_PipAfterBell
	msgbox Copperwick_Foundry_Text_PipSorry, MSGBOX_DEFAULT
	release
	end

Copperwick_Foundry_EventScript_PipAfterBell:
	msgbox Copperwick_Foundry_Text_PipHappy, MSGBOX_DEFAULT
	release
	end

Copperwick_Foundry_Text_BellHasNoClapper:
	.string "Maren: Welcome to the foundry.\n"
	.string "I cast the bell for this town.\p"
	.string "A bell needs a clapper to strike it,\n"
	.string "and ours fell off the cart on\l"
	.string "Briar Lane.\p"
	.string "Pip went back for it, but something\n"
	.string "in the tall grass hummed at him.\p"
	.string "If you find it, please bring it in.$"

Copperwick_Foundry_Text_IsThatOurClapper:
	.string "Maren: That bronze you’re carrying…\n"
	.string "That’s the clapper of our bell!$"

Copperwick_Foundry_Text_TakeThisBell:
	.string "Maren: You brought it back, and\n"
	.string "there isn’t a dent in it!\p"
	.string "I made this small one from the same\n"
	.string "bronze. I want you to have it.$"

Copperwick_Foundry_Text_LetsHangIt:
	.string "Maren: A Pokémon that holds it grows\n"
	.string "fond of you more quickly.\p"
	.string "Now, let’s hang this clapper!$"

Copperwick_Foundry_Text_BellRings:
	.string "Maren: Hear that? Copperwick has\n"
	.string "its voice back.\p"
	.string "They can hear it all the way up in\n"
	.string "the hills.$"

Copperwick_Foundry_Text_MarenThanks:
	.string "Maren: I listen for the bell at noon\n"
	.string "and think of you, {PLAYER}.$"

Copperwick_Foundry_Text_PipSorry:
	.string "Pip: I tied the knot on that cart.\n"
	.string "It wasn’t a very good knot.$"

Copperwick_Foundry_Text_PipHappy:
	.string "Pip: I get to ring it on holidays!\n"
	.string "I’ve also learned a better knot.$"
