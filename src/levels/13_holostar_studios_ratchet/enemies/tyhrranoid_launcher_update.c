#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L13_003B8010 */
typedef struct {
    s32 w0;
    s32 w4;
    f32 f8;
    f32 fC;
    s32 w10;
    s32 w14;
    s32 w18;
    f32 f1C;
    f32 f20;
    s32 w24;
    s32 w28;
} V_3B8010;

__asm__(".extern D_L13_001DF59C, 4");
extern u8 (*D_L13_001DF59C)[0x100];
extern s32 D_L13_001DF0C0;
extern vu0_v4 (*D_L13_001DF680)[8];
extern u8 D_00142CA0[];
extern u8 D_001A4C60[];
extern void func_003C2880(void *);
extern s32 func_00382380(void *, s32, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0043B510(s32);
extern f32 func_003C4088(f32, f32, f32);
extern void *func_L13_0034C658(s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L13_0034C730(void *, void *, void *);

/* Update of a launcher: while the hero is inside its trigger cuboid it takes a waiting moby from
   its group and launches it from another cuboid in a slightly random direction, at a rate set by
   where in the trigger cuboid the hero is. */
void func_L13_003B8010(u8 *moby) {
    V_3B8010 *vars = *(V_3B8010 **)(moby + 0x68);
    vu0_v4 local;
    vu0_v4 start;
    vu0_v4 target;

    if (moby[0x20] == 0) {
        if (vars->w24 != 0 && D_00142CA0[0x1D] != 0) {
            func_003C2880(moby);
            return;
        }
        if (func_00382380(D_001A4C60, vars->w0, 0) != 0) {
            func_L01_004450F0(moby, 1, -1);
        }
        if (vars->w28 >= 0) {
            if (vars->w10 == -1 || D_L13_001DF59C[vars->w10][0x20] == 0xFE ||
                D_L13_001DF59C[vars->w10][0x20] == 0xFD) {
                func_L01_0043B510(vars->w28);
            }
        }
    }
    if (moby[0x20] == 1) {
        void *waiting;
        f32 rate;
        f32 angle;
        if (func_00382380(D_001A4C60, vars->w0, &local) == 0) {
            func_L01_004450F0(moby, 0, -1);
            return;
        }
        rate = func_003C4088(vars->f8, vars->fC, (local.z + 1.0f) * 0.5f);
        if (vars->w14 + (s32)(50.0f / rate) < D_L13_001DF0C0) {
            waiting = func_L13_0034C658(vars->w4);
            if (waiting != 0) {
                f32 heading = func_0038D160(local.x, local.y);
                angle = func_0038DAB8(heading, func_L01_00443A18(0.0f, vars->f20 * 0.017453292f));
                start = D_L13_001DF680[vars->w18][3];
                target.x = func_0038D098(angle) * vars->f1C;
                target.y = func_0038D0B0(angle) * vars->f1C;
                target.z = 0.0f;
                vec_add_ab(&target, &start, &target);
                func_L13_0034C730(waiting, &start, &target);
                vars->w14 = D_L13_001DF0C0;
            }
        }
    }
}
/* localdecomp:end func_L13_003B8010 */
