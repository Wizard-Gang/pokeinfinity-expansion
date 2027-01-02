#ifndef GUARD_CONSTANTS_VARS_SINNOH_H
#define GUARD_CONSTANTS_VARS_SINNOH_H

// Sinnoh's variables are the reserved ones from 160 to 319. See docs/contracts/id-registry.md.
#define SINNOH_VARS_START (RESERVED_VARS_START + 160)

// 0: the program on the bedroom's TV ends, 1: it is over
#define VAR_TWINLEAF_BEDROOM_TV_STATE  (SINNOH_VARS_START + 0)
// 0: the rival comes upstairs, 1: he left
#define VAR_TWINLEAF_BEDROOM_STATE     (SINNOH_VARS_START + 1)
// 0: Mom says that the rival left, 1: she warns about tall grass at the door, 2: the player may go,
// 3: back home with the first Pokémon, 4: got the Running Shoes, 5: left with them, 6: has the parcel, 7: left with it
#define VAR_TWINLEAF_HOME_STATE        (SINNOH_VARS_START + 2)
// 0: the rival runs into the player at his door, 1: he went back in
#define VAR_TWINLEAF_TOWN_RIVAL_STATE  (SINNOH_VARS_START + 3)
// 1: a neighbor stops the player at the way to Route 201, 2: the way is open
#define VAR_TWINLEAF_TOWN_EXIT_STATE   (SINNOH_VARS_START + 4)
// 0: the rival packs in his room, 1: he left
#define VAR_TWINLEAF_RIVALS_ROOM_STATE (SINNOH_VARS_START + 5)
// 0: the rival waits, 1: the player chooses the first Pokémon, 2: the rival waits again after the battle,
// 3: the lake is next and every other way is closed, 4: the ways are open
#define VAR_ROUTE201_STATE             (SINNOH_VARS_START + 6)
// 0: the rival waits for the player, 1: they went in
#define VAR_VERITY_LAKEFRONT_STATE     (SINNOH_VARS_START + 7)
// 0: the man at the lake, 1: everyone left
#define VAR_LAKE_VERITY_STATE          (SINNOH_VARS_START + 8)
// 0: the assistant waits, 1: the professor follows the player out of the lab, 2: the tour of the town is over
#define VAR_SANDGEM_TOWN_STATE         (SINNOH_VARS_START + 9)
// 0: the professor waits, 1: the player has the Pokédex
#define VAR_SANDGEM_LAB_STATE          (SINNOH_VARS_START + 10)
// 0: the founder has not asked yet, 1: she misses the bell's clapper, 2: the bell rings and the reward is given
#define VAR_COPPERWICK_BELL_STATE      (SINNOH_VARS_START + 11)

#endif // GUARD_CONSTANTS_VARS_SINNOH_H
