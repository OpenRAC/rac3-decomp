#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00330018 */
extern struct Hero hero_us;
extern s32 hero_max_health_us[];
extern void arena_reset(void *);
extern u8 arena_round_has_boss(s32, s32);
extern s32 rand_below_us(s32);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Initialises the moby's state fields from argument a1 and a global byte, clears its counters, sets
 * a random timer of 0x960 or more, and calls moby_set_state with state 2. */
void arena_challenge_start_us(struct Moby *a0, s32 a1) {
    struct ArenaChallengeRecord *d;
    struct Hero *p;

    d = a0->pvar;
    d->round = 0;
    d->challenge = a1;
    arena_reset(a0);
    d->unk_A8 = 4;
    d->unk_AA = arena_round_has_boss(d->challenge, d->round);
    p = &hero_us;
    p->health = hero_max_health_us[0];
    d->health = p->health;
    d->health2 = p->health;
    d->unk_C0 = 0;
    d->unk_C4 = 0;
    d->unk_C8 = 0;
    d->unk_CC = 0;
    d->unk_D4 = 0;
    d->unk_D2 = 0;
    d->unk_D0 = 0;
    d->unk_D6 = 0;
    d->unk_D8 = rand_below_us(0x4B0) + 0x960;
    if (d->unk_E0 & 1) {
        d->unk_E0 = 3;
    } else {
        d->unk_E0 = 0;
    }
    moby_set_triggered(a0, 0);
    moby_set_state(a0, 2, -1);
}
/* localdecomp:end func_L07_00330018 */
