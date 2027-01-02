Copperwick_Mart_MapScripts::
	.byte 0

Copperwick_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Copperwick_Mart_Stock
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Copperwick_Mart_Stock:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_REPEL
	pokemartlistend

Copperwick_Mart_EventScript_Woman::
	msgbox Copperwick_Mart_Text_Woman, MSGBOX_NPC
	end

Copperwick_Mart_Text_Woman:
	.string "They sell Repels here.\p"
	.string "Handy, if you’d rather look at the\n"
	.string "briars than fight what’s in them.$"
