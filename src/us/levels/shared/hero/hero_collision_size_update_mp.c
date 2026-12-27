#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_006217E8 */
extern u8 hero_value_decode_table_us[];
extern f32 approach_float_us(f32 *, f32, f32);
extern f32 game_spring(f32 *value, f32 target, f32 *rate, f32 gain, f32 damping, f32 cap);
extern f32 vec_distance_xy_us(void *, void *);


/*
 * Updates the camera's target offsets and smoothing values: copies three values from the table,
 * chooses their targets from several obfuscated mode checks on bytes near +0x19E4, then eases them
 * with approach and game_spring.
 */
void hero_collision_size_update_mp_us(void *ratchet) {
    struct HeroCollisionSizeRecord *g = ratchet;
    HeroCollisionSizeUpdateView buf;
    struct HeroCollisionSizeSizes *p = g->unk_2520;

    g->capsule_top_target = p->capsule_top_target;
    g->capsule_bottom_target = p->capsule_bottom_target;
    g->rate = p->rate;
    if ((({
        u8 *q = &g->unk_14CC[1306];
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 4) == 0) {
        if (g->jump_push_frames < g->state_timer && g->past_jump_apex == 0) {
            g->capsule_bottom_target = g->jump_capsule_bottom;
        }
    } else if ((({
        u8 *q = &g->unk_14CC[1304];
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 6) == 0) {
        g->capsule_bottom_target = ((vu0_v4 *) g->unk_2520)[1].w;
    } else if ((({
        u8 *q = &g->unk_14CC[1304];
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 4) == 0 || g->unk_24FD != 0) {
        g->capsule_top_target = 0.8f - ((vu0_v4 *) g->unk_2520)[1].x;
    } else if ((({
        u8 *q = &g->unk_14CC[1304];
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 0x7E) == 0) {
        g->rate = 0.8f;
    }
    if (g->wall_hit == 0 || (({
        u8 *q = &g->unk_14CC[1308];
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 0x12) == 0 || (({
        u8 *q = &g->unk_14CC[1311];
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 0x12) == 0 ||
        g->capsule_bottom < ((vu0_v4 *) g->unk_2520)[1].z - 0.17f || (({
        u8 *q = &g->unk_14CC[1306];
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 0x11) == 0 ||
        g->unk_374 != 0 || vec_distance_xy_us(g->unk_1D0, g->unk_A0) > g->radius * 0.5f) {
        approach_float_us((f32 *)g->unk_1E0, g->capsule_top_target, 0.02f);
        approach_float_us(&g->capsule_bottom, g->capsule_bottom_target, 0.02f);
        game_spring(&g->radius, g->rate, (f32 *)g->target, 0.02f, 0.3f, 0.06666667f);
    }
}
/* localdecomp:end func_L39_006217E8 */
