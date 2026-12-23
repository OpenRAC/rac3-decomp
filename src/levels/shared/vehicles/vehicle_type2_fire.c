#include "common.h"

/* declared by functions of L39_0052CE80.c, which this file was cut from */
typedef struct { u8 pad[0x90]; s32 f90; } R_0052CE80;
extern R_0052CE80 *func_L39_005422E8(f32, void *, s32, void *, s32, s32, s32, s32);

/* localdecomp:start func_L39_0052CF70 */
/* Log: needs --flags=-mvu0-use-vf0-vf2 --mode S --as ps2as. Compared with retail ignoring nops: every instruction equal; the only
   difference is retail's 'nop nop' before each of the two div.s (no row in config/levels/divs_nops.txt for this function: counts 2 2).
   Keys: compare o->f2B0 directly (not through a local), f21 declared in the if block, k = m->w2548 then 'if (w180 == 2) k = 0'
   (movz), 'o->w1D8 == 0 ? 0xA : 0xB' (movn), the u32 -1 argument, sda float with section(".sdata") + .extern 4. */
#include "vu0.h"

typedef struct Aux_0052CF70 {
    u8 pad0[0x1A0];
    u32 w1A0;
} Aux_0052CF70;

typedef struct Sub2_0052CF70 {
    s32 w0;
    u8 pad4[0x320 - 4];
    s16 h320;
    u8 pad322[0x2534 - 0x322];
    Aux_0052CF70 *p2534;
    u8 pad2538[0x2548 - 0x2538];
    s32 w2548;
} Sub2_0052CF70;

typedef struct Sub1_0052CF70 {
    u8 pad0[0x2D8];
    Sub2_0052CF70 *p2D8;
} Sub1_0052CF70;

typedef struct Obj_0052CF70 {
    u8 pad0[0x1D8];
    s32 muzzle_index;
    s32 fire_cooldown;
    u8 pad1E0[0x1F8 - 0x1E0];
    Sub1_0052CF70 *p1F8;
    u8 pad1FC[4];
    u8 b200[0x10];
    u8 pad210[0x28C - 0x210];
    s32 w28C;
    u8 pad290[0x2A0 - 0x290];
    f32 f2A0[4];
    f32 lock_progress;
    u8 pad2B4[0x310 - 0x2B4];
    vu0_q aim_point;
} Obj_0052CF70;

typedef struct Self_0052CF70 {
    u8 pad0[0x68];
    Obj_0052CF70 *p68;
} Self_0052CF70;

typedef struct Dst2_0052CF70 {
    u8 pad0[0x30];
    s32 w30;
} Dst2_0052CF70;

typedef struct Dst_0052CF70 {
    u8 pad0[0x68];
    Dst2_0052CF70 *p68;
    u8 pad6C[0x90 - 0x6C];
    s32 w90;
} Dst_0052CF70;

typedef struct Glob_0052CF70 {
    u8 pad0[0x180];
    s32 w180;
} Glob_0052CF70;

extern Glob_0052CF70 *D_001D5F30_sda;
/* per-function alias: the file declares D_L39_0024AAE0 without a section, which this function reads through $gp */
extern f32 D_L39_0024AAE0_0052CF70 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AAE0_0052CF70, 4");
extern s32 func_0038CAD0(void *);
extern void func_003C2EC0(void *, s32, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_L39_005BE878(s32, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003F1F20(s32, void *);
extern s32 func_L39_0066E010(void *, s32, void *, s32, void *);

/* Fires the driver's twin guns while a fire button is held: aims from the current muzzle at the
   aim point (leading towards the locked target once the lock is at least 0.9), spawns the
   projectile with rumble, sends the shot event, then switches muzzle and waits 7 frames. */
void func_L39_0052CF70(Self_0052CF70 *moby) {
    Obj_0052CF70 *pvars = moby->p68;
    Sub2_0052CF70 *driver = pvars->p1F8->p2D8;
    struct {
        u8 m[0x30];
        vu0_q v30;
        vu0_q v40;
        vu0_q v50;
        vu0_q v60;
    } aim;
    f32 lock_blend;
    f32 facing_dot;
    Dst_0052CF70 *projectile;
    Glob_0052CF70 *match_settings;
    s32 style;

    func_0038CAD0(&pvars->fire_cooldown);
    if (pvars->fire_cooldown > 0) {
        return;
    }
    if (driver->h320 > 0) {
        return;
    }
    if ((driver->p2534->w1A0 & 0xA8) == 0) {
        return;
    }
    func_003C2EC0(moby, pvars->muzzle_index, &aim);
    if (pvars->lock_progress >= 0.9f) {
        f32 lead;

        lock_blend = (pvars->lock_progress - 0.9f) / 0.100000024f;
        lead = func_0038CF00(&aim.v30, &pvars->aim_point) / 1.5000001f;
        func_L39_005BE878(pvars->w28C, &aim.v50, 0);
        func_0038CE20(&aim.v60, pvars->f2A0, lead * lock_blend);
        vec_add_ab(&aim.v50, &aim.v50, &aim.v60);
    } else {
        aim.v50 = pvars->aim_point;
    }
    vec_sub_ab(&aim.v40, &aim.v50, &aim.v30);
    facing_dot = func_0038CE68(&aim.v40, &aim);
    if (facing_dot > 0.0f) {
        func_0038CF68(&aim.v40, &aim.v40, 1.5000001f);
    } else {
        func_0038CF68(&aim.v40, pvars->b200, 1.5000001f);
    }
    match_settings = D_001D5F30_sda;
    style = driver->w2548;
    if (match_settings->w180 == 2) {
        style = 0;
    }
    projectile = ((Dst_0052CF70 *(*)(f32, void *, void *, void *, s32, u32, s32, s32))func_L39_005422E8)(D_L39_0024AAE0_0052CF70, moby, &aim.v40, &aim.v30, 0, -1, 1, style);
    func_L01_003F1F20(0x1B, driver->p2534);
    if (projectile != 0) {
        projectile->w90 = driver->w0;
        projectile->p68->w30 = func_L39_0066E010(driver, pvars->muzzle_index == 0 ? 0xA : 0xB, projectile, 0, &aim.v40);
    }
    pvars->muzzle_index = (pvars->muzzle_index + 1) & 1;
    pvars->fire_cooldown = 7;
}
/* localdecomp:end func_L39_0052CF70 */
