#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/enemies/boss_fight_helpers_deploy_floor.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 class_vtable_get(s32, s32, s32);

/* declared by functions of L21_00338638.c, which this file was cut from */
extern void boss_fight_tally_fighters(void *);

/* localdecomp:start func_L21_003387B0 */
#include "vu0.h"
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 fast_atan2(f32, f32);
extern void boss_fight_tally_fighters(void *arg0);
extern u8 *level_moby_array_base;
extern s32 moby_group_last_index;
extern u16 *level_moby_groups[];
#include "structs/hero.h"
extern struct Hero hero;
extern vu0_v4 obani_zero_vector __attribute__((section(".sdata")));
extern f32 obani_arena_center;
__asm__(".extern D_L21_001DCF40, 4");

/* Brings back every helper waiting in status 1: places it at a random point within 4 units of
   the arena center, clear of the hero and of other helpers, facing the hero. */
void boss_fight_helpers_deploy_floor(struct Moby *moby) {
    struct BossFightVars *pvars = moby->pvar;
    struct BossFightHelpersDeployFloorHelper *helper_funcs = class_vtable_get(0x1C18, 0, 0x44);
    vu0_v4 position;
    vu0_v4 facing;
    u16 *member_ref;
    u16 *other_ref;
    s32 k;
    s32 found;
    s32 blocked;
    struct BossFightHelpersDeployFloorHelper *helper;
    u8 *other;
    f32 radius;
    f32 angle;
    struct Moby *ratchet_moby;

    if (helper_funcs == 0) {
        return;
    }
    while (pvars->unk_7E != 0) {
        found = 0;
        member_ref = level_moby_groups[pvars->idx];
        while (1) {
            k = pvars->idx;
            if ((k & 0xFF) == 0xFF) break;
            if (moby_group_last_index < k) break;
            if (member_ref == 0) break;
            if (!((s16)member_ref[-1] >= 0 || member_ref == level_moby_groups[k])) break;
            helper = level_moby_array_base + ((*member_ref & 0x7FFF) << 8);
            if (helper == 0) break;
            if (((s32 (*)(u8 *))(helper_funcs->unk_1C))(helper) == 1) {
                found = 1;
                break;
            }
            member_ref++;
        }
        if (!found) {
            return;
        }
        for (;;) {
            radius = rand_range(0.0f, 4.0f);
            angle = rand_angle();
            position.x = fast_cos(angle) * radius;
            position.y = fast_sin(angle) * radius;
            position.z = 0.0f;
            vec_add_ab(&position, &obani_arena_center, &position);
            if (vec_distance_xy(&position, &hero.pos) < 0.6f) continue;
            blocked = 0;
            other_ref = level_moby_groups[pvars->idx];
            while (1) {
                k = pvars->idx;
                if ((k & 0xFF) == 0xFF) break;
                if (moby_group_last_index < k) break;
                if (other_ref == 0) break;
                if (!((s16)other_ref[-1] >= 0 || other_ref == level_moby_groups[k])) break;
                other = level_moby_array_base + ((*other_ref & 0x7FFF) << 8);
                if (other == 0) break;
                if (((s32 (*)(u8 *))(helper_funcs->unk_1C))(other) == 3 &&
                    vec_distance_xy(&position, other + 0x10) < 0.6f) {
                    blocked = 1;
                    break;
                }
                other_ref++;
            }
            if (!blocked) break;
        }
        position.z = raycast_down_height_front(&position, 0, 0, 0.5f);
        facing = obani_zero_vector;
        ratchet_moby = hero.body_moby;
        facing.z = fast_atan2(ratchet_moby->position.x - helper->unk_10, ratchet_moby->position.y - helper->unk_14);
        ((void (*)(u8 *, s32, void *, void *))(helper_funcs->unk_0C))(helper, 3, &position, &facing);
        ((void (*)(u8 *, s32))(helper_funcs->unk_18))(helper, 3);
        ((void (*)(u8 *, s32))(*(void **)&helper_funcs->unk_10))(helper, 1);
        boss_fight_tally_fighters(moby);
    }
}
/* localdecomp:end func_L21_003387B0 */
