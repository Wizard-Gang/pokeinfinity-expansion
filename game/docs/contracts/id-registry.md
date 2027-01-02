# Contract: ID registry

Claim an item, TM, flag, variable, trainer or slot ID here before using it in code. An ID is never reused. Changing a claim needs a decision in an issue first.

This records claims made before the registry existed, and the collisions that #223 settled. "Confirmed" means that the constants headers agree with the claim. It does not mean that a script or a save was tested. Base is the tree that every region shares.

The Sinnoh, Unova and Johto claims below are not in the base yet, except where a row says so.

## Cartridges

`CARTRIDGE_ID` in `include/constants/save.h`. Every save holds the ID of the cartridge that wrote it, and a cartridge refuses the save of another. 0 is never valid.

| ID | Cartridge | Status |
| --- | --- | --- |
| 1 | FireRed / LeafGreen | Claimed |
| 2 | HeartGold / SoulSilver | Claimed |
| 3 | Emerald / Ruby / Sapphire | Claimed |
| 4 | Platinum / Diamond / Pearl, one combined build | Claimed |
| 5 | Black / White | Held |
| 6 | Plaza | Held for M4 |

## TMs

TM numbers follow the order in `include/constants/tms_hms.h`. Every game target has TM01 to TM95 with the same moves; only a Black / White build would differ, as listed below. The item after TM95 has no TM number.

| TMs | Item IDs | Owner | Checked |
| --- | --- | --- | --- |
| TM51-92 | 632-673 | Shared by Johto and Sinnoh, same moves in the same order | Confirmed |
| TM93 Rock Climb, TM94 Defog | 674-675 | Sinnoh | Confirmed; Johto's list has the same two moves at the same numbers |
| TM95 Whirlpool | 676 | Johto | Confirmed |
| TM96-100 | 677-681 | Free | Confirmed: no list gives them a move |
| TM01-95 in a Black / White build | 582-676 | Unova, its own Gen 5 list in `tms_hms_unova.h` | Confirmed; the same item IDs hold different moves there, by design |

## Items

| IDs | Owner | Checked |
| --- | --- | --- |
| 0-873 | Shared engine items | Confirmed; the base ends at 873 |
| 874 SecretPotion | Johto; also serves Sinnoh | Confirmed in both |
| 875 Vs. Recorder | Johto; also serves Sinnoh | Confirmed in both; Unova has it at 875 too |
| 876-887 | Johto | Confirmed |
| 888 Seal Case, 889 Fashion Case | Johto | Confirmed; Sinnoh has the same two at the same numbers |
| 890-939 | Sinnoh | Confirmed; 890-913 used. Unova also uses 896, Pal Pad |
| 940-989 | Unova | Confirmed; 940-949 used |

## Trainers

A trainer's ID also picks its "defeated" flag, so an ID range is a flag range too. `MAX_TRAINERS_COUNT` is 4096. These numbers are for builds on Emerald's trainer table; the FireRed build numbers its own.

| IDs | Owner | Checked |
| --- | --- | --- |
| 0-863 | Hoenn | Confirmed in the base |
| 864-1487 | Kanto | Confirmed in the base |
| 1488-2239 | Johto | Confirmed; 1488-1783 used. The base already has 209 of the 296. 1697-1701 are the first story trainers |
| 2240-2815 | Sinnoh | Confirmed; 2240-2755 used. The base already has 2240-2245 |
| 2816-3167 | Sinnoh; no trainers, the flags hold items on the ground | Confirmed; the flags of 2816-3113 used |
| 3168-4095 | Unova | Confirmed; within 3169-3783 used |

## Reserved variables

Numbers count from `RESERVED_VARS_START` (16720). 640 are reserved (0-639) since save schema 3; the base commit named above had 400.

| Offsets | Owner | Checked |
| --- | --- | --- |
| 0-159 | Johto | Confirmed; 0-150 and 153-156 named. 143-144 hold the Apricorn trees that were picked today, and 145-150 Mom's savings and gifts. The name at 156 is the start of four variables, 156-159 |
| 160-319 | Sinnoh | Confirmed; 160-315 used. The base already has 160-171, the first story states and the errand in Copperwick |
| 320-479 | Unova | Confirmed; all used |
| 480-639 | Free | Confirmed; 480-511 were held for Sinnoh in notes only and no code uses them, so #223 released them |

## Reserved flags

Numbers count from `RESERVED_FLAGS_START` (7168). There are four blocks of 768, 0-3071. Kanto and Johto have their own blocks before it: flags 5632-6399 and 6400-7167.

| Offsets | Owner | Checked |
| --- | --- | --- |
| 0-767, block 1 | Sinnoh | Confirmed. The base already has 0-25, the first story, Briar Lane and Copperwick |
| 768-1535, block 2 | Unova | Confirmed |
| 1536-1791, first 256 of block 3 | Unova | Confirmed; used to 1714 |
| 1792-1919, 256-383 of block 3 | Sinnoh | Confirmed; 1792-1888 used. 1877-1888 hold the twelve ground items of settled collision 1 |
| 1920-3071 | Free | Confirmed |

## Daily flags

`DAILY_FLAGS_START` is 5568. The game clears all 64, 0-63, once a day, so a daily flag has to stay inside them. FireRed numbers its own.

| Offsets | Owner | Checked |
| --- | --- | --- |
| 0-2 | Hoenn and shared | Confirmed; 1-2 used |
| 3-6 | Johto | Claimed by #223; the base marks them as unused |
| 7-20 | Hoenn and shared | Confirmed; 10-18 and 20 used |
| 21-29 | Johto | Claimed by #223; the base marks them as unused |
| 30-63 | Sinnoh | Confirmed; all used |

## Object graphics

Numbers of people and objects on the map (`OBJ_EVENT_GFX_*`). A save holds them, and the save layout check can't see it when they move.

| Numbers | Owner | Checked |
| --- | --- | --- |
| 0-387 | Hoenn, Kanto and shared | Confirmed |
| 388 | Not used; `NUM_OBJ_EVENT_GFX` | Confirmed; a static assert holds it |
| 389-404 | The 16 variable graphics, `OBJ_EVENT_GFX_VAR_0` to `VAR_F` | Confirmed; the same static assert holds the start |

Save schema 4 moved the variable graphics here from 481-496. New people go before `NUM_OBJ_EVENT_GFX` and move them again, with a new schema number.

## Collisions

`node tools/checks/identifiers.mjs` compares the claims for trainers, reserved variables, reserved flags and daily flags. Each number there has exactly one owner, and "Free" counts as one.

Different things on one number, settled by #223. Use the new numbers when the content arrives:

1. **Reserved flags 768-779, Sinnoh and Unova.** Unova keeps them for its first twelve flags, which start with its eight badges. The twelve Sinnoh items on the ground (`FLAG_ITEM_SINNOH_VICTORY_ROAD_2_TM_DARK_PULSE` to `FLAG_ITEM_SNOWPOINT_TEMPLE_5_FULL_HEAL`) move to 1877-1888 in the same order.
2. **Daily flags 51-63, Sinnoh and Johto.** Sinnoh keeps them, because it uses all of 30-63. Of the 13 Johto flags (`FLAG_JOHTO_2729` to `FLAG_JOHTO_2749`), the first four move to 3-6 and the other nine to 21-29, in the same order.

The same thing defined twice, so a merge has to keep one definition:

3. **Items 874, 875, 888 and 889**, Sinnoh and Johto: same names, same numbers.
4. **Item 875**, also in Unova, and **item 896**, Sinnoh and Unova: same names, same numbers.
5. **TM93 and TM94**, Sinnoh and Johto: same moves, same numbers.

For 3 to 5 only names and numbers were compared, not prices, icons or descriptions.

No overlap was found between the regions' trainers or reserved variables.

## Active profiles

Run `node tools/checks/identifiers.mjs` from the repository root. The following ranges describe the two shipped profiles and the unreleased heartgold and platinum builds, which still use Emerald's numbers. All bounds are inclusive. Schema 6 reserves the same storage in every cartridge, but only the declarations of the active profile give a saved number its meaning. The regional claims above remain reservations even where no current target uses them.

| Target | Flag count | Variable count | Trainer capacity | Daily start | Reserved flag start | Reserved variable start | Cartridge |
| --- | --- | --- | --- | --- | --- | --- | --- |
| emerald | 10240 | 976 | 4096 | 5568 | 7168 | 16720 | 3 |
| firered | 2304 | 256 | 768 | 912 | none | none | 1 |
| heartgold | 10240 | 976 | 4096 | 5568 | 7168 | 16720 | 2 |
| platinum | 10240 | 976 | 4096 | 5568 | 7168 | 16720 | 4 |

Each trainer owns the defeat flag at 1280 plus its trainer ID. FireRed uses its own Kanto numbering starting at 0. Emerald, heartgold and platinum use the trainer ranges above. Trainer 0 means no trainer. Zero-valued compatibility flags and variables in the base and FireRed headers are placeholders. Kanto, Johto and Sinnoh extension headers may not introduce zero assignments.

| Target | Kind | Header | Active ranges |
| --- | --- | --- | --- |
| emerald | flag | flags | 1-1279,5376-5631,16384-16511 |
| emerald | flag | flags_kanto | 5632-6399 |
| emerald | flag | flags_johto | 6400-7167 |
| emerald | flag | flags_sinnoh | 7168-7935 |
| emerald | var | vars | 16384-16639,32768-32789 |
| emerald | var | vars_kanto | 16640-16719 |
| emerald | var | vars_johto | 16720-16879 |
| emerald | var | vars_sinnoh | 16880-17039 |
| emerald | trainer | opponents | 1-863 |
| emerald | trainer | opponents_frlg | 864-1487 |
| emerald | trainer | opponents_johto | 1488-2239 |
| emerald | trainer | opponents_sinnoh | 2240-2815 |
| firered | flag | flags | 1-31 |
| firered | flag | flags_frlg | 32-1279,2048-2303,16384-16511 |
| firered | var | vars | 16384-16415,32768-32789 |
| firered | var | vars_frlg | 16416-16639 |
| firered | trainer | opponents_frlg | 1-767 |
| heartgold | flag | flags | 1-1279,5376-5631,16384-16511 |
| heartgold | flag | flags_kanto | 5632-6399 |
| heartgold | flag | flags_johto | 6400-7167 |
| heartgold | flag | flags_sinnoh | 7168-7935 |
| heartgold | var | vars | 16384-16639,32768-32789 |
| heartgold | var | vars_kanto | 16640-16719 |
| heartgold | var | vars_johto | 16720-16879 |
| heartgold | var | vars_sinnoh | 16880-17039 |
| heartgold | trainer | opponents | 1-863 |
| heartgold | trainer | opponents_frlg | 864-1487 |
| heartgold | trainer | opponents_johto | 1488-2239 |
| heartgold | trainer | opponents_sinnoh | 2240-2815 |
| platinum | flag | flags | 1-1279,5376-5631,16384-16511 |
| platinum | flag | flags_kanto | 5632-6399 |
| platinum | flag | flags_johto | 6400-7167 |
| platinum | flag | flags_sinnoh | 7168-7935 |
| platinum | var | vars | 16384-16639,32768-32789 |
| platinum | var | vars_kanto | 16640-16719 |
| platinum | var | vars_johto | 16720-16879 |
| platinum | var | vars_sinnoh | 16880-17039 |
| platinum | trainer | opponents | 1-863 |
| platinum | trainer | opponents_frlg | 864-1487 |
| platinum | trainer | opponents_johto | 1488-2239 |
| platinum | trainer | opponents_sinnoh | 2240-2815 |

Temporary names and direct symbolic aliases refer to the original owner. Hidden item and trainer range markers do not claim entries. Special flags and variables live outside the saved ranges. In flags_frlg.h the unused labels at 0x4002 and 0x4004 share their numbers with FLAG_ENABLE_MULTI_CORRIDOR_DOOR and FLAG_STORING_ITEMS_IN_PYRAMID_BAG respectively. Only these two unused labels are exempt at those addresses.

The Item enum includes numeric TM and HM slots. A generated move name aliases its slot. ITEMS_COUNT and ITEM_FIELD_ARROW name the limit and the interface marker at 874. Neither gives the base a stored item at 874. The audit checks the numbered graphics enum and variable graphics directly, without a generated map header. It does not inspect generated map events or authorize any new identifiers.
