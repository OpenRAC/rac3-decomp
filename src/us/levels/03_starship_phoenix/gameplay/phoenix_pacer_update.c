#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003CE9F8 */
#include "vu0.h"
extern u8 item_owned_1e_us[];
extern s32 D_L03_001D6694_003CE9F8;
extern s32 hero_state_us[];
extern s32 D_00142C10[];
extern u8 cheat_big_clank_us[8];
extern f32 D_001DF000_sda[] __attribute__((section(".sdata"))); __asm__(".extern D_001DF000_sda, 4");
extern f32 D_001DF010_sda[] __attribute__((section(".sdata"))); __asm__(".extern D_001DF010_sda, 4");
extern void moby_remove_us(void *);
extern s32 game_mode_in_cutscene(void);
extern void phoenix_pacer_init_us(struct Moby *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 rand_range_us(f32, f32);
extern void vec3_lerp_us(f32 *, f32 *, f32 *, f32);
extern s32 points_within_radius(f32, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 walker_step_with_params(void *, void *, f32, s32, f32, f32, f32);
extern s32 rand_int_us(s32, s32);
extern void walker_step_in_place(void *);
extern s32 timer_tick_us(void *);
extern void map_path_start_by_index(void *, s32, s32, s32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_turn_towards(void *, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
/* Update of a walking character (removed while the flag at `item_owned_1e_us` is set). It waits
   until the progress bit 0x10000 is set, then walks to random points on a line between
   `phoenix_pacer_line_start` and `phoenix_pacer_line_end`, pausing and facing 90 degrees between
   them; other states follow the path at pvars+0x130. */
void phoenix_pacer_update_us(struct Moby *a0) {
    struct PhoenixPacerVars *q = a0->pvar;
    f32 d[4];
    f32 ang;
    if (item_owned_1e_us[0] != 0) {
        moby_remove_us(a0);
        return;
    }
    if (game_mode_in_cutscene() != 0 || hero_state_us[0] == 0x65) {
        if (D_L03_001D6694_003CE9F8 == 2) {
            a0->in_view = 0;
            a0->mode_flags |= 1;
        }
        return;
    }
    a0->in_view = 1;
    a0->mode_flags &= ~1;
    switch (a0->state) {
    case 0:
        phoenix_pacer_init_us(a0);
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 1);
        }
        moby_set_state(a0, 4, -1);
        break;
    case 1:
        if (moby_state_entered(a0) != 0) {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 1);
            }
        }
        if (D_00142C10[0] & 0x10000) {
            *(vu0_q *)&a0->position = *(vu0_q *)D_001DF000_sda;
            a0->rotation.z = 1.5707964f;
            q->walker.flags &= ~0x10;
            moby_set_state(a0, 3, -1);
        }
        break;
    case 2:
        if (moby_state_entered(a0) != 0) {
            vec3_lerp_us(&q->target.x, D_001DF000_sda, D_001DF010_sda, rand_range_us(0.0f, 1.0f));
            if (points_within_radius(0.5f, &q->target, &a0->position) != 0) {
                moby_set_state(a0, 3, -1);
                break;
            }
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, 15);
            }
            vec_sub_ab(d, &q->target, &a0->position);
            q->unk_138 = fast_atan2_us(d[0], d[1]);
        }
        if (angle_between_us(a0->rotation.z, q->unk_138) > DEG_TO_RAD(1.0f)) {
            walker_step_in_place_yaw(a0, q->unk_138);
        } else {
            walker_step_with_params(a0, &q->target, q->unk_138, q->walker.flags, 0.033333335f, 0.0011111111f, 0.0022222223f);
        }
        if (points_within_radius(0.2f, &a0->position, &q->target) != 0) {
            moby_set_state(a0, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a0) != 0) {
            q->timer = rand_int_us(0x28, 0x78);
        }
        ang = DEG_TO_RAD(90.0f);
        if (angle_between_us(a0->rotation.z, ang) > DEG_TO_RAD(5.0f)) {
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, 15);
            }
            walker_step_in_place_yaw(a0, ang);
        } else {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 15);
            }
            walker_step_in_place(a0);
        }
        if (timer_tick_us(&q->timer) != 0) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a0) != 0) {
            map_path_start_by_index(a0, q->path_index, -1, 0);
        }
        if (walker_follow_path_by_index(a0, q->path_index) == 0 && !(D_00142C10[0] & 0x10000)) {
            walker_turn_towards(a0, fast_atan2_us(q->walker.velocity.x, q->walker.velocity.y));
        } else {
            moby_set_state(a0, 1, -1);
        }
        break;
    }
    if (cheat_big_clank_us[1] != 0) {
        q->layer.factor = 2.75f;
    }
    joint_layer_drive(a0, &q->layer, 6, 0.03f, 0.3f);
}
/* localdecomp:end func_L03_003CE9F8 */
