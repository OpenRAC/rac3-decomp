#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/shared_enemies_records.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 moby_state_entered();

/* localdecomp:start func_L04_00362AE0 */
extern f32 rand_range_us(f32, f32);
extern s32 map_path_start_by_index(void *, s32, s32, s32);
extern s32 *map_path_table_marcadia_us[];

/* Moby update: when its animation ends it picks a random animation speed and blend. On a flag it
 * picks the nearer end of its path and starts walking from there (or sets state 4 without a path);
 * returns 1 then, else 0. */
s32 tyhrranoid_three_eyed_patrol_pause_us(struct TyhrranoidThreeEyedRecord *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    s32 *path;
    f32 d;
    if (moby_state_entered(a0) != 0) {
        a0->anim_speed = rand_range_us(0.85000002f, 1.15f);
        if (a0->cur_seq != 1) {
            moby_anim_blend_us(a0, 1, 0, (s32)rand_range_us(4.0f, 12.0f));
        }
    }
    if (a0->anim_flags & 2) {
        if (pv->path_index != -1) {
            path = map_path_table_marcadia_us[pv->path_index];
            moby_set_state(a0, 2, -1);
            d = vec_distance_xy_us(a0->unk_10, path + 4);
            if (vec_distance_xy_us(a0->unk_10, path + path[0] * 4) < d) {
                map_path_start_by_index(a0, pv->path_index, 0, path[0] - 1);
            } else {
                map_path_start_by_index(a0, pv->path_index, path[0] - 1, 0);
            }
        } else {
            moby_set_state(a0, 4, -1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00362AE0 */
