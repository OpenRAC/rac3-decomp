#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

typedef struct {
    u8 pad0[8128];
    f32 hist[224];
    s32 head;
    s32 count;
} HeroHistoryView;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x20];
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x1A06 - 0xA0];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} HeroWallGravityView;

/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern void vec_scale(void *, void *, f32);

/* localdecomp:start func_L39_006314E0 */
#include "vu0.h"
/* log:
 * v1: first reading, separate Vec4s and decode buffer: 242 diff (frame 0xA0, 1.4f misread).
 * v2: decode buffer is the union that also holds the first vector (sp+0, as in `hero_orientation_update_mp`),
 *     file's decode idiom, func_00590508 with a plain 1.4f: 8 diff, then vec_add_ab for d+c: 6 diff
 *     (a2 = 1 scheduled before the $f12/$f13 moves at both `hero_point_local_mp` calls).
 *     Tried: a zero variable, (f32 *)&buf, int 0 args, named prototype, 0.3f*len, VM permuter
 *     (240 s, nothing). sched2 dump: a2's insn wins the LUID tie, so in retail it was emitted
 *     after the float moves.
 * v3: `hero_point_local_mp` called with the flag as its LAST parameter (EABI gives it $a2 either
 *     way, but it is then loaded after the floats): MATCH with --flags=-mvu0-use-vf0-vf2.
 */
typedef struct {
    u8 pad0[0x18];
    s32 w18;
    s32 w1C;
    u8 pad20[0x20];
    Vec4 v40;
} MpCollResult;

typedef union HeroValueDecodeBuffer {
    u8 b[8];
    u32 w[2];
    u128_t q;
    f32 f[4];
} HeroValueDecodeBuffer;

extern u8 hero_value_decode_table[];
extern MpCollResult coll_result;
extern f32 hero_flat_length_mp(u8 *, f32 *);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void hero_set_up_component_mp(HeroWallGravityView *, Vec4 *, Vec4 *, f32);
extern f32 hero_slope_angle_mp(u8 *, Vec4 *);
extern f32 vec_length_xy(Vec4 *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);

/* Casts two lines ahead of the moving multiplayer hero. On a steep surface (50 degrees or more)
   or collision material 8 or 12, it records the moby hit and removes the velocity into that
   surface. use_facing nonzero makes the lines follow his facing instead of his velocity. */
void hero_wall_collide_mp(u8 *ratchet, s32 use_facing) {
    HeroValueDecodeBuffer buf;
    f32 reach;
    f32 height;

    if (hero_flat_length_mp(ratchet, (f32 *)(ratchet + 0x120)) < 0.002f) {
        return;
    }
    height = 0.37f;
    reach = 0.5f;
    {
        u32 dec;
        s32 eq;

    {
        u8 *q = ratchet + 0x19E6;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 x;
            u32 y;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *p;

            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            p = buf.b;
            for (i = 0; i < 40; i += 5) {
                *p++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            x = buf.w[0] ^ (u32)q;
            y = buf.w[1] ^ x;
            buf.w[0] = x;
            buf.w[1] = y;
            dec = y;
        }
    }
        eq = dec == 0x11;
        if (!eq) {
    {
        u8 *q = ratchet + 0x19E6;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 x;
            u32 y;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *p;

            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            p = buf.b;
            for (i = 0; i < 40; i += 5) {
                *p++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            x = buf.w[0] ^ (u32)q;
            y = buf.w[1] ^ x;
            buf.w[0] = x;
            buf.w[1] = y;
            dec = y;
        }
    }
            eq = dec == 0x12;
        }
        if (eq) {
            height = 0.0f;
            reach = 0.7f;
        }
    }
    {
        Vec4 high_end;
        Vec4 low_start;
        Vec4 low_end;
        f32 slope;
        s32 material;

        ((void (*)(u8 *, f32 *, f32, f32, f32, s32))hero_point_local_mp)(ratchet, buf.f, 0.0f, 0.0f, height, 1);
        ((void (*)(u8 *, f32 *, f32, f32, f32, s32))hero_point_local_mp)(ratchet, low_start.f, 0.0f, 0.0f, height * 0.3f, 1);
        if (use_facing != 0 || vec_length_xy((Vec4 *)(ratchet + 0x120)) < 0.01f) {
            vec_set_length(&high_end, ratchet + 0x20, reach);
            vec_set_length(&low_end, ratchet + 0x20, reach * 1.4f);
        } else {
            hero_set_up_component_mp((HeroWallGravityView *)ratchet, &high_end, (Vec4 *)(ratchet + 0x120), 0.0f);
            vec_set_length(&high_end, &high_end, reach);
            vec_scale(&low_end, &high_end, 1.4f);
        }
        vec_add_ba(&high_end, &high_end, &buf);
        vec_add_ab(&low_end, &low_end, &low_start);
        material = -1;
        if (coll_line(&low_start, &low_end, 2, *(void **)(ratchet + 0x2524), 0) != 0 && coll_result.w1C > 0) {
            material = collision_hit_material();
        }
        slope = 0.0f;
        if (coll_line(&buf, &high_end, 2, *(void **)(ratchet + 0x2524), 0) != 0 && coll_result.w1C > 0) {
            slope = hero_slope_angle_mp(ratchet, &coll_result.v40);
        }
        if (slope >= 0.87266463f || material == 8 || material == 12) {
            f32 dot;
            *(s32 *)(ratchet + 0x200) = coll_result.w18;
            hero_set_up_component_mp((HeroWallGravityView *)ratchet, &coll_result.v40, &coll_result.v40, 0.0f);
            vec_set_length(&coll_result.v40, &coll_result.v40, 1.0f);
            dot = vec3_dot(&coll_result.v40, ratchet + 0x120);
            if (dot < 0.0f) {
                vec_scale(&coll_result.v40, &coll_result.v40, -dot);
                vec_add_ba(ratchet + 0x120, ratchet + 0x120, &coll_result.v40);
            }
        }
    }
}
/* localdecomp:end func_L39_006314E0 */

/* localdecomp:start func_L39_006318E8 */
#include "vu0.h"

extern void vec_set_length(void *, void *, f32);
extern void coll_segment_clip_positive(void *, void *);

/* Builds the two ends of a vertical line through the hero, at offsets start_offset and
   end_offset along up: along his body moby's up axis when use_body_up is set, otherwise along
   world z with the second end kept at or above zero. */
void hero_probe_segment_mp(u8 *ratchet, f32 *start, f32 *end, s32 use_body_up, f32 start_offset, f32 end_offset) {
    Vec4 offset;
    Vec4 start_copy;

    if (use_body_up) {
        vec_set_length(&offset, *(u8 **)(ratchet + 0x2524) + 0xE0, end_offset);
        vec_add_ba(end, ratchet + 0xA0, &offset);
        vec_set_length(&offset, *(u8 **)(ratchet + 0x2524) + 0xE0, start_offset);
        vec_add_ab(start, ratchet + 0xA0, &offset);
        start_copy.q = *(u128_t *)start;
        coll_segment_clip_positive(&start_copy, end);
    } else {
        offset.q = *(u128_t *)(ratchet + 0xA0);
        *(u128_t *)end = offset.q;
        end[2] = end[2] + end_offset;
        if (end[2] < 0.0f) {
            end[2] = 0.0f;
        }
        *(u128_t *)start = offset.q;
        start[2] = start[2] + start_offset;
    }
}
/* localdecomp:end func_L39_006318E8 */
