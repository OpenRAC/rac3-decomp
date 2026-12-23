#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

/* localdecomp:start func_L39_006384C0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_006384C0;
typedef union {
    u8 b[16];
    u32 w[2];
} LedgeScrambleBuf;
typedef struct {
    u8 pad0[0xA0];
    V4_006384C0 fA0;
    u8 padB0[0x120 - 0xB0];
    V4_006384C0 f120;
    u8 pad130[0x2DE - 0x130];
    s16 h2DE;
    u8 pad2E0[0x33A - 0x2E0];
    s16 h33A;
    u8 pad33C[0x377 - 0x33C];
    u8 b377;
    u8 pad378[0x19E4 - 0x378];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x2468 - 0x19E7];
    f32 f2468;
    u8 pad246C[0x2524 - 0x246C];
    s32 f2524;
} HeroLedgeGuardView;
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0x20];
    u8 f40[0x10];
} LedgeCollResult;

extern u8 hero_value_decode_table[];
extern LedgeCollResult coll_result;
extern f32 hero_flat_length_mp(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_add_forward_mp(void *, void *, void *, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern void hero_add_up_mp(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern f32 hero_slope_angle_mp(void *, void *);
void hero_scale_velocity_mp(u8 *a0, f32 s);

/* Ledge guard: probes downward a little ahead of the moving hero (at least min_distance away)
   and, when there is no walkable ground there, stops him and returns 1. Returns 0 when he is not
   moving, when ground is found, or when the checks at the top rule it out. */
s32 hero_stop_at_ledge_mp(HeroLedgeGuardView *ratchet, f32 lookahead, f32 min_distance) {

    if (hero_flat_length_mp(ratchet, &ratchet->f120) == 0.0f) {
        return 0;
    }
    if (ratchet->f2468 > 0.5f) {
        u8 *q = &ratchet->b19E6;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            LedgeScrambleBuf buf;
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 mm = n + 1;
            u8 *d = buf.b;
            s32 i;
            u32 x, y;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[mm + ((k + i) & 7) * 255];
            }
            x = buf.w[0] ^ (u32)q;
            y = buf.w[1] ^ x;
            buf.w[0] = x;
            buf.w[1] = y;
            r = y;
        }
        if ((r ^ 6) != 0 && ratchet->h33A == 0 && ratchet->b377 == 0) {
            return 0;
        }
    }
    if (ratchet->h2DE != 0) {
        return 0;
    }
    {
    V4_006384C0 probe_top;
    V4_006384C0 probe_bottom;
    s32 should_stop;
    {
        u8 *q = &ratchet->b19E4;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            LedgeScrambleBuf buf;
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 mm = n + 1;
            u8 *d = buf.b;
            s32 i;
            u32 x, y;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[mm + ((k + i) & 7) * 255];
            }
            x = buf.w[0] ^ (u32)q;
            y = buf.w[1] ^ x;
            buf.w[0] = x;
            buf.w[1] = y;
            r = y;
        }
        if ((r ^ 0x1F) == 0) {
            lookahead = 2.0f;
        }
    }
    vec_scale(&probe_top, &ratchet->f120, lookahead);
    if (0.0f < min_distance && hero_flat_length_mp(ratchet, &probe_top) < min_distance) {
        hero_set_flat_length_mp(ratchet, &probe_top, &probe_top, 0.0f);
        hero_add_forward_mp(ratchet, &probe_top, &probe_top, min_distance);
    }
    hero_set_up_component_mp(ratchet, &probe_top, &probe_top, 0.0f);
    should_stop = 1;
    vec_add_ab(&probe_top, &probe_top, &ratchet->fA0);
    probe_bottom = probe_top;
    hero_add_up_mp(ratchet, &probe_top, &probe_top, 0.3f);
    hero_add_up_mp(ratchet, &probe_bottom, &probe_bottom, -0.35f);
    if (coll_line(&probe_top, &probe_bottom, 4, ratchet->f2524, 0) != 0) {
        LedgeCollResult *p = &coll_result;
        if (p->f1C > 0 && hero_slope_angle_mp(ratchet, p->f40) <= 0.87266463f) {
            should_stop = 0;
        }
    }
    if (should_stop == 0) {
        return 0;
    }
    hero_scale_velocity_mp((u8 *)ratchet, 0.0f);
    return 1;
    }
}
/* localdecomp:end func_L39_006384C0 */
