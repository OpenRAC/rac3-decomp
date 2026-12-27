#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "pvars/holostar_studios_ratchet.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L13_003B8010 */

__asm__(".extern D_L13_001DF59C, 4");
extern u8 (*moby_array)[0x100];
extern s32 frame_counter;
extern vu0_v4 (*cuboid_table)[8];
extern u8 item_owned[];
extern u8 hero_position[];
extern void moby_remove(void *);
extern s32 point_in_cuboid(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void progress_flag_set(s32);
extern f32 lerp(f32, f32, f32);
extern void *one_eyed_tyhrranoid_find_waiting(s32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void one_eyed_tyhrranoid_launch(void *, void *, void *);

/* Update of a launcher: while the hero is inside its trigger cuboid it takes a waiting moby from
   its group and launches it from another cuboid in a slightly random direction, at a rate set by
   where in the trigger cuboid the hero is. */
void tyhrranoid_launcher_update(struct Moby *moby) {
    struct TyhrranoidLauncherVars *vars = moby->pvar;
    vu0_v4 local;
    vu0_v4 start;
    vu0_v4 target;

    if (moby->state == 0) {
        if (vars->unk_24 != 0 && item_owned[0x1D] != 0) {
            moby_remove(moby);
            return;
        }
        if (point_in_cuboid(hero_position, vars->cuboid_index, 0) != 0) {
            moby_set_state(moby, 1, -1);
        }
        if (vars->flag >= 0) {
            if (vars->moby_index == -1 || moby_array[vars->moby_index][0x20] == 0xFE ||
                moby_array[vars->moby_index][0x20] == 0xFD) {
                progress_flag_set(vars->flag);
            }
        }
    }
    if (moby->state == 1) {
        void *waiting;
        f32 rate;
        f32 angle;
        if (point_in_cuboid(hero_position, vars->cuboid_index, &local) == 0) {
            moby_set_state(moby, 0, -1);
            return;
        }
        rate = lerp(vars->unk_08, vars->unk_0C, (local.z + 1.0f) * 0.5f);
        if (vars->unk_14 + (s32)(50.0f / rate) < frame_counter) {
            waiting = one_eyed_tyhrranoid_find_waiting(vars->group);
            if (waiting != 0) {
                f32 heading = fast_atan2(local.x, local.y);
                angle = angle_add(heading, rand_range_signed(0.0f, vars->unk_20 * 0.017453292f));
                start = cuboid_table[vars->cuboid_index2][3];
                target.x = fast_cos(angle) * vars->unk_1C;
                target.y = fast_sin(angle) * vars->unk_1C;
                target.z = 0.0f;
                vec_add_ab(&target, &start, &target);
                one_eyed_tyhrranoid_launch(waiting, &start, &target);
                vars->unk_14 = frame_counter;
            }
        }
    }
}
/* localdecomp:end func_L13_003B8010 */
