#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L04_00345568 */
extern struct Hero hero_us;
extern u8 hero_position_us[];
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void fade_to_black_us(s32);
extern void hero_death_done_us(void);
extern void hero_change_state_marcadia_us(s32, s32);

/* Moby update: state 0 just initializes; state 1 checks each entry of its table with
 * point_in_cuboid and, when hit, either kills the hero via `hero_death_done_us` or triggers
 * `hero_change_state_marcadia_us`, depending on the table's count and hero state. */
void hazard_cuboids_update_us(struct Moby *a0)
{
    HazardCuboidTable *t = a0->pvar;
    s32 *e;
    struct Hero *q;
    struct HazardCuboidsHeroBlock *m;
    s32 i;
    s32 j;
    s32 v;

    switch (a0->state) {
    case 0:
        a0->state = 1;
        a0->update_dist = 0xFF;
        break;
    case 1:
        q = &hero_us;
        e = t->entries + 32;
        for (i = 0; i < 32; i++) {
            v = t->entries[i];
            if (v < 0)
                continue;
            if (point_in_cuboid_us(hero_position_us, v, 0) == 0)
                continue;
            if (t->count != 0) {
                q->sink_override = 0.25f;
                continue;
            }
            m = hero_position_us - 0x80;
            if (m->body_kind != 0) {
                fade_to_black_us(10);
                hero_death_done_us();
            } else if (m->state != 0x79) {
                hero_change_state_marcadia_us(0x79, 1);
            }
        }
        for (j = 0; j < 32; j++) {
            v = e[j];
            if (v < 0)
                continue;
            if (point_in_cuboid_us(hero_position_us, v, 0) == 0)
                continue;
            fade_to_black_us(10);
            hero_death_done_us();
        }
        break;
    }
}
/* localdecomp:end func_L04_00345568 */
