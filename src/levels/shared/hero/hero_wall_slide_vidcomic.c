#include "common.h"

/* localdecomp:start func_L30_004BD6C0 */
#include "vu0.h"
#include "structs/hero.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004BD6C0;

extern struct Hero D_001A4BE0;
typedef struct {
    u8 pad0[0x18];
    struct Moby *moby;
    s32 count;
    u8 pad20[0x20];
    V4_004BD6C0 normal;
} Coll_004BD6C0;

extern Coll_004BD6C0 D_L30_001E9000;
extern f32 func_L01_00511408(void *);
extern void func_L01_005110E8(void *, f32, f32, f32, s32);
extern f32 func_0038CED8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00511508(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D5630(void);
extern f32 func_L01_00511848(void *);
extern f32 func_0038CE68(void *, void *);

/* Probes ahead along the hero's intended velocity and, when it meets a surface steeper than 50
   degrees or of material 8 or 12, removes the part of the velocity going into it. force probes
   along his facing instead. */
void func_L30_004BD6C0(s32 force) {
    V4_004BD6C0 probe_start;
    V4_004BD6C0 probe_end;
    V4_004BD6C0 low_start;
    V4_004BD6C0 low_end;
    f32 slope;
    f32 height;
    f32 reach;
    s32 material;

    if (func_L01_00511408(&D_001A4BE0.intended_vel) < 0.002f) {
        return;
    }
    height = 0.395f;
    reach = 0.5f;
    if ((u32)(D_001A4BE0.state_type - 0x11) < 2) {
        height = 0.0f;
        reach = 0.7f;
    } else if (D_001A4BE0.body_kind == 1) {
        height = 0.35f;
        reach = 0.27f;
    } else if (D_001A4BE0.body_kind == 5) {
        height = 0.4f;
        reach = 0.9f;
    }
    func_L01_005110E8(&probe_start, 0.0f, 0.0f, height, 1);
    func_L01_005110E8(&low_start, 0.0f, 0.0f, height * 0.3f, 1);
    if (force != 0 || func_0038CED8(&D_001A4BE0.intended_vel) < 0.01f) {
        func_0038CF68(&probe_end, &D_001A4BE0, reach);
        func_0038CF68(&low_end, &D_001A4BE0, reach * 1.4f);
    } else {
        func_L01_00511508(&probe_end, &D_001A4BE0.intended_vel, 0.0f);
        func_0038CF68(&probe_end, &probe_end, reach);
        func_0038CE20(&low_end, &probe_end, 1.4f);
    }
    vec_add_ba(&probe_end, &probe_end, &probe_start);
    vec_add_ab(&low_end, &low_end, &low_start);
    material = -1;
    if (func_003D3CB0(&low_start, &low_end, 2, D_001A4BE0.hero_moby, 0) && D_L30_001E9000.count > 0) {
        material = func_003D5630();
    }
    slope = 0.0f;
    if (func_003D3CB0(&probe_start, &probe_end, 2, D_001A4BE0.hero_moby, 0) && D_L30_001E9000.count > 0) {
        slope = func_L01_00511848(&D_L30_001E9000.normal);
    }
    if (slope >= 0.87266463f || material == 8 || material == 12) {
        f32 into_wall;
        D_001A4BE0.moby_stood_on = D_L30_001E9000.moby;
        func_L01_00511508(&D_L30_001E9000.normal, &D_L30_001E9000.normal, 0.0f);
        func_0038CF68(&D_L30_001E9000.normal, &D_L30_001E9000.normal, 1.0f);
        into_wall = func_0038CE68(&D_L30_001E9000.normal, &D_001A4BE0.intended_vel);
        if (into_wall < 0.0f) {
            func_0038CE20(&D_L30_001E9000.normal, &D_L30_001E9000.normal, -into_wall);
            vec_add_ba(&D_001A4BE0.intended_vel, &D_001A4BE0.intended_vel, &D_L30_001E9000.normal);
        }
    }
}
/* localdecomp:end func_L30_004BD6C0 */
