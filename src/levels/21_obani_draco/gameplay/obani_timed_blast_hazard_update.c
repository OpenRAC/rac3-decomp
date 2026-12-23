#include "common.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/gameplay/obani_timed_blast_hazard_update.h"

/* localdecomp:start func_L21_0039DC38 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    f32 f10;
    s32 f14;
} ObaniBlastHazardVars;

extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick(void *);
extern f32 vec_distance(void *, void *);
extern void obani_timed_blast_shot_spawn(void *, s32);
extern void particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern u8 hero_position[];
__asm__(".extern D_L21_001D66B0, 16");
extern u8 obani_zero_vector;
extern u16 *level_moby_groups[];
extern u8 *level_moby_array_base;
__asm__(".extern D_L21_001DED9C, 16");
extern s32 moby_group_last_index;

/* Timed hazard cycle: waits, then, if the hero is at least a set distance away, sets off effects
   on this moby or on every group member of the same class. State 1 then hands the timer over to
   a partner moby. */
void obani_timed_blast_hazard_update(u8 *moby) {
    u8 state = moby[0x20];
    ObaniBlastHazardVars *pvars = *(ObaniBlastHazardVars **)(moby + 0x68);
    u8 *member;
    u16 *member_ref;

    switch (state) {
    case 0:
        if (pvars->f4 == -1) {
            moby_set_state(moby, 2, -1);
        } else if (pvars->fC == -1) {
            pvars->f0 = (pvars->f4 * 5 + 2) / 6;
            moby_set_state(moby, 3, -1);
        } else {
            pvars->f0 = (pvars->f4 * 5 + 2) / 6;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (timer_tick(pvars)) {
            moby_set_state(moby, 2, -1);
            if (pvars->f10 < vec_distance(moby + 0x10, hero_position)) {
                obani_timed_blast_shot_spawn(moby, pvars->f14);
                particle_spawn_sparkle(moby + 0x10, 0x21, 10.0f, 15.0f, 0xAF076007, 0, 2, &obani_zero_vector, 0.0f, 0);
                particle_spawn_sparkle(moby + 0x10, 0x21, 8.0f, 12.0f, 0x7F7F7F7F, 0, 2, &obani_zero_vector, 0.0f, 0);
            }
            {
                u8 *partner = level_moby_array_base + (pvars->fC << 8);
                (*(ObaniBlastHazardVars **)(partner + 0x68))->f0 = (pvars->f8 * 5 + 2) / 6;
                partner[0x20] = state;
            }
        }
        break;
    case 3:
        if (timer_tick(pvars)) {
            if (pvars->f10 < vec_distance(moby + 0x10, hero_position)) {
                member_ref = level_moby_groups[moby[0x21]];
                while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member_ref != 0 &&
                       ((s16)member_ref[-1] >= 0 || member_ref == level_moby_groups[moby[0x21]])) {
                    member = level_moby_array_base + ((*member_ref & 0x7FFF) << 8);
                    if (member == 0) break;
                    if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
                        obani_timed_blast_shot_spawn(member, pvars->f14);
                        particle_spawn_sparkle(member + 0x10, 0x21, 2.0f, 7.0f, 0xAF076007, 0, 2, &obani_zero_vector, 0.0f, 0);
                        particle_spawn_sparkle(member + 0x10, 0x21, 0.5f, 3.0f, 0x7F7F7F7F, 0, 2, &obani_zero_vector, 0.0f, 0);
                    }
                    member_ref++;
                }
            }
            pvars->f0 = (pvars->f4 * 5 + 2) / 6;
        }
        break;
    }
}
/* localdecomp:end func_L21_0039DC38 */
