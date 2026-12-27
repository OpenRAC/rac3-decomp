#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L08_0039C028 */
extern s32 splitter_large_init(void *);
extern void splitter_large_split(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void moby_group_flag_pvar_2d8(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep of the large splitting enemy: initialization, hits, infection and target
   search. Returns 1 when it has died and split and the update should remove it. */
s32 splitter_large_upkeep(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct SplitterLargeVars *pvars = moby->pvar;
    struct MobyHit *hit;

    if (moby->state == 0 && splitter_large_init(moby)) {
        return 1;
    }
    if (pvars->damage.life_state == 2) {
        splitter_large_split(moby);
        return 1;
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        pvars->position = hit->momentum;
    }
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0)) {
        moby_group_flag_pvar_2d8(moby);
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.unk_2E != 0) {
        splitter_large_split(moby);
        return 1;
    }
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    } else {
        if (moby->behavior == 2) {
            enemy_roster_add(moby, 3);
        }
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L08_0039C028 */

/* localdecomp:start func_L08_0039C220 */
#include "vu0.h"
extern s32 level_current;
extern f32 rand_angle(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Initializes the large splitting enemy's pvars. It starts hidden when it waits for another
   moby, or sunk into the ground when flagged to emerge (pvars +0x314). Always returns 0. */
s32 splitter_large_init(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    SplitterLargeUpkeepSplitterLargeVars *pvars = moby->pvar;
    f32 ground_z;
    f32 z;

    pvars->position = moby->position;
    pvars->angle = rand_angle();
    pvars->unk_170 = 8;
    pvars->unk_1A8 = 3;
    pvars->unk_19C = 0.15f;
    pvars->unk_190 = 0.5f;
    pvars->unk_1DB = 0xFF;
    pvars->unk_194 = 0.5f;
    pvars->unk_1D7 = 1;
    pvars->unk_1D8 = 0;
    pvars->unk_1D9 = 0;
    pvars->unk_1DA = 0;
    pvars->unk_210 = 1.0f;
    pvars->unk_70 = 0.5f;
    pvars->unk_74 = 0.25f;
    pvars->unk_78 = 1.0f;
    pvars->unk_7C = 1.25f;
    pvars->unk_80 = 1.6580628f;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_9C = 0.00392f;
    walker_set_params(moby, 0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f);
    pvars->unk_58 = 0x14;
    pvars->unk_5A = 0xE;
    if (pvars->unk_34 == 0) {
        pvars->unk_34 = 1;
        pvars->unk_30 = 1.0f;
    }
    pvars->unk_40 = 1.0f;
    pvars->unk_39 = 1;
    pvars->unk_3E = 1;
    pvars->unk_3F = 0;
    moby_set_state(moby, 1, 0);
    if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 0);
    if ((pvars->unk_300 != -1 || pvars->unk_308 != -1) && level_current != 8) {
        moby_set_state(moby, 9, 4);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    if (pvars->unk_314 != 0) {
        ground_z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        z = moby->position.z;
        if (z - ground_z > 3.0f) ground_z = z;
        moby->position.z = ground_z - 1.0f;
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    return 0;
}
/* localdecomp:end func_L08_0039C220 */
