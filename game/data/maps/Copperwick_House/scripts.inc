Copperwick_House_MapScripts::
	.byte 0

Copperwick_House_EventScript_Man::
	lock
	faceplayer
	goto_if_eq VAR_COPPERWICK_BELL_STATE, 2, Copperwick_House_EventScript_ManAfterBell
	msgbox Copperwick_House_Text_ManRested, MSGBOX_DEFAULT
	release
	end

Copperwick_House_EventScript_ManAfterBell:
	msgbox Copperwick_House_Text_ManAwake, MSGBOX_DEFAULT
	release
	end

Copperwick_House_Text_ManRested:
	.string "A whole week without the bell, and\n"
	.string "I’ve never slept so well.\p"
	.string "Don’t tell Maren I said that.$"

Copperwick_House_Text_ManAwake:
	.string "There it goes again…\n"
	.string "Well, I was up anyway.$"
