#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_state_swing_mp.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0064D4A8 */
#include "vu0.h"


extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_spring(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern void hero_stick_move_mp(void *, s32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance_xy(void *, void *);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern f32 approach_float(f32 *, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 vec_length_xy(void *);
extern f32 hero_forward_component_mp(void *, void *);
extern void hero_anim_speed_to_frame_mp(void *, f32, f32, f32, f32);

/* State handler for swinging from a target moby: turns and tilts the hero towards it, lets the
   stick pump the swing, keeps him on the rope length, which springs towards its set value, and
   picks the swing animation at each turn of the arc. */
void hero_state_swing_mp(HeroStateSwingView *ratchet)
{
    vu0_v4 to_anchor;
    vu0_v4 aim_angles;
    f32 rot[16] __attribute__((aligned(16)));
    f32 inv[16] __attribute__((aligned(16)));
    vu0_v4 e;
    vu0_v4 v;
    vu0_v4 d;
    vu0_v4 w;
    f32 length_change;
    f32 previous_length;
    f32 speed;
    f32 previous_vz;
    f32 a;
    f32 k;

    f32 s;
    f32 half_period;
    s32 below_anchor;
    s32 forward;

    if (ratchet->anim_flags & 2) {
        if (ratchet->body_moby->cur_seq == 0x2C) {
            hero_anim_set_mp(ratchet, 0x2D, 10, 0, 10.0f);
            ratchet->anim_speed = 0.300000012f;
        }
    }
    previous_vz = ratchet->vel.z;
    if (ratchet->swing_target_moby == 0 || ratchet->swing_target_moby->unk_68 == 0) {
        return;
    }
    if (ratchet->swing_target_moby->unk_68->unk_34 != 0) {
        f32 h = ratchet->swing_target_moby->unk_F8;
        if (90.0f < angle_between(h, ratchet->rot.z)) {
            h = angle_add(h, 3.14159274f);
        }
        angle_spring(&ratchet->swing_yaw, &ratchet->unk_1608, h, 0.0288000014f, 0.432000041f, 0.0f, 0);
    }
    ratchet->move_yaw = ratchet->swing_yaw;
    hero_turn_towards_mp(ratchet, 0, 0.0288000014f, 0.432000041f, 0.0942477882f);

    vec_sub_ba(&to_anchor, &ratchet->swing_target_moby->pos, &ratchet->pos);
    vec_set_length(&to_anchor, &to_anchor, 1.0f);
    if (to_anchor.z < 0.230000004f) {
        to_anchor.z = 0.230000004f;
    }
    qzero(&e);
    e.z = ratchet->rot.z;
    matrix_from_angles(rot, &e);
    matrix_transpose_rotation(inv, rot);
    below_anchor = 1;
    vec4_transform(&to_anchor, &to_anchor, inv);
    aim_angles.x = -fast_atan2(sqrt_asm(to_anchor.x * to_anchor.x + to_anchor.z * to_anchor.z), to_anchor.y);
    aim_angles.y = fast_atan2(to_anchor.z, to_anchor.x);
    angle_spring(&ratchet->rot.y, &ratchet->rotv.y, aim_angles.y, 0.0576000027f, 0.288000017f, 0.191986233f, 0);
    angle_spring(&ratchet->rot.x, &ratchet->rotv.x, aim_angles.x, 0.0576000027f, 0.288000017f, 0.191986233f, 0);
    if (!(ratchet->pos.z < ratchet->swing_target_moby->pos.z)) {
        below_anchor = 0;
    }
    if (ratchet->swing_hooked != 0) {
        if (below_anchor != 0 && ratchet->state_timer >= 0x22) {
            if (0.25f < ratchet->stick_mag) {
                f32 k;
                hero_stick_move_mp(ratchet, 0, 1.0f);
                k = ratchet->stick_mag * 0.00420000032f;
                if (0.100000009f < k) {
                    k = 0.100000009f;
                }
                v.x = fast_cos(ratchet->move_yaw) * k;
                v.y = fast_sin(ratchet->move_yaw) * k;
                v.z = 0.0f;
                vec_add_ab(&ratchet->vel, &ratchet->vel, &v);
            }
        }
        if (ratchet->swing_hooked != 0) {
            if (vec_distance_xy(&ratchet->pos, &ratchet->swing_target_moby->pos) < ratchet->swing_rest_length * 1.57000005f || 1.5f < ratchet->ground_distance) {
                hero_apply_gravity_mp(ratchet, &ratchet->vel, &ratchet->outside_push, 0.0160000008f);
                if (ratchet->swing_entry_push != 0) {
                    if (0.0f < hero_up_component_mp((u8 *)ratchet, (f32 *)&ratchet->vel)) {
                        vec_sub_ab(&v, &ratchet->pos, &ratchet->swing_target_moby->pos);
                        hero_apply_gravity_mp(ratchet, &ratchet->vel, &ratchet->vel, 0.0228000004f);
                    }
                }
            }
            {
                f32 g = vec_length(&ratchet->vel) * 0.000300000014f;
                vec_scale(&v, &ratchet->vel, -1.0f);
                vec_set_length(&v, &v, g);
                vec_add_ab(&ratchet->vel, &ratchet->vel, &v);
            }
        }
    }
    if (ratchet->swing_target_moby != 0) {
        SwingTargetData *m = ratchet->swing_target_moby->unk_68;
        if (m != 0) {
            speed = vec_length(&ratchet->vel);
            if (m->target < speed) {
                approach_float(&speed, m->target, 0.00600000005f);
                vec_set_length(&ratchet->vel, &ratchet->vel, speed);
            }
        }
    }
    k = 0.150000006f;
    a = angle_add(ratchet->rot.z, -1.57079637f);
    w.x = fast_cos(a) * k;
    w.y = fast_sin(a) * k;
    w.z = 0.0f;
    vec_add_ba(&w, &w, &ratchet->pos);
    vec_add_ab(&v, &w, &ratchet->vel);
    vec_sub_ab(&d, &v, &ratchet->swing_target_moby->pos);
    vec_set_length(&d, &d, ratchet->swing_length);
    vec_add_ba(&v, &ratchet->swing_target_moby->pos, &d);
    vec_sub_ab(&ratchet->vel, &v, &w);
    previous_length = ratchet->swing_length;
    game_spring(&ratchet->swing_length, &ratchet->unk_15F8, ratchet->swing_rest_length, ratchet->swing_rope_spring_k, ratchet->swing_rope_damping, ratchet->damage);
    length_change = ratchet->swing_length - previous_length;
    if (ratchet->swing_length < vec_length(&d)) {
        vec_set_length(&d, &d, length_change);
        vec_add_ab(&ratchet->pos, &ratchet->pos, &d);
    }
    if (ratchet->swing_entry_push != 0 && below_anchor != 0) {
        k = 0.280000031f;
        s = vec_length_xy(&ratchet->vel);
        if (s < k) {
            f32 z = 0.0f;
            game_spring(&s, &ratchet->unk_1604, k, 0.0676800013f, 0.432000041f, z);
            v.x = fast_cos(ratchet->swing_yaw) * ratchet->unk_1604;
            v.y = fast_sin(ratchet->swing_yaw) * ratchet->unk_1604;
            v.z = z;
            vec_add_ba(&ratchet->vel, &ratchet->vel, &v);
        }
    }
    if (ratchet->swing_hooked == 0 || ratchet->air_frames == 0) {
        return;
    }
    if (!(previous_vz < 0.0f && 0.0f < ratchet->vel.z) && ratchet->swing_anim_dir == 0) {
        return;
    }
    half_period = sqrt_asm(ratchet->swing_rest_length / ratchet->swing_gravity) * 3.14159274f;
    ratchet->swing_entry_push = 0;
    if (ratchet->swing_anim_dir != 0) {
        forward = ratchet->swing_anim_dir == 1;
    } else {
        v = ratchet->outside_push;
        forward = 0.0f < hero_forward_component_mp(ratchet, &v);
    }
    if (forward) {
        if (ratchet->body_moby->cur_seq != 0x2D) {
            hero_anim_set_mp(ratchet, 0x2D, 6, 0, 14.0f);
            ratchet->swing_anim_dir = 1;
        } else if (ratchet->body_moby->prev_seq == ratchet->body_moby->cur_seq) {
            hero_anim_speed_to_frame_mp(ratchet, 42.0f, half_period, 0.5f, -1.0f);
            ratchet->swing_anim_dir = 0;
        }
    } else {
        if (ratchet->body_moby->cur_seq != 0x2D) {
            hero_anim_set_mp(ratchet, 0x2D, 0x15, 0, 7.0f);
            ratchet->swing_anim_dir = 2;
        } else if (ratchet->body_moby->prev_seq == ratchet->body_moby->cur_seq) {
            hero_anim_speed_to_frame_mp(ratchet, 12.0f, half_period, 0.5f, -1.0f);
            ratchet->swing_anim_dir = 0;
        }
    }
}
/* localdecomp:end func_L39_0064D4A8 */

/* localdecomp:start func_L39_0064DCF0 */
#include "vu0.h"


extern struct HeroAttackRow hero_attack_table[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;

extern f32 hero_flat_length_mp(void *, void *);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_auto_aim_mp(void *, f32, f32, f32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern s32 rumble_start_id(s32, s32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);

/* State handler for hero state 0x14, a leaping melee attack: lunges towards the target or along
   the facing, damages what is in front, shakes the pad and, with the upgraded weapon, starts an
   extra effect at frame 25.7. Then drives the rise and the fall by the state timer. */
void hero_state_jump_attack_mp(HeroMp *ratchet)
{
    s32 full_speed;
    f32 target_distance;
    f32 rise_speed;
    s32 state_time;
    f32 max_fall;
    s32 rise_frames;
    s32 fall_start;

    if (ratchet->anim_changing != 0 || ratchet->anim_frame < (f32)hero_attack_table[ratchet->attack_record].end) {
        ratchet->unk_469 = 2;
    }
    ratchet->target_speed = 0.0f;
    full_speed = 0;
    if ((ratchet->unk_370 & 0xFFFF0000000000) != 0 || ratchet->unk_379 != 0 || 4.0f < ratchet->ground_distance) {
        full_speed = 1;
    }
    if (ratchet->unk_1064 != 0) {
        {
            u8 tmp[16] __attribute__((aligned(16)));
            u8 v[16] __attribute__((aligned(16)));

            vec_sub_ab(tmp, ratchet->unk_1064 + 0x10, ratchet->unk_A0);
            target_distance = hero_flat_length_mp(ratchet, tmp);
            if ((2.0f < target_distance && target_distance < 5.0f) || full_speed) {
                ratchet->target_speed = 0.09f;
            }
            hero_approach_speed_mp(ratchet, 0.0100000007f, 0.0100000007f);
            vec_set_length(v, ratchet->unk_20, ratchet->ground_speed);
            hero_set_flat_length_mp(ratchet, ratchet->dir, ratchet->dir, 0.0f);
            vec_add_ab(ratchet->dir, ratchet->dir, v);
        }
    } else {
        if (full_speed && ratchet->state_timer < 0x3A) {
            ratchet->target_speed = 0.09f;
        }
        hero_approach_speed_mp(ratchet, 0.006f, 0.006f);
        hero_set_flat_length_mp(ratchet, ratchet->dir, ratchet->dir, ratchet->ground_speed);
    }
    if (ratchet->heading_locked != 0 || ratchet->unk_1064 != 0) {
        ratchet->move_yaw = ratchet->attack_target_yaw;
        ratchet->move_dir = ratchet->attack_dir;
        hero_turn_towards_mp(ratchet, 0, 0.0720000044f, 0.288000017f, 0.3385939f);
    } else if (ratchet->anim_frame < 25.0f) {
        hero_auto_aim_mp(ratchet, 8.0f, 1.04719758f, 1.04719758f);
    }
    rise_speed = 0.15400001406669617f;
    if (2.25f < ratchet->ground_distance) {
        rise_speed = 0.07700000703334808f;
    } else if (1.8f < ratchet->ground_distance) {
        rise_speed = 0.10780000686645508f;
    }
    if (ratchet->anim_changing == 0 && 23.5f < ratchet->anim_frame && ratchet->unk_148 < 0.0f && ratchet->air_frames != 0) {
        {
            u8 pos[16] __attribute__((aligned(16)));
            u8 v[16] __attribute__((aligned(16)));
            HeroStateJumpAttackDamageRecord hit;

            *(vu0_q *)pos = *(vu0_q *)ratchet->unk_A0;
            hero_raise_along_up(ratchet, pos, pos, -0.5f);
            vec_set_length(v, ratchet->unk_20, 2.0f);
            damage_info_fill(&hit, ratchet->body_moby, 0x10000, 2.0f, v);
            hit.unk_0C = 5627.9248f;
            hit.unk_19 = 1;
            hit.unk_1A = 0x47;
            hit.unk_18 = 0;
            ball_damage(pos, 0x10, ratchet->body_moby, &hit, 0.4f);
        }
    }
    if (hero_anim_passed_frame_mp(ratchet, 25.7f) != 0) {
        u16 bits;

        rumble_start_id(0x19, ratchet->unk_2534);
        ratchet->timer = 0x2A;
        {
            u8 *q = &ratchet->unk_1A40;

            if (*q == 0) {
                bits = 0;
            } else {
                HeroUpdateStateHeroValueDecodeBuffer buf;
                u32 a;
                u32 b;
                s32 n;
                s32 kk;
                s32 m;
                s32 i;
                u8 *dd;

                n = *q;
                kk = ((u32)q - n) & 7;
                m = n + 1;
                dd = buf.b;
                for (i = 0; i < 24; i += 3) {
                    *dd++ = hero_weapon_bits_decode_table[((kk + i) & 7) * 209 + m];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                bits = buf.h[2];
            }
        }
        if ((s16)bits < 0) {
            ratchet->own_camera->unk_40 = 0.1f;
            ratchet->own_camera->unk_48 = 0x19;
            ratchet->own_camera->unk_2C = 0;
            {
                u8 *q = &ratchet->unk_319;
                s16 v = 0x1D;
                u8 *hk = q;
                HeroUpdateStateHeroValueDecodeBuffer buf;
                u32 key;
                s32 kk;
                s32 m;
                s32 i;
                s32 t;
                u8 *dd;

                if (*q == 0) {
                    *q = ++hero_value_decode_table[0];
                } else {
                    t = *q;
                    *q = hero_value_spare_handle[0];
                    hero_value_spare_handle[0] = t;
                }
                key = ((u32 *)hero_value_decode_table)[((u32)hk * mp_menu_frame_count) % 510];
                kk = ((u32)q - *q) & 7;
                buf.h[2] = v;
                buf.w[0] = (u32)q ^ key;
                buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
                m = *q + 1;
                dd = buf.b;
                for (i = 0; i < 24; i += 3) {
                    hero_value_decode_table[m + ((kk + i) & 7) * 255] = *dd++;
                }
            }
        }
    }
    state_time = ratchet->state_timer;
    rise_frames = 7;
    fall_start = 12;
    if (state_time < rise_frames) {
        f32 f;

        f = hero_up_component_mp((u8 *)ratchet, (f32 *)ratchet->dir);
        approach_float(&f, rise_speed, 0.0600000024f);
        hero_set_up_component_mp(ratchet, ratchet->dir, ratchet->dir, f);
    } else if (state_time > fall_start) {
        hero_apply_gravity_mp(ratchet, ratchet->dir, ratchet->dir, 0.052f);
        if (hero_up_component_mp((u8 *)ratchet, (f32 *)ratchet->dir) < 0.0f) {
            ratchet->unk_1080 = 1.0f;
        }
        max_fall = -0.740000069f;
        if (hero_up_component_mp((u8 *)ratchet, (f32 *)ratchet->dir) < max_fall) {
            hero_set_up_component_mp(ratchet, ratchet->dir, ratchet->dir, max_fall);
        }
    }
}
/* localdecomp:end func_L39_0064DCF0 */
