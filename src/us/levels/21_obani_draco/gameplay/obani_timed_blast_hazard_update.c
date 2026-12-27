#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L21_0039C358 */

extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_us(void *);
extern f32 vec_distance_us(void *, void *);
extern void obani_timed_blast_shot_spawn(void *, s32);
extern void particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern u8 hero_position_us[];
__asm__(".extern D_L21_001D66B0_0039C358, 16");
extern u8 D_L21_001D66B0_0039C358;
extern u16 *level_moby_groups_l21_us[];
extern u8 *level_moby_array_base_l21_us;
__asm__(".extern D_L21_001DEE1C, 16");
extern s32 moby_group_last_index_l21_us;

/* Timed hazard cycle: waits, then, if the hero is at least a set distance away, sets off effects
   on this moby or on every group member of the same class. State 1 then hands the timer over to a
   partner moby. */
void obani_timed_blast_hazard_update_us(struct Moby *m) {
    u8 state = m->state;
    struct ObaniTimedBlastHazardVars *v = m->pvar;
    struct ObaniTimedBlastMember *e;
    u16 *p;

    switch (state) {
    case 0:
        if (v->timer2 == -1) {
            moby_set_state(m, 2, -1);
        } else if (v->moby_index == -1) {
            v->timer = v->timer2;
            moby_set_state(m, 3, -1);
        } else {
            v->timer = v->timer2;
            moby_set_state(m, 1, -1);
        }
        break;
    case 1:
        if (timer_tick_us(v)) {
            moby_set_state(m, 2, -1);
            if (v->unk_10 < vec_distance_us(&m->position, hero_position_us)) {
                obani_timed_blast_shot_spawn(m, v->unk_14);
                particle_spawn_sparkle(&m->position, 0x28, 10.0f, 15.0f, 0xAF076007, 0, 2, &D_L21_001D66B0_0039C358, 0.0f, 0);
                particle_spawn_sparkle(&m->position, 0x28, 8.0f, 12.0f, 0x7F7F7F7F, 0, 2, &D_L21_001D66B0_0039C358, 0.0f, 0);
            }
            {
                struct Moby *o = (struct Moby *)(level_moby_array_base_l21_us + (v->moby_index << 8));
                (*(ObaniBlastHazardVars **)&o->pvar)->unk_00 = v->unk_08;
                o->state = state;
            }
        }
        break;
    case 3:
        if (timer_tick_us(v)) {
            if (v->unk_10 < vec_distance_us(&m->position, hero_position_us)) {
                p = level_moby_groups_l21_us[m->group];
                while (m->group != 0xFF && m->group <= moby_group_last_index_l21_us && p != 0 &&
                       ((s16)p[-1] >= 0 || p == level_moby_groups_l21_us[m->group])) {
                    e = (struct ObaniTimedBlastMember *)(level_moby_array_base_l21_us + ((*p & 0x7FFF) << 8));
                    if (e == 0) break;
                    if (e->oclass == m->oclass) {
                        obani_timed_blast_shot_spawn(e, v->unk_14);
                        particle_spawn_sparkle(&e->pos, 0x28, 2.0f, 7.0f, 0xAF076007, 0, 2, &D_L21_001D66B0_0039C358, 0.0f, 0);
                        particle_spawn_sparkle(&e->pos, 0x28, 0.5f, 3.0f, 0x7F7F7F7F, 0, 2, &D_L21_001D66B0_0039C358, 0.0f, 0);
                    }
                    p++;
                }
            }
            v->timer = v->timer2;
        }
        break;
    }
}
/* localdecomp:end func_L21_0039C358 */
