/* NTSC-U counterpart of func_L01_0035E010 (src/levels/shared/L01_0035C8D0.c). */
#include "common.h"
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
#include "vu0.h"
typedef struct {
    s128 velocity;
    u8 pad10[0x10];
    s32 bounces;
    s32 landed;
    s32 countdown;
    s32 shadow;
    s32 sound;
} __attribute__((aligned(16))) PodVars_0035DEC8;

/* localdecomp:start func_L01_0035D2C0 */
typedef struct { u8 pad[0x1C]; s32 count; u8 pad20[8]; f32 z; } Collision_0035E010;
extern Collision_0035E010 D_L01_001EAA80;

void func_L01_0035D2C0(u8 *pod)
{
    extern void func_L01_004C4AD8(s32, void *, s32);
    extern void func_L01_004C4190(void *, void *, f32);
    extern s32 func_L01_003F9498(void *, s32, void *, f32);
    extern u32 func_003D00C0(void);
    extern u8 *func_L01_00301508(void *, s32, f32, f32);
    extern f32 func_0037E2A8(void);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern void func_L01_00465410(void *, void *, s32, s32);
    extern void func_L01_00441FB8(void *, s32, s32);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern s32 func_00388398(void *);
    extern f32 func_00388770(void *);
    vu0_v4 old, pos, velocity;
    vu0_v4 *velocity_ptr;
    PodVars_0035DEC8 *vars;
    u8 *particle;
    u32 material;
    s32 i, life, kind;
    f32 angle, speed;
    old = *(vu0_v4 *)(pod + 0x10);
    vars = *(PodVars_0035DEC8 **)(pod + 0x68);
    func_L01_004C4AD8(vars->shadow, vars, 0);
    func_L01_004C4190(pod + 0x10, vars, 0.00305555575f);
    vec_add_ab(pod + 0x10, vars, pod + 0x10);
    if (func_L01_003F9498(pod + 0x10, 16, pod, 0.1f)) {
        material = func_003D00C0();
        if (material < 2 || material == 11) {
            qzero(vars);
            vars->landed = 1;
            *(f32 *)((u8 *)vars + 8) = -0.0250000022f;
            pos.x = *(f32 *)(pod + 0x10);
            pos.y = *(f32 *)(pod + 0x14);
            pos.z = D_L01_001EAA80.z;
            particle = func_L01_00301508(&pos, 3, 2.0f, 1.025f);
            if (particle) particle[0x23] = 0x70;
            velocity_ptr = &velocity;
            for (i = 0; i < 16; i++) {
                angle = func_0037E2A8();
                speed = func_0037E250(0.0f, 0.0500000045f);
                velocity.x = func_00388960(angle) * speed;
                velocity.y = func_00388978(angle) * speed;
                velocity.z = func_0037E250(0.0500000045f, 0.108333342f);
                life = func_0037E208(90, 120);
                kind = func_0037E1D8(2);
                func_L01_00465410(&pos, velocity_ptr, kind, life);
            }
            func_L01_00441FB8(pod, 1, -1);
        } else if (*(s32 *)((u8 *)&D_L01_001EAA80 + 0x1C) > 0) {
            func_L01_00441FB8(pod, 2, -1);
        }
    } else if (func_003CE740(&old, pod + 0x10, 16, pod, 0)) {
        if (func_003D00C0() == 0 && *(f32 *)((u8 *)vars + 8) < 0.0f) {
            qzero(vars);
            vars->landed = 1;
            *(f32 *)((u8 *)vars + 8) = -0.0250000022f;
            pos.x = *(f32 *)(pod + 0x10);
            pos.y = *(f32 *)(pod + 0x14);
            pos.z = D_L01_001EAA80.z;
            particle = func_L01_00301508(&pos, 3, 2.0f, 1.025f);
            if (particle) particle[0x23] = 0x70;
            velocity_ptr = &velocity;
            for (i = 0; i < 16; i++) {
                angle = func_0037E2A8();
                speed = func_0037E250(0.0f, 0.0500000045f);
                velocity.x = func_00388960(angle) * speed;
                velocity.y = func_00388978(angle) * speed;
                velocity.z = func_0037E250(0.0500000045f, 0.108333342f);
                life = func_0037E208(90, 120);
                kind = func_0037E1D8(2);
                func_L01_00465410(&pos, velocity_ptr, kind, life);
            }
            func_L01_00441FB8(pod, 1, -1);
        }
        if (D_L01_001EAA80.count > 0) func_L01_00441FB8(pod, 2, -1);
    }
    if (func_00388398(&vars->countdown) || func_00388770(vars) < 0.00833333377f) {
        func_L01_00441FB8(pod, 2, -1);
    }
}
/* localdecomp:end func_L01_0035D2C0 */
