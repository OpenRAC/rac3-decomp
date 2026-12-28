#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"

#include "vu0.h"
extern s32 timer_tick_short_us(void *);

/* localdecomp:start func_L09_003BCD58 */
__asm__(".extern D_L09_001E011C, 16");
extern u8 *moby_array_base_tyhrranosis_us;
extern f32 hero_beam_target_block_us[];
extern u8 *hero_moby[];
extern s32 anim_frame_reached_us(void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void homing_l09_shot_spawn(void *, void *, void *, void *, s32, s32, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Drives the weapon's shooting animation and fires a homing shot from a barrel when it reaches
   frame 2. With no_target set the shot gets no target; no_turn and strong_homing are passed to
   the shot, and strong_homing also skips the wait between shots. */
void boss_fire_homing_shot_us(struct Moby *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    struct BossFireHomingShotVars *p = a0->pvar;
    struct Moby *m = moby_array_base_tyhrranosis_us + p->moby_index * 0x100;
    f32 a[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));

    if ((u32)(m->cur_seq - 3) < 2) {
        if (anim_frame_reached_us(m, 1.0f) != 0) {
            moby_point_position_us(m, m->cur_seq == 3 ? 7 : 11, a);
            moby_point_position_us(m, m->cur_seq == 3 ? 8 : 12, b);
            if (a4 != 0 && a0->state == 7) {
                c[0] = fast_cos_us(DEG_TO_RAD(170.0f)) * 0.4666667f;
                c[1] = fast_sin_us(DEG_TO_RAD(170.0f)) * 0.4666667f;
                c[2] = 0.0f;
            } else if (a4 != 0 && a0->state == 20) {
                f32 *o = c;
                f32 ang;
                f32 *t;
                ang = fast_atan2_us(b[0] - a[0], b[1] - a[1]);
                t = hero_beam_target_block_us;
                dir_from_angles_us(o, 0.4666667f, ang, fast_atan2_us(vec_distance_xy_us(b, t), t[2] - b[2]));
            } else if (a1 != 0 || a4 != 0) {
                vec_sub_ab(c, b, a);
                vec_set_length_us(c, c, 0.4666667f);
            } else {
                f32 *o = c;
                f32 ang;
                f32 *t;
                ang = fast_atan2_us(b[0] - a[0], b[1] - a[1]);
                t = hero_beam_target_block_us;
                dir_from_angles_us(o, 0.4666667f, ang, fast_atan2_us(vec_distance_xy_us(b, t), t[2] - b[2]));
            }
            moby_play_sound_us(1, 0, m);
            homing_l09_shot_spawn(a0, b, c, a4 != 0 ? 0 : hero_moby[0], p->damage_record.damage2, a1, a2, a3);
        } else if (m->anim_flags & 2) {
            moby_anim_blend_us(m, 0, 0, 5);
        }
    } else if (timer_tick_short_us(&p->timer) != 0 || a3 != 0) {
        p->timer = 45;
        p->unk_D2D++;
        moby_anim_blend_us(m, (p->unk_D2D & 1) ? 3 : 4, 0, 10);
    }
}
/* localdecomp:end func_L09_003BCD58 */
