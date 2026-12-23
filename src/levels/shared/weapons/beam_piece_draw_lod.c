#include "common.h"

typedef struct {
    f32 value;
    s32 pad;
} Item_408D28;

/* declared by functions of L01_0040A8B8.c, which this file was cut from */
extern s32 func_0038DBD8(u32 a, u32 b, f32 f);

/* localdecomp:start func_L01_0040B3C0 */
#include "vu0.h"

typedef struct {
    f32 *p0;
    f32 *p1;
    f32 *dir;
    f32 scale;
    f32 lo;
    f32 hi;
    f32 *a18;
    f32 *a1c;
    f32 *a20;
    f32 *a24;
    u32 c28;
    u32 c2c;
} S_0040B3C0;

typedef struct {
    u8 pad[0x38];
    f32 r0;
    f32 r1;
    s32 x40;
    s32 x44;
    s32 x48;
} O_0040B3C0;

typedef void (*Fan_0040B3C0)(f32 *dir, f32 *a, f32 *b, f32 lo, f32 hi, f32 *p);
typedef void (*Draw_0040B3C0)(s32 a0, f32 *a1, f32 *a2, f32 f12, s32 a3, s32 t0, s32 t1);

extern u8 D_L01_001E29C0[];
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_0038DBD8(u32 a, u32 b, f32 f);
extern void func_L01_0040B138(u32 a, u32 b, Item_408D28 *items);
extern void func_L01_0040AF70(f32 *dir, f32 *a, f32 *b, f32 *p, f32 lo, f32 hi);
extern void func_L01_0040B1F0(s32 a0, f32 *a1, f32 *a2, f32 f12, s32 a3, s32 t0, s32 t1);
extern void func_L01_0040B300(s32 a0, f32 *a1, f32 *a2, s32 a3, s32 t0, s32 t1, f32 f12);

/* Draws one piece of a beam with detail by camera distance: within params' near distance several
   layers, beyond the far distance a single one, and in between the near layers fade out as the
   far one fades in. */
void func_L01_0040B3C0(O_0040B3C0 *params, S_0040B3C0 *segment) {
    S_0040B3C0 segment_copy = *segment;
    S_0040B3C0 *seg = &segment_copy;
    f32 start_dist_sq = func_L01_0040E548(D_L01_001E29C0, seg->p0);
    f32 end_dist_sq = func_L01_0040E548(D_L01_001E29C0, seg->p1);
    f32 start_far;
    f32 end_far;
    s32 c0;
    s32 c1;

    if (start_dist_sq < params->r0 * params->r0 && end_dist_sq < params->r0 * params->r0) {
        func_L01_0040B138(seg->c28, seg->c28, (Item_408D28 *)params->x40);
        ((Fan_0040B3C0)func_L01_0040AF70)(seg->dir, seg->p0, seg->p1, seg->lo, seg->hi, (f32 *)params->x40);
        func_L01_0040B1F0((s32)params, seg->a18, seg->a1c, seg->scale, 1, params->x48, params->x40);
        func_L01_0040B138(seg->c2c, seg->c2c, (Item_408D28 *)params->x44);
        ((Fan_0040B3C0)func_L01_0040AF70)(seg->dir, seg->p0, seg->p1, seg->lo, seg->hi, (f32 *)params->x44);
        func_L01_0040B1F0((s32)params, seg->a20, seg->a24, seg->scale, 0, params->x48, params->x44);
        ((Fan_0040B3C0)func_L01_0040AF70)(seg->dir, seg->p0, seg->p1, -seg->lo, -seg->hi, (f32 *)params->x44);
        func_L01_0040B1F0((s32)params, seg->a20, seg->a24, seg->scale, 1, params->x48, params->x44);
        return;
    }
    if (params->r1 * params->r1 < start_dist_sq && params->r1 * params->r1 < end_dist_sq) {
        func_L01_0040B138(seg->c28, seg->c28, (Item_408D28 *)params->x48);
        ((Fan_0040B3C0)func_L01_0040AF70)(seg->dir, seg->p0, seg->p1, seg->lo, seg->hi, (f32 *)params->x48);
        ((Draw_0040B3C0)func_L01_0040B300)((s32)params, seg->a18, seg->a1c, seg->scale, 1, params->x48, params->x48);
        return;
    }
    start_far = (sqrt_asm(start_dist_sq) - params->r0) * (1.0f / (params->r1 - params->r0));
    if (start_far > 1.0f) {
        start_far = 1.0f;
    } else if (start_far < 0.0f) {
        start_far = 0.0f;
    }
    end_far = (sqrt_asm(end_dist_sq) - params->r0) * (1.0f / (params->r1 - params->r0));
    if (end_far > 1.0f) {
        end_far = 1.0f;
    } else if (end_far < 0.0f) {
        end_far = 0.0f;
    }
    c0 = func_0038DBD8(0, seg->c28, start_far);
    c1 = func_0038DBD8(0, seg->c28, end_far);
    func_L01_0040B138(c0, c1, (Item_408D28 *)params->x48);
    ((Fan_0040B3C0)func_L01_0040AF70)(seg->dir, seg->p0, seg->p1, seg->lo, seg->hi, (f32 *)params->x48);
    ((Draw_0040B3C0)func_L01_0040B300)((s32)params, seg->a18, seg->a1c, seg->scale, 1, params->x48, params->x48);
    c0 = func_0038DBD8(seg->c28, 0, start_far);
    c1 = func_0038DBD8(seg->c28, 0, end_far);
    func_L01_0040B138(c0, c1, (Item_408D28 *)params->x40);
    ((Fan_0040B3C0)func_L01_0040AF70)(seg->dir, seg->p0, seg->p1, seg->lo, seg->hi, (f32 *)params->x40);
    func_L01_0040B1F0((s32)params, seg->a18, seg->a1c, seg->scale, 1, params->x48, params->x40);
    c0 = func_0038DBD8(seg->c2c, 0, start_far);
    c1 = func_0038DBD8(seg->c2c, 0, end_far);
    func_L01_0040B138(c0, c1, (Item_408D28 *)params->x44);
    ((Fan_0040B3C0)func_L01_0040AF70)(seg->dir, seg->p0, seg->p1, seg->lo, seg->hi, (f32 *)params->x44);
    func_L01_0040B1F0((s32)params, seg->a20, seg->a24, seg->scale, 0, params->x48, params->x44);
    ((Fan_0040B3C0)func_L01_0040AF70)(seg->dir, seg->p0, seg->p1, -seg->lo, -seg->hi, (f32 *)params->x44);
    func_L01_0040B1F0((s32)params, seg->a20, seg->a24, seg->scale, 1, params->x48, params->x44);
}
/* localdecomp:end func_L01_0040B3C0 */

/* localdecomp:start func_L01_0040B858 */
typedef struct {vu0_v4 from,to; s32 state,time;} W16Line;
typedef struct {
    s32 fadein, fadeout;
    f32 fade;
    s32 a, b;
    f32 width, widthScale, first;
    f32 p0, p1, p2, p3, step;
    s32 count;
    u8 pad[8];
    void *a40, *a44, *a48;
    s32 texture;
} W16Params;
typedef struct {f32 v[4];} W16Vals;
typedef struct {void *a, *b, *cross; f32 length, width, other; f32 *f0, *f1, *f2, *f3; s32 a28, b2c;} W16Draw;
extern W16Params D_L01_002C54B0;
extern s32 D_L01_001DFB40_0040B858;
__asm__(".extern D_L01_001DFB40_0040B858, 16");
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DFB40, 4");
extern s32 D_001D6430_sda;
__asm__(".extern D_001D6430_sda, 4");
extern s32 D_001D6450_sda;
__asm__(".extern D_001D6450_sda, 4");
extern s32 D_001D6410_sda;
__asm__(".extern D_001D6410_sda, 4");
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_L01_0040F518(f32, f32);
extern void func_003A9440(s32, unsigned long);
extern unsigned long func_00389598(s32);
extern void func_0038C750(void);
extern void func_0038CE20(void *, void *, f32);

static __inline__ f32 g16(f32 x) {
    return (x * 5.0f + 2.0f) / 6.0f;
}

/* Draws a beam in pieces of bounded length, its width growing while it fades in and shrinking
   while it fades out (state 2, which ends the line), with four texture layers scrolling by the
   frame counter. */
void func_L01_0040B858(W16Line *beam, W16Params *params) {
    vu0_v4 dir, cam, side, from, to;
    W16Draw draw;
    W16Vals vals;
    f32 t, width, length, done, first_width, piece, end, next, r;
    s32 elapsed;
    if (!beam->state) return;
    if (!params) params = &D_L01_002C54B0;
    if (beam->state == 2) {
        elapsed = D_L01_001DFB40_0040B858 - beam->time;
        if (elapsed >= params->fadeout) { beam->state = 0; beam->time = 0; return; }
        width = 1.0f - (f32)elapsed / (f32)params->fadeout;
    } else if (beam->time > 0) {
        elapsed = D_L01_001DFB40 - beam->time;
        if (elapsed >= params->fadein) { beam->time = 0; width = 1.0f; }
        else width = (f32)elapsed / (f32)params->fadein * params->fade;
    } else width = 1.0f;
    width = width * params->width;
    first_width = width * params->widthScale;
    vec_sub_ba(&dir, &beam->to, &beam->from);
    length = func_0038CEA8(&dir);
    done = 0.0f;
    func_0038CF68(&dir, &dir, 1.0f);
    vec_sub_ba(&cam, D_L01_001E29C0, &beam->from);
    func_0038CE90(&side, &cam, &dir);
    func_0038CF68(&side, &side, 1.0f);
    if (!params->a40) params->a40 = &D_001D6430_sda;
    if (!params->a44) params->a44 = &D_001D6450_sda;
    if (!params->a48) params->a48 = &D_001D6410_sda;
    r = func_L01_0040F518((f32)D_L01_001DFB40_0040B858, g16(1.0f / params->p0));
    t = g16(1.0f / params->p1);
    vals.v[1] = r / g16(1.0f / params->p0) - 8.0f;
    r = func_L01_0040F518((f32)D_L01_001DFB40_0040B858, t);
    t = g16(1.0f / (params->p0 * params->p2));
    vals.v[0] = r / g16(1.0f / params->p1) - 8.0f;
    r = func_L01_0040F518((f32)D_L01_001DFB40_0040B858, t);
    t = g16(1.0f / (params->p1 * params->p3));
    vals.v[3] = r / g16(1.0f / (params->p0 * params->p2)) - 8.0f;
    r = func_L01_0040F518((f32)D_L01_001DFB40_0040B858, t);
    t = r / g16(1.0f / (params->p1 * params->p3)) - 8.0f;
    draw.a = &from; draw.b = &to; draw.cross = &side;
    draw.width = width; draw.other = width;
    draw.f0 = &vals.v[0]; draw.f1 = &vals.v[1]; draw.f2 = &vals.v[2]; draw.f3 = &vals.v[3];
    draw.a28 = params->a; draw.b2c = params->b;
    vals.v[2] = t;
    func_003A9440(8, 0);
    func_003A9440(20, 0xff9000000260UL);
    func_003A9440(71, 0x513f1);
    func_003A9440(6, func_00389598(params->texture));
    func_0038C750();
    if (params->first > 0.0f) {
        piece = params->first;
        if (length < piece) piece = length;
        from = beam->from;
        func_0038CE20(&to, &dir, piece);
        done = piece + done;
        vec_add_ab(&to, &to, &beam->from);
        draw.width = first_width; draw.length = piece;
        func_L01_0040B3C0((O_0040B3C0 *)params, (S_0040B3C0 *)&draw);
        draw.width = width;
    }
    while (done < length - 0.05f) {
        piece = length - done;
        if (params->step * (f32)params->count < piece) piece = params->step * (f32)params->count;
        func_0038CE20(&from, &dir, done);
        next = done + piece;
        vec_add_ab(&from, &from, &beam->from);
        func_0038CE20(&to, &dir, next);
        done = next;
        vec_add_ab(&to, &to, &beam->from);
        draw.length = piece;
        func_L01_0040B3C0((O_0040B3C0 *)params, (S_0040B3C0 *)&draw);
    }
    func_003A9440(71, 0x5360b);
}
/* localdecomp:end func_L01_0040B858 */
