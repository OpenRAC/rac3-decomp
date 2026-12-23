#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/phoenix_pacer_update.h"

/* localdecomp:start func_L03_003D0A28 */
#include "vu0.h"
typedef int u128_003D0A28 __attribute__((mode(TI)));
extern u8 item_owned_1e_us[];
extern s32 game_mode_current_splitters;
extern s32 hero_state[];
extern s32 D_00142C10[];
extern u8 cheat_big_clank[8];
extern f32 phoenix_pacer_line_start[] __attribute__((section(".sdata"))); __asm__(".extern D_001DEFC0_sda, 4");
extern f32 phoenix_pacer_line_end[] __attribute__((section(".sdata"))); __asm__(".extern D_001DEFD0_sda, 4");
extern void moby_remove(void *);
extern s32 game_mode_in_cutscene(void);
extern void phoenix_pacer_init(u8 *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 rand_range(f32, f32);
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern s32 points_within_radius(f32, void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 walker_step_with_params(void *, void *, f32, s32, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern void walker_step_in_place(void *);
extern s32 timer_tick(void *);
extern void map_path_start_by_index(void *, s32, s32, s32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_turn_towards(void *, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
/* Update of a walking character (removed while the flag at `item_owned_1e_us` is set). It waits until
   the progress bit 0x10000 is set, then walks to random points on a line between `phoenix_pacer_line_start` and
   `phoenix_pacer_line_end`, pausing and facing 90 degrees between them; other states follow the path at
   pvars+0x130. */
void phoenix_pacer_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 to_point[4];
    f32 rest_yaw;
    if (item_owned_1e_us[0] != 0) {
        moby_remove(moby);
        return;
    }
    if (game_mode_in_cutscene() != 0 || hero_state[0] == 0x65) {
        if (game_mode_current_splitters == 2) {
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
        }
        return;
    }
    moby[0x31] = 1;
    *(u16 *)(moby + 0x34) &= ~1;
    switch (moby[0x20]) {
    case 0:
        phoenix_pacer_init(moby);
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, 1);
        }
        moby_set_state(moby, 4, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 1);
            }
        }
        if (D_00142C10[0] & 0x10000) {
            *(u128_003D0A28 *)(moby + 0x10) = *(u128_003D0A28 *)phoenix_pacer_line_start;
            *(f32 *)(moby + 0xF8) = 1.5707964f;
            *(s32 *)(pvars + 0x68) &= ~0x10;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            vec3_lerp((f32 *)(pvars + 0x120), phoenix_pacer_line_start, phoenix_pacer_line_end, rand_range(0.0f, 1.0f));
            if (points_within_radius(0.5f, pvars + 0x120, moby + 0x10) != 0) {
                moby_set_state(moby, 3, -1);
                break;
            }
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 12);
            }
            vec_sub_ab(to_point, pvars + 0x120, moby + 0x10);
            *(f32 *)(pvars + 0x138) = fast_atan2(to_point[0], to_point[1]);
        }
        if (angle_between(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x138)) > 0.017453292f) {
            walker_step_in_place_yaw(moby, *(f32 *)(pvars + 0x138));
        } else {
            walker_step_with_params(moby, pvars + 0x120, *(f32 *)(pvars + 0x138), *(s32 *)(pvars + 0x68), 0.040000003f, 0.0016000001f, 0.0032000002f);
        }
        if (points_within_radius(0.2f, moby + 0x10, pvars + 0x120) != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x134) = rand_int(0x21, 0x64);
        }
        rest_yaw = 1.5707964f;
        if (angle_between(*(f32 *)(moby + 0xF8), rest_yaw) > 0.08726646f) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 12);
            }
            walker_step_in_place_yaw(moby, rest_yaw);
        } else {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 12);
            }
            walker_step_in_place(moby);
        }
        if (timer_tick(pvars + 0x134) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            map_path_start_by_index(moby, *(s32 *)(pvars + 0x130), -1, 0);
        }
        if (walker_follow_path_by_index(moby, *(s32 *)(pvars + 0x130)) == 0 && !(D_00142C10[0] & 0x10000)) {
            walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0xD0), *(f32 *)(pvars + 0xD4)));
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    /* Scales one joint up to 2.75, probably a big-head cheat. */
    if (cheat_big_clank[1] != 0) {
        *(f32 *)(pvars + 0x1E0) = 2.75f;
    }
    joint_layer_drive(moby, pvars + 0x170, 6, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L03_003D0A28 */
