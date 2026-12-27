#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/koros_records.h"

#include "vu0.h"

/* localdecomp:start func_L14_003611C8 */
typedef struct {
    u8 pad[0x30];
    s32 unk_30;
    s32 unk_34;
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
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void beam_cannon_pick_random_aim(struct BeamCannonModeRecord *, struct BeamCannonModeVars *);
extern void moby_set_state(void *, s32, s32);

/* Probably aims a moby at the target moby (class 0x1C93) when a level state is set: stores the
 * pitch and yaw to it in the vars and may switch to state 3 with moby_set_state; returns 1 when it
 * does. */
s32 beam_cannon_mode_update_us(struct BeamCannonModeRecord *a0, struct BeamCannonModeVars *a1) {
    vu0_v4 v;
    u8 *o;
    f32 f;
    if (game_mode_in_cutscene() != 0) {
        if (D_L14_001E6480_003611C8.unk_30 == 1) {
            if (D_L14_001E6480_003611C8.unk_34 == beam_cannon_cutscene_aim_frame_us) {
                o = scene_moby_by_class(0x1C93);
                if (o == 0) {
                    goto state1;
                }
                vec_sub_ab(&v, o + 0x10, &a0->unk_10);
                v.x += beam_cannon_cutscene_aim_offset_x_us;
                v.z += beam_cannon_cutscene_aim_offset_z_us;
                a1->angle = fast_atan2_us(vec_length_xy_us(&v), v.z);
                f = fast_atan2_us(v.x, v.y);
                a1->yaw = f;
                a0->unk_F8 = f;
                mat3_from_euler_vu0_us(a0->unk_C0, a0->unk_F0);
                a1->unk_24 = 0;
                a1->angle2 = a1->angle;
                a1->unk_20 = 0;
                a1->angle22 = a1->angle;
                goto state1;
            }
            if (D_L14_001E6480_003611C8.unk_34 == beam_cannon_cutscene_fire_frame_us) {
                o = scene_moby_by_class(0x1C93);
                if (o != 0) {
                    vec_sub_ab(&v, o + 0x10, &a0->unk_10);
                    a1->angle = fast_atan2_us(vec_length_xy_us(&v), v.z);
                    a1->yaw = fast_atan2_us(v.x, v.y);
                    moby_set_state(a0, 3, -1);
                return 1;
                }
            }
        } else {
            a1->angle = 0.0f;
            a1->yaw = 0.0f;
            if (a0->unk_20 == 2) {
                moby_set_state(a0, 3, -1);
                return 1;
            }
            goto check6;
        }
    }
    if (a0->unk_20 == 2) {
        beam_cannon_pick_random_aim(a0, a1);
        moby_set_state(a0, 3, -1);
                return 1;
    }
check6:
    if (a0->unk_20 == 6) {
        goto state1;
    }
    return 0;
state1:
    moby_set_state(a0, 1, -1);
    return 1;
}
/* localdecomp:end func_L14_003611C8 */
