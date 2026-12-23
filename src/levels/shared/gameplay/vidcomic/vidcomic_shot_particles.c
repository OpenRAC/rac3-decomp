#include "common.h"

/* declared by functions of L31_003A06D0.c, which this file was cut from */
extern s32 func_0038DBD8(f32, s32, s32);

/* localdecomp:start func_L31_003A0D30 */
#include "vu0.h"
__asm__(".extern D_L31_001DE6EC, 4");
extern s32 D_L31_001DE6EC;
__asm__(".extern D_L31_001DE72C, 4");
extern f32 D_L31_001DE72C;
__asm__(".extern D_L31_001DE710, 4");
extern f32 D_L31_001DE710;
__asm__(".extern D_L31_001DE714, 4");
extern f32 D_L31_001DE714;
__asm__(".extern D_L31_001DE71C, 4");
extern s32 D_L31_001DE71C;
__asm__(".extern D_L31_001DE720, 4");
extern s32 D_L31_001DE720;
__asm__(".extern D_L31_001DE764, 4");
extern s32 D_L31_001DE764;
__asm__(".extern D_L31_001DE724, 4");
extern f32 D_L31_001DE724;
__asm__(".extern D_L31_001DE728, 4");
extern f32 D_L31_001DE728;
__asm__(".extern D_L31_001DE718, 4");
extern f32 D_L31_001DE718;
__asm__(".extern D_L31_001DE730, 4");
extern s32 D_L31_001DE730;
__asm__(".extern D_L31_001DE75C, 1");
extern u8 D_L31_001DE75C;
__asm__(".extern D_L31_001DE704, 4");
extern f32 D_L31_001DE704;
__asm__(".extern D_L31_001DE6F0, 4");
extern f32 D_L31_001DE6F0;
__asm__(".extern D_L31_001DE6E8, 4");
extern f32 D_L31_001DE6E8;
__asm__(".extern D_L31_001DE70C, 4");
extern f32 D_L31_001DE70C;
__asm__(".extern D_L31_001DE768, 4");
extern s32 D_L31_001DE768;
__asm__(".extern D_L31_001DE700, 4");
extern f32 D_L31_001DE700;
__asm__(".extern D_L31_001DE6FC, 4");
extern f32 D_L31_001DE6FC;
__asm__(".extern D_L31_001DE6F8, 4");
extern s32 D_L31_001DE6F8;
__asm__(".extern D_L31_001DE6F4, 4");
extern f32 D_L31_001DE6F4;
__asm__(".extern D_L31_001DE708, 4");
extern s32 D_L31_001DE708;
__asm__(".extern D_L31_001DE760, 1");
extern u8 D_L31_001DE760;
typedef int u128_003A0D30 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    vu0_v4 vel;
    u8 pad20[0x3C - 0x20];
    s32 x3C;
    u8 pad40[0x44 - 0x40];
    s32 col0a;
    s32 col0b;
    s32 col1a;
    s32 col1b;
    u8 pad54[0x58 - 0x54];
    f32 acc0;
    f32 acc1;
    f32 scale;
} V_003A0D30;
extern s32 func_L01_00456250(void *);
extern s32 func_L30_0034D8D8(void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern s32 func_L30_0034DBA0(s32, s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Emits the shot's two particle streams while it is in view: sparks scattered along and across
   its path, and a second puff around it that drifts with its velocity. Secondary shots emit
   smaller particles that fade with age. */
void func_L31_003A0D30(u8 *moby) {
    V_003A0D30 *vars = *(V_003A0D30 **)(moby + 0x68);
    vu0_v4 offset;
    vu0_v4 spawn_pos;
    vu0_v4 velocity;
    f32 scale;
    f32 opacity;
    f32 swap;
    f32 size;
    f32 side_random;
    s32 life;
    s32 color;
    u8 *particle;

    if (vars->x3C == 0) {
        scale = vars->scale;
    } else {
        scale = 1.0f;
    }
    if (vars->x3C == 0) {
        opacity = (f32)*(u16 *)(moby + 0x96) / (f32)D_L31_001DE6EC;
        if (1.0f < opacity) {
            opacity = 1.0f;
        }
        opacity = 1.0f - opacity;
        opacity *= 128.0f;
    } else {
        opacity = 128.0f;
    }
    if (moby[0x20] == 3) {
        opacity = 0.0f;
    }
    if (func_L01_00456250(moby) == 0) {
        scale *= 0.5f;
    }
    if (func_L30_0034D8D8(moby + 0x10, 1.1f) == 0) {
        return;
    }
    vars->acc0 += D_L31_001DE72C * scale;
    while (1.0f < vars->acc0) {
        vars->acc0 -= 1.0f;
        *(u128_003A0D30 *)&spawn_pos = *(u128_003A0D30 *)(moby + 0x10);
        func_0038CF68(&offset, &vars->vel, 1.0f);
        func_0038CE20(&offset, &offset, func_003824E0(-D_L31_001DE710 * scale, D_L31_001DE710 * scale));
        vec_add_ab(&spawn_pos, &offset, &spawn_pos);
        func_0038CF68(&offset, &vars->vel, 1.0f);
        swap = offset.x;
        offset.x = -offset.z;
        offset.z = swap;
        offset.y = 0.0f;
        side_random = func_003824E0(-1.0f, 1.0f);
        func_0038CE20(&offset, &offset, D_L31_001DE714 * side_random * scale);
        vec_add_ab(&spawn_pos, &offset, &spawn_pos);
        qzero(&velocity);
        life = D_L31_001DE71C + (s32)((f32)(D_L31_001DE720 - D_L31_001DE71C) * fabs_asm(side_random));
        if (D_L31_001DE764 != 0) {
            color = func_0038DBD8(func_003824E0(0.0f, 1.0f), vars->col0a, vars->col0b);
        } else {
            color = func_L30_0034DBA0(vars->col0a, vars->col0b);
        }
        size = func_003824E0(D_L31_001DE724 * scale, D_L31_001DE728 * scale);
        particle = func_L01_004713C8(&spawn_pos, &velocity, life, color, func_00382498(-4, 4), opacity < 64.0f ? 64 : (s32)opacity, 0, size, 0.0f, D_L31_001DE718, D_L31_001DE730);
        if (particle != 0) {
            particle[3] = D_L31_001DE75C;
        }
    }
    vars->acc1 += D_L31_001DE704;
    while (1.0f < vars->acc1) {
        vars->acc1 -= 1.0f;
        qzero(&spawn_pos);
        spawn_pos.x = func_003824E0(-D_L31_001DE6F0 * scale, D_L31_001DE6F0 * scale);
        spawn_pos.y = D_L31_001DE6E8;
        spawn_pos.z = func_003824E0(-D_L31_001DE6F0 * scale, D_L31_001DE6F0 * scale);
        vec_add_ba(&spawn_pos, &spawn_pos, moby + 0x10);
        *(u128_003A0D30 *)&velocity = *(u128_003A0D30 *)&vars->vel;
        func_0038CE20(&velocity, &velocity, D_L31_001DE70C);
        if (moby[0x20] == 3) {
            qzero(&velocity);
        }
        if (D_L31_001DE768 != 0) {
            color = func_0038DBD8(func_003824E0(0.0f, 1.0f), vars->col1a, vars->col1b);
        } else {
            color = func_L30_0034DBA0(vars->col1a, vars->col1b);
        }
        size = func_003824E0(D_L31_001DE700 * scale, D_L31_001DE6FC * scale);
        particle = func_L01_004713C8(&spawn_pos, &velocity, D_L31_001DE6F8, color, func_00382498(-4, 4), (s32)opacity, 0, size, 0.0f, D_L31_001DE6F4, D_L31_001DE708);
        if (particle != 0) {
            particle[3] = D_L31_001DE760;
        }
    }
}
/* localdecomp:end func_L31_003A0D30 */
