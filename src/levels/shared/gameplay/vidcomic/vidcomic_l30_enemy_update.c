#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;

/* localdecomp:start func_L30_003A1AF8 */
#include "vu0.h"
__asm__(".extern D_L30_001DE8FC, 4");
extern s32 D_L30_001DE8FC;
__asm__(".extern D_L30_001DE994, 4");
extern f32 D_L30_001DE994;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2880(void *);
extern s32 func_L01_004561B8(void *);
extern void func_L30_003A1D08_003A1AF8(void *);
extern void func_L30_003A14F8(void *);
extern void func_L30_003A1A68(void *);
extern void func_L30_003A22F0_003A1AF8(void *);
extern void func_L30_003A2608_003A1AF8(void *);
extern void func_L30_003A3070(void *);
extern void func_L30_003A2C68(void *, s32);
extern void func_L30_003A2FA8(void *);
extern void func_L30_003A2808_003A1AF8(void *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Q_3A1AF8;
typedef struct {
    Q_3A1AF8 x0;
    u8 p10[0x20 - 0x10]; Q_3A1AF8 x20; Q_3A1AF8 centre;
    u8 p40[0x54 - 0x40]; s32 x54;
    u8 p58[0x6C - 0x58]; f32 radius;
} V_3A1AF8;
typedef struct {
    u8 p0[0x10]; Q_3A1AF8 x10; u8 x20; u8 p21[0x60 - 0x21]; u8 x60;
    u8 p61[0xAA - 0x61]; s16 xAA;
    u8 pAC[0xF4 - 0xAC]; f32 xF4;
} O_3A1AF8;

/* Update of a vid-comic enemy (classes 0x1946 and 0x1C1A): places the moby one radius from its
   collision center along its tilt, runs the handler for its state, then handles hits and the
   hero. State 0x42 is death, with the explosion or debris for its class. */
void func_L30_003A1AF8(O_3A1AF8 *moby) {
    V_3A1AF8 *pvars = *(V_3A1AF8 **)((u8 *)moby + 0x68);
    Q_3A1AF8 offset;
    Q_3A1AF8 drag;

    offset.x = func_0038D098(func_0038DAB8(-moby->xF4, -1.5707964f)) * pvars->radius;
    offset.z = func_0038D0B0(func_0038DAB8(-moby->xF4, -1.5707964f)) * pvars->radius;
    offset.y = 0.0f;
    vec_add_ba(&moby->x10, &offset, &pvars->centre);
    switch (moby->x20) {
    case 1:
        func_L30_003A1D08_003A1AF8(moby);
        break;
    case 0x42:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->x54 & 1) {
                D_L30_001DE8FC--;
            }
            func_003A52A0(1, 0, moby);
            func_003A52A0(3, 0, moby);
        }
        if (moby != 0) {
            if (moby->xAA == 0x1946) {
                func_L30_003A14F8(moby);
            }
            if (moby->xAA == 0x1C1A) {
                func_L30_003A1A68(moby);
            }
        }
        func_003C2880(moby);
        return;
    case 2:
        func_L30_003A22F0_003A1AF8(moby);
        break;
    case 3:
        func_L30_003A2608_003A1AF8(moby);
        break;
    case 0:
    case 4:
        func_L30_003A3070(moby);
        break;
    case 5:
        if (moby->x60 & 2) {
            func_L30_003A2C68(moby, 1);
        }
        break;
    case 6:
        func_L30_003A2FA8(moby);
        break;
    case 7:
        if (func_L01_004561B8(moby) != 0) {
            func_0038CF68(&drag, &pvars->x20, -D_L30_001DE994);
            vec_add_ab(&pvars->x0, &pvars->x0, &drag);
        }
        if (moby->x60 & 2) {
            func_L30_003A2C68(moby, 2);
        }
        break;
    }
    func_L30_003A2808_003A1AF8(moby);
}
/* localdecomp:end func_L30_003A1AF8 */

/* localdecomp:start func_L30_003A1D08 */
#include "vu0.h"
typedef struct {
    Vec4 velocity;
    Vec4 target;
    Vec4 x20;
    Vec4 centre;
    f32 x40;
    f32 x44;
    u8 pad48[0x4C - 0x48];
    s32 x4C;
    s32 x50;
    u8 pad54[0x5C - 0x54];
    f32 x5C;
    u8 pad60[0x64 - 0x60];
    s32 x64;
    u8 pad68[0x6C - 0x68];
    f32 radius;
    u8 pad70[0x74 - 0x70];
    f32 x74;
    u8 pad78[0x80 - 0x78];
    f32 path_x[32];
    f32 path_z[32];
} V_003A1D08;
typedef struct {
    u8 pad[0x48];
    f32 x48;
    u8 pad4C[0x68 - 0x4C];
    V_003A1D08 *x68;
    u8 pad6C[0xF4 - 0x6C];
    f32 xF4;
    f32 xF8;
} O_003A1D08;
extern u8 D_001A4BE0[];
extern s32 D_L30_001DF2C0_003A1D08;
extern s32 D_L30_001DE93C_003A1D08;
__asm__(".extern D_L30_001DE93C_003A1D08, 4");
extern s32 D_L30_001DE8EC_003A1D08;
__asm__(".extern D_L30_001DE8EC_003A1D08, 4");
extern f32 D_L30_001DE8F0_003A1D08;
__asm__(".extern D_L30_001DE8F0_003A1D08, 4");
extern f32 D_L30_001DE930_003A1D08;
__asm__(".extern D_L30_001DE930_003A1D08, 4");
extern f32 D_L30_001DE8BC_003A1D08;
__asm__(".extern D_L30_001DE8BC_003A1D08, 4");
extern f32 D_L30_001DE8B0_003A1D08;
__asm__(".extern D_L30_001DE8B0_003A1D08, 4");
extern f32 D_L30_001DE988_003A1D08;
__asm__(".extern D_L30_001DE988_003A1D08, 4");
extern f32 D_L30_001DE958_003A1D08;
__asm__(".extern D_L30_001DE958_003A1D08, 4");
extern f32 D_L30_001DE95C_003A1D08;
__asm__(".extern D_L30_001DE95C_003A1D08, 4");
extern f32 D_L30_001DE964_003A1D08;
__asm__(".extern D_L30_001DE964_003A1D08, 4");
extern f32 D_L30_001DE8A8_003A1D08;
__asm__(".extern D_L30_001DE8A8_003A1D08, 4");
extern f32 D_L30_001DE8A4_003A1D08;
__asm__(".extern D_L30_001DE8A4_003A1D08, 4");
extern u8 D_L30_001E1221_003A1D08;
extern Vec4 D_L30_001E1200_003A1D08 __attribute__((section(".sdata")));
extern Vec4 D_L30_001E9020_003A1D08;
extern s32 func_L01_004561B8_003A1D08(void *);
extern void func_L30_003A20D0_003A1D08(void *, s32 *, f32 *, s32, s32);
extern void func_L02_003BA9F8_003A1D08(void *, void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L30_0034D1E8_003A1D08(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 func_0038CEA8(void *);
extern s32 func_L01_003FB640_003A1D08(void *, s32, u8 *, f32);
extern void func_L30_003A2C68_003A1D08(void *, s32);
extern s32 func_0038CAD0(void *);
extern f32 func_L30_0034C9F8_003A1D08(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_00448890_003A1D08(void *, f32, void *, f32, f32, f32, s32);
extern void func_0038CE90(void *, void *, void *);
/* State 1 of the vid-comic enemy: every few frames picks the path point ahead of it as the
   target, accelerates across its surface normal towards it, moves as a colliding sphere, bounces
   off walls and tilts to follow its motion. */
void func_L30_003A1D08(O_003A1D08 *moby) {
    V_003A1D08 *pvars = moby->x68;
    s32 entered = 0;
    s32 point_index;
    f32 point_distance = 9999.0f;
    s32 target_point;
    s32 ahead;
    s32 collided;
    f32 f;
    Vec4 to_target;
    Vec4 along;
    Vec4 across;
    Vec4 step;
    Vec4 push;
    Vec4 gravity;
    Vec4 cross;

    if (func_L01_004561B8_003A1D08(moby)) {
        qzero(pvars);
        entered = 1;
        pvars->x50 = pvars->x64;
    }
    /* Spread the path search over frames: each moby takes its turn by address. */
    if ((D_L30_001DF2C0_003A1D08 & D_L30_001DE93C_003A1D08) == (((s32)moby >> 8) & D_L30_001DE93C_003A1D08) || entered) {
        func_L30_003A20D0_003A1D08(moby, &point_index, &point_distance, 1, 1);
        if (point_index != -1 && pvars->x4C <= point_index) {
            pvars->x4C = point_index;
        }
        ahead = pvars->x4C + D_L30_001DE8EC_003A1D08;
        target_point = 31;
        if (ahead <= 31) {
            target_point = ahead;
        }
        pvars->target.f[0] = pvars->path_x[target_point];
        pvars->target.f[1] = *(f32 *)(D_001A4BE0 + 0x84);
        pvars->target.f[2] = pvars->path_z[target_point];
    }
    vec_sub_ab(&to_target, &pvars->target, &pvars->centre);
    func_L02_003BA9F8_003A1D08(&to_target, &pvars->x20, &along, &across);
    func_0038CF68(&step, &across, pvars->x5C);
    vec_add_ab(&pvars->velocity, &pvars->velocity, &step);
    func_0038CF68(&gravity, &pvars->x20, D_L30_001DE8F0_003A1D08);
    collided = func_L30_0034D1E8_003A1D08(moby, &pvars->centre, pvars, &gravity, pvars->radius, 0.0f, 0.0f, pvars->x74, D_L30_001DE930_003A1D08, 0.0f, 1, 1, 1, 0);
    if (D_L30_001E1221_003A1D08 != 0) {
        vec_sub_ba(&pvars->x20, &D_L30_001E1200_003A1D08, &pvars->centre);
        func_0038CF68(&push, &pvars->x20, -pvars->radius);
        vec_add_ab(&pvars->centre, &D_L30_001E1200_003A1D08, &push);
        func_0038CF68(&pvars->x20, &pvars->x20, 1.0f);
        qzero(pvars);
    } else if (collided == 0) {
        if (func_L01_003FB640_003A1D08(&pvars->centre, 2, 0, pvars->radius + func_0038CEA8(pvars) + D_L30_001DE8BC_003A1D08)) {
            vec_sub_ba(&pvars->x20, &D_L30_001E9020_003A1D08, &pvars->centre);
            func_0038CF68(&push, &pvars->x20, -pvars->radius);
            vec_add_ab(&pvars->centre, &D_L30_001E9020_003A1D08, &push);
            func_0038CF68(&pvars->x20, &pvars->x20, 1.0f);
            func_L02_003BA9F8_003A1D08(pvars, &pvars->x20, &along, &across);
            pvars->velocity.q = across.q;
        } else {
            func_L30_003A2C68_003A1D08(moby, 2);
        }
    }
    moby->x48 = D_L30_001DE8B0_003A1D08 * func_0038CEA8(pvars) / D_L30_001DE988_003A1D08;
    if (func_0038CAD0(&pvars->x50)) {
        func_L30_003A2C68_003A1D08(moby, 7);
    }
    if (func_0038CEA8(&pvars->x20) > 0.0f) {
        f = func_L30_0034C9F8_003A1D08(&pvars->x20);
        f = func_0038DAB8(f, 1.5707964f);
        func_L01_00448890_003A1D08(&moby->xF4, f, &pvars->x40, D_L30_001DE958_003A1D08, D_L30_001DE95C_003A1D08, D_L30_001DE964_003A1D08, 0);
        func_0038CE90(&cross, pvars, &pvars->x20);
        if (cross.f[1] < 0.0f) {
            f = D_L30_001DE8A8_003A1D08;
        } else {
            f = D_L30_001DE8A4_003A1D08;
        }
        func_L01_00448890_003A1D08(&moby->xF8, f, &pvars->x44, D_L30_001DE958_003A1D08, D_L30_001DE95C_003A1D08, D_L30_001DE964_003A1D08, 0);
    }
}
/* localdecomp:end func_L30_003A1D08 */

/* localdecomp:start func_L30_003A20D0 */
#include "vu0.h"
/* log (needs --flags=-mvu0-use-vf0-vf2 --as ps2as):
 * 1. first draft from retail: 108 diff (loop counter shared with the computed start)
 * 2. separate start, i = start in each loop: 12 diff (temps' registers)
 * 3. start = x4C; if (x180 > D) start++: MATCH
 */
typedef struct {
    u8 pad[0x20];
    Vec4 x20;
    Vec4 centre;
    u8 pad40[0x4C - 0x40];
    s32 point_index;
    u8 pad50[0x80 - 0x50];
    f32 path_x[32];
    f32 path_z[32];
    s32 same_point_frames;
} V_003A20D0;
typedef struct {
    u8 pad[0x68];
    V_003A20D0 *x68;
} O_003A20D0;
extern s32 D_L30_001DE9F4;
__asm__(".extern D_L30_001DE9F4, 4");
extern s32 D_L30_001DE8EC;
__asm__(".extern D_L30_001DE8EC, 4");
extern void func_L02_003BA9F8(void *, void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
/* Finds the point of the moby's 32-point path (x and z) nearest to it, searching all points or a
   window from the last one; with mode non-zero it only considers points ahead of its heading and
   compares the sideways distance. Writes the index (-1 if none) and distance, and counts how
   long the result has stayed the same. */
void func_L30_003A20D0(void *moby, s32 *out_index, f32 *out_distance, s32 search_all, s32 mode) {
    V_003A20D0 *pvars = ((O_003A20D0 *)moby)->x68;
    s32 i;
    s32 start;
    s32 end;

    *out_index = -1;
    *out_distance = 9999.0f;
    if (search_all) {
        start = 0;
        end = 32;
    } else {
        start = pvars->point_index;
        if (pvars->same_point_frames > D_L30_001DE9F4) {
            start++;
        }
        end = start + D_L30_001DE8EC;
        if (start >= 32) {
            start = 31;
        }
        if (end >= 32) {
            end = 31;
        }
    }
    if (mode == 0) {
        for (i = start; i <= end; i++) {
            f32 dx = pvars->centre.f[0] - pvars->path_x[i];
            f32 dz = pvars->centre.f[2] - pvars->path_z[i];
            f32 d = dx * dx + dz * dz;
            if (d < *out_distance) {
                *out_index = i;
                *out_distance = d;
            }
        }
    } else {
        for (i = start; i <= end; i++) {
            Vec4 to_point __attribute__((aligned(16)));
            Vec4 along;
            Vec4 across;
            qzero(&to_point);
            to_point.f[0] = pvars->path_x[i];
            to_point.f[2] = pvars->path_z[i];
            vec_sub_ab(&to_point, &to_point, &pvars->centre);
            func_L02_003BA9F8(&to_point, &pvars->x20, &along, &across);
            if (func_0038CE68(&pvars->x20, &along) < 0.0f) {
                if (func_0038CEA8(&across) < *out_distance) {
                    *out_distance = func_0038CEA8(&across);
                    *out_index = i;
                }
            }
        }
    }
    if (pvars->point_index == *out_index) {
        pvars->same_point_frames++;
    } else {
        pvars->same_point_frames = 0;
    }
}
/* localdecomp:end func_L30_003A20D0 */

/* localdecomp:start func_L30_003A22F0 */
#include "vu0.h"
/* log (needs --flags=-mvu0-use-vf0-vf2 --as ps2as):
 * 1. first draft from retail: 76 diff
 * 2. ternary inside the call's arguments (not if/else): 12 (clamp registers)
 * 3. clamp through a second variable, i = 31; if (j <= 31) i = j: 2
 * 4. v->x50 > v->x68 (load order): MATCH
 */
typedef struct {
    Vec4 velocity;
    Vec4 target;
    Vec4 x20;
    Vec4 centre;
    f32 x40;
    f32 x44;
    s32 x48;
    s32 point_index;
    s32 x50;
    u8 pad54[0x60 - 0x54];
    f32 acceleration;
    u8 pad64[0x68 - 0x64];
    s32 x68;
    f32 radius;
    u8 pad70[0x78 - 0x70];
    f32 x78;
    u8 pad7C[0x80 - 0x7C];
    f32 path_x[32];
    f32 path_z[32];
} V_003A22F0;
typedef struct {
    u8 pad[0x48];
    f32 x48;
    u8 pad4C[0x68 - 0x4C];
    V_003A22F0 *x68;
    u8 pad6C[0xAA - 0x6C];
    s16 xAA;
    u8 padAC[0xF4 - 0xAC];
    f32 xF4;
    f32 xF8;
} O_003A22F0;
extern u8 D_001A4BE0[];
extern u8 D_L30_001DE910;
__asm__(".extern D_L30_001DE910, 1");
extern s32 D_L30_001DE93C;
__asm__(".extern D_L30_001DE93C, 4");
extern s32 D_L30_001DE8EC;
__asm__(".extern D_L30_001DE8EC, 4");
extern s32 D_L30_001DE998;
__asm__(".extern D_L30_001DE998, 4");
extern f32 D_L30_001DE99C;
__asm__(".extern D_L30_001DE99C, 4");
extern f32 D_L30_001DE904;
__asm__(".extern D_L30_001DE904, 4");
extern f32 D_L30_001DE930;
__asm__(".extern D_L30_001DE930, 4");
extern f32 D_L30_001DE958;
__asm__(".extern D_L30_001DE958, 4");
extern f32 D_L30_001DE95C;
__asm__(".extern D_L30_001DE95C, 4");
extern f32 D_L30_001DE964;
__asm__(".extern D_L30_001DE964, 4");
extern f32 D_L30_001DE8A4;
__asm__(".extern D_L30_001DE8A4, 4");
extern f32 D_L30_001DE8A8;
__asm__(".extern D_L30_001DE8A8, 4");
extern f32 D_L30_001DE8D8;
__asm__(".extern D_L30_001DE8D8, 4");
extern f32 D_L30_001DE990;
__asm__(".extern D_L30_001DE990, 4");
extern s32 D_L30_001DF2C0;
extern u8 D_L30_001D66B0[] __attribute__((section(".sdata")));
extern Vec4 D_L30_001E9020;
extern void func_L30_003A2DE8(void *);
extern s32 func_L01_004561B8(void *);
extern void func_L30_003A20D0(void *, s32 *, f32 *, s32, s32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_L30_003A2C68(void *, s32);
extern f32 func_0038CEA8(void *);
/* State 2 of the vid-comic enemy: flies towards a path point ahead with a speed that pulses over
   D_L30_001DE998 frames, and after a delay, if it touches the world, turns to state 3 heading
   for the contact point. */
void func_L30_003A22F0(O_003A22F0 *moby) {
    V_003A22F0 *pvars = moby->x68;
    s32 entered = 0;
    s32 point_index;
    f32 point_distance;
    s32 target_point;
    s32 frame;
    s32 ahead;
    f32 pulse;
    Vec4 to_target __attribute__((aligned(16)));

    if (D_L30_001DE910) {
        func_L30_003A2DE8(moby);
    }
    if (func_L01_004561B8(moby)) {
        qzero(&pvars->x20);
        pvars->x50 = 0;
        entered = 1;
        pvars->x20.f[2] = -1.0f;
        pvars->x44 = 0;
    }
    if ((D_L30_001DF2C0 & D_L30_001DE93C) == (((s32)moby >> 8) & D_L30_001DE93C) || entered) {
        func_L30_003A20D0(moby, &point_index, &point_distance, entered, 0);
        if (point_index != -1) {
            pvars->point_index = point_index;
        }
        ahead = pvars->point_index + D_L30_001DE8EC;
        target_point = 31;
        if (ahead <= 31) {
            target_point = ahead;
        }
        pvars->target.f[0] = pvars->path_x[target_point];
        pvars->target.f[1] = *(f32 *)(D_001A4BE0 + 0x84);
        pvars->target.f[2] = pvars->path_z[target_point];
    }
    frame = pvars->x50 + 1;
    pvars->x50 = frame;
    pulse = func_0038DB48((f32)(frame % D_L30_001DE998) / (f32)D_L30_001DE998 * 3.1415927f);
    vec_sub_ba(&to_target, &pvars->target, &pvars->centre);
    pulse = func_0038D0B0(pulse);
    func_0038CF68(&to_target, &to_target, pvars->acceleration * (D_L30_001DE99C * pulse + 1.0f));
    vec_add_ba(&pvars->velocity, &pvars->velocity, &to_target);
    func_L30_0034D1E8(moby, &pvars->centre, pvars, D_L30_001D66B0, pvars->radius, 0.0f, pvars->x78, pvars->x78, D_L30_001DE930, 0.0f, 1, 0, 0, 1);
    func_L01_00448890(&moby->xF4, 0.0f, &pvars->x40, D_L30_001DE958, D_L30_001DE95C, D_L30_001DE964, 0);
    func_L01_00448890(&moby->xF8, pvars->velocity.f[0] > 0.0f ? D_L30_001DE8A8 : D_L30_001DE8A4, &pvars->x44, D_L30_001DE958, D_L30_001DE95C, D_L30_001DE964, 0);
    if (moby->xAA != 0x1C1A && pvars->x50 > pvars->x68
        && (D_L30_001DF2C0 & D_L30_001DE93C) == (((s32)moby >> 8) & D_L30_001DE93C)
        && func_L01_003FB640(&pvars->centre, 2, 0, D_L30_001DE904)) {
        pvars->target.q = D_L30_001E9020.q;
        vec_sub_ab(&pvars->x20, &pvars->target, &pvars->centre);
        func_0038CF68(&pvars->x20, &pvars->x20, 1.0f);
        func_L30_003A2C68(moby, 3);
        return;
    }
    moby->x48 = D_L30_001DE8D8 * func_0038CEA8(pvars) / D_L30_001DE990;
}
/* localdecomp:end func_L30_003A22F0 */

/* localdecomp:start func_L30_003A2608 */
#include "vu0.h"
/* log (needs --flags=-mvu0-use-vf0-vf2 --as ps2as):
 * 1. j-form by hand: 119 diff (vf roles, $gp globals via lui)
 * 2. ps2as + .extern hints, .sdata on the vector global: 94 diff
 * 3. vu0.h helpers (vec_sub_ba/vec_add_ab/vec_sub_ab): 40 diff (s0 = &v->x30 CSE'd)
 * 4. if/else for the select, scalar u8 flag: 16; .sdata on D_L30_001D66B0: 10
 * 5. func_L30_0034D1E8 floats-before-ints prototype: 3 (flag in v0, retail v1)
 * 6. func_L30_0034D1E8 returns s32 (retail: lw $v0, 0xBC($sp) at its exit): MATCH
 */
typedef struct {
    Vec4 velocity;
    Vec4 target;
    Vec4 x20;
    Vec4 centre;
    f32 x40;
    f32 x44;
    u8 pad48[0x60 - 0x48];
    f32 acceleration;
    u8 pad64[0x6C - 0x64];
    f32 radius;
    u8 pad70[0x78 - 0x70];
    f32 x78;
} V_003A2608;
typedef struct {
    u8 pad[0x48];
    f32 x48;
    u8 pad4C[0x68 - 0x4C];
    V_003A2608 *x68;
    u8 pad6C[0xF4 - 0x6C];
    f32 xF4;
    f32 xF8;
} O_003A2608;
extern u8 D_L30_001DE910;
__asm__(".extern D_L30_001DE910, 1");
extern f32 D_L30_001DE930;
__asm__(".extern D_L30_001DE930, 4");
extern f32 D_L30_001DE958;
__asm__(".extern D_L30_001DE958, 4");
extern f32 D_L30_001DE95C;
__asm__(".extern D_L30_001DE95C, 4");
extern f32 D_L30_001DE964;
__asm__(".extern D_L30_001DE964, 4");
extern f32 D_L30_001DE8A4;
__asm__(".extern D_L30_001DE8A4, 4");
extern f32 D_L30_001DE8A8;
__asm__(".extern D_L30_001DE8A8, 4");
extern f32 D_L30_001DE8D8;
__asm__(".extern D_L30_001DE8D8, 4");
extern f32 D_L30_001DE990;
__asm__(".extern D_L30_001DE990, 4");
extern u8 D_L30_001D66B0[] __attribute__((section(".sdata")));
extern u8 D_L30_001E1220;
extern Vec4 D_L30_001E11F0 __attribute__((section(".sdata")));
extern void func_L30_003A2DE8(void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 func_0038CEA8(void *);
extern f32 func_L30_0034C9F8(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_L30_003A2C68(void *, s32);
/* State 3 of the vid-comic enemy: accelerates to its target point, and on hitting the world
   snaps to the surface and switches to state 5. Tilts to follow its motion. */
void func_L30_003A2608(O_003A2608 *moby) {
    V_003A2608 *pvars = moby->x68;
    Vec4 to_target;
    Vec4 push;
    Vec4 to_target_new;

    if (D_L30_001DE910) {
        func_L30_003A2DE8(moby);
    }
    vec_sub_ba(&to_target, &pvars->target, &pvars->centre);
    func_0038CF68(&to_target, &to_target, pvars->acceleration);
    vec_add_ab(&pvars->velocity, &pvars->velocity, &to_target);
    func_L30_0034D1E8(moby, &pvars->centre, pvars, D_L30_001D66B0, pvars->radius, 0.0f, pvars->x78, pvars->x78, D_L30_001DE930, 0.0f, 1, 0, 0, 1);
    if (D_L30_001E1220 != 0) {
        vec_sub_ba(&pvars->x20, &D_L30_001E11F0, &pvars->centre);
        func_0038CF68(&push, &pvars->x20, -pvars->radius);
        vec_add_ab(&pvars->centre, &D_L30_001E11F0, &push);
        func_0038CF68(&pvars->x20, &pvars->x20, 1.0f);
        func_L30_003A2C68(moby, 5);
    }
    if (func_0038CEA8(pvars) > 0.0f) {
        f32 angle = func_L30_0034C9F8(&pvars->x20);
        angle = func_0038DAB8(angle, 1.5707964f);
        func_L01_00448890(&moby->xF4, angle, &pvars->x40, D_L30_001DE958, D_L30_001DE95C, D_L30_001DE964, 0);
        vec_sub_ab(&to_target_new, &pvars->target, &pvars->centre);
        func_0038CE90(&push, pvars, &to_target_new);
        if (push.f[1] < 0.0f) {
            angle = D_L30_001DE8A8;
        } else {
            angle = D_L30_001DE8A4;
        }
        func_L01_00448890(&moby->xF8, angle, &pvars->x44,
                          D_L30_001DE958, D_L30_001DE95C, D_L30_001DE964, 0);
    }
    moby->x48 = D_L30_001DE8D8 * func_0038CEA8(pvars) / D_L30_001DE990;
}
/* localdecomp:end func_L30_003A2608 */

/* localdecomp:start func_L30_003A2808 */
#include "vu0.h"
/* log (needs --flags=-mvu0-use-vf0-vf2 --as ps2as):
 * 1. first draft (hero as D_001A4BE0 + off, goto to the shared 2AF8 call): 182 diff
 * 2. hero pointer local for the whole function: 90 (anchor kept in one saved reg)
 * 3. tails duplicated per branch instead of the goto (cross-jumped back): branch shape right
 * 4. hero pointer per block: 8; func_003A52A0 as s32 (v0 busy): 4 (vf1/vf2 swapped)
 * 5. one h assigned per block, block-local pointer in the last block: MATCH
 */
typedef struct M_003A2808 {
    u8 pad[0x10];
    Vec4 x10;
    u8 x20;
    u8 pad21[0x68 - 0x21];
    struct V_003A2808 *x68;
    u8 pad6C[0xA8 - 0x6C];
    u8 xA8;
    u8 padA9;
    s16 xAA;
} M_003A2808;
typedef struct V_003A2808 {
    Vec4 velocity;
    u8 pad10[0x30 - 0x10];
    Vec4 centre;
    u8 pad40[0x54 - 0x40];
    s32 flags;
    s32 x58;
    u8 pad5C[0x7C - 0x5C];
    s32 fuse_timer;
    u8 pad80[0xFC - 0x80];
    f32 xFC;
    u8 pad100[0x17C - 0x100];
    f32 x17C;
} V_003A2808;
typedef struct {
    u8 pad[0x10];
    Vec4 x10;
    M_003A2808 *x20;
    u8 pad24[0x2C - 0x24];
    f32 x2C;
} P_003A2808;
extern u8 D_001A4BE0[];
extern s32 D_L30_001DF2C0;
extern s32 D_L30_001E9018[];
extern s32 D_L30_001DE954;
__asm__(".extern D_L30_001DE954, 4");
extern f32 D_L30_001DE9F8;
__asm__(".extern D_L30_001DE9F8, 4");
extern f32 D_L30_001DE980;
__asm__(".extern D_L30_001DE980, 4");
extern f32 D_L30_001DE97C;
__asm__(".extern D_L30_001DE97C, 4");
extern s32 D_L30_001DE8C0;
__asm__(".extern D_L30_001DE8C0, 4");
extern f32 D_L30_001DE8AC;
__asm__(".extern D_L30_001DE8AC, 4");
extern f32 D_L30_001DE92C;
__asm__(".extern D_L30_001DE92C, 4");
extern s32 D_L30_001DE940;
__asm__(".extern D_L30_001DE940, 4");
extern f32 D_L30_001DE8D4;
__asm__(".extern D_L30_001DE8D4, 4");
extern P_003A2808 *func_L01_00447490(void *, u32, s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L30_003A2C68(void *, s32);
extern void func_L30_003A2AF8(void *);
extern void func_L30_0034CB68(void *, void *, s32, s32, s32, s32, f32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_0038CAD0(void *);
extern f32 func_0038CF00(void *, void *);
/* Runs after the enemy's state handler. A queued hit knocks it flying (state 6) or kills it
   (state 0x42) and sets off nearby explosives; it also keeps the moby in the hero's depth plane,
   damages the hero on contact, counts down the chain-blast fuse and kills it when it falls low
   enough. */
void func_L30_003A2808(M_003A2808 *moby) {
    V_003A2808 *pvars = moby->x68;
    u8 *hero_data;
    P_003A2808 *hit;
    M_003A2808 *attacker;
    s16 attacker_class;
    Vec4 to_hero __attribute__((aligned(16)));
    f32 floor_point[3];
    Vec4 push __attribute__((aligned(16)));

    hit = func_L01_00447490(moby, 0x10000, 0);
    if (hit != 0) {
        moby->xA8 = 0xFF;
        if (moby->x20 != 4) {
            if (moby->xAA != 0x1C1A || pvars->fuse_timer + D_L30_001DE954 < D_L30_001DF2C0) {
                if (hit->x2C > 0.0f) {
                    attacker = hit->x20;
                    if (attacker != 0) {
                        attacker_class = attacker->xAA;
                        if (attacker_class != 0x1946 && attacker_class != 0x1C1A) {
                            hero_data = D_001A4BE0;
                            if (attacker_class == (*(M_003A2808 **)(hero_data + 0x25C0))->xAA) {
                                push.q = hit->x10.q;
                                func_0038CF68(&push, &push, 1.0f);
                                func_0038CF68(pvars, hero_data + 0x110, D_L30_001DE9F8);
                                vec_add_ba(&pvars->velocity, &pvars->velocity, &push);
                                func_0038CF68(pvars, pvars, func_003824E0(D_L30_001DE980, D_L30_001DE97C));
                                func_L30_003A2C68(moby, 6);
                            } else if (attacker_class == 0x1678) {
                                vec_sub_ba(&pvars->velocity, &pvars->centre, &attacker->x10);
                                func_0038CF68(pvars, pvars, func_003824E0(D_L30_001DE980, D_L30_001DE97C));
                                func_L30_003A2C68(moby, 6);
                            } else {
                                func_L30_003A2C68(moby, 0x42);
                            }
                            func_L30_003A2AF8(moby);
                        }
                    }
                }
            }
        }
    }
    if (moby->x20 == 6) {
        func_L30_003A2AF8(moby);
    }
    hero_data = D_001A4BE0;
    moby->x10.f[1] = *(f32 *)(hero_data + 0x84);
    if ((D_L30_001DF2C0 & D_L30_001DE8C0) == (((s32)moby >> 8) & D_L30_001DE8C0)) {
        if (moby->x20 != 4) {
            vec_sub_ba(&to_hero, hero_data + 0x80, &moby->x10);
            func_0038CF68(&to_hero, &to_hero, 1.0f);
            func_L30_0034CB68(moby, &to_hero, 1, -1, 0, 0, D_L30_001DE8AC, D_L30_001DE92C);
            if (D_L30_001E9018[0] != 0 && D_L30_001E9018[0] == *(s32 *)(hero_data + 0x25C0) && pvars->x58 == 0) {
                func_003A52A0(0, 0, moby);
                pvars->x58 = D_L30_001DE940;
            }
        }
    }
    if ((pvars->flags & 4) && func_0038CAD0(&pvars->fuse_timer)) {
        func_L30_003A2AF8(moby);
        func_L30_003A2C68(moby, 0x42);
    }
    if (moby->x20 != 4) {
        u8 *hero_data2 = D_001A4BE0;
        floor_point[0] = pvars->xFC;
        floor_point[1] = *(f32 *)(hero_data2 + 0x84);
        floor_point[2] = pvars->x17C;
        if (func_0038CF00(&pvars->centre, floor_point) <= D_L30_001DE8D4 && moby->x20 != 0x42) {
            func_L30_003A2C68(moby, 0x42);
        }
    }
}
/* localdecomp:end func_L30_003A2808 */

/* localdecomp:start func_L30_003A2AF8 */
#include "vu0.h"

typedef struct {
    vu0_v4 vel;
    u8 pad10[0x54 - 0x10];
    s32 flags;
    u8 pad58[0x7C - 0x58];
    s32 fuse_timer;
} V_003A2AF8;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    void *vars;
} M_003A2AF8;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    V_003A2AF8 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 xAA;
} O_003A2AF8;

__asm__(".extern D_L30_001DE8F8, 4");
__asm__(".extern D_L30_001DE8E8, 4");
__asm__(".extern D_L30_001DE9FC, 4");
extern f32 D_L30_001DE8F8;
extern s32 D_L30_001DE8E8;
extern f32 D_L30_001DE9FC;
extern O_003A2AF8 *D_L30_001ED080[];
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);

/* Sets off every unfused explosive moby (class 0x1946) within D_L30_001DE8F8 of this one: flags
   it, gives it a fuse that is longer the farther it is, and pushes it away. */
void func_L30_003A2AF8(void *moby_ptr)
{
    M_003A2AF8 *moby = moby_ptr;
    void *pvars = moby->vars;
    s32 count;
    s32 i;
    O_003A2AF8 *other;
    V_003A2AF8 *other_pvars;
    Vec4 away;

    count = func_003D4D00(&moby->pos, 1, moby, 0, D_L30_001DE8F8);
    for (i = 0; i < count; i++) {
        other = D_L30_001ED080[i];
        if (other == 0 || other->xAA != 0x1946) {
            continue;
        }
        other_pvars = other->vars;
        if (other_pvars == 0 || (other_pvars->flags & 4)) {
            continue;
        }
        other_pvars->flags |= 4;
        other_pvars->fuse_timer = (s32)((f32)D_L30_001DE8E8 * 0.5f
                       * (func_0038CF00(&moby->pos, &other->pos) / D_L30_001DE8F8 + 1.0f));
        vec_sub_ba(&away, &other->pos, &moby->pos);
        func_0038CE20(&away, &away, func_0038CEA8(pvars) * D_L30_001DE9FC);
        vec_add_ab(&other_pvars->vel, &other_pvars->vel, &away);
    }
}
/* localdecomp:end func_L30_003A2AF8 */
