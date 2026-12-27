#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/enemy.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/vector.h"

/* localdecomp:start func_L19_003AB7D0 */
typedef struct {
    /* 0x000 */ struct EnemyBlocks blocks;
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct WalkerRecord walker;
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ struct TargetInfo target_info;
    /* 0x240 */ u8 unk_240[0x18];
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
    if (pvars->damage.swallowed != 0) {
        moby_killed_default(moby);
        return 1;
    }
    enemy_roster_add(moby, 3);
    pvars->home_x = moby->position.x;
    pvars->home_y = moby->position.y;
    pvars->ground_z = raycast_down_height_front(&moby->position, 0, 0.5f, 0);
    /* A current target is kept only while it stays inside the shape group given by the pvars. */
    if (pvars->target_info.target != 0) {
        keep_target = point_in_shape_group(&pvars->target_info.target->position, pvars->shape_group);
    } else {
        if (moby->behavior != 1) {
            return 0;
        }
        enemy_find_target(moby, -1, &pvars->home_x, 0, 0, 1, 1, 0, 0, 0, pvars->unk_25C * 0.5f, pvars->check_line, 1.0f);
        if (pvars->target_info.target != 0 && pvars->target_info.target->oclass == 2404) {
            goto clear;
        }
        keep_target = pvars->target_info.valid;
    }
    if (keep_target == 0) {
clear:
        pvars->target_info.target = 0;
        pvars->target_info.valid = 0;
    }
    return 0;
}
/* localdecomp:end func_L19_003AB7D0 */
