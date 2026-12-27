#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/enemies_types.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x10];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x3D];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x25];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u8 unk_96[0x12];
    /* 0xA8 */ u8 unk_A8;
} O;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 unk_10;
    u8 state;
    u8 pad21[0x3];
    u8 *unk_24;
    u8 pad28[0x1B];
    u8 unk_43;
    u8 pad44[0x1C];
    u8 unk_60;
    u8 pad61[0x7];
    void *unk_68;
    u8 pad6C[0x29];
    u8 state2;
    u8 pad96[0x2];
    s32 unk_98;
    u8 pad9C[0x24];
    vu0_v4 unk_C0;
    f32 unk_D0;
    f32 unk_D4;
    u8 padD8[0x1C];
    f32 angle;
    f32 angle2;
} AO;
typedef struct {
    u8 pad0[0x30];
    f32 unk_30;
    u8 pad34[0x32];
    s16 point_count;
    u8 pad68[0x3C];
    f32 unk_A4;
    s32 unk_A8;
    u8 padAC[0x78];
    u8 rate;
    u8 pad125[0xF];
    s32 unk_134;
    u8 pad138[0x28];
    u8 unk_160;
    u8 pad161[0xBF];
    vu0_v4 unk_220;
    s32 unk_230;
    s16 unk_234;
    u8 pad236[0x6E];
    f32 unk_2A4;
    f32 unk_2A8;
    u8 pad2AC[0x18];
    f32 unk_2C4;
    u8 pad2C8[0x20];
    f32 unk_2E8;
    f32 unk_2EC;
    s32 unk_2F0;
    s16 unk_2F4;
    s16 unk_2F6;
    s32 unk_2F8;
    f32 unk_2FC;
    vu0_v4 unk_300;
    u8 pad310[0x8];
    f32 unk_318;
    u8 pad31C[0xC];
    f32 unk_328;
    u8 pad32C[0x4];
    s16 timer;
    s16 unk_332;
    s32 sound;
    s32 sound2;
    f32 unk_33C;
    s32 unk_340;
    s32 unk_344;
    s32 unk_348;
    s32 unk_34C;
    u8 pad350[0x4];
    s32 unk_354;
    s32 unk_358;
} AP;
typedef struct {
    /* 0x00 */ s32 n;
    /* 0x04 */ s32 unk_04[3];
} Q16;

/* localdecomp:start func_L01_003ADAC0 */
extern s32 carrier_pre_update(O *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_change_state(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern void walker_move_by(void *, void *);
extern void angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern f32 dist2_xy(void *, void *);
extern s32 enemy_knockback_update(void *, void *);
extern void carrier_fire_shot_us(u8 *, void *);
extern void carrier_update_visuals_us(CarrierUpdateView *);
extern void carrier_destroy(void *);
extern void moby_points_smoke_and_explode(void *o, s32 n, s32 *arr, f32 sc);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 cosine_ease_us(f32, f32, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void approach_eased_speed_us(void *, f32, f32, f32, f32);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern u8 sound_slots_base_us[];
extern u8 hero_position_us[];
extern u8 D_001426E1[];
extern s32 D_001D545C_sda_003ADAC0;
__asm__(".extern D_001D545C_sda_003ADAC0, 4");
extern s32 D_001DE560_sda;
__asm__(".extern D_001DE560_sda, 4");
extern struct Hero D_001A4BE0_3AF290;
extern Q16 *D_L01_0021F740_3AF290[];

/* Update for an armed carrier moby (probably a Tyhrranoid vehicle) with a pilot and riders:
   sub-state picks when to move along its paths or attack, and the state handles rising, driving,
   turning to the target, swinging a sustained shot, firing bursts and dying. */
void carrier_update_us(AO *o) {
    AP *p = o->unk_68;
    vu0_v4 a, b, c, d, e;
    Q16 *q, *q11, *q12;
    u8 *k, *m;
    s32 h6, i, t, t1, t2, t3, t4, t5, r, u;
    u8 bb;
    f32 f20, f21, f, fa, fn;

    if (carrier_pre_update((O *)o) != 0) return;
    i = p->sound;
    if (i == -1 || ((struct SoundSlot *)(m = sound_slots_base_us + (i << 7)))->owner != o || m[0xD0] == 0)
        p->sound = moby_play_sound_us(1, 4, o);
    switch (o->state2) {
    case 0:
        if (o->state == 0xD) break;
        if (moby_substate_entered(o) != 0 || o->state == 3) {
            if (o->state != 0xB) moby_set_state(o, 2, -1);
        }
        u = p->unk_2F0;
        if (u != -1 && p->unk_2F4 == 0) {
            if (o->state == 9) break;
            if (point_in_shape_group(hero_position_us, u) == 0) break;
            if (D_001D545C_sda_003ADAC0 == 1 && D_001426E1[0] == 0) break;
            p->unk_A8 &= ~0x400;
            moby_set_state(o, 9, -1);
            break;
        }
        if (p->unk_234 != 1 && p->unk_358 == 0) break;
        p->unk_A8 &= ~0x400;
        if (p->unk_348 != -1) moby_set_state(o, 1, 2);
        else moby_set_state(o, 1, 1);
        break;
    case 1:
        if (o->state == 0xD) break;
        if (moby_substate_entered(o) != 0 || o->state == 1) {
            moby_set_state(o, 4, -1);
            if (p->unk_340 != -1 && p->unk_2F4 == 0) moby_set_state(o, 0xC, -1);
        }
        if (p->unk_358 != 0 && p->unk_234 != 1)
            enemy_find_target(o, -1, 0, 0, 0, 0, 1, 0, 0, 0, 100.0f, 10.0f, 1.0f);
        if (p->unk_234 == 1) {
            if (o->state == 0xC) break;
            if (vec_distance_xy_us(&o->unk_10, &p->unk_220) < 10.0f) {
                moby_change_state(o, 7, -1);
                break;
            }
            if (o->state == 5) {
                moby_set_state(o, 6, -1);
                break;
            }
            if (o->state == 8) moby_set_state(o, 1, 0);
            break;
        }
        if (o->state == 4 || o->state == 5 || o->state == 8) moby_set_state(o, 1, 0);
        break;
    case 2:
        if (o->state == 0xD) break;
        if (moby_substate_entered(o) != 0 || o->state == 1) moby_change_state(o, 6, -1);
        if (p->unk_348 != -1 && p->unk_354 == -1) {
            a.x = fast_cos_us(fast_atan2_us(p->unk_220.x - o->unk_10.x, p->unk_220.y - o->unk_10.y));
            a.y = fast_sin_us(fast_atan2_us(p->unk_220.x - o->unk_10.x, p->unk_220.y - o->unk_10.y));
            f20 = o->unk_D0 * a.x + o->unk_D4 * a.y;
            a.z = 0.0f;
            if (p->unk_34C != 0) f20 = -f20;
            f21 = a.z;
            q = D_L01_0021F740_3AF290[p->unk_348];
            k = (u8 *)(q + 1);
            if (!(f21 < f20)) k += (q->n - 1) * 16;
            b = *(vu0_v4 *)k;
            vec_sub_ba(&b, &b, &o->unk_10);
            if (p->unk_A4 < vec_length_us(&b)) {
                fa = f20 / vec_length_us(&a);
                if (!(f21 < f20)) fa = -fa;
                approach_eased_speed_us(&p->unk_33C, fa, 0.027777778f, 0.027777778f, 0.5f);
                vec_set_length_us(&b, &b, p->unk_33C);
                c = o->unk_10;
                walker_move_by(o, &b);
                vec_sub_ba(&c, &o->unk_10, &c);
                vec_add_ab(&p->unk_300, &p->unk_300, &c);
            }
            angle_approach(&o->angle2, &p->rate, p->unk_328, 0.027777778f, 0.027777778f, 1.6666667f, 0);
            if (angle_between_us(o->angle2, p->unk_328) < 0.034906585f) {
                if (vec3_dot_us(&o->unk_C0, &a) < 0.0f)
                    damage_queue_add_unpushed(o, 0, 0x10000, &o->unk_10, 500.0f);
            }
        }
        if (p->unk_358 != 0 && p->unk_234 != 1)
            enemy_find_target(o, -1, 0, 0, 0, 0, 1, 0, 0, 0, 100.0f, 10.0f, 1.0f);
        if (p->unk_234 == 1) {
            if (o->state != 0xC) {
                if (vec_distance_xy_us(&o->unk_10, &p->unk_220) < 10.0f) {
                    moby_change_state(o, 7, -1);
                    break;
                }
                if (o->state == 5) {
                    moby_set_state(o, 6, -1);
                    break;
                }
                if (o->state != 8) break;
                moby_set_state(o, 1, 0);
                break;
            }
        }
        if (o->state == 4 || o->state == 5 || o->state == 8) moby_set_state(o, 1, 0);
        break;
    }
    switch (o->state) {
    case 2:
        if (o->unk_43 != 1) moby_anim_blend_us(o, 1, 0, 10);
        if (!(o->unk_60 & 2)) break;
        moby_set_state(o, 3, -1);
        break;
    case 11:
        if (moby_state_entered(o) != 0) {
            p->unk_A8 |= 0x400;
            if (o->unk_43 != 1) moby_anim_blend_us(o, 1, 0, 10);
        }
        if (walker_follow_path_by_index(o, p->unk_344) == 0) break;
        q11 = D_L01_0021F740_3AF290[p->unk_344];
        f20 = vec_distance_xy_us(&o->unk_10, q11 + 1);
        if (vec_distance_xy_us(&o->unk_10, q11 + q11->n) < f20) walker_set_path(o, q11, 0, q11->n - 1);
        else walker_set_path(o, q11, q11->n - 1, 0);
        break;
    case 4:
        if (moby_state_entered(o) != 0) {
            if (o->unk_43 != 1) moby_anim_blend_us(o, 1, 0, 10);
            walker_set_params(o, 0.0016666667f, 0.06666667f, 0.0008726647f, 0.029088823f);
        }
        walker_turn_towards(o, fast_atan2_us(p->unk_220.x - o->unk_10.x, p->unk_220.y - o->unk_10.y));
        if (angle_between_us(o->angle2, fast_atan2_us(p->unk_220.x - o->unk_10.x, p->unk_220.y - o->unk_10.y)) < 0.017453292f)
            moby_set_state(o, 5, -1);
        break;
    case 12:
        if (moby_state_entered(o) != 0) {
            p->unk_A8 |= 0x400;
            if (o->unk_43 != 1) moby_anim_blend_us(o, 1, 0, 10);
            if (p->unk_134 == 0) {
                q12 = D_L01_0021F740_3AF290[p->unk_340];
                f20 = vec_distance_xy_us(&o->unk_10, q12 + 1);
                if (vec_distance_xy_us(&o->unk_10, q12 + q12->n) < f20) walker_set_path(o, q12, 0, 0);
                else walker_set_path(o, q12, q12->n - 1, 0);
            }
        }
        if (walker_follow_path_by_index(o, p->unk_340) != 0) {
            p->unk_2F4 = 1;
            moby_set_state(o, 1, -1);
        }
        break;
    case 6:
        r = moby_state_entered(o);
        if (r != 0) {
            if (o->unk_43 != 0) moby_anim_blend_us(o, 0, 0, 10);
            p->timer = 10;
            p->unk_332 = 20;
            p->unk_300 = p->unk_220;
            p->unk_2E8 = -2.0f;
            p->unk_2EC = -0.2617994f;
            p->unk_2F8 = 330;
            p->unk_2FC = 0.003030303f;
            p->unk_2F6 = 1;
            t1 = p->sound2;
            if (t1 == -1 || ((struct SoundSlot *)(m = sound_slots_base_us + (t1 << 7)))->owner != o || m[0xD0] == 0)
                p->sound2 = moby_play_sound_us(0, 4, o);
        }
        d = (vu0_v4){0.0f, 0.0f, 1.0f, 0.0f};
        f21 = (f32)p->unk_2F8 * p->unk_2FC;
        moby_point_position_us(o, 0, &a);
        if (p->unk_358 == 0) {
            vec_sub_ab(&b, &p->unk_300, &a);
        } else {
            f = fast_atan2_us(o->unk_C0.x, o->unk_C0.y);
            b.x = fast_cos_us(f) * p->unk_2C4;
            f = fast_atan2_us(o->unk_C0.x, o->unk_C0.y);
            b.y = fast_sin_us(f) * p->unk_2C4;
            b.z = 0.0f;
            vec_add_ba(&p->unk_300, &b, &o->unk_10);
        }
        if (p->unk_2C4 < vec_length_us(&b)) {
            vec_set_length_us(&b, &b, p->unk_2C4);
            vec_add_ba(&b, &b, &o->unk_10);
            b.z = p->unk_300.z;
            b.z = raycast_down_height_us(&b, 0, 0, 0.5f);
            vec_sub_ba(&b, &b, &o->unk_10);
        }
        f = vec_length_us(&b);
        vec_set_length_us(&b, &b, f + p->unk_2E8);
        vec_add_ba(&c, &o->unk_10, &b);
        c.z = p->unk_300.z;
        c.z = raycast_down_height_us(&c, 0, 0, 0.5f);
        vec_sub_ab(&c, &c, &o->unk_10);
        vec_rotate_axis_us(&c, &c, &d, p->unk_2EC);
        e = c;
        vec_add_ba(&e, &e, &o->unk_10);
        vec_set_length_us(&c, &c, 0.5833334f);
        f = fast_atan2_us(vec_distance_xy_us(&e, &a), a.z - e.z);
        f20 = angle_sub_us(f, o->angle);
        f = angle_sub_us(fast_atan2_us(e.x - a.x, e.y - a.y), o->angle2);
        if (1.5707964f < f20) f20 = 1.5707964f;
        else if (f20 < 0.0f) f20 = 0.0f;
        if (1.5707964f < f) f = 1.5707964f;
        else if (f < -1.5707964f) f = -1.5707964f;
        p->unk_2A4 = f20;
        p->unk_2A8 = f;
        if (timer_tick_us(&p->unk_2F8) != 0) {
            t2 = p->sound2;
            if (t2 != -1 && ((struct SoundSlot *)(m = sound_slots_base_us + (t2 << 7)))->owner == o && m[0xD0] != 0)
                sound_stop_us(t2);
            p->sound2 = -1;
            moby_set_state(o, 8, -1);
        } else {
            f = cosine_ease_us(8.0f, -2.0f, f21);
            h6 = p->unk_2F6;
            fn = p->unk_2EC + (f32)h6 * 0.005f;
            p->unk_2E8 = f;
            p->unk_2EC = fn;
            if (0.2617994f < fabs_asm(fn)) p->unk_2F6 = -h6;
        }
        if (timer_tick_short_us(&p->unk_332) == 0) break;
        carrier_fire_shot_us((u8 *)o, 0);
        p->unk_332 = 5;
        break;
    case 7:
        if (moby_state_entered(o) != 0) {
            if (o->unk_43 != 0) moby_anim_blend_us(o, 0, 0, 10);
            p->timer = 10;
            p->unk_332 = 5;
            t3 = p->sound2;
            if (t3 == -1 || ((struct SoundSlot *)(m = sound_slots_base_us + (t3 << 7)))->owner != o || m[0xD0] == 0)
                p->sound2 = moby_play_sound_us(0, 4, o);
        }
        if (dist2_xy(&o->unk_10, &p->unk_220) < 81.0f) {
            walker_set_params(o, 0.0016666667f, 0.06666667f, 0.019392548f, 1.1635529f);
            if (p->unk_230 == (s32)D_001A4BE0_3AF290.body_moby) {
                vec_scale_us(&a, &D_001A4BE0_3AF290.vel, 10.0f);
                vec_add_ab(&p->unk_220, &D_001A4BE0_3AF290.pos, &a);
            }
        } else {
            walker_set_params(o, 0.0016666667f, 0.06666667f, 0.004848137f, 0.29088822f);
        }
        if (p->unk_348 == -1)
            walker_turn_towards(o, fast_atan2_us(p->unk_220.x - o->unk_10.x, p->unk_220.y - o->unk_10.y));
        moby_point_position_us(o, 0, &a);
        f20 = angle_sub_us(fast_atan2_us(vec_distance_xy_us(&p->unk_220, &a), a.z - p->unk_220.z), o->angle);
        f = angle_sub_us(fast_atan2_us(p->unk_220.x - a.x, p->unk_220.y - a.y), o->angle2);
        p->unk_2A4 = f20;
        p->unk_2A8 = f;
        if (timer_tick_short_us(&p->unk_332) == 0) break;
        carrier_fire_shot_us((u8 *)o, (void *)1);
        p->unk_332 = 5;
        if (p->timer-- > 0) break;
        t4 = p->sound2;
        if (t4 != -1 && ((struct SoundSlot *)(m = sound_slots_base_us + (t4 << 7)))->owner == o && m[0xD0] != 0)
            sound_stop_us(t4);
        p->sound2 = -1;
        moby_set_state(o, 8, -1);
        break;
    case 9:
        if (moby_state_entered(o) != 0) p->unk_332 = 60;
        if (timer_tick_short_us(&p->unk_332) != 0) {
            o->unk_98 = *(s32 *)&((struct Moby *)o->unk_24)->position.x;
            p->unk_2F4 = 1;
            moby_set_state(o, 10, -1);
        } else {
            o->unk_10.z = cosine_ease_us(p->unk_318 + 5.0f, p->unk_318, (f32)p->unk_332 / 60.0f);
        }
        break;
    case 13:
        if (moby_state_entered(o) != 0) moby_play_sound_us(3, 0, o);
        r = enemy_knockback_update(o, (u8 *)p + 0x160);
        t5 = p->sound2;
        if (t5 != -1) {
            if (((struct SoundSlot *)(m = sound_slots_base_us + (t5 << 7)))->owner == o && m[0xD0] != 0)
                sound_stop_us(t5);
            p->sound2 = -1;
        }
        if ((r & 1) || p->unk_30 <= 0.0f) {
            carrier_destroy(o);
            return;
        }
        if (r & 2) moby_set_state(o, 1, o->state2);
        break;
    }
    if (o->state2 != 0) moby_points_smoke_and_explode(o, p->point_count, &D_001DE560_sda, 1.0f);
    carrier_update_visuals_us((CarrierUpdateView *)o);
}
/* localdecomp:end func_L01_003ADAC0 */
