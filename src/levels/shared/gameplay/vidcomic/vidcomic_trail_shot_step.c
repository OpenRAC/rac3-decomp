#include "common.h"

/* localdecomp:start func_L32_0034A2D0 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

extern s32 D_L32_001DD018;
extern s32 D_L32_001DD01C;
extern f32 D_L32_001DD020;
extern s32 D_L32_001DD024;
extern f32 D_L32_001DD028;
extern f32 D_L32_001DD02C;
extern f32 D_L32_001DD030;
extern f32 D_L32_001DD034;
extern f32 D_L32_001DD088;
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CE20(Vec4 *, Vec4 *, f32);
extern s32 func_L30_0034DBA0(s32, s32);
extern void func_L01_004713C8(Vec4 *, Vec4 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Emits a trail of sprites from a moby: adds the emit rate to the accumulator at pvars +0x1C
   and, for each whole unit, spawns one sprite near the moby's position, moving along the pvars
   velocity, with random color and spin. */
void func_L32_0034A2D0(u8 *moby) {
    Vec4 pos;
    Vec4 vel;
    u8 *pvars;
    s32 color;
    s32 spin;

    pvars = *(u8 **)(moby + 104);
    *(f32 *)(pvars + 28) += D_L32_001DD028;
    while (*(f32 *)(pvars + 28) > 1.0f) {
        *(f32 *)(pvars + 28) -= 1.0f;
        pos.q = *(u128_t *)(moby + 16);
        pos.f[0] += func_003824E0(-D_L32_001DD088, 0.0f);
        pos.f[2] += func_003824E0(-D_L32_001DD02C, D_L32_001DD02C);
        vel.q = *(u128_t *)pvars;
        func_0038CE20(&vel, &vel, D_L32_001DD034);
        color = func_L30_0034DBA0(D_L32_001DD018, D_L32_001DD01C);
        spin = func_00382498(-4, 4);
        func_L01_004713C8(&pos, &vel, D_L32_001DD024, color, spin, 128, 0, D_L32_001DD030, 0.0f, func_003824E0(-D_L32_001DD020, D_L32_001DD020), 0);
    }
}
/* localdecomp:end func_L32_0034A2D0 */

/* localdecomp:start func_L32_0034A428 */
/* Clears the pvars words from +0x10 to +0x24. */
void func_L32_0034A428(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 104);
    s32 i;
    for (i = 2; i >= 0; i--) {
        pvars[4 + i] = 0;
    }
    pvars[7] = 0;
    pvars[8] = 0;
    pvars[9] = 0;
}
/* localdecomp:end func_L32_0034A428 */

/* localdecomp:start func_L32_0034A460 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x20];
    s32 flags;
    u8 pad24[0xC];
} S_0034A460;
typedef struct { u8 pad[0x25C0]; void *f25C0; } S_1A4BE0_0034A460;
extern S_1A4BE0_0034A460 D_001A4BE0;
extern f32 D_L32_001DD040;
/* the loop's three limits, reached through $gp (addiu $a3, $gp, 0x7E8): the default assembler
 * only does that for an extern it knows to be 8 bytes or less */
__asm__(".extern D_L32_001DD098, 8");
extern f32 D_L32_001DD098[] __attribute__((section(".sdata")));
extern Vec4 D_L32_001E99A0;
extern void func_0038CF68(Vec4 *, Vec4 *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
/* Moves the moby one step by the x and z velocity in its pvars, while three values at pvars
   +0x10 grow towards their limits. If the path hits something, puts the moby at the hit point
   and returns 1; otherwise returns 0. */
s32 func_L32_0034A460(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    Vec4 start;
    Vec4 end;
    Vec4 direction;
    S_0034A460 damage;
    f32 *value;
    f32 *limit;
    f32 step;
    s32 i;

    qzero(&direction);
    direction.f[2] = *(f32 *)(pvars + 8);
    direction.f[0] = *(f32 *)(pvars + 0);
    func_0038CF68(&direction, &direction, 1.0f);
    func_L01_00446760(&damage, D_001A4BE0.f25C0, 0x10000, 1.0f, &direction);
    damage.flags |= 1;
    end.q = start.q = *(u128_t *)(moby + 0x10);
    end.f[2] += *(f32 *)(pvars + 8);
    end.f[0] += *(f32 *)(pvars + 0);
    step = D_L32_001DD040;
    value = (f32 *)(pvars + 0x10);
    limit = D_L32_001DD098;
    for (i = 2; i >= 0; i--) {
        f32 t = *value + step;
        f32 l = *limit;
        f32 r;
        if (l > t) {
            r = t;
        } else {
            r = l;
        }
        *value = r;
        value++;
        limit++;
    }
    if (func_003D3CB0(&start, &end, 0x10, D_001A4BE0.f25C0, &damage) != 0) {
        *(u128_t *)(moby + 0x10) = D_L32_001E99A0.q;
        return 1;
    }
    *(u128_t *)(moby + 0x10) = end.q;
    return 0;
}
/* localdecomp:end func_L32_0034A460 */
