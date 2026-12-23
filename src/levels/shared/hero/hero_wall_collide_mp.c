#include "common.h"

typedef struct {
    u8 pad0[8128];
    f32 hist[224];
    s32 head;
    s32 count;
} S_0062F240;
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
} Obj62FA50;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} S_62FD10;

/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 D_L39_004997E0[];
extern void func_0038CE20(void *, void *, f32);

/* localdecomp:start func_L39_006314E0 */
#include "vu0.h"
/* log:
 * v1: first reading, separate Vec4s and decode buffer: 242 diff (frame 0xA0, 1.4f misread).
 * v2: decode buffer is the union that also holds the first vector (sp+0, as in func_L39_0062FE58),
 *     file's decode idiom, func_00590508 with a plain 1.4f: 8 diff, then vec_add_ab for d+c: 6 diff
 *     (a2 = 1 scheduled before the $f12/$f13 moves at both func_L39_00632180 calls).
 *     Tried: a zero variable, (f32 *)&buf, int 0 args, named prototype, 0.3f*len, VM permuter
 *     (240 s, nothing). sched2 dump: a2's insn wins the LUID tie, so in retail it was emitted
 *     after the float moves.
 * v3: func_L39_00632180 called with the flag as its LAST parameter (EABI gives it $a2 either
 *     way, but it is then loaded after the floats): MATCH with --flags=-mvu0-use-vf0-vf2.
 */
typedef struct {
    u8 pad0[0x18];
    s32 w18;
    s32 w1C;
    u8 pad20[0x20];
    Vec4 v40;
} S_006314E0;

typedef union Buf_006314E0 {
    u8 b[8];
    u32 w[2];
    u128_t q;
    f32 f[4];
} Buf_006314E0;

extern u8 D_L39_004997E0[];
extern S_006314E0 D_L39_0025F740;
extern f32 func_L39_006325D8(u8 *, f32 *);
extern void func_L39_00632180(u8 *, f32 *, s32, f32, f32, f32);
extern void func_L39_00632558(S_62FD10 *, Vec4 *, Vec4 *, f32);
extern f32 func_L39_00632100(u8 *, Vec4 *);
extern f32 func_0038CED8(Vec4 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D5630(void);

/* Casts two lines ahead of the moving multiplayer hero. On a steep surface (50 degrees or more)
   or collision material 8 or 12, it records the moby hit and removes the velocity into that
   surface. use_facing nonzero makes the lines follow his facing instead of his velocity. */
void func_L39_006314E0(u8 *hero, s32 use_facing) {
    Buf_006314E0 buf;
    f32 reach;
    f32 height;

    if (func_L39_006325D8(hero, (f32 *)(hero + 0x120)) < 0.002f) {
        return;
    }
    height = 0.37f;
    reach = 0.5f;
    {
        u32 dec;
        s32 eq;

    {
        u8 *q = hero + 0x19E6;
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
                *p++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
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
        u8 *q = hero + 0x19E6;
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
                *p++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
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

        ((void (*)(u8 *, f32 *, f32, f32, f32, s32))func_L39_00632180)(hero, buf.f, 0.0f, 0.0f, height, 1);
        ((void (*)(u8 *, f32 *, f32, f32, f32, s32))func_L39_00632180)(hero, low_start.f, 0.0f, 0.0f, height * 0.3f, 1);
        if (use_facing != 0 || func_0038CED8((Vec4 *)(hero + 0x120)) < 0.01f) {
            func_0038CF68(&high_end, hero + 0x20, reach);
            func_0038CF68(&low_end, hero + 0x20, reach * 1.4f);
        } else {
            func_L39_00632558((S_62FD10 *)hero, &high_end, (Vec4 *)(hero + 0x120), 0.0f);
            func_0038CF68(&high_end, &high_end, reach);
            func_0038CE20(&low_end, &high_end, 1.4f);
        }
        vec_add_ba(&high_end, &high_end, &buf);
        vec_add_ab(&low_end, &low_end, &low_start);
        material = -1;
        if (func_003D3CB0(&low_start, &low_end, 2, *(void **)(hero + 0x2524), 0) != 0 && D_L39_0025F740.w1C > 0) {
            material = func_003D5630();
        }
        slope = 0.0f;
        if (func_003D3CB0(&buf, &high_end, 2, *(void **)(hero + 0x2524), 0) != 0 && D_L39_0025F740.w1C > 0) {
            slope = func_L39_00632100(hero, &D_L39_0025F740.v40);
        }
        if (slope >= 0.87266463f || material == 8 || material == 12) {
            f32 dot;
            *(s32 *)(hero + 0x200) = D_L39_0025F740.w18;
            func_L39_00632558((S_62FD10 *)hero, &D_L39_0025F740.v40, &D_L39_0025F740.v40, 0.0f);
            func_0038CF68(&D_L39_0025F740.v40, &D_L39_0025F740.v40, 1.0f);
            dot = func_0038CE68(&D_L39_0025F740.v40, hero + 0x120);
            if (dot < 0.0f) {
                func_0038CE20(&D_L39_0025F740.v40, &D_L39_0025F740.v40, -dot);
                vec_add_ba(hero + 0x120, hero + 0x120, &D_L39_0025F740.v40);
            }
        }
    }
}
/* localdecomp:end func_L39_006314E0 */

/* localdecomp:start func_L39_006318E8 */
#include "vu0.h"

extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0044A850(void *, void *);

/* Builds the two ends of a vertical line through the hero, at offsets start_offset and
   end_offset along up: along his body moby's up axis when use_body_up is set, otherwise along
   world z with the second end kept at or above zero. */
void func_L39_006318E8(u8 *hero, f32 *start, f32 *end, s32 use_body_up, f32 start_offset, f32 end_offset) {
    Vec4 offset;
    Vec4 start_copy;

    if (use_body_up) {
        func_0038CF68(&offset, *(u8 **)(hero + 0x2524) + 0xE0, end_offset);
        vec_add_ba(end, hero + 0xA0, &offset);
        func_0038CF68(&offset, *(u8 **)(hero + 0x2524) + 0xE0, start_offset);
        vec_add_ab(start, hero + 0xA0, &offset);
        start_copy.q = *(u128_t *)start;
        func_L01_0044A850(&start_copy, end);
    } else {
        offset.q = *(u128_t *)(hero + 0xA0);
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
