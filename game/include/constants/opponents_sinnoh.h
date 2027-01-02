#ifndef GUARD_CONSTANTS_OPPONENTS_SINNOH_H
#define GUARD_CONSTANTS_OPPONENTS_SINNOH_H

// Sinnoh's trainers. Only its build has these teams. See src/data/trainers_sinnoh.party.
// Kanto's and Johto's ranges end before this. See docs/contracts/id-registry.md.
#define SINNOH_TRAINERS_START 2240

// Each rival battle has one entry for each Pokémon that he can have.
#define TRAINER_SINNOH_RIVAL_TURTWIG  (SINNOH_TRAINERS_START + 0)
#define TRAINER_SINNOH_RIVAL_CHIMCHAR (SINNOH_TRAINERS_START + 1)
#define TRAINER_SINNOH_RIVAL_PIPLUP   (SINNOH_TRAINERS_START + 2)

#define TRAINER_SINNOH_YOUNGSTER_TOBIN (SINNOH_TRAINERS_START + 3)
#define TRAINER_SINNOH_LASS_ODETTE     (SINNOH_TRAINERS_START + 4)
#define TRAINER_SINNOH_HIKER_CORWIN    (SINNOH_TRAINERS_START + 5)

#define TRAINERS_COUNT_SINNOH 6

#endif // GUARD_CONSTANTS_OPPONENTS_SINNOH_H
