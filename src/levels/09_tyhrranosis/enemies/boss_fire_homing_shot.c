#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BE330.c, which this file was cut from */
extern s32 timer_tick_short(void *);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void matrix_from_angles_xyz(void *, void *);

/* declared by functions of L09_003BE450.c, which this file was cut from */
extern s32 timer_tick_short(void *);

/* localdecomp:start func_L09_003BE5D0 */
__asm__(".extern D_L09_001E009C, 16");
extern u8 *moby_array;
extern f32 hero_beam_target_block[];
extern u8 *hero_moby[];
extern s32 anim_frame_reached(void *, f32);
extern void moby_point_position(void *, s32, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void homing_l09_shot_spawn(void *, void *, void *, void *, s32, s32, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 timer_tick_short(void *);

/* Drives the weapon's shooting animation and fires a homing shot from a barrel when it reaches
   frame 2. With no_target set the shot gets no target; no_turn and strong_homing are passed to
   the shot, and strong_homing also skips the wait between shots. */
void boss_fire_homing_shot(u8 *boss, s32 no_turn, s32 homing, s32 strong_homing, s32 no_target) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = moby_array + *(s32 *)(pvars + 0xCD0) * 0x100;
    f32 muzzle[4] __attribute__((aligned(16)));
    f32 barrel_tip[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));

    if ((u32)(weapon[0x43] - 3) < 2) {
        if (anim_frame_reached(weapon, 2.0f) != 0) {
            moby_point_position(weapon, weapon[0x43] == 3 ? 7 : 11, muzzle);
            moby_point_position(weapon, weapon[0x43] == 3 ? 8 : 12, barrel_tip);
            if (no_target != 0 && boss[0x20] == 7) {
                velocity[0] = fast_cos(2.9670596f) * 0.56000006f;
                velocity[1] = fast_sin(2.9670596f) * 0.56000006f;
                velocity[2] = 0.0f;
            } else if (no_target != 0 && boss[0x20] == 20) {
                f32 *o = velocity;
                f32 ang;
                f32 *t;
                ang = fast_atan2(barrel_tip[0] - muzzle[0], barrel_tip[1] - muzzle[1]);
                t = hero_beam_target_block;
                dir_from_angles(o, 0.56000006f, ang, fast_atan2(vec_distance_xy(barrel_tip, t), t[2] - barrel_tip[2]));
            } else if (no_turn != 0 || no_target != 0) {
                vec_sub_ab(velocity, barrel_tip, muzzle);
                vec_set_length(velocity, velocity, 0.56000006f);
            } else {
                f32 *o = velocity;
                f32 ang;
                f32 *t;
                ang = fast_atan2(barrel_tip[0] - muzzle[0], barrel_tip[1] - muzzle[1]);
                t = hero_beam_target_block;
                dir_from_angles(o, 0.56000006f, ang, fast_atan2(vec_distance_xy(barrel_tip, t), t[2] - barrel_tip[2]));
            }
            moby_play_sound(1, 0, weapon);
            homing_l09_shot_spawn(boss, barrel_tip, velocity, no_target != 0 ? 0 : hero_moby[0], pvars[0x45], no_turn, homing, strong_homing);
        } else if (weapon[0x60] & 2) {
            moby_anim_blend(weapon, 0, 0, 4);
        }
    } else if (timer_tick_short(pvars + 0xD36) != 0 || strong_homing != 0) {
        *(s16 *)(pvars + 0xD36) = 37;
        pvars[0xD2D]++;
        moby_anim_blend(weapon, (pvars[0xD2D] & 1) ? 3 : 4, 0, 8);
    }
}
/* localdecomp:end func_L09_003BE5D0 */
