#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_0032A4D8 */
typedef struct {
    s32 n;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} Path_0032A4D8;
typedef struct {
    u8 pad0[0x90];
    s32 t90[4];
    u8 padA0[0x15C - 0xA0];
    s32 i15C;
    s32 i160;
    f32 f164;
    f32 f168;
    u8 pad16C[4];
    f32 f170;
    f32 f174;
    f32 f178;
    u8 pad17C[4];
    vu0_v4 v180;
    vu0_v4 v190;
} S_0032A4D8;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0xC0 - 0x20];
    u8 mC0[0x30];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} O_0032A4D8;
typedef struct {
    u8 pad0[0x70];
    vu0_v4 r70;
} T_0032A4D8;
extern Path_0032A4D8 *D_L05_0021ED80[];
extern u8 *D_L05_001DFC80;
__asm__(".extern D_L05_001DC8B4, 4");
extern f32 D_L05_001DC8B4;
__asm__(".extern D_L05_001DC8B8, 4");
extern f32 D_L05_001DC8B8;
__asm__(".extern D_L05_001DC8C0, 4");
extern f32 D_L05_001DC8C0;
__asm__(".extern D_L05_001DC8C4, 4");
extern f32 D_L05_001DC8C4;
__asm__(".extern D_L05_001DC8C8, 4");
extern f32 D_L05_001DC8C8;
extern f32 func_L01_00477ED0(s32, s32, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern f32 func_L05_0032A238(S_0032A4D8 *, Path_0032A4D8 *, s32 *, f32, f32);
extern void func_L05_0032A360(S_0032A4D8 *, Path_0032A4D8 *, s32, void *, f32);
extern void func_L01_003ABF48(O_0032A4D8 *, S_0032A4D8 *, void *, f32 *, f32 *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern f32 func_0038DBA0(f32, f32);

/* Flies the moby one frame along its current path towards a stop, easing speed and turning and
   banking it, and matching the stop cuboid's rotation at the ends. Returns 0 once it is at the
   end of the path and level with that rotation, otherwise 1. */
s32 func_L05_0032A4D8(O_0032A4D8 *moby, S_0032A4D8 *pvars) {
    vu0_v4 segment_dir;
    vu0_v4 previous_position = moby->pos;
    vu0_v4 target_rotation;
    vu0_v4 ahead_point;
    vu0_v4 to_ahead;
    f32 tmp;
    s32 segment;
    Path_0032A4D8 *path = D_L05_0021ED80[pvars->i160];
    T_0032A4D8 *stop_cuboid = (T_0032A4D8 *)(D_L05_001DFC80 + (pvars->t90[pvars->i15C] << 7));
    f32 distance_left = func_L01_00477ED0(pvars->i160, 1, pvars->v180.w, pvars->f164, 20.0f);
    f32 path_position;
    f32 ahead_position;
    f32 facing_dot;
    f32 look_ahead;
    /* Dead initialiser (sp is set again from dot below). It is the only use of the 20.0 after the
     * call, so cse gives the call's argument and this compare one pseudo that crosses the call:
     * retail's 20.0 in the saved $f20 (mov.s $f14,$f20). Flow drops the dead stores, jump2 the
     * leftover branch and its compare. Precedent: rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c
     * gives a constant a second use with a dead store (velocity[2] = 0.0f) so it stays in a saved
     * register. No live form exists: retail deletes the compare in flow2, after reload. */
    f32 speed_limit = (distance_left < 20.0f) ? distance_left : 20.0f;
    f32 segment_fraction;
    s32 arrived;
    s32 at_end;

    if (pvars->f164 < 0.0f) {
        vec_sub_ba(&segment_dir, &path->pts[0], &pvars->v180);
    } else {
        segment = pvars->f164;
        if (segment == path->n - 1) {
            vec_sub_ba(&segment_dir, &pvars->v190, &path->pts[segment]);
        } else {
            vec_sub_ba(&segment_dir, &path->pts[segment + 1], &path->pts[segment]);
        }
    }
    func_0038CF68(&segment_dir, &segment_dir, 1.0f);
    facing_dot = func_0038CE68(&segment_dir, moby->mC0);
    if (facing_dot <= 0.0f) {
        speed_limit = D_L05_001DC8B8;
    } else {
        facing_dot = facing_dot * D_L05_001DC8B4;
        if (1.0f < facing_dot) {
            facing_dot = 1.0f;
        }
        speed_limit = D_L05_001DC8B8 + (20.0f - D_L05_001DC8B8) * facing_dot;
    }
    tmp = 0.0f;
    func_003C41A0(&tmp, &pvars->f168, distance_left, 0.0032000002f, 0.0032000002f, speed_limit * 0.020000001f);
    arrived = 0;
    path_position = func_L05_0032A238(pvars, path, &segment, pvars->f164, pvars->f168);
    pvars->f164 = path_position;
    at_end = 0;
    if (segment >= path->n - 1) {
        segment = path->n - 1;
        at_end = 1;
    }
    segment_fraction = path_position - segment;
    if (at_end && 1.0f <= segment_fraction) {
        segment_fraction = 1.0f;
        arrived = 1;
        pvars->f164 = path_position - pvars->f168 / path->pts[segment].w;
    }
    func_L05_0032A360(pvars, path, segment, &moby->pos, segment_fraction);
    target_rotation.x = 0.0f;
    if ((target_rotation.x < pvars->v180.w && segment == -1) || (pvars->v180.w < target_rotation.x && segment == 0)) {
        func_L01_003ABF48(moby, pvars, &previous_position, &target_rotation.x, &target_rotation.y);
        target_rotation.x = func_0038DAB8(target_rotation.x, stop_cuboid->r70.x);
        if (0.43633232f < target_rotation.y) {
            target_rotation.y = 0.43633232f;
        } else if (target_rotation.y < -0.43633232f) {
            target_rotation.y = -0.43633232f;
        }
        target_rotation.y = func_0038DAB8(target_rotation.y, stop_cuboid->r70.y);
        target_rotation.z = moby->fF8;
    } else if (segment >= path->n - 2) {
        func_L01_003ABF48(moby, pvars, &previous_position, &target_rotation.x, &target_rotation.y);
        target_rotation.x = -target_rotation.x;
        target_rotation.y = -target_rotation.y;
        target_rotation.x = func_0038DAB8(target_rotation.x, stop_cuboid->r70.x);
        if (0.43633232f < target_rotation.y) {
            target_rotation.y = 0.43633232f;
        } else if (target_rotation.y < -0.43633232f) {
            target_rotation.y = -0.43633232f;
        }
        target_rotation.y = func_0038DAB8(target_rotation.y, stop_cuboid->r70.y);
        target_rotation.z = stop_cuboid->r70.z;
    } else {
        look_ahead = pvars->f168 * D_L05_001DC8C0;
        if (D_L05_001DC8C4 < look_ahead) {
            look_ahead = D_L05_001DC8C4;
        } else if (look_ahead < D_L05_001DC8C8) {
            look_ahead = D_L05_001DC8C8;
        }
        ahead_position = func_L05_0032A238(pvars, path, &segment, pvars->f164, look_ahead);
        segment = ahead_position;
        func_L05_0032A360(pvars, path, segment, &ahead_point, ahead_position - segment);
        vec_sub_ab(&to_ahead, &ahead_point, &moby->pos);
        target_rotation.y = -func_0038D160(func_0038CED8(&to_ahead), to_ahead.z);
        if (0.43633232f < target_rotation.y) {
            target_rotation.y = 0.43633232f;
        } else if (target_rotation.y < -0.43633232f) {
            target_rotation.y = -0.43633232f;
        }
        target_rotation.z = func_0038D160(to_ahead.x, to_ahead.y);
    }
    func_L01_00448890(&moby->fF4, target_rotation.y, &pvars->f174, 0.00069813174f, 0.00069813174f, 0.10471976f, 0);
    func_L01_00448890(&moby->fF8, target_rotation.z, &pvars->f178, 0.0010471976f, 0.0010471976f, 0.10471976f, 0);
    target_rotation.x = func_0038DAB8(target_rotation.x, pvars->f178 * pvars->f168 * -50.0f);
    if (0.43633232f < target_rotation.x) {
        target_rotation.x = 0.43633232f;
    } else if (target_rotation.x < -0.43633232f) {
        target_rotation.x = -0.43633232f;
    }
    func_L01_00448890(&moby->fF0, target_rotation.x, &pvars->f170, 0.00069813174f, 0.00069813174f, 0.10471976f, 0);
    target_rotation = stop_cuboid->r70;
    if (0.01f < __builtin_fabsf(func_0038DBA0(moby->fF0, target_rotation.x))
        || 0.01f < __builtin_fabsf(func_0038DBA0(moby->fF4, target_rotation.y))
        || 0.01f < __builtin_fabsf(func_0038DBA0(moby->fF8, target_rotation.z))) {
        arrived = 0;
    }
    return arrived ^ 1;
}
/* localdecomp:end func_L05_0032A4D8 */

/* localdecomp:start func_L05_0032AB50 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_0032AB50;
typedef struct {
    u8 p0[0x70];
    s32 f70;
    u8 p74[0x80 - 0x74];
    s32 f80;
    u8 p84[4];
    s32 f88;
    s32 f8C;
    s32 t90[4];
    s32 tA0[4];
    s32 tB0[4];
    u8 pC0[0xE0 - 0xC0];
    s32 tE0[4];
    s32 tF0[4];
    u8 p100[0x130 - 0x100];
    s32 t130[8];
    f32 f150;
    f32 f154;
    f32 f158;
    s32 f15C;
    u8 p160[0x16C - 0x160];
    s32 f16C;
} S_0032AB50;
extern u8 *D_L05_001DFC80;
extern void func_L01_00477BC0(s32, s32);
extern void func_L05_00328E98(void *obj, Vec4_0032AB50 a, Vec4_0032AB50 b);
extern void func_L05_00328EC0(void *obj, void *target, Vec4_0032AB50 a, Vec4_0032AB50 b);
extern f32 func_003824E0(f32, f32);
extern void func_L05_00328F00(u8 *, S_0032AB50 *);
extern void func_L05_00329618(u8 *, S_0032AB50 *);
extern void func_L05_003298C0(u8 *, S_0032AB50 *);
extern s32 func_L05_00329DA8(u8 *, S_0032AB50 *);
extern void func_L01_004450F0(void *, s32, s32);

/* Sets up the moby on its first frame: prepares the lengths of its stops' paths, randomizes
   three phases and, if pvars +0x70 says it is unlocked, places it at a chosen stop's cuboid
   (state 2); otherwise it enters state 1 with no collision. */
void func_L05_0032AB50(u8 *moby, S_0032AB50 *pvars) {
    s32 i;
    s32 k;
    s32 j;
    s32 stop;
    u8 *stop_cuboid;
    Vec4_0032AB50 position;
    Vec4_0032AB50 rotation;

    for (i = 0; i < 4; i++) {
        if (pvars->t90[i] != -1) {
            func_L01_00477BC0(pvars->tA0[i], 0);
            if (pvars->tB0[i] != -1) {
                func_L01_00477BC0(pvars->tB0[i], 0);
            }
        }
    }
    for (k = 0; k < 4; k++) {
        if (pvars->tE0[k] != -1) {
            func_L01_00477BC0(pvars->tF0[k], 0);
        }
    }
    *(u16 *)(moby + 0x32) = 0x80;
    moby[0x30] = 0xFF;
    pvars->f16C = -1;
    pvars->f80 = 0;
    pvars->f8C = 0;
    position = *(Vec4_0032AB50 *)(moby + 0x10);
    rotation = *(Vec4_0032AB50 *)(moby + 0xF0);
    func_L05_00328E98(pvars, position, rotation);
    pvars->f150 = func_003824E0(-0.2f, 0.2f);
    pvars->f154 = func_003824E0(0.0f, 3.1415927f);
    pvars->f158 = func_003824E0(0.0f, 3.1415927f);
    pvars->f88 = 0;
    for (j = 7; j >= 0; j--) {
        pvars->t130[j] = 0;
    }
    if (pvars->f70 == 0) {
        func_L05_00328F00(moby, pvars);
    }
    func_L05_00329618(moby, pvars);
    func_L05_003298C0(moby, pvars);
    if (pvars->f70 != 0) {
        func_L01_004450F0(moby, 2, -1);
        stop = func_L05_00329DA8(moby, pvars);
        pvars->f15C = stop;
        stop_cuboid = D_L05_001DFC80 + (pvars->t90[stop] << 7);
        position = *(Vec4_0032AB50 *)(stop_cuboid + 0x30);
        rotation = *(Vec4_0032AB50 *)(stop_cuboid + 0x70);
        func_L05_00328EC0(moby, pvars, position, rotation);
    } else {
        pvars->f15C = -1;
        func_L01_004450F0(moby, 1, -1);
        *(u16 *)(moby + 0x34) |= 1;
        *(s32 *)(moby + 0x98) = 0;
    }
}
/* localdecomp:end func_L05_0032AB50 */
