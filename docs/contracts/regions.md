# Games and regions

One engine source builds every game. A game is one build target in `game/Makefile`. Every target has its own identity.

`game/include/constants/game_description.h` has one block per target, and `constants/global.h` includes it for every file. Engine code that differs by game reads a field from that block. New code does not test for a game by name. Older `IS_FRLG` tests move over when their code changes.

| Field | Meaning |
| --- | --- |
| `GAME_REGION` | Home region. It must match the map set that mapjson builds for the target. |
| `GAME_START_MAP`, `GAME_START_X`, `GAME_START_Y` | Where a new game begins. -1 for both is the middle of the map. |
| `GAME_START_IN_TRUCK` | Whether the moving truck scene plays first |
| `GAME_START_HEAL` | Where the player wakes after fainting until a script sets another place. `HEAL_LOCATION_NONE` when a script in the first map sets it. |
| `GAME_USES_MACHINE_CLOCK` | Whether the game goes by the clock of the machine. A new game then starts the daily events itself, and resets the clock only if it does not work. In the other games a new game on an empty save resets the clock, and the story starts the daily events. |
| `GAME_DEX_ENDS_AT_DEOXYS` | Whether the complete Pokédex stops at Deoxys and leaves out Lugia and Ho-Oh |
| `GAME_HAS_CRIES` | Whether the cartridge holds the Pokémon cries, about 9 MB. The HeartGold / SoulSilver and Sinnoh builds go without them for now, and [#22](https://github.com/Wizard-Gang/pokeinfinity-expansion/issues/22) brings them back. |
| `GAME_HAS_TIME_ENCOUNTERS` | Whether wild Pokémon depend on the time of day. Only the HeartGold / SoulSilver build has it on. |
| `GAME_HAS_FOLLOWERS` | Whether the lead Pokémon walks behind the player. Only the HeartGold / SoulSilver build has it on. A scene where it would stand in the way starts with `startfollowerscene` and runs `endfollowerscene` before every way out. |

Other parts of a region already have one source. Do not copy them into the description.

| Part | Source |
| --- | --- |
| Maps and layouts | `region` in each `map.json`, `layout_version` in `layouts.json` and `rom_maps` in `game/tools/mapjson/mapjson.cpp`. Layouts of a later region go at the end, and a game without them leaves their rows out. |
| Map groups | `group_order` in `game/data/maps/map_groups.json` for Hoenn and Kanto, `region_groups` for every later region. Region groups are only ever added at the end. Their maps have the same number in every game, and a game without them keeps the same ROM. |
| Respawn points | `game/src/data/heal_locations.json`. `only_in` limits an entry to one game, such as `IS_DPPT`. |
| Place names | `regions` in `game/src/data/region_map/region_map_sections.json`. Each region after Kanto reuses the same numbers, and only its own games know its names. A save keeps a place in one byte, which leaves each of these regions 43 names. |
| Region map | `gRegionMapInfos` and `GetMapSecIdAt` in `game/src/region_map.c`. The rectangle of a place in `region_map_sections.json` must cover its squares in `region_map_layout_*.h`, or in `region_map_johto.h` for Johto. Sinnoh has no second table: its rectangles are the squares, and `node tools/checks/regions.mjs` refuses a place without squares of its own. A region without a map of its own shows Hoenn's. |
| Wild Pokémon | `game/src/data/wild_encounters.json`, and the guard for each table in `game/tools/wild_encounters/wild_encounters_to_header.py`. A label that ends in `_Morning`, `_Day`, `_Evening` or `_Night` is the table for that time. A map without an evening table uses the day's, and any other missing time uses the morning's. A label without a time counts as the morning's. |
| Trainers, flags, variables and items | [Shared identifiers](../../game/docs/contracts/id-registry.md), checked by `tools/checks/identifiers.mjs` |
| Site profile, slot and cartridge ID | [targets.json](targets.json) and `platform/profiles` |

## Combined builds

Games of one pair or trio can share a build. HeartGold and SoulSilver are one combined build, and so are Diamond, Pearl and Platinum. A combined build is one game here: one target, one description, one game ID, one cartridge ID and one save slot, with the content of every game in it. Cartridge ID 2 serves HeartGold and SoulSilver, and 4 serves Diamond, Pearl and Platinum. FireRed and LeafGreen already share one build.

Do not add a target or an identity for a single game of a combined build. When the originals contradict each other, the issue that brings the content decides what the build does. Black and White have no decision yet.

One game never loads the save of another. The cartridge ID in the save is what the engine compares, so no two targets may share one.

## The HeartGold / SoulSilver build

`make -C game heartgold` builds HeartGold and SoulSilver as one unreleased game. A new game starts in the player's bedroom in New Bark Town. The story goes on to the first badge. It covers New Bark Town, Cherrygrove City, Violet City, Routes 29 to 31, Sprout Tower, the Gym and the buildings. The ways to Routes 27, 32, 36 and 46 and to Dark Cave stay closed until those maps arrive. People use sprites that the engine already has, because object graphics have the same numbers in every game. Read [#7](https://github.com/Wizard-Gang/pokeinfinity-expansion/issues/7) for the next parts.

Some things differ from HeartGold and SoulSilver for now:

- The Mystery Egg and the Apricorn Box are story text and flags. A new item would change the item numbers of every game.
- Of the seven siblings of the weekdays only Tuscany is here, because the others stand on maps that are not built. On Tuesdays she waits on Route 29, once the player has the first Badge. Her Shock Ribbon needs all seven.
- The game goes by the clock of the machine, as on the DS, and a new game starts the daily events. Nothing in the game sets the time.
- The Elder gives no TM. His was Flash, which is an HM here, so TM70 holds another move.
- In the catching lesson on Route 29, the friend's Marill is at level 5 and the wild Rattata at level 4. The public guides give no levels.
- Professor Oak opens a new game with the picture that the engine already has, and the music of the scene is still Emerald's. Before him the game offers help with the controls and the adventure. That text is our own, because the originals describe the touch screen. Oak's first line follows the clock, and is the one of midday if the clock does not work.
- The title screen shows a scene that was drawn for this build, with Ho-Oh, Lugia and Suicune around a lighthouse, and its banner names both games. The title song is still Emerald's.
- The Vs. Recorder and its scene are missing.
- Mom saves money from the day that Elm has the Egg. A quarter of the winnings from Trainers goes to her while she saves, and she holds up to 999,999. She buys gifts from it, which a delivery man hands over in the Poké Marts while some wait. Five of a Berry are always of one kind. She does not call about them, and mentions them at home.
- The region map names the towns, the routes, Lake of Rage and Mt. Silver. That takes 36 of the 43 names. About 17 caves, towers and parks are still to come, so they do not all fit and the slice that brings them must settle this first. Until then their squares have no name, and Sprout Tower counts as Violet City.
- The region map has no close-up pictures of the towns, and nobody can fly in Johto yet. Players read it in the Pokégear, once the Guide Gent has given them the Map Card, and on the area page of the Pokédex. A box there shows the weekday and the time in the 24-hour format, unless the clock does not work. The weekday is our addition. The maps on the walls have no such box. The Pokégear has no other screen yet, and the PokéNav is not in this build's menu.
- The rival, Falkner and the Elder use pictures and trainer classes that the engine already has. Their teams are in `game/src/data/trainers_johto_story.party`, which only this build includes.

Its regional Pokédex has the 256 Pokémon of the Johto list in HeartGold and SoulSilver, in their order. The list is `FOREACH_SPECIES_IN_JOHTO_DEX_ORDER` in `game/include/constants/pokedex.h`. Every other Pokémon is in the National Pokédex only. The order was checked against [Pokémon Heart and Soul](https://github.com/Wizard-Gang/pokehns-expansion/blob/167aa6d537b109bb229c231ddce4616974c4da71/CREDITS.md) by its authors, which builds on Modern Emerald, RHH's pokeemerald-expansion and pret's pokeemerald. That game also lists 26 later evolutions, which this build leaves out.

## The Sinnoh build

`make -C game platinum` builds Diamond, Pearl and Platinum as one unreleased game. A new game starts in the player's bedroom in Twinleaf Town. The story goes on to the Parcel that Barry's mother hands over. It covers Twinleaf Town, Route 201, Verity Lakefront, Lake Verity, Sandgem Town and their buildings. The ways to Routes 202 and 219 stay closed until those maps arrive. Where the originals differ, this part follows Platinum. Read [#9](https://github.com/Wizard-Gang/pokeinfinity-expansion/issues/9) for the next parts.

The maps, texts and scenes come from [pret's pokeplatinum](https://github.com/pret/pokeplatinum). The Nintendo DS draws its maps as 3D models, so the tiles here are pictures of those models in the 16 colors per palette that this hardware has.

Some things differ from Platinum for now:

- Barry doesn't walk behind the player to the lake. He runs ahead and waits there, and he calls out when the player goes the other way. A partner who follows would change the saves of every game.
- The rival is always called Barry. The player names him in the introduction, which is still Emerald's.
- The Pokédex has no Sinnoh order. The Journal is story text.
- The region map is original. It shows the whole region of the plan on [#9](https://github.com/Wizard-Gang/pokeinfinity-expansion/issues/9), and a place has a name once its maps are in the build. It has no close-up pictures of the towns, and nobody can fly in Sinnoh yet.
- People use sprites that the engine already has, such as Wally for Barry, Professor Birch for Rowan and Steven for Cyrus. The music comes from Hoenn and Kanto.
- Water doesn't move, doors don't open and wild Pokémon are the same at every time of day.
- The Pokémon Center has one floor.
- Two items are missing, because the player can't reach them yet: the hidden Odd Keystone at tile 11, 29 in Twinleaf Town and TM38 at tile 25, 54 on the west bank of Lake Verity. The part that brings Surf adds them.
- The encounter rate in the grass is 20 where Platinum has 30. Platinum turns away 60% of the tries first, so its 30 means a battle on about 12% of the steps. This engine has no such rule, and its 20 means about 11%. 30 would mean about 17%.

Barry's teams are in `game/src/data/trainers_sinnoh.party`, which only this build includes.

## Adding a game

1. Claim the cartridge ID and the identifiers that the region needs.
2. Add the target to the Makefile, its maps to `rom_maps` and its block to the description.
3. Run `node tools/checks/regions.mjs` and `node --test tests/regions.test.mjs`. A missing field, a shared game ID, slot or cartridge ID, or a region that differs from its map set is refused by name.
4. Adding a game must not change Emerald or FireRed, or the pull request explains each intended difference. The [prerelease checks](../releases.md#prerelease-checks) compare both with their pins.

Only Emerald's maps hold the Battle Plaza, so only Emerald writes a catalog.

Registration on the site is a later step with its own review. See [supported games](README.md#supported-games).
