#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/mp_match.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L40_00434240 */


__asm__(".extern D_L40_002417C0, 16");
extern struct MpMatchSettings *D_L40_002417C0;
extern s32 *D_L40_002412A0;
extern u8 scramble_table_us[];
extern u8 scramble_spare_key_us[];
__asm__(".extern D_L40_00248048, 16");
extern u32 scramble_key_multiplier_us;

extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 trigger_linked_light_enabled(void *);
extern void moby_remove_us(void *);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern struct MpHero *hero_local_get_us(s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 moby_state_entered(void *);
extern void draw_callback2_add(void *, void *);
extern f32 approach_float_us(void *, f32, f32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern f32 angle_sub_us(f32, f32);
extern void recharge_station_draw(u8 *);

static inline u8 Gt(f32 a, f32 b) {
    return (u8)(a > b);
}

static inline u8 Ne(f32 a, f32 b) {
    return (u8)(a != b);
}

static inline f32 SfGet(u8 *q) {
    RechargeStationUpdateView buf;
    s32 n, k, m, i;
    u8 *d;
    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = scramble_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
    return buf.f[1];
}

static inline void SfSet(u8 *q, f32 v) {
    u8 *hk = q;
    RechargeStationUpdateView buf;
    u32 key;
    s32 k, m, j, tt;
    u8 *d;
    if (*q == 0) {
        *q = ++scramble_table_us[0];
    } else {
        tt = *q;
        *q = scramble_spare_key_us[0];
        scramble_spare_key_us[0] = tt;
    }
    key = ((u32 *)scramble_table_us)[((u32)hk * scramble_key_multiplier_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.f[1] = v;
    buf.w[1] ^= key;
    m = *q + 1;
    d = buf.b;
    for (j = 0; j < 40; j += 5) {
        scramble_table_us[m + ((k + j) & 7) * 255] = *d++;
    }
}

/*
 * Update of a recharge pad: removed when the match setting +0x190 is off; state 1 watches the
 * local players standing on it (player +0x2CC is the pad), and for one whose current value (a
 * scrambled float) is under the maximum it sets the current to the maximum, starts its refill
 * delay (+0x2514 = 360), plays a sound and goes to state 2 (a flash drawn by recharge_station_draw
 * until +0.85). Spins its ring.
 * @param moby the pad.
 */
void recharge_station_update_us(struct Moby *a0) {
    struct TriggerLinkedLightEnabledVars *s;
    vu0_v4 vec;
    s32 s5;
    s32 i;

    s = a0->pvar;
    if (a0->state_time < 0x7FFD) {
        a0->state_time += 1;
    }
    vec = *(vu0_v4 *)&a0->position;
    vec.w = 2.0f;
    if (sphere_in_view_mp(&vec, 0, (f32)a0->update_dist) == -1) {
        s->unk_08 = 0;
        return;
    }
    s5 = trigger_linked_light_enabled(a0);
    switch (a0->state) {
    case 0:
        if (D_L40_002417C0->options.base_structures == 0) {
            moby_remove_us(a0);
            return;
        }
        s->player = 0;
        if (s->layer.active == 0) {
            joint_layer_hook(a0, 0, &s->layer);
        }
        moby_set_state(a0, 1, -1);
    case 1:
        if (s->player != 0) {
            if (((struct MpHero *)s->player)->unk_2CC != a0) {
                s->player = 0;
            }
        } else {
            for (i = 0; i < *D_L40_002412A0; i++) {
                struct MpHero *t0 = hero_local_get_us(i);
                s32 ok;
                s32 t4;
                f32 zero;
                if (t0 != 0 && t0->unk_2CC == a0 && t0->air_frames == 0) {
                    f32 fa = SfGet(t0->scrambled);
                    f32 fb = SfGet(t0->health);
                    ok = fb < fa;
                    if ((u8)ok && s5 != 0) {
                        if (s->unk_08 == 0) {
                            s32 arg = 0;
                            s->unk_08 = 1;
                            t4 = (s32)SfGet(t0->scrambled);
                            zero = 0.0f;
                            ok = SfGet(t0->health) != zero;
                            if ((u8)ok) {
                                SfSet(t0->health, (f32)t4);
                                t0->unk_2514 = 360;
                            }
                            s->player = t0;
                            moby_play_sound_mp(arg, 0, a0);
                            moby_set_state(a0, 2, -1);
                            break;
                        }
                    } else {
                        s->unk_08 = 0;
                    }
                } else {
                    s->unk_08 = 0;
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(a0) != 0) {
            s->unk_00 = 0.0f;
        }
        if (s->unk_00 < 0.85f) {
            draw_callback2_add(recharge_station_draw, a0);
            approach_float_us(s, 0.85f, 0.0333333351f);
        } else {
            moby_set_state(a0, 1, -1);
        }
        break;
    }
    if (s5 != 0) {
        s->layer.scale.x = 1.0f;
    } else {
        s->layer.scale.x = 0.0f;
    }
    quat_from_axis_rotation_us(&s->layer.transform, 2, s->angle);
    s->angle = angle_sub_us(s->angle, DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME);
}
/* localdecomp:end func_L40_00434240 */
