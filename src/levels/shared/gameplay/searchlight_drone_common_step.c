#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* localdecomp:start func_L19_003AB7D0 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x5E];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F[0x1D1];
    /* 0x230 */ struct Moby *target;
    /* 0x234 */ s16 target_found;
    /* 0x236 */ u8 unk_236[0x22];
    /* 0x258 */ f32 check_line;
    /* 0x25C */ f32 unk_25C;
    /* 0x260 */ s32 shape_group;
    /* 0x264 */ u8 unk_264[0x1C];
    /* 0x280 */ f32 home_x;
    /* 0x284 */ f32 home_y;
    /* 0x288 */ f32 ground_z;
} SearchlightSenseVars;
extern void searchlight_drone_init(struct Moby *);
extern void enemy_roster_add(struct Moby *, s32);
extern s32 enemy_take_hit_from_pvars(struct Moby *, s32, s32, s32);
extern void moby_killed_default(struct Moby *);
extern f32 raycast_down_height_front(Vec4f *, s32, f32, s32);
extern s32 point_in_shape_group(Vec4f *, s32);
extern void enemy_find_target(struct Moby *, s32, f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Common per-frame step of the enemy: initializes it in state 0, registers it on the enemy
   roster, takes hits, records its position and the ground below, and keeps or finds a target.
   Returns 1 when it was killed and should be removed. */
s32 searchlight_drone_common_step(struct Moby *moby) {
    SearchlightSenseVars *pvars = moby->pvar;
    s32 keep_target;
    if (moby->state == 0) {
        searchlight_drone_init(moby);
    }
    enemy_roster_add(moby, 1);
    enemy_take_hit_from_pvars(moby, 0, 0, 0);
    if (pvars->unk_5E != 0) {
        moby_killed_default(moby);
        return 1;
    }
    enemy_roster_add(moby, 3);
    pvars->home_x = moby->position.x;
    pvars->home_y = moby->position.y;
    pvars->ground_z = raycast_down_height_front(&moby->position, 0, 0.5f, 0);
    /* A current target is kept only while it stays inside the shape group given by the pvars. */
    if (pvars->target != 0) {
        keep_target = point_in_shape_group(&pvars->target->position, pvars->shape_group);
    } else {
        if (moby->behavior != 1) {
            return 0;
        }
        enemy_find_target(moby, -1, &pvars->home_x, 0, 0, 1, 1, 0, 0, 0, pvars->unk_25C * 0.5f, pvars->check_line, 1.0f);
        if (pvars->target != 0 && pvars->target->oclass == 2404) {
            goto clear;
        }
        keep_target = pvars->target_found;
    }
    if (keep_target == 0) {
clear:
        pvars->target = 0;
        pvars->target_found = 0;
    }
    return 0;
}
/* localdecomp:end func_L19_003AB7D0 */
