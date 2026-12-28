#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/hero_types.h"

extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_0061F020 */

extern s32 coll_hit_moby_mp_us __attribute__((section(".data")));
extern vu0_q coll_hit_point_mp_us[];
extern s32 hero_sequence_forced_pitch_mp(struct HeroAimPitchRecord *, s32, f32 *);
extern f32 angle_add_us(f32, f32);
extern f32 vec_distance_us(void *, void *);
extern s32 hero_probe_forward_mp(struct HeroAimPitchRecord *, s32, f32, f32);
extern s32 moby_is_class_type_9_mp(s32);
extern s32 hero_held_item_mp(void *);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2524];
    /* 0x2524 */ u8 *unk_2524;
} HeroAimPitchUpdateMpData;


/*
 * Sets the pitch at which the hero holds his weapon (+0xDF4, with a sideways value) when the
 * current item aims: from the ground slope, a wall or object ahead, or the hero's own pitch,
 * clamped. One item kind copies the result on to +0xD40 to +0xD88.
 */
void hero_aim_pitch_update_mp_us(struct HeroAimPitchRecord *g) {
    f32 ang;
    f32 tmp;
    f32 f2;
    f32 lim;
    f32 sc;
    s32 sel;
    s32 x1;
    s32 v;

    g->wading = 0;
    {
        AimPitchScrambleBuf buf;
        u8 *p = g->unk_1A17;
        if (*p == 0) {
            x1 = 0;
        } else {
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            u8 *d = buf.b;
            s32 i;
            u32 b;
            for (i = 0; i < 24; i += 3) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)p;
            b = buf.w[1] ^ buf.w[0];
            buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
            x1 = buf.b[4];
        }
    }
    if (x1 == 0) return;
    if (g->timer != 0) return;
    if (g->no_firing != 0) return;
    ang = 0.0f;
    tmp = ang;
    hero_sequence_forced_pitch_mp(g, (((HeroAimPitchUpdateMpData *)g)->unk_2524)[0x43], &tmp);
    if (tmp != ang) return;
    lim = g->wading ? 1.5999999f : 1.3f;
    sc = g->firing ? 0.7f : 0.57f;
    if (g->look_cam_mode == 2) {
        ang = angle_add_us(g->look_cam_pitch, DEG_TO_RAD(10.0f));
        if (ang > DEG_TO_RAD(20.0f)) ang = DEG_TO_RAD(20.0f);
        if (ang < -DEG_TO_RAD(80.0f)) ang = -DEG_TO_RAD(80.0f);
        if (g->unk_1A05 != 0) ang = angle_add_us(ang, -DEG_TO_RAD(9.0f));
    } else {
        if (hero_probe_forward_mp(g, 0, sc, lim)) {
            if (!(g->firing && coll_hit_moby_mp_us && moby_is_class_type_9_mp(coll_hit_moby_mp_us))) {
                ang = vec_distance_us(g->unk_A0, coll_hit_point_mp_us);
                ang = (1.3f - (ang - g->radius)) / 1.3f * 1.25f * -DEG_TO_RAD(70.0f);
                if (ang > -DEG_TO_RAD(30.0f)) ang = -DEG_TO_RAD(30.0f);
                if (ang < -DEG_TO_RAD(70.0f)) ang = -DEG_TO_RAD(70.0f);
            }
            g->wading = 1;
        }
        if (g->look_cam_mode == 1) {
            f32 lo = -DEG_TO_RAD(80.0f);
            f32 hi = DEG_TO_RAD(20.0f);
            if (g->wading == 0 || g->look_cam_pitch < ang) {
                ang = g->look_cam_pitch;
                if (ang > hi) {
                    ang = hi;
                } else if (ang < lo) {
                    ang = lo;
                }
                g->wading = 0;
                v = hero_held_item_mp(g);
                if (g->unk_1A05 != 0) {
                    ang = angle_add_us(ang, -DEG_TO_RAD(6.5f));
                } else {
                    s32 x2;
                    u8 *p = &g->unk_1314[1746];
                    if (*p == 0) {
                        x2 = 0;
                    } else {
                        AimPitchScrambleBuf buf;
                        s32 n = *p;
                        s32 m = n + 1;
                        s32 k = ((s32)p - n) & 7;
                        u8 *d = buf.b;
                        s32 i;
                        for (i = 0; i < 40; i += 5) {
                            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                        }
                        buf.w[0] ^= (u32)p;
                        buf.w[1] ^= buf.w[0];
                        x2 = buf.w[1];
                    }
                    if (x2 == 0) {
                        if ((u32)(v - 3) < 2 || v == 0x13 || v == 0x12) {
                            ang = angle_add_us(ang, DEG_TO_RAD(8.5f));
                        }
                    }
                }
            }
        }
    }
    if (ang == 0.0f) return;
    f2 = 0.0f;
    sel = -1;
    if (g->unk_474 == 2) sel = g->sel;
    if (sel == 4) {
        f2 = ang * -0.00997331f;
        if (f2 > DEG_TO_RAD(40.0f)) f2 = DEG_TO_RAD(40.0f);
    }
    if (g->look_cam_mode == 2) {
        g->unk_E34 = 0.3f;
        g->unk_E38 = 0.9f;
    } else {
        g->unk_E34 = 0.05f;
        g->unk_E38 = 0.3f;
    }
    g->unk_DF4 = ang;
    g->fall_tilt = f2;
    {
        s32 x3;
        AimPitchScrambleBuf buf;
        u8 *p = g->unk_1A17;
        if (*p == 0) {
            x3 = 0;
        } else {
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            u8 *d = buf.b;
            s32 i;
            u32 b;
            for (i = 0; i < 24; i += 3) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)p;
            b = buf.w[1] ^ buf.w[0];
            buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
            x3 = buf.b[4];
        }
        if ((x3 ^ 2) == 0) {
            g->unk_D84 = g->unk_E34;
            g->unk_D88 = g->unk_E38;
            g->unk_D44 = g->unk_DF4;
            g->unk_D40 = g->fall_tilt;
        }
    }
}
/* localdecomp:end func_L39_0061F020 */
