#include "common.h"
#include "vu0.h"
#include "structs/moby.h"

extern void func_003C2F58(u8 *, s32, f32 *);

/* localdecomp:start func_L07_003C9488 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *D_L07_0021D2C0[];
extern s32 func_L06_004591F8(void *, void *, u8);

/* Makes the walker follow path number idx from its current position. mode 0 and 1 pick the
   direction; mode 2 chooses it from which half of the path the nearest point is in. */
void func_L07_003C9488(u8 *moby, s32 path_index, u8 mode) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *path = D_L07_0021D2C0[path_index];
    u128_t pos;
    s32 point;
    u8 forward;

    *(u8 **)(vars + 0x214) = path;
    pos = *(u128_t *)(moby + 0x10);
    point = func_L06_004591F8(&pos, path, 0);
    *(s16 *)(vars + 0x218) = point;
    forward = mode;
    if (mode == 2) {
        forward = (*(s32 *)path >> 1) < (s16)point;
    }
    if (forward == 0) {
        *(s16 *)(vars + 0x21A) = *(u16 *)path - 1;
    } else {
        *(s16 *)(vars + 0x21A) = 0;
    }
}
/* localdecomp:end func_L07_003C9488 */

/* localdecomp:start func_L07_003C9528 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_003C9528;
typedef struct { s32 count; u8 pad[12]; Vec_003C9528 points[1]; } Path_003C9528;
typedef struct {
    u8 pad[0xC4];
    Path_003C9528 *path;
    s16 index;
    s16 backwards;
} Control_003C9528;

/* Returns how far along its path the walker is, from 0 to 1, or -1 if it has no path. */
f32 func_L07_003C9528(u8 *moby) {
    extern f32 func_0038CEA8(Vec_003C9528 *);
    extern void func_0038CF68_003C9528(Vec_003C9528 *, Vec_003C9528 *, f32);
    extern f32 func_0038CE68(Vec_003C9528 *, Vec_003C9528 *);
    Control_003C9528 *follow = (Control_003C9528 *)(*(u8 **)(moby + 0x68) + 0x150);
    Path_003C9528 *path = follow->path;
    s16 first, last;
    Vec_003C9528 direction, offset;
    f32 length, t;
    if (path == 0) return -1.0f;
    if (follow->backwards == 0) {
        if (follow->index >= path->count - 1) return 1.0f;
        first = follow->index;
        last = follow->index + 1;
    } else {
        if (follow->index <= 0) return 0.0f;
        last = follow->index;
        first = follow->index - 1;
    }
    vec_sub_ab(&direction, &path->points[last], &path->points[first]);
    length = func_0038CEA8(&direction);
    func_0038CF68_003C9528(&direction, &direction, 1.0f);
    vec_sub_ab(&offset, moby + 0x10, &path->points[first]);
    t = func_0038CE68(&direction, &offset) / length;
    if (t > 1.0f) t = 1.0f;
    else if (t < 0.0f) t = 0.0f;
    return ((f32)first + t) / (f32)(path->count - 1);
}
/* localdecomp:end func_L07_003C9528 */

#include "vu0.h"

/* localdecomp:start func_L07_003C96C0 */
typedef int Quad_003C96C0 __attribute__((mode(TI)));
typedef struct Path_003C96C0 {
    s32 count;
    u8 pad04[0xC];
    Quad_003C96C0 pts[1];
} Path_003C96C0;

extern void func_0038CE20(void *, void *, f32);

/* Writes to out the position at parameter t along the path, where the integer part is the point
   number; past the end it gives the last point. */
void func_L07_003C96C0(Path_003C96C0 *path, Quad_003C96C0 *out, f32 t) {
    vu0_v4 segment;
    s32 index = (u8)(s32)t;

    if (index >= path->count - 1) {
        *out = *(Quad_003C96C0 *)((u8 *)path + path->count * 16);
    } else {
        vec_sub_ba(&segment, &path->pts[(u8)(index + 1)], &path->pts[index]);
        func_0038CE20(&segment, &segment, t - (f32)index);
        vec_add_ba(out, &path->pts[index], &segment);
    }
}
/* localdecomp:end func_L07_003C96C0 */

/* localdecomp:start func_L07_003C9780 */
/* Advances two beam parameters: a grows by da and stops at 1, b grows by db and wraps past 1. */
void func_L07_003C9780(float *extend, float *scroll, float extend_step, float scroll_step) {
    *extend += extend_step;
    if (*extend > 1.0f) {
        *extend = 1.0f;
    }
    *scroll += scroll_step;
    if (*scroll > 1.0f) {
        *scroll -= 1.0f;
    }
}
/* localdecomp:end func_L07_003C9780 */

/* localdecomp:start func_L07_003C97D0 */
/* from rac2-decomp's func_00312E10, renamed */
int func_L07_003C97D0(unsigned char *moby) { return moby[0x20] == 1; }
/* localdecomp:end func_L07_003C97D0 */

/* localdecomp:start func_L07_003C97E0 */
#include "vu0.h"
/* Spawns two ray particles that converge on the current gun joint, a charge-up effect that ends
   no later than the shot timer. */
void func_L07_003C97E0(u8 *moby) {
    extern void func_003C2F58(u8 *, s32, f32 *);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DB48(f32);
    extern void func_00382760(void *, f32, f32, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_L01_00474078(void *, void *, s32, u32, u32, s32, s32, f32, f32, f32, f32);
    vu0_q muzzle, offset, origin;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    func_003C2F58(moby, vars[0x4DC], (f32 *)&muzzle);
    for (i = 1; i >= 0; i--) {
        f32 speed, angle, pitch;
        s32 life;
        speed = func_003824E0(3.0f, 5.0f);
        angle = func_003824E0(-0.785398185f, 0.785398185f);
        angle = func_0038DB48(*(f32 *)(moby + 0xF8) + *(f32 *)(vars + 0x288) + angle);
        pitch = func_003824E0(-0.785398185f, 0.785398185f);
        func_00382760(&offset, speed, angle, pitch);
        life = func_00382498(20, 30);
        if (*(s16 *)(vars + 0x4C6) < life) life = *(s16 *)(vars + 0x4C6);
        origin = muzzle;
        vec_add_ab(&origin, &muzzle, &offset);
        func_0038CE20(&offset, &offset, -1.0f / life);
        func_L01_00474078(&origin, &offset, life, 0x80808020, 0x30FF8020, 4, 0, 0.04f, 3.0f, 1.5f, 0.5f);
    }
}
/* localdecomp:end func_L07_003C97E0 */

/* localdecomp:start func_L07_003C99A0 */
typedef struct { u8 pad0[0x164]; u8 *texture; } Effects_003C99A0;
extern Effects_003C99A0 D_L07_0021EC98;

/* Spawns up to one pair of short-lived flame particles at the end of the current beam. */
void func_L07_003C99A0(u8 *moby) {
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_00382468(s32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_003C4C18(void *, f32);
    extern void func_00382760(void *, f32, f32, f32);
    extern u8 *func_L01_0046FB40(void *, void *, s32, u32, s32, s32, s32, f32, f32, s32, f32);
    vu0_v4 tip;
    vu0_v4 position;
    vu0_v4 velocity;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 speed;
    f32 angle;
    f32 size;
    s32 count;
    s32 i;
    s32 duration;
    u8 kind;
    u8 frame;
    u8 *effect;

    if (*(f32 *)(vars + 0x488) == 1.0f) {
        *(vu0_q *)&tip = *(vu0_q *)(vars + 0x470);
    } else {
        func_003C2F58(moby, vars[0x4DC], (f32 *)&position);
        vec_sub_ba(&tip, vars + 0x470, &position);
        func_0038CE20(&tip, &tip, *(f32 *)(vars + 0x488));
        vec_add_ab(&tip, &position, &tip);
    }
    count = func_00382498(0, 2);
    for (i = 0; i < count; i++) {
        *(vu0_q *)&position = *(vu0_q *)&tip;
        func_003C4C18(&position, 0.3f);
        speed = func_003824E0(3.0f, 5.5f) * 0.020000001f;
        angle = func_00382538();
        func_00382760(&velocity, speed, angle, func_003824E0(1.0471976f, 3.1415927f));
        kind = 253;
        if (func_00382468(2) == 0) {
            kind = 3;
        }
        frame = func_00382468(256);
        duration = (func_00382498(20, 40) * 5 + 2) / 6;
        size = func_003824E0(0.25f, 0.75f) * 210000.0f;
        effect = func_L01_0046FB40(&position, &velocity, duration, 0x806020, kind, 127, 0, size, size, 0, 0.00392f);
        if (effect) {
            effect[2] = *D_L07_0021EC98.texture;
            frame = effect[8] + 32;
        }
        size *= 0.3f;
        effect = func_L01_0046FB40(&position, &velocity, duration, 0xFFFFFF, kind, 127, 64, size, size, 0, 0.00392f);
        if (effect) {
            effect[8] = frame;
            effect[2] = *D_L07_0021EC98.texture;
        }
    }
}
/* localdecomp:end func_L07_003C99A0 */

/* localdecomp:start func_L07_003C9C40 */
#include "vu0.h"
/* Draw callback for the single aimed beam, from the current gun joint to the aim point; its
   width grows over the start of the shot. */
void func_L07_003C9C40(u8 *moby) {
    extern void func_003C2F58(u8 *, s32, f32 *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_L07_003C9E88(void *, void *, f32, f32);
    vu0_v4 start, to_aim, end;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 width;
    func_003C2F58(moby, vars[0x4DC], (f32 *)&start);
    vec_sub_ab(&to_aim, vars + 0x470, &start);
    if (*(f32 *)(vars + 0x488) == 1.0f) {
        *(vu0_q *)&end = *(vu0_q *)(vars + 0x470);
    } else {
        func_0038CE20(&end, &to_aim, *(f32 *)(vars + 0x488));
        vec_add_ab(&end, &start, &end);
    }
    if (moby[0x20] != 0x1A) {
        width = *(s16 *)(vars + 0x4C6) / 10.0f;
        if (width > 1.0f) width = 1.0f;
        func_L07_003C9E88(&start, &end, width, *(f32 *)(vars + 0x48C));
    } else {
        func_L07_003C9E88(&start, &end, 1.0f, *(f32 *)(vars + 0x48C));
    }
}
/* localdecomp:end func_L07_003C9C40 */

/* localdecomp:start func_L07_003C9D50 */
extern void func_L07_003C9D88(u8 *o, s32 a);

/* Draw callback that draws the beams of both sides. */
void func_L07_003C9D50(u8 *moby) {
    func_L07_003C9D88(moby, 0);
    func_L07_003C9D88(moby, 1);
}
/* localdecomp:end func_L07_003C9D50 */

/* localdecomp:start func_L07_003C9D88 */
#include "vu0.h"
/* Traces and draws the beam of one side, straight out from that side's joint up to 20 units. */
void func_L07_003C9D88(u8 *moby, s32 side_index) {
    extern void func_003C2EC0(void *, s32, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L07_003C9280(void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_L07_003C9E88(void *, void *, f32, f32);
    vu0_v4 matrix[4];
    vu0_v4 muzzle;
    vu0_v4 reach;
    vu0_v4 tip;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 side = (u8)side_index;
    func_003C2EC0(moby, side, matrix);
    muzzle = matrix[3];
    func_0038CF68(&reach, &matrix[1], side == 0 ? 20.0f : -20.0f);
    vec_add_ab(vars + 0x470, &muzzle, &reach);
    func_L07_003C9280(moby);
    if (*(f32 *)(vars + 0x488) == 1.0f) {
        vec_add_ab(&tip, &muzzle, &reach);
    } else {
        func_0038CE20(&tip, &reach, *(f32 *)(vars + 0x488));
        vec_add_ab(&tip, &muzzle, &tip);
    }
    func_L07_003C9E88(&muzzle, &tip, 1.0f, *(f32 *)(vars + 0x48C));
}
/* localdecomp:end func_L07_003C9D88 */

/* localdecomp:start func_L07_003C9E88 */
#include "vu0.h"
extern vu0_v4 D_L07_001E1EC0;
typedef struct { vu0_v4 pos[4]; s32 color[4]; f32 uv[8]; u8 rest[32]; } Draw_003C9E88;
/* Draws a beam between start and end as two camera-facing quads (a wide dim one and a scrolling
   core) with glows at both ends. fraction scales the width and offset scrolls the texture. */
void func_L07_003C9E88(vu0_v4 *start, vu0_v4 *end, f32 width_scale, f32 scroll) {
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_003D93B0(void *, s32, s32, s32);
    extern void func_003D2DA0(void *, s32, s32);
    extern f32 func_0038CF38(void *, void *);
    extern f32 func_00382538(void);
    extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
    vu0_v4 start_side;
    vu0_v4 end_side;
    vu0_v4 direction;
    Draw_003C9E88 quad;
    f32 width;
    f32 width2;
    f32 length;
    f32 random;
    vec_sub_ab(&direction, end, start);
    vec_sub_ab(&start_side, start, &D_L07_001E1EC0);
    width = width_scale * 0.25f;
    func_0038CE90(&start_side, &start_side, &direction);
    func_0038CF68(&start_side, &start_side, width);
    vec_sub_ba(&end_side, end, &D_L07_001E1EC0);
    func_0038CE90(&end_side, &end_side, &direction);
    func_0038CF68(&end_side, &end_side, width);
    func_003D93B0(&quad, 0x2B, 1, 0x80);
    quad.color[3] = 0x40802020;
    quad.color[2] = 0x40802020;
    quad.color[1] = 0x40802020;
    quad.color[0] = 0x40802020;
    vec_add_ab(&quad.pos[0], start, &start_side);
    vec_sub_ba(&quad.pos[1], start, &start_side);
    vec_add_ba(&quad.pos[2], end, &end_side);
    vec_sub_ba(&quad.pos[3], end, &end_side);
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    func_003D2DA0(&quad, 0, 0);
    func_003D93B0(&quad, 0x27, 1, 0x80);
    quad.color[1] = -256;
    quad.color[3] = 0x80FF0000;
    quad.color[0] = -256;
    quad.color[2] = 0x80FF0000;
    width2 = width_scale * 0.35f;
    func_0038CF68(&start_side, &start_side, width2);
    func_0038CF68(&end_side, &end_side, width2);
    vec_add_ba(&quad.pos[0], start, &start_side);
    vec_sub_ba(&quad.pos[1], start, &start_side);
    vec_add_ba(&quad.pos[2], end, &end_side);
    vec_sub_ba(&quad.pos[3], end, &end_side);
    length = func_0038CF38(start, end) * 0.6f;
    if (length > 14.0f) length = 14.0f;
    quad.uv[0] = -7.0f - scroll;
    quad.uv[1] = 0.0f;
    quad.uv[2] = -7.0f - scroll;
    quad.uv[3] = 1.0f;
    quad.uv[4] = (length + -7.0f) - scroll;
    quad.uv[5] = 0.0f;
    quad.uv[6] = (length + -7.0f) - scroll;
    quad.uv[7] = 1.0f;
    func_003D2DA0(&quad, 0, 0);
    random = func_00382538();
    func_003D9508(start, 0x47, 0x60606020, 1, 0.9f, 0.4f, random);
    random = func_00382538();
    func_003D9508(start, 0x47, 0x80FFFFFF, 1, 0.25f, 0.4f, random);
    random = func_00382538();
    func_003D9508(end, 0x47, 0x60604020, 0, 0.75f, 0.0f, random);
    random = func_00382538();
    func_003D9508(end, 0x47, 0x80FFFFFF, 0, 0.5f, 0.0f, random);
}
/* localdecomp:end func_L07_003C9E88 */
