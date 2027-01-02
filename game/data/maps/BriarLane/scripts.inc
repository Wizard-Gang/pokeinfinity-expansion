BriarLane_MapScripts::
	.byte 0

BriarLane_EventScript_Tobin::
	trainerbattle_single TRAINER_SINNOH_YOUNGSTER_TOBIN, BriarLane_Text_TobinIntro, BriarLane_Text_TobinDefeat
	msgbox BriarLane_Text_TobinAfter, MSGBOX_AUTOCLOSE
	end

BriarLane_EventScript_Odette::
	trainerbattle_single TRAINER_SINNOH_LASS_ODETTE, BriarLane_Text_OdetteIntro, BriarLane_Text_OdetteDefeat
	msgbox BriarLane_Text_OdetteAfter, MSGBOX_AUTOCLOSE
	end

BriarLane_EventScript_Corwin::
	trainerbattle_single TRAINER_SINNOH_HIKER_CORWIN, BriarLane_Text_CorwinIntro, BriarLane_Text_CorwinDefeat
	msgbox BriarLane_Text_CorwinAfter, MSGBOX_AUTOCLOSE
	end

BriarLane_EventScript_SouthSign::
	msgbox BriarLane_Text_SouthSign, MSGBOX_SIGN
	end

BriarLane_EventScript_NorthSign::
	msgbox BriarLane_Text_NorthSign, MSGBOX_SIGN
	end

BriarLane_EventScript_Walker::
	msgbox BriarLane_Text_Walker, MSGBOX_NPC
	end

@ The clapper of Copperwick's bell. It stays here if the player runs from the Pokémon that holds it.
BriarLane_EventScript_Clapper::
	lockall
	msgbox BriarLane_Text_SomethingHums, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_BRONZOR, 7
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, BriarLane_EventScript_ClapperStays
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, BriarLane_EventScript_ClapperStays
	removeobject LOCALID_BRIAR_LANE_CLAPPER
	playfanfare MUS_OBTAIN_ITEM
	message BriarLane_Text_TookClapper
	waitfanfare
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BriarLane_EventScript_ClapperStays:
	msgbox BriarLane_Text_ClapperStays, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

BriarLane_Text_TobinIntro:
	.string "I walk this lane every day before\n"
	.string "breakfast.\p"
	.string "My Pokémon walk it twice!$"

BriarLane_Text_TobinDefeat:
	.string "All that walking,\n"
	.string "and no breakfast…$"

BriarLane_Text_TobinAfter:
	.string "The lane bends west and then north.\n"
	.string "The ledge only works one way.$"

BriarLane_Text_OdetteIntro:
	.string "Shh! You’ll scare the Budew.\n"
	.string "Oh, never mind. Battle me!$"

BriarLane_Text_OdetteDefeat:
	.string "Now I’ve scared them myself.$"

BriarLane_Text_OdetteAfter:
	.string "Budew open up when it’s quiet.\n"
	.string "They hated the old bell at first.\p"
	.string "Now they seem to miss it.$"

BriarLane_Text_CorwinIntro:
	.string "Copperwick is just ahead, and I’m\n"
	.string "the last hill you have to climb!$"

BriarLane_Text_CorwinDefeat:
	.string "Flattened!$"

BriarLane_Text_CorwinAfter:
	.string "I time my walks by the town’s bell.\n"
	.string "It hasn’t rung all week.\p"
	.string "I’ve been late for every lunch.$"

BriarLane_Text_Walker:
	.string "Hear that? A low hum, somewhere in\n"
	.string "the tall grass to the northeast.\p"
	.string "No Pokémon I know sounds like metal.$"

BriarLane_Text_SomethingHums:
	.string "A heavy piece of bronze lies here.\n"
	.string "It’s humming…\p"
	.string "A Pokémon is clinging to it!$"

BriarLane_Text_TookClapper:
	.string "{PLAYER} picked up the bronze clapper\n"
	.string "of a bell!$"

BriarLane_Text_ClapperStays:
	.string "The bronze is still humming.$"

BriarLane_Text_SouthSign:
	.string "Briar Lane\n"
	.string "South: Sandgem Town\p"
	.string "North: Copperwick$"

BriarLane_Text_NorthSign:
	.string "Copperwick ahead\n"
	.string "Listen for the bell!$"
