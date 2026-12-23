#include "common.h"

/* localdecomp:start func_L40_0042CE98 */
typedef int u128_0042CE98 __attribute__((mode(TI)));

typedef struct V4_0042CE98 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0042CE98;

typedef struct S2_0042CE98 {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s32 f10;
    f32 f14;
    u8 pad18[0x1C - 0x18];
    s32 f1C;
    u8 pad20[0x30 - 0x20];
    V4_0042CE98 f30;
} S2_0042CE98;

typedef struct Moby_0042CE98 {
    u8 pad0[0x10];
    V4_0042CE98 pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    u16 f32;
    u8 pad34[0x68 - 0x34];
    S2_0042CE98 *f68;
    u8 pad6C[0xB8 - 0x6C];
    void *fB8;
    u8 padBC[0xF0 - 0xBC];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} Moby_0042CE98;

extern s32 D_L40_00247920;
__asm__(".extern D_L40_00247920, 4");
extern s16 D_L40_002499C0[] __attribute__((section(".sdata")));
extern s16 D_L40_002499D0[] __attribute__((section(".sdata")));

extern u8 *func_003C24B0(s32, s32);
extern f32 func_L39_005B44C8(void);

/* L40_003F4638.c declares it void (void *, void *, s32, void *, s32, f32); retail returns the moby */
/* shock_bolt_spawn: spawns a Shock Droid's bolt moby (class 0x1B3A) at position, owned by the shooter, aimed at target_pos: it lives (D_L40_00247920 x 5/6 PAL-scaled) frames, gets random spin angles, a damage value and flags,
 * and resets the three light slots D_L40_002499C0. Declared void elsewhere; retail returns the new moby.
 * @return the bolt moby, or 0 */
void *func_L40_0042CE98(void *position, void *shooter, s32 unused, void *target_pos, s32 flags, f32 damage) {
    Moby_0042CE98 *bolt;
    S2_0042CE98 *bolt_vars;
    s32 n;
    s32 i;
    u16 dist;

    bolt = (Moby_0042CE98 *)func_003C24B0(0x1B3A, 0x80);
    if (bolt != 0) {
        bolt->f30 = 0xFF;
        dist = 0xFF;
        bolt->f31 = 1;
        bolt->f32 = dist;
        bolt->state = 0;
        bolt->fB8 = shooter;
        bolt_vars = bolt->f68;
        *(u128_0042CE98 *)&bolt_vars->f30 = *(u128_0042CE98 *)target_pos;
        *(u128_0042CE98 *)&bolt->pos = *(u128_0042CE98 *)position;
        n = (D_L40_00247920 * 5 + 2) / 6;
        bolt_vars->f1C = flags;
        bolt_vars->f10 = n;
        bolt_vars->f14 = 1.0f / n;
        bolt->fF0 = func_L39_005B44C8();
        bolt->fF4 = func_L39_005B44C8();
        bolt->fF8 = func_L39_005B44C8();
        bolt_vars->f0 = func_L39_005B44C8();
        bolt_vars->f4 = func_L39_005B44C8();
        bolt_vars->f8 = func_L39_005B44C8();
        bolt->fB8 = shooter;
        bolt_vars->fC = damage;
        for (i = 0; i < 3; i++) {
            D_L40_002499C0[i] = -1;
            D_L40_002499D0[i] = 0x18;
        }
        bolt->state = 0;
    }
    return bolt;
}
/* localdecomp:end func_L40_0042CE98 */

/* localdecomp:start func_L40_0042D000 */
#include "vu0.h"

typedef int u128_0042D000 __attribute__((mode(TI)));
typedef struct {
    u128_0042D000 v0, v1, v2;
} Ray_0042D000;
typedef struct {
    u8 *ptr;
    s32 pad;
    s32 color[4];
} Col_0042D000;

extern vu0_v4 D_L40_00247930 __attribute__((section(".sdata")));
__asm__(".extern D_L40_00247930, 8");
extern f32 D_L40_00247924;
__asm__(".extern D_L40_00247924, 4");
extern s32 D_L40_00247920;
__asm__(".extern D_L40_00247920, 4");
extern Col_0042D000 D_L40_0025B998;
extern u8 D_L40_00242930[] __attribute__((section(".sdata")));
extern u8 *D_L40_0029AF58[];

extern void func_0038D000(void *, void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_L39_005BC330(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_00446780(void *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void func_L40_0042D5D8(void *, s32, s32);
extern f32 func_0038CEA8(void *);
extern s32 func_L39_0059EBC8(void *, f32, f32, f32, f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_00424D88(s32);
extern void func_003C2880(void *);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern void func_L01_00399E80(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L40_0042D4C8(void *);

/* shock_bolt_update: update of the Shock Droid bolt: it starts at the shooter's muzzle point (joint 3, plus an offset in the shooter's matrix) and bends a curved path to the target (pVar +0x30). State 0 line-tests the shot (coll_line); a hit queues a ball of damage (func_L01_00446780, radius 1.5, the damage float at +0xC)
 * and bursts sparks (shock_bolt_impact_effects), then it sets a light and goes to state 1, which burns off flame particles, queues the glow draw (shock_bolt_draw_callback) and ends after its timer (+0x10). It is removed outside the 2..1021 map box.
 * @param bolt the bolt moby */
void func_L40_0042D000(u8 *bolt)
{
    vu0_v4 delta;
    Ray_0042D000 ray;
    vu0_v4 dir;
    vu0_v4 hit_point;
    u8 *bolt_vars = *(u8 **)(bolt + 0x68);
    f32 angle;
    f32 size;
    u8 *particle;
    s32 i;

    func_0038D000(&delta, &D_L40_00247930, *(u8 **)(bolt + 0xB8) + 0xC0);
    func_003C2F58(*(void **)(bolt + 0xB8), 3, bolt + 0x10);
    vec_add_ba(bolt + 0x10, bolt + 0x10, &delta);
    ray.v0 = *(u128_0042D000 *)(bolt + 0x10);
    func_L39_005BC330(bolt + 0x10, &ray.v1, 1);
    ray.v2 = *(u128_0042D000 *)(bolt + 0x10);
    vec_sub_ba(&dir, bolt_vars + 0x30, bolt + 0x10);
    func_0038CF68(&dir, &dir, 1.0f);
    if (func_0038D160(*(f32 *)(bolt_vars + 0x30) - *(f32 *)(bolt + 0x10),
                      *(f32 *)(bolt_vars + 0x34) - *(f32 *)(bolt + 0x14)) < 1.5707964f) {
        angle = func_L39_005B4410(0.0f, -0.7853982f);
    } else {
        angle = func_L39_005B4410(0.0f, 0.7853982f);
    }
    *(u128_0042D000 *)(bolt_vars + 0x40) = *(u128_0042D000 *)(bolt + 0x10);
    *(f32 *)(bolt_vars + 0x48) -= D_L40_00247924;
    vec_sub_ba(bolt_vars + 0x40, bolt_vars + 0x40, bolt + 0x10);
    func_0038D890(bolt_vars + 0x40, bolt_vars + 0x40, &dir, angle);
    vec_add_ab(bolt_vars + 0x40, bolt + 0x10, bolt_vars + 0x40);

    switch (bolt[0x20]) {
    case 0:
        if (func_003D3CB0(bolt + 0x10, bolt_vars + 0x30, 0, *(void **)(bolt + 0xB8), 0) != 0) {
            *(u128_0042D000 *)&hit_point = *(u128_0042D000 *)D_L40_0025B998.color;
            func_L01_00446780(bolt, 1.5f, &hit_point, 0x210001, *(f32 *)(bolt_vars + 0xC), 1.0f, 1, 1, 0);
            if (D_L40_0025B998.ptr == 0) {
                func_L40_0042D5D8(&hit_point, 0xF, 0);
            } else if (*(s32 *)(D_L40_0025B998.ptr + 0x98) != 0) {
                func_L40_0042D5D8(&hit_point, 0xA, 0);
            }
            bolt[0x20] = 1;
            *(s32 *)(bolt_vars + 0x10) = (D_L40_00247920 * 5 + 2) / 6;
        } else {
            bolt[0x20] = 1;
            *(s32 *)(bolt_vars + 0x10) = (D_L40_00247920 * 5 + 2) / 6;
        }
        vec_sub_ba(&hit_point, bolt_vars + 0x30, bolt + 0x10);
        func_0038CF68(&hit_point, &hit_point, func_0038CEA8(&hit_point) * 0.5f);
        vec_add_ba(&hit_point, bolt + 0x10, &hit_point);
        *(s32 *)(bolt_vars + 0x18) = func_L39_0059EBC8(&hit_point, 10.0f, 0.0f, 0.1f, 0.1f, 1.0f);
        break;
    case 1:
        if (func_0038CAD0(bolt_vars + 0x10) != 0) {
            if (*(s32 *)(bolt_vars + 0x18) != -1) {
                func_L01_00424D88(*(s32 *)(bolt_vars + 0x18));
            }
            func_003C2880(bolt);
            return;
        }
        for (i = 9; i >= 0; i--) {
            size = func_L39_005B4410(0.25f, 0.4f) * 210000.0f;
            particle = func_L01_0046FB40(bolt + 0x10, D_L40_00242930, 2, 0x804020, 2, 0x7F, 0x10, size, size, 0, 0.0f);
            if (particle != 0) {
                particle[2] = D_L40_0029AF58[25][0];
            }
            particle = func_L01_0046FB40(bolt + 0x10, D_L40_00242930, 2, 0xFF8040, -1, 0x7F, 0x10, size, size, 0, 0.0f);
            if (particle != 0) {
                particle[2] = D_L40_0029AF58[25][0];
            }
        }
        func_L01_00399E80(bolt);
        func_L01_00404A10(func_L40_0042D4C8, bolt);
        break;
    }
    if (*(f32 *)(bolt + 0x10) < 2.0f || 1021.0f < *(f32 *)(bolt + 0x10) ||
        *(f32 *)(bolt + 0x14) < 2.0f || 1021.0f < *(f32 *)(bolt + 0x14) ||
        *(f32 *)(bolt + 0x18) < 2.0f || 1021.0f < *(f32 *)(bolt + 0x18)) {
        func_003C2880(bolt);
    }
}
/* localdecomp:end func_L40_0042D000 */
