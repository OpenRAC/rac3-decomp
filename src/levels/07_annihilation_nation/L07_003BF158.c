#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L07_003BF158 */
/* Spawns a homing shot (class 0x1A9F) and, recursively, the rest of its chain of count segments,
   each fainter than the one before. Returns the moby, or 0. */
u8 *func_L07_003BF158(u8 *owner, u128_t *position, u128_t *rotation, s32 target, u8 damage, s32 count, s32 index) {
    extern u8 *func_003C24B0(s32, s32);
    extern void func_003C7C38(void *);
    u8 *moby = func_003C24B0(0x1A9F, 0x80);
    u8 *vars;
    u128_t *moby_position, *moby_rotation;
    if (moby != 0) {
        *(u8 **)(moby + 0xB8) = owner;
        vars = *(u8 **)(moby + 0x68);
        moby_position = (u128_t *)(moby + 0x10);
        moby_rotation = (u128_t *)(moby + 0xF0);
        *moby_position = *position;
        *moby_rotation = *rotation;
        *(u16 *)(moby + 0x34) = *(u16 *)(owner + 0x34);
        *(u16 *)(moby + 0x32) = *(u16 *)(owner + 0x32);
        moby[0x30] = 0xFF;
        moby[0x31] = 1;
        *(u16 *)(vars + 0xC) = 0x19;
        *(s32 *)(vars + 0x10) = 0;
        moby[0x20] = 1;
        *(s32 *)(vars + 4) = target;
        vars[0xE] = index;
        vars[0xF] = damage;
        if (index > 0) {
            moby[0x23] = (1.0f - (f32)index / (f32)count) * 128.0f;
            *(u16 *)(moby + 0x34) |= 9;
        }
        if (index + 1 < count) {
            *(u8 **)vars = func_L07_003BF158(moby, moby_position, moby_rotation, target, damage, count, index + 1);
        }
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L07_003BF158 */

/* localdecomp:start func_L07_003BF2D0 */
/* Clears mode bit 1 on this segment and all that follow, probably making them visible. */
void func_L07_003BF2D0(void *moby) {
    void *next;

    next = *(*(void ***)((u8 *)moby + 0x68));
    if (next != 0) {
        func_L07_003BF2D0(next);
    }
    *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) & 0xFFFE);
}
/* localdecomp:end func_L07_003BF2D0 */

/* localdecomp:start func_L07_003BF318 */
/* Gives every following segment of the chain the position and rotation of a. */
void func_L07_003BF318(u8 *leader, u8 *segment) {
    if (segment != 0) {
        func_L07_003BF318(segment, **(u8 ***)(segment + 0x68));
        *(u128_t *)(segment + 0x10) = *(u128_t *)(leader + 0x10);
        *(u128_t *)(segment + 0xF0) = *(u128_t *)(leader + 0xF0);
    }
}
/* localdecomp:end func_L07_003BF318 */

/* localdecomp:start func_L07_003BF368 */
void func_003C2880(void *);

/* Removes the moby and every segment after it. */
void func_L07_003BF368(void *moby) {
    void *next;

    next = *(*(void ***)((u8 *)moby + 0x68));
    if (next != 0) {
        func_L07_003BF368(next);
    }
    func_003C2880(moby);
}
/* localdecomp:end func_L07_003BF368 */

/* localdecomp:start func_L07_003BF3A8 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003BF3A8;
/* Turns the moby's yaw toward the target by at most maxTurn radians; if a direction is given,
   only while the target lies ahead of it. */
void func_L07_003BF3A8(u8 *moby, u8 *target, f32 max_turn, void *direction) {
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    V_003BF3A8 to_target;
    f32 angle;
    if (target != 0) {
        __asm__(
            "lqc2 $vf1, 16(%1)\n"
            "lqc2 $vf2, 16(%2)\n"
            "vsub.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "=m"(to_target) : "r"(target), "r"(moby) : "vf1", "vf2", "memory");
        if (direction == 0 || func_0038CE68(&to_target, direction) > 0.0f) {
            angle = func_0038D160(*(f32 *)(target + 0x10) - *(f32 *)(moby + 0x10),
                                  *(f32 *)(target + 0x14) - *(f32 *)(moby + 0x14));
            angle = func_0038DB00(angle, *(f32 *)(moby + 0xF8));
            if (angle > max_turn) angle = max_turn;
            else if (angle < -max_turn) angle = -max_turn;
            *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), angle);
        }
    }
}
/* localdecomp:end func_L07_003BF3A8 */

/* localdecomp:start func_L07_003BF480 */
/* PAL near miss, reserved50 P01 (2026-11-23): 28 differing words with
 * -mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as.
 * The flag-only whole level-07 build matches. Shared vec_add_ab removes the
 * original eight-word opaque-VU interleaving residue (historical draft: 36).
 * The remaining alpha/conditional-move allocation is unresolved: retail keeps
 * 0x44 in fp; this C hoists 2 instead. Narrow alpha/rotation and a conditional
 * expression produced the same wrong bytes; stopped after three formulations.
 * Earlier alpha-placement searches are not reset. Requires owner V_003BF3A8
 * and u128_t declarations. Not promoted. */
#include "vu0.h"

/* localdecomp:start func_L07_003BF480 */
extern f32 D_001DE520_sda[] __attribute__((section(".sdata"))); __asm__(".extern D_001DE520_sda, 4");
extern s32 D_001DE510_sda[] __attribute__((section(".sdata"))); __asm__(".extern D_001DE510_sda, 4");
extern u8 D_L07_0021EC98[];
/* Emits the shot's flight effects behind it: a flash effect moby, two sparks and, one frame in
   six, an extra sprite particle. */
void func_L07_003BF480(u8 *moby) {
    extern s32 func_00382468(s32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_L07_003B9C28(void *, s32, s32, s32, s32, f32, f32, f32, f32);
    extern void func_0038D750(void *, s32, f32);
    extern void func_0038D810(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_003C4C18(void *, f32);
    extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    f32 yaw_rotation[4];
    f32 matrix[3][4];
    V_003BF3A8 tail, position, velocity, scratch;
    s32 index;
    s32 tint;
    s32 i;
    f32 scale;
    u8 *base;

    index = (u8)func_00382468(3);
    scale = D_001DE520_sda[index];
    tint = D_001DE510_sda[index];
    func_L07_003B9C28(moby + 0x10, 8, 2, tint, tint, scale * 3.0f, scale * 15.0f, scale * 3.0f, scale * 8.0f);
    func_0038D750(yaw_rotation, 2, *(f32 *)(moby + 0xF8));
    func_0038D810(yaw_rotation, matrix);
    func_0038CE20(&tail, matrix, 1.25f);
    vec_add_ab(&tail, moby + 0x10, &tail);
    base = D_L07_0021EC98;
    for (i = 1; i >= 0; i--) {
        s32 life;
        s32 rotation;
        f32 size;
        u8 *particle;

        *(u128_t *)&position = *(u128_t *)&tail;
        func_003C4C18(&position, 1.5f);
        *(u128_t *)&scratch = 0;
        scratch.y = func_00382468(2) ? -0.060000002f : 0.060000002f;
        scratch.z = 0.060000002f;
        *(u128_t *)&velocity = *(u128_t *)&scratch;
        func_0038D000(&velocity, &velocity, matrix);
        func_003C4C18(&velocity, 0.0200000014f);
        life = func_00382498(17, 33);
        rotation = 254;
        if (func_00382468(2) != 0) {
            rotation = 2;
        }
        size = func_003824E0(126000.0078125f, 189000.0f);
        particle = func_L01_00475C60(&position, &velocity, life, rotation, 0x7F5786AE, 0x2E475C, size, size * 1.5f, 0.0200000014f, 0);
        if (particle != 0) {
            particle[2] = **(u8 **)(base + 0x10);
            particle[3] = 0x44;
        }
    }
    if (func_00382468(6) == 0) {
        s32 life;
        s32 color;
        s32 rotation;
        f32 size;
        u8 *particle;

        *(u128_t *)&position = *(u128_t *)&tail;
        func_003C4C18(&position, 0.15f);
        *(u128_t *)&scratch = 0;
        scratch.y = func_00382468(2) ? -0.3f : 0.3f;
        scratch.z = 0.2000000179f;
        *(u128_t *)&velocity = *(u128_t *)&scratch;
        func_0038D000(&velocity, &velocity, matrix);
        func_003C4C18(&velocity, 0.100000009f);
        life = func_00382498(50, 67);
        color = 0x2E475C;
        if (func_00382468(2) != 0) {
            color = 0x5786AE;
        }
        rotation = 254;
        if (func_00382468(2) != 0) {
            rotation = 2;
        }
        size = func_003824E0(42000.0f, 63000.00390625f);
        particle = func_L01_004713C8(&position, &velocity, life, color, rotation, 127, 127, size, size, 0.0100000007f, func_00382468(3) + 10);
        if (particle != 0) {
            particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L07_003BF480 */
/* localdecomp:end func_L07_003BF480 */

/* localdecomp:start func_L07_003BF838 */
typedef struct {
    u8 pad0[0x10];
    f32 f10;
} S_003BF838;

extern void func_L01_00404808(void (*)(void *), void *);
void func_L07_003BF8A8(void *);

/* Advances the shot's animation phase, wrapping it back, and registers its draw callback. */
void func_L07_003BF838(u8 *moby) {
    S_003BF838 *vars = *(S_003BF838 **)(moby + 0x68);
    f32 phase = vars->f10 + 0.036000002f;

    vars->f10 = phase;
    if (phase > 1.0f) {
        vars->f10 = phase - 0.180000007f;
    }
    func_L01_00404808(func_L07_003BF8A8, moby);
}
/* localdecomp:end func_L07_003BF838 */

/* localdecomp:start func_L07_003BF8A8 */
extern f32 D_001E1EC0[];
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_L07_003BFAE8(void *, f32, f32, u8);

/* Draw callback of a homing shot: draws a pair of ribbons for each animation step, ordered by
   which side the camera is on. */
void func_L07_003BF8A8(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *vars;
    f32 strength, view_angle;
    s32 count, i, j;
    u8 side;
    if (!moby || moby[0x20] == 0xFE || moby[0x20] == 0xFD || *(s16 *)(moby + 0xAA) != 0x1A9F) return;
    vars = *(u8 **)(moby + 0x68);
    i = (s32)(*(f32 *)(vars + 0x10) / 0.15f);
    strength = *(f32 *)(vars + 0x10) / 0.85f;
    count = i + 1;
    if (strength > 1.0f) strength = 1.0f;
    view_angle = func_0038D160(D_001E1EC0[0] - *(f32 *)(moby + 0x10), D_001E1EC0[1] - *(f32 *)(moby + 0x14));
    view_angle = func_0038DB00(view_angle, *(f32 *)(moby + 0xF8));
    if (__builtin_fabsf(view_angle) < 0.34906584f) {
        for (j = 0; j < count; i--, j++) {
            f32 t = *(f32 *)(vars + 0x10) - i * 0.15f;
            func_L07_003BFAE8(moby, t, strength, 0);
            func_L07_003BFAE8(moby, t, strength, 1);
        }
    } else {
        f32 step = 0.15f;
        side = view_angle > 0.0f;
        for (i = 0; i < count * 2; i++) {
            if (i < count) func_L07_003BFAE8(moby, *(f32 *)(vars + 0x10) - i * step, strength, !side);
            else func_L07_003BFAE8(moby, *(f32 *)(vars + 0x10) - (count * 2 - i - 1) * step, strength, side);
        }
    }
}
/* localdecomp:end func_L07_003BF8A8 */

/* localdecomp:start func_L07_003BFAE8 */
#include "vu0.h"
typedef struct { f32 x, y, z; } V3_003BFAE8;
extern V3_003BFAE8 D_L07_002A2A90[];
static __inline__ void put_003BFAE8(V3_003BFAE8 *d, vu0_v4 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}
extern f32 D_L07_002A2B50[];
extern u32 D_L07_001E16C8[] __attribute__((section(".sdata")));

/* Draws one curved ribbon trailing along the shot's chain of segments: t sets its length, width
   and fade, mode which side it is on. */
void func_L07_003BFAE8(void *moby_arg, f32 age, f32 strength, u8 side)
{
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_003C4088(f32, f32, f32);
    extern void func_0038D750(void *, s32, f32);
    extern void func_0038D810(void *, void *);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038C750(void);
    extern long func_00389598(s32);
    extern void func_003A9440(s32, unsigned long);
    extern void func_003D3A24(s32, void *, void *, void *, s32);
    vu0_v4 rot;
    vu0_v4 matrix_rows[3];
    vu0_v4 offset;
    vu0_v4 radial;
    vu0_v4 temp;
    u8 *original = moby_arg;
    u8 *self;
    f32 blend, height, r0, r1, a0, a1, f0, f1, position, sign, negh, phase, x;
    f32 s, radius, angle, fade, u;
    u32 color, edge;
    s32 i;
    vu0_v4 *matrix;
    u32 *colors;

    blend = (1.0f - func_0038D098(age * 3.1415927f)) * 0.5f;
    height = func_003C4088(12.0f, 8.0f, age) * strength;
    r0 = func_003C4088(1.8f, 1.0f, age);
    r1 = func_003C4088(3.0f, 6.0f, age);
    a0 = func_003C4088(1.5707964f, 1.3089969f, blend);
    a1 = func_003C4088(1.5707964f, 0.0f, blend);
    position = 0.0f;
    f1 = func_003C4088(-0.5f, 4.0f, age);
    if (age < 0.5f) {
        color = ((s32)(age * 2.0f * 128.0f) << 24) | 0x808080;
    } else {
        color = ((s32)((1.0f - age) * 2.0f * 128.0f) << 24) | 0x808080;
    }
    x = age * 2.3f * age * 2.0f;
    phase = x - cvtsw_asm(cvtws_asm(x));
    sign = 1.0f;
    if (side) {
        sign = -1.0f;
    }
    negh = -height;
    self = original;
    i = 0;
    matrix = matrix_rows;
    edge = 0x808080;
    colors = D_L07_001E16C8;
    for (; i < 8; i++) {
        func_0038D750(&rot, 2, *(f32 *)(self + 0xF8));
        func_0038D810(&rot, matrix);
        s = (1.0f - func_0038D098(position * 3.1415927f)) * 0.5f;
        radius = func_003C4088(r0, r1, s);
        angle = func_003C4088(a0, a1, s);
        fade = func_003C4088(0.12f, f1, position);
        *(vu0_q *)&offset = 0;
        offset.x = negh * position;
        offset.y = sign * fade;
        func_0038D000(&offset, &offset, matrix);
        *(vu0_q *)&temp = 0;
        temp.y = sign * radius * func_0038D098(angle);
        temp.z = radius * func_0038D0B0(angle);
        radial = temp;
        func_0038D000(&radial, &radial, matrix);
        vec_add_ba(&temp, original + 0x10, &offset);
        u = s * 2.3f - phase;
        D_L07_002A2B50[i * 4 + 1] = 1.0f;
        put_003BFAE8(&D_L07_002A2A90[i * 2], &temp);
        vec_add_ab(&temp, &temp, &radial);
        put_003BFAE8(&D_L07_002A2A90[i * 2 + 1], &temp);
        D_L07_002A2B50[i * 4] = u;
        D_L07_002A2B50[i * 4 + 2] = u;
        D_L07_002A2B50[i * 4 + 3] = 0.0f;
        if (i == 0 || i == 7) {
            colors[0] = edge;
        } else {
            colors[0] = color;
        }
        colors[1] = edge;
        if (**(u8 ***)(self + 0x68) != 0) {
            self = **(u8 ***)(self + 0x68);
            position = 0.0f;
        } else {
            position += 0.16666667f;
        }
        colors += 2;
    }
    func_0038C750();
    func_003A9440(6, func_00389598(0x65));
    func_003A9440(8, 4);
    func_003A9440(0x42, 0x8000000044UL);
    func_003D3A24(16, D_L07_002A2A90, D_L07_001E16C8, D_L07_002A2B50, 1);
}
/* localdecomp:end func_L07_003BFAE8 */
