#include "common.h"

/* types of func_L35_003A45A0, from upstream's L35_003A29A8.c */
typedef struct { u8 pad[0x1C]; s32 mode; } Row;
typedef struct { u8 pad[0x100]; Row rows[4]; } State;

/* types of func_L35_003A42F8, from upstream's L35_003A29A8.c */
typedef struct { u8 pad[0x1C]; s32 kind; } Entry_003A42F8;
typedef struct { u8 pad[0x100]; Entry_003A42F8 entries[4]; } State_003A42F8;

/* declared by functions of L35_003A29A8.c, which this file was cut from */
extern void func_L01_004450F0(u8 *moby, s32 a, s32 b);
extern s32 func_0038CAD0(void *);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_L35_003A48F0(u8 *a0);
extern void func_L35_003A4A88(u8 *a0);
extern void func_L35_003A3D10(u8 *);
extern void func_L35_003A4BD8(u8 *a0);
extern void func_L35_003A4180(u8 *a0, s32 a1);
extern void func_L35_003A42F8(u8 *self);
extern void func_L35_003A45A0(u8 *obj);
extern void func_L35_003A4D00(u8 *m);

/* localdecomp:start func_L35_003A4180 */
extern void func_L01_004450F0(u8 *moby, s32 a, s32 b);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern f32 D_L35_001DEA30;
extern s32 D_L35_001DEA34;
extern f32 D_L35_001DEA20;
extern s32 D_L35_001DE9F0;
extern f32 D_L35_001DEA14;
extern f32 D_L35_001DEA0C;
__asm__(".extern D_L35_001DEA30, 4");
__asm__(".extern D_L35_001DEA34, 4");
__asm__(".extern D_L35_001DEA20, 4");
__asm__(".extern D_L35_001DE9F0, 4");
__asm__(".extern D_L35_001DEA14, 4");
__asm__(".extern D_L35_001DEA0C, 4");

/* Puts this rocket-firing enemy into a new state and starts that state's animation, setting the
   playback speed where the state needs its own. */
void func_L35_003A4180(u8 *moby, s32 state) {
    func_L01_004450F0(moby, state, -1);
    switch (moby[0x20]) {
    case 1:
        func_003C3A10(moby, 7, (s32)D_L35_001DEA30, D_L35_001DEA34);
        *(f32 *)(moby + 0x48) = D_L35_001DEA20;
        *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x44) + *(f32 *)(moby + 0x4C);
        break;
    case 3:
        if (moby[0x43] != 2) {
            func_003C3A10(moby, 2, 0, D_L35_001DE9F0);
        }
        break;
    case 4:
        if (moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, D_L35_001DE9F0);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 5:
        if (moby[0x43] != 6) {
            func_003C3A10(moby, 6, 0, D_L35_001DE9F0);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 6:
        if (moby[0x94] != 6) {
            if (moby[0x43] != 5) {
                func_003C3A10(moby, 5, (s32)D_L35_001DEA14, D_L35_001DE9F0);
            }
            *(f32 *)(moby + 0x48) = D_L35_001DEA0C;
        }
        break;
    case 2:
    case 7:
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, D_L35_001DE9F0);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 8:
        if (moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, D_L35_001DE9F0);
        }
        break;
    case 0:
    case 0x42:
        break;
    }
}
/* localdecomp:end func_L35_003A4180 */

/* localdecomp:start func_L35_003A42F8 */
#include "vu0.h"
extern void func_L35_003A4180(u8 *a0, s32 a1);
extern s32 func_L01_004561B8(u8 *);
extern f32 func_L01_004395E0(u8 *);
extern s32 func_0038CAD0(void *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L35_003A5780(f32 *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L35_003A3D10(u8 *);
extern s32 func_L31_00346798(u8 *, f32, f32, f32);
extern s32 func_L01_00456500(void *, s32);
extern f32 D_L35_001DEA18;
extern f32 D_L35_001DE9E8;
extern f32 D_L35_001DE9EC;
extern f32 D_L35_001DEA08;
extern u8 D_1A4C60[];

/* Size metadata for the file's single-pass assembler; no instructions. */
__asm__(".extern D_L35_001DEA18, 4");
__asm__(".extern D_L35_001DE9E8, 4");
__asm__(".extern D_L35_001DE9EC, 4");
__asm__(".extern D_L35_001DEA08, 4");

/* Aimed attack of the rocket enemy: waits out the pause before a burst, then fires rockets at an
   interval, sweeping or randomizing the aim between the action's two angles. When the burst ends
   it picks the next action and state. */
void func_L35_003A42F8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *action;
    f32 lean_angle;
    f32 muzzle_pos[4];
    s32 action_index = *(s32 *)(pvars + 0x180);
    if (action_index < 0 || action_index >= *(s32 *)(pvars + 0x188)) {
        func_L35_003A4180(moby, 5);
        return;
    }
    action = pvars + 0x100 + action_index * 32;
    if (func_L01_004561B8(moby))
        *(s32 *)(pvars + 0xF8) = *(s32 *)(action + 0x10);
    if (func_L01_004395E0(moby) > D_L35_001DEA18)
        *(s32 *)(moby + 0x48) = 0;
    /* 0x198 is the pause before the burst, 0x19C the burst length, 0xF8 the gap between shots. */
    if (!func_0038CAD0(pvars + 0x198)) return;
    if (!func_0038CAD0(pvars + 0x19C)) {
        f32 left_yaw_error = fabs_asm(func_0038DB00(D_L35_001DE9E8, *(f32 *)(moby + 0xF8)));
        s32 faces_left = left_yaw_error < fabs_asm(func_0038DB00(D_L35_001DE9EC, *(f32 *)(moby + 0xF8)));
        lean_angle = 0.7853981852531433f;
        if (faces_left) lean_angle = 2.356194496154785f;
        /* Action kind 1 sweeps the aim over the burst; kind 0 picks a random angle after each
           shot. */
        if (*(s32 *)(action + 0x1C) == 1) {
            *(f32 *)(pvars + 0x190) = func_003C4088(*(f32 *)(action + 8), *(f32 *)(action + 12), 1.0f - (f32)*(s32 *)(pvars + 0x19C) / (f32)((*(s32 *)(action + 0x18) * 5 + 2) / 6));
        }
        *(f32 *)(pvars + 0xB0) = func_0038DB00(*(f32 *)(pvars + 0x190), lean_angle);
        if (func_0038CAD0(pvars + 0xF8)) {
            func_003C2F58(moby, 0, muzzle_pos);
            muzzle_pos[1] = *(f32 *)(D_1A4C60 + 4);
            *(s32 *)(pvars + 0xF8) = *(s32 *)(action + 0x10);
            func_003A52A0(0, 0, moby);
            func_L35_003A5780(muzzle_pos, *(f32 *)(pvars + 0x190));
            if (*(s32 *)(action + 0x1C) == 0)
                *(f32 *)(pvars + 0x190) = func_003824E0(*(f32 *)(action + 8), *(f32 *)(action + 12));
        }
    } else {
        *(s32 *)(pvars + 0x198) = (*(s32 *)(action + 0x14) * 5 + 2) / 6;
        func_L35_003A3D10(moby);
        if (!func_L31_00346798(moby, D_L35_001DE9E8, D_L35_001DE9EC, D_L35_001DEA08)) {
            func_L35_003A4180(moby, 8);
            return;
        }
        if (*(s32 *)(pvars + 0x18C) != -1 && !func_L01_00456500(D_1A4C60, *(s32 *)(pvars + 0x18C))) {
            func_L35_003A4180(moby, 2);
            return;
        }
        if (((State_003A42F8 *)pvars)->entries[*(s32 *)(pvars + 0x180)].kind == 2)
            func_L35_003A4180(moby, 7);
        else
            func_L35_003A4180(moby, 6);
    }
}
/* localdecomp:end func_L35_003A42F8 */

/* localdecomp:start func_L35_003A45A0 */
/* PAL port of the NTSC-U match src/us/levels/func_L35_003A2CA0.c */
#include "vu0.h"
extern f32 D_L35_001DE9E8;
__asm__(".extern D_L35_001DE9E8, 4");
extern f32 D_L35_001DE9EC;
__asm__(".extern D_L35_001DE9EC, 4");
extern s32 D_L35_001DE9F0;
__asm__(".extern D_L35_001DE9F0, 4");
extern s32 D_L35_001DE9F4;
__asm__(".extern D_L35_001DE9F4, 4");
extern f32 D_L35_001DEA08;
__asm__(".extern D_L35_001DEA08, 4");
extern f32 D_L35_001DEA0C;
__asm__(".extern D_L35_001DEA0C, 4");
extern f32 D_L35_001DEA10;
__asm__(".extern D_L35_001DEA10, 4");
extern f32 D_L35_001DEA40;
__asm__(".extern D_L35_001DEA40, 4");
extern f32 D_L35_001DEA4C;
__asm__(".extern D_L35_001DEA4C, 4");
extern f32 D_L35_001DEA58;
__asm__(".extern D_L35_001DEA58, 4");
extern u8 D_001A4C60[];
extern s32 D_L35_001E1D80;
__asm__(".extern D_L35_001E1D80, 16");

extern void func_L35_003A4180(u8 *a0, s32 a1);
extern s32 func_L01_004561B8(u8 *);
extern f32 func_L01_004395E0(u8 *);
extern s32 func_0038CAD0(void *);
extern f32 func_0038DB00(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L35_003A5780(f32 *, f32);
extern void func_L35_003A3D10(u8 *);
extern s32 func_L31_00346798(u8 *, f32, f32, f32);
extern s32 func_L01_00456500(void *, s32);
extern s32 func_L01_0044E1B8(u8 *, f32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);


/* Level-shot attack of the rocket enemy: like the aimed attack, but each rocket flies straight
   left or right, on the firing frame of animation 4. Also keeps the enemy on the ground. */
void func_L35_003A45A0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *action;
    s32 faces_left = 1;
    f32 left_yaw_error, right_yaw_error;
    f32 muzzle_pos[4];

    left_yaw_error = fabs_asm(func_0038DB00(D_L35_001DE9E8, *(f32 *)(moby + 0xF8)));
    right_yaw_error = fabs_asm(func_0038DB00(D_L35_001DE9EC, *(f32 *)(moby + 0xF8)));
    faces_left = left_yaw_error < right_yaw_error;
    if (func_L01_004561B8(moby)) {
        *(s32 *)(pvars + 0xF8) = 0;
    }
    if (*(s32 *)(pvars + 0x180) < 0 || *(s32 *)(pvars + 0x180) >= *(s32 *)(pvars + 0x188)) {
        func_L35_003A4180(moby, 5);
        return;
    }
    action = pvars + 0x100 + *(s32 *)(pvars + 0x180) * 32;
    if (func_0038CAD0(pvars + 0x198) && !func_0038CAD0(pvars + 0x19C)) {
        if (func_0038CAD0(pvars + 0xF8)) {
            f32 anim_frame = func_L01_004395E0(moby);
            *(s32 *)(pvars + 0xF8) = *(s32 *)(action + 0x10);
            if ((*(long *)(moby + 0x40) & 0xFFFF0000) == 0x4040000 && anim_frame < D_L35_001DEA10) {
                func_003C2F58(moby, 0, muzzle_pos);
                muzzle_pos[1] = *(f32 *)(D_001A4C60 + 4);
                func_003A52A0(0, 0, moby);
                func_L35_003A5780(muzzle_pos, faces_left ? 3.14159274f : 0.0f);
            }
            func_003C3A10(moby, 4, 0, D_L35_001DE9F4);
            *(f32 *)(moby + 0x48) = D_L35_001DEA0C;
        }
        if ((*(long *)(moby + 0x40) & 0xFFFF0000) == 0x4040000) {
            if (func_L01_0044E1B8(moby, D_L35_001DEA10)) {
                func_003C2F58(moby, 0, muzzle_pos);
                muzzle_pos[1] = *(f32 *)(D_001A4C60 + 4);
                func_003A52A0(0, 0, moby);
                func_L35_003A5780(muzzle_pos, faces_left ? 3.14159274f : 0.0f);
            }
        }
    } else if (*(long *)(pvars + 0x198) == 0) {
        *(s32 *)(pvars + 0x198) = (*(s32 *)(action + 0x14) * 5 + 2) / 6;
        func_L35_003A3D10(moby);
        if (!func_L31_00346798(moby, D_L35_001DE9E8, D_L35_001DE9EC, D_L35_001DEA08)) {
            func_L35_003A4180(moby, 8);
        } else if (*(s32 *)(pvars + 0x18C) != -1 && !func_L01_00456500(D_001A4C60, *(s32 *)(pvars + 0x18C))) {
            func_L35_003A4180(moby, 2);
        } else if (((State *)pvars)->rows[*(s32 *)(pvars + 0x180)].mode == 2) {
            func_L35_003A4180(moby, 7);
        } else {
            func_L35_003A4180(moby, 6);
        }
    }
    if (moby[0x60] & 2) {
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, D_L35_001DE9F0);
        }
        *(f32 *)(moby + 0x48) = D_L35_001DEA0C;
    }
    func_L30_0034D1E8(moby, moby + 0x10, pvars + 0xE0, &D_L35_001E1D80, D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C, 0.0f, 0.0f,
                      D_L35_001DEA58, 1, 1, 1, 0);
}
/* localdecomp:end func_L35_003A45A0 */

/* localdecomp:start func_L35_003A48F0 */
#include "vu0.h"
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L31_00346798(u8 *, f32, f32, f32);
extern f32 func_L01_004395E0(u8 *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038DB00(f32, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L35_003A4180(u8 *a0, s32 a1);
extern f32 D_L35_001DE9E8;
extern f32 D_L35_001DE9EC;
extern f32 D_L35_001DE9F8;
extern f32 D_L35_001DEA08;
extern f32 D_L35_001DEA24;
extern f32 D_L35_001DEA28_003A48F0;
extern f32 D_L35_001DEA40;
extern f32 D_L35_001DEA4C_003A48F0;
__asm__(".extern D_L35_001DE9E8, 4");
__asm__(".extern D_L35_001DE9EC, 4");
__asm__(".extern D_L35_001DE9F8, 4");
__asm__(".extern D_L35_001DEA08, 4");
__asm__(".extern D_L35_001DEA24, 4");
__asm__(".extern D_L35_001DEA28_003A48F0, 4");
__asm__(".extern D_L35_001DEA40, 4");
__asm__(".extern D_L35_001DEA4C_003A48F0, 4");

/* State 1 of the rocket enemy: falls under gravity and, once the animation has played far
   enough, goes to wait, walk or turn depending on whether it is at its post and facing the right
   way. */
void func_L35_003A48F0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 anim_frame;

    if (func_L01_004561B8(moby) != 0) {
        func_L30_0034D1E8(moby, moby + 0x10, pvars + 0xE0, ((u8 *)&D_L35_001E1D80), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A48F0,
                          0.0f, 0.0f, D_L35_001DEA28_003A48F0, 1, 1, 1, 0);
    }
    func_L30_0034D1E8(moby, moby + 0x10, pvars + 0xE0, ((u8 *)&D_L35_001E1D80), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A48F0,
                      0.0f, 0.0f, D_L35_001DEA28_003A48F0, 1, 1, 1, 0);
    anim_frame = func_L01_004395E0(moby);
    if (!(moby[0x60] & 2) && !(D_L35_001DEA24 < anim_frame)) {
        return;
    }
    if (func_0038CF00(pvars + 0xD0, moby + 0x10) < D_L35_001DE9F8) {
        if (func_L31_00346798(moby, D_L35_001DE9E8, D_L35_001DE9EC, D_L35_001DEA08) != 0) {
            func_L35_003A4180(moby, 2);
        } else {
            func_L35_003A4180(moby, 8);
        }
    } else {
        if (fabs_asm(func_0038DB00(*(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0xD0) ? D_L35_001DE9EC : D_L35_001DE9E8,
                                   *(f32 *)(moby + 0xF8))) <= D_L35_001DEA08) {
            func_L35_003A4180(moby, 3);
        } else {
            func_L35_003A4180(moby, 8);
        }
    }
}
/* localdecomp:end func_L35_003A48F0 */

/* localdecomp:start func_L35_003A4A88 */
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L31_00346798(u8 *, f32, f32, f32);
extern s32 func_0038CAD0(void *);
extern s32 func_L30_0034D8D8(void *, f32);
extern s32 func_L01_00456500(void *, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L35_003A4180(u8 *a0, s32 a1);
typedef int Q_003A4A88 __attribute__((mode(TI)));
extern f32 D_L35_001DE9E8;
extern f32 D_L35_001DE9EC;
extern f32 D_L35_001DEA08;
extern f32 D_L35_001DEA50_003A4A88;
extern s32 D_L35_001DE9F0;
extern f32 D_L35_001DEA40;
extern f32 D_L35_001DEA4C_003A4A88;
extern f32 D_L35_001DEA58_003A4A88;
__asm__(".extern D_L35_001DE9E8, 4");
__asm__(".extern D_L35_001DE9EC, 4");
__asm__(".extern D_L35_001DEA08, 4");
__asm__(".extern D_L35_001DEA50_003A4A88, 4");
__asm__(".extern D_L35_001DE9F0, 4");
__asm__(".extern D_L35_001DEA40, 4");
__asm__(".extern D_L35_001DEA4C_003A4A88, 4");
__asm__(".extern D_L35_001DEA58_003A4A88, 4");

/* Waiting state of the rocket enemy: turns when the hero is on its other side, and starts an
   attack once the pause is over, the enemy is in view and the hero is inside its attack area.
   Also plays a flinch after a hit (probably). */
void func_L35_003A4A88(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    func_L01_004561B8(moby);
    if (func_L31_00346798(moby, D_L35_001DE9E8, D_L35_001DE9EC, D_L35_001DEA08) == 0) {
        func_L35_003A4180(moby, 8);
        return;
    }
    if (func_0038CAD0(pvars + 0x198) != 0 && func_L30_0034D8D8(moby + 0x10, D_L35_001DEA50_003A4A88) != 0) {
        if (*(s32 *)(pvars + 0x18C) == -1 || func_L01_00456500(&D_001A4C60, *(s32 *)(pvars + 0x18C)) != 0) {
            func_L35_003A4180(moby, 4);
            return;
        }
    }
    if (*(s32 *)(pvars + 0x194) != 0) {
        *(s32 *)(pvars + 0x194) = 0;
        if (moby[0x43] != 8) {
            func_003C3A10(moby, 8, 0, D_L35_001DE9F0);
        }
    }
    if ((moby[0x60] & 2) && moby[0x43] != 0) {
        func_003C3A10(moby, 0, 0, D_L35_001DE9F0);
    }
    func_L30_0034D1E8(moby, moby + 0x10, pvars + 0xE0, ((u8 *)&D_L35_001E1D80), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A4A88,
                      0.0f, 0.0f, D_L35_001DEA58_003A4A88, 1, 1, 1, 0);
}
/* localdecomp:end func_L35_003A4A88 */

/* localdecomp:start func_L35_003A4BD8 */
/* log: first draft 10 diff (la split); D_L35_001E1D80 as .sdata + .extern 16 -> MATCH with divs row 2. */
#include "vu0.h"
extern s32 func_L01_004561B8(u8 *);
extern void func_L31_00346B10(void *, void *, f32, f32, f32, f32, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 func_0038CEA8(void *);
extern void func_L35_003A4180(u8 *a0, s32 a1);
extern f32 D_L35_001DEA44;
extern f32 D_L35_001DE9F8;
extern f32 D_L35_001DEA48_003A4BD8;
extern f32 D_L35_001DEA40;
extern f32 D_L35_001DEA58_003A4BD8;
extern f32 D_L35_001DEA4C_003A4BD8;
extern f32 D_L35_001DEA3C;
__asm__(".extern D_L35_001DEA44, 4");
__asm__(".extern D_L35_001DE9F8, 4");
__asm__(".extern D_L35_001DEA48_003A4BD8, 4");
__asm__(".extern D_L35_001DEA40, 4");
__asm__(".extern D_L35_001DEA58_003A4BD8, 4");
__asm__(".extern D_L35_001DEA4C_003A4BD8, 4");
__asm__(".extern D_L35_001DEA3C, 4");

/* Walking state of the rocket enemy: steers toward its post along x, scales the walk animation
   with its speed, and returns to waiting on arrival. */
void func_L35_003A4BD8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *velocity;
    f32 anim_speed;

    func_L01_004561B8(moby);
    velocity = pvars + 0xE0;
    func_L31_00346B10(moby, velocity, *(f32 *)(pvars + 0xD0), D_L35_001DE9F8, D_L35_001DEA48_003A4BD8, D_L35_001DEA44, D_L35_001DEA44);
    func_L30_0034D1E8(moby, moby + 0x10, velocity, ((u8 *)&D_L35_001E1D80), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A4BD8,
                      D_L35_001DEA48_003A4BD8, 0.0f, D_L35_001DEA58_003A4BD8, 1, 1, 1, 0);
    anim_speed = D_L35_001DEA3C * func_0038CEA8(velocity) / D_L35_001DEA48_003A4BD8;
    *(f32 *)(moby + 0x48) = anim_speed;
    if (5.0f < anim_speed) {
        *(f32 *)(moby + 0x48) = 5.0f;
    } else if (anim_speed < 0.5f) {
        *(f32 *)(moby + 0x48) = 0.5f;
    }
    if (fabs_asm(*(f32 *)(pvars + 0xD0) - *(f32 *)(moby + 0x10)) < D_L35_001DE9F8) {
        func_L35_003A4180(moby, 2);
    }
}
/* localdecomp:end func_L35_003A4BD8 */

/* localdecomp:start func_L35_003A4D00 */
#include "vu0.h"
typedef int Q_003A4D00 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} V_003A4D00;
extern f32 D_L35_001DE9E8;
extern f32 D_L35_001DE9EC;
extern f32 D_L35_001DE9F8;
extern f32 D_L35_001DEA08;
extern f32 D_L35_001DEA3C;
extern f32 D_L35_001DEA48_003A4D00;
extern f32 D_L35_001DEA5C;
extern f32 D_L35_001DEA60;
extern f32 D_L35_001DEA64;
extern f32 D_L35_001DEA68;
__asm__(".extern D_L35_001DE9E8, 4");
__asm__(".extern D_L35_001DE9EC, 4");
__asm__(".extern D_L35_001DE9F8, 4");
__asm__(".extern D_L35_001DEA08, 4");
__asm__(".extern D_L35_001DEA3C, 4");
__asm__(".extern D_L35_001DEA48_003A4D00, 4");
__asm__(".extern D_L35_001DEA5C, 4");
__asm__(".extern D_L35_001DEA60, 4");
__asm__(".extern D_L35_001DEA64, 4");
__asm__(".extern D_L35_001DEA68, 4");

extern s32 func_L01_004561B8(u8 *);
extern f32 func_0038DB00(f32, f32);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern void func_L35_003A4180(u8 *a0, s32 a1);

/* Turning state of the rocket enemy: rotates its yaw toward left or right (facing the hero when
   it is at its post, the post otherwise), then goes on to wait or walk. */
void func_L35_003A4D00(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 at_post = 1;
    f32 target_yaw;
    f32 yaw_left;
    union {
        Q_003A4D00 q;
        V_003A4D00 v;
    } face_point;

    if (!(fabs_asm(*(f32 *)(pvars + 0xD0) - *(f32 *)(moby + 0x10)) < D_L35_001DE9F8)) {
        at_post = 0;
    }
    if (func_L01_004561B8(moby)) {
        *(s32 *)(pvars + 0xE0) = 0;
        *(s32 *)(pvars + 0x1A0) = 0;
    }
    if (at_post == 0) {
        face_point.q = *(Q_003A4D00 *)(pvars + 0xD0);
    } else {
        face_point.q = (*(Q_003A4D00 *)&D_001A4C60);
    }
    if (*(f32 *)(moby + 0x10) < face_point.v.x) {
        target_yaw = D_L35_001DE9EC;
    } else {
        target_yaw = D_L35_001DE9E8;
    }
    yaw_left = func_0038DB00(target_yaw, *(f32 *)(moby + 0xF8));
    if (fabs_asm(yaw_left) <= D_L35_001DEA08) {
        if (at_post) {
            func_L35_003A4180(moby, 2);
        } else {
            func_L35_003A4180(moby, 3);
        }
        return;
    }
    func_L01_00448890(moby + 0xF8, pvars + 0x1A0, target_yaw == D_L35_001DE9E8 ? -1 : 1, target_yaw, D_L35_001DEA5C, D_L35_001DEA5C, D_L35_001DEA64);
    if (D_L35_001DEA68 < yaw_left) {
        yaw_left = D_L35_001DEA68;
    } else if (yaw_left < -D_L35_001DEA68) {
        yaw_left = -D_L35_001DEA68;
    }
    *(f32 *)(moby + 0x48) = func_003C4088(D_L35_001DEA3C * func_0038CEA8(pvars + 0xE0) / D_L35_001DEA48_003A4D00, D_L35_001DEA60, fabs_asm(yaw_left) / D_L35_001DEA68);
    func_0038D098(func_0038DB48(yaw_left));
}
/* localdecomp:end func_L35_003A4D00 */
