#include "common.h"

typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } S_001CCFD0_003AFF18;

/* localdecomp:start func_L03_003AF848 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
typedef struct { u8 pad0[0x64]; f32 f64; f32 f68; u8 pad6C[0x80 - 0x6C]; u8 j80[0xE8 - 0x80]; f32 fE8; u8 padEC[0x100 - 0xEC]; vu0_v4 v100; u8 pad110[4]; s32 f114; s32 f118; u8 pad11C[0x144 - 0x11C]; s32 f144; } P_003AF848;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x42 - 0x20]; u8 f42; u8 pad43[0x68 - 0x43]; P_003AF848 *f68; u8 pad6C[0xF8 - 0x6C]; f32 fF8; } M_003AF848;
f32 func_0038CF38(void *, void *);
f32 func_0038D160(f32, f32);
f32 func_0038DBA0(f32, f32);
f32 func_0038CEA8(void *);
void func_0038CAD0();
f32 func_003824E0(f32, f32);
f32 func_0038DAB8(f32, f32);
f32 func_0038DB00(f32, f32);
f32 func_0038CED8(void *);
void func_00382760(void *, f32, f32, f32);
void func_L01_0044E850(void *, void *, s32, f32, f32);

/* Turns the character's head and upper body. It looks at a forced point, at the hero when he is
   close and in front, or at a random point picked every few seconds, within angle limits. */
void func_L03_003AF848(void *moby_ptr) {
    M_003AF848 *moby = (M_003AF848 *)moby_ptr;
    P_003AF848 *pvars = moby->f68;
    vu0_v4 to_target;
    vu0_q qa, qb;
    vu0_v4 target;
    vu0_v4 eye_pos;
    f32 pitch, yaw, rand_yaw, rand_pitch;
    f32 spring = 0.02f;
    f32 max_step = 0.3f;

    if (moby->f42 == 1) {
        pitch = 0.0f;
        yaw = pitch;
    } else {
        if (pvars->f144 != 0) {
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(moby->pos));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->v100));
        } else {
            if (func_0038CF38(&moby->pos, &D_001A4BE0.pos) < 8.0f &&
                func_0038DBA0(moby->fF8, func_0038D160(D_001A4BE0.pickup_point.x - moby->pos.x, D_001A4BE0.pickup_point.y - moby->pos.y)) < 1.5707964f) {
                if (0.01f < func_0038CEA8(&D_001A4BE0.vel)) {
                    pvars->f114 = 100;
                } else {
                    func_0038CAD0(&pvars->f114);
                }
            } else if (pvars->f114 != 0) {
                pvars->f114 = 0;
                pvars->v100 = *(vu0_v4 *)&D_001A4BE0.pickup_point;
            }
            if (((s32 (*)(s32 *))func_0038CAD0)(&pvars->f118)) {
                pvars->f118 = (func_003824E0(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f;
                rand_yaw = func_0038DAB8(moby->fF8, func_003824E0(-90.0f, 90.0f) * 0.017453292f);
                rand_pitch = func_003824E0(0.0f, 30.0f) * 0.017453292f;
                func_00382760(&pvars->v100, 6.0f, rand_yaw, rand_pitch);
                vec_add_ab(&pvars->v100, &pvars->v100, &moby->pos);
            }
            if (pvars->f114 != 0) {
                spring = 0.04f;
                max_step = 0.3f;
                target = *(vu0_v4 *)&D_001A4BE0.pickup_point;
            } else {
                target = pvars->v100;
            }
            eye_pos = moby->pos;
            eye_pos.z += 2.0f;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(target));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(eye_pos));
        }
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(to_target) : "j"(qa));
        yaw = func_0038DB00(func_0038D160(to_target.x, to_target.y), moby->fF8);
        pitch = -func_0038D160(func_0038CED8(&to_target), to_target.z);
    }
    if (yaw > 1.2217305f) {
        yaw = 1.2217305f;
    } else if (yaw < -1.2217305f) {
        yaw = -1.2217305f;
    }
    if (pitch > 0.08726646f) {
        pitch = 0.08726646f;
    } else if (pitch < -0.5235988f) {
        pitch = -0.5235988f;
    }
    pvars->f68 = yaw * 0.8f;
    pvars->fE8 = yaw * 0.2f;
    pvars->f64 = pitch;
    func_L01_0044E850(moby, pvars, 0, spring * 1.44f, max_step * 1.44f);
    func_L01_0044E850(moby, pvars->j80, 1, spring * 1.44f, max_step * 1.44f);
}
/* localdecomp:end func_L03_003AF848 */






















