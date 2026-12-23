#include "common.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L14_003622D0 (src/levels/14_koros/L14_003622D0.c) */
#include "vu0.h"

/* localdecomp:start func_L14_003611C8 */
typedef struct {
    u8 pad[0x30];
    s32 f30;
    s32 f34;
} CutscenePlaybackState;
extern CutscenePlaybackState D_L14_001E6480_003611C8;
__asm__(".extern D_L14_001DD90C, 4");
__asm__(".extern D_L14_001DD910, 4");
__asm__(".extern D_L14_001DD914, 4");
__asm__(".extern D_L14_001DD918, 4");
extern s32 beam_cannon_cutscene_aim_frame_us;
extern s32 beam_cannon_cutscene_fire_frame_us;
extern f32 beam_cannon_cutscene_aim_offset_x_us;
extern f32 beam_cannon_cutscene_aim_offset_z_us;
extern s32 game_mode_in_cutscene(void);
extern u8 *scene_moby_by_class(s32);
extern f32 func_003887A0(void *);
extern f32 func_00388A28(f32, f32);
extern void func_00388BD0(void *, void *);
extern void beam_cannon_pick_random_aim(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);

/* Probably aims a moby at the target moby (class 0x1C93) when a level state is set: stores the
 * pitch and yaw to it in the vars and may switch to state 3 with moby_set_state; returns 1 when it
 * does. */
s32 beam_cannon_mode_update_us(u8 *a0, u8 *a1) {
    vu0_v4 v;
    u8 *o;
    f32 f;
    if (game_mode_in_cutscene() != 0) {
        if (D_L14_001E6480_003611C8.f30 == 1) {
            if (D_L14_001E6480_003611C8.f34 == beam_cannon_cutscene_aim_frame_us) {
                o = scene_moby_by_class(0x1C93);
                if (o == 0) {
                    goto state1;
                }
                vec_sub_ab(&v, o + 0x10, a0 + 0x10);
                v.x += beam_cannon_cutscene_aim_offset_x_us;
                v.z += beam_cannon_cutscene_aim_offset_z_us;
                *(f32 *)(a1 + 0x18) = func_00388A28(func_003887A0(&v), v.z);
                f = func_00388A28(v.x, v.y);
                *(f32 *)(a1 + 0x1C) = f;
                *(f32 *)(a0 + 0xF8) = f;
                func_00388BD0(a0 + 0xC0, a0 + 0xF0);
                *(s32 *)(a1 + 0x24) = 0;
                *(f32 *)(a1 + 0x1F4) = *(f32 *)(a1 + 0x18);
                *(s32 *)(a1 + 0x20) = 0;
                *(f32 *)(a1 + 0x214) = *(f32 *)(a1 + 0x18);
                goto state1;
            }
            if (D_L14_001E6480_003611C8.f34 == beam_cannon_cutscene_fire_frame_us) {
                o = scene_moby_by_class(0x1C93);
                if (o != 0) {
                    vec_sub_ab(&v, o + 0x10, a0 + 0x10);
                    *(f32 *)(a1 + 0x18) = func_00388A28(func_003887A0(&v), v.z);
                    *(f32 *)(a1 + 0x1C) = func_00388A28(v.x, v.y);
                    moby_set_state(a0, 3, -1);
                return 1;
                }
            }
        } else {
            *(f32 *)(a1 + 0x18) = 0.0f;
            *(f32 *)(a1 + 0x1C) = 0.0f;
            if (a0[0x20] == 2) {
                moby_set_state(a0, 3, -1);
                return 1;
            }
            goto check6;
        }
    }
    if (a0[0x20] == 2) {
        beam_cannon_pick_random_aim(a0, a1);
        moby_set_state(a0, 3, -1);
                return 1;
    }
check6:
    if (a0[0x20] == 6) {
        goto state1;
    }
    return 0;
state1:
    moby_set_state(a0, 1, -1);
    return 1;
}
/* localdecomp:end func_L14_003611C8 */
