#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0064AC00 */
#include "vu0.h"


extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_spring(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void matrix_from_angles_us(void *, void *);
extern void matrix_transpose_rotation_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void hero_stick_move_mp(void *, s32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern f32 vec_length_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 approach_float_us(f32 *, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 vec_length_xy_us(void *);
extern f32 hero_forward_component_mp(void *, void *);
extern void hero_anim_speed_to_frame_mp(void *, f32, f32, f32, f32);

/* State handler for swinging from a target moby: turns and tilts the hero towards it, lets the
   stick pump the swing, keeps him on the rope length, which springs towards its set value, and
   picks the swing animation at each turn of the arc. */
void hero_state_swing_mp_us(HeroStateSwingView *p)
{
    vu0_v4 dir;
    vu0_v4 ang;
    f32 rot[16] __attribute__((aligned(16)));
    f32 inv[16] __attribute__((aligned(16)));
    vu0_v4 e;
    vu0_v4 v;
    vu0_v4 d;
    vu0_v4 w;
    f32 len;
    f32 old;
    f32 spd;
    f32 vz;
    f32 a;
    f32 k;

    f32 s;
    f32 t;
    s32 above;
    s32 hit;

    if (p->anim_flags & 2) {
        if (p->body_moby->cur_seq == 0x2C) {
            hero_anim_set_mp(p, 0x2D, 10, 0, 12.0f);
            p->anim_speed = 0.300000012f;
        }
    }
    vz = p->vel.z;
    if (p->swing_target_moby == 0 || p->swing_target_moby->unk_68 == 0) {
        return;
    }
    if (p->swing_target_moby->unk_68->unk_34 != 0) {
        f32 h = p->swing_target_moby->unk_F8;
        if (90.0f < angle_between_us(h, p->rot.z)) {
            h = angle_add_us(h, 3.1415927f);
        }
        angle_spring(&p->swing_yaw, &p->unk_1608, h, 0.019999999553f, 0.300000011921f, 0.0f, 0);
    }
    p->move_yaw = p->swing_yaw;
    hero_turn_towards_mp_us(p, 0, 0.019999999553f, 0.300000011921f, DEG_TO_RAD(4.5f));

    vec_sub_ba(&dir, &p->swing_target_moby->pos, &p->pos);
    vec_set_length_us(&dir, &dir, 1.0f);
    if (dir.z < 0.230000004f) {
        dir.z = 0.230000004f;
    }
    qzero(&e);
    e.z = p->rot.z;
    matrix_from_angles_us(rot, &e);
    matrix_transpose_rotation_us(inv, rot);
    above = 1;
    vec4_transform_us(&dir, &dir, inv);
    ang.x = -fast_atan2_us(sqrt_asm(dir.x * dir.x + dir.z * dir.z), dir.y);
    ang.y = fast_atan2_us(dir.z, dir.x);
    angle_spring(&p->rot.y, &p->rotv.y, ang.y, 0.0399999991059f, 0.20000000298f, DEG_TO_RAD(550.0f) * NTSC_FRAME_TIME, 0);
    angle_spring(&p->rot.x, &p->rotv.x, ang.x, 0.0399999991059f, 0.20000000298f, DEG_TO_RAD(550.0f) * NTSC_FRAME_TIME, 0);
    if (p->pos.z < p->swing_target_moby->pos.z) {
    } else {
        above = 0;
    }
    if (p->swing_hooked != 0) {
        if (above != 0 && p->state_timer >= 0x29) {
            if (0.25f < p->stick_mag) {
                f32 k;
                hero_stick_move_mp(p, 0, 1.0f);
                k = p->stick_mag * 0.00350000010803f;
                if (0.0833333358169f < k) {
                    k = 0.0833333358169f;
                }
                v.x = fast_cos_us(p->move_yaw) * k;
                v.y = fast_sin_us(p->move_yaw) * k;
                v.z = 0.0f;
                vec_add_ab(&p->vel, &p->vel, &v);
            }
        }
        if (p->swing_hooked != 0) {
            if (vec_distance_xy_us(&p->pos, &p->swing_target_moby->pos) < p->swing_rest_length * 1.57000005f || 1.5f < p->ground_distance) {
                hero_apply_gravity_mp(p, &p->vel, &p->outside_push, 0.0111111113802f);
                if (p->swing_entry_push != 0) {
                    if (0.0f < hero_up_component_mp((u8 *)p, (f32 *)&p->vel)) {
                        vec_sub_ab(&v, &p->pos, &p->swing_target_moby->pos);
                        hero_apply_gravity_mp(p, &p->vel, &p->vel, 0.0158333331347f);
                    }
                }
            }
            {
                f32 g = vec_length_us(&p->vel) * 0.000250000011874f;
                vec_scale_us(&v, &p->vel, -1.0f);
                vec_set_length_us(&v, &v, g);
                vec_add_ab(&p->vel, &p->vel, &v);
            }
        }
    }
    if (p->swing_target_moby != 0) {
        SwingTargetData *m = p->swing_target_moby->unk_68;
        if (m != 0) {
            spd = vec_length_us(&p->vel);
            if (m->target < spd) {
                approach_float_us(&spd, m->target, 0.00416666688398f);
                vec_set_length_us(&p->vel, &p->vel, spd);
            }
        }
    }
    k = 0.150000006f;
    a = angle_add_us(p->rot.z, -DEG_TO_RAD(90.0f));
    w.x = fast_cos_us(a) * k;
    w.y = fast_sin_us(a) * k;
    w.z = 0.0f;
    vec_add_ba(&w, &w, &p->pos);
    vec_add_ab(&v, &w, &p->vel);
    vec_sub_ab(&d, &v, &p->swing_target_moby->pos);
    vec_set_length_us(&d, &d, p->swing_length);
    vec_add_ba(&v, &p->swing_target_moby->pos, &d);
    vec_sub_ab(&p->vel, &v, &w);
    old = p->swing_length;
    game_spring(&p->swing_length, &p->unk_15F8, p->swing_rest_length, p->swing_rope_spring_k, p->swing_rope_damping, p->damage);
    len = p->swing_length - old;
    if (p->swing_length < vec_length_us(&d)) {
        vec_set_length_us(&d, &d, len);
        vec_add_ab(&p->pos, &p->pos, &d);
    }
    if (p->swing_entry_push != 0 && above != 0) {
        k = 0.233333349228f;
        s = vec_length_xy_us(&p->vel);
        if (s < k) {
            f32 z = 0.0f;
            game_spring(&s, &p->unk_1604, k, 0.0469999983907f, 0.300000011921f, z);
            v.x = fast_cos_us(p->swing_yaw) * p->unk_1604;
            v.y = fast_sin_us(p->swing_yaw) * p->unk_1604;
            v.z = z;
            vec_add_ba(&p->vel, &p->vel, &v);
        }
    }
    if (p->swing_hooked == 0 || p->air_frames == 0) {
        return;
    }
    if ((vz < 0.0f && 0.0f < p->vel.z) || p->swing_anim_dir != 0) {
        t = sqrt_asm(p->swing_rest_length / p->swing_gravity) * 3.1415927f;
        p->swing_entry_push = 0;
        if (p->swing_anim_dir != 0) {
            hit = p->swing_anim_dir == 1;
        } else {
            v = p->outside_push;
            hit = 0.0f < hero_forward_component_mp(p, &v);
        }
        if (hit) {
            if (p->body_moby->cur_seq != 0x2D) {
                hero_anim_set_mp(p, 0x2D, 6, 0, 17.0f);
                p->swing_anim_dir = 1;
            } else if (p->body_moby->prev_seq == p->body_moby->cur_seq) {
                hero_anim_speed_to_frame_mp(p, 42.0f, t, 0.5f, -1.0f);
                p->swing_anim_dir = 0;
            }
        } else {
            if (p->body_moby->cur_seq != 0x2D) {
                hero_anim_set_mp(p, 0x2D, 0x15, 0, 9.0f);
                p->swing_anim_dir = 2;
            } else if (p->body_moby->prev_seq == p->body_moby->cur_seq) {
                hero_anim_speed_to_frame_mp(p, 12.0f, t, 0.5f, -1.0f);
                p->swing_anim_dir = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_0064AC00 */
