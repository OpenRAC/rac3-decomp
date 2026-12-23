#include "common.h"

typedef struct Obj_003A88E8 {
    u8 pad0[0x94C];
    s16 charge_timer;
    u8 pad94E[0x0E];
    s32 charge;
    u8 pad960[0x20];
    s32 power_level;
    s32 power_frames;
} Obj_003A88E8;


typedef struct {
    u8 pad0[0x954];
    s32 anim;
    f32 use_radius;
} S_3A8998;

/* localdecomp:start func_L24_003A8898 */
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);

/* Handles hits on the exhibit: runs the shared enemy hit reaction, except in states 10 and 11
   where the pending damage is discarded. Always returns 0. */
s32 func_L24_003A8898(u8 *moby) {
    if (moby[0x20] != 10 && moby[0x20] != 11) {
        func_L01_00452FB0(moby, *(u8 **)(moby + 0x68) + 0x160, 0, 0, 0);
    } else {
        moby[0xA8] = 0xFF;
    }
    return 0;
}
/* localdecomp:end func_L24_003A8898 */

/* localdecomp:start func_L24_003A88E8 */
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_00404808(void (*)(void), void *);
extern void func_L24_003A7F58(void);

/* Per-frame housekeeping: the power level expires after 500 frames, the beam charge drops one
   step every 10 frames down to 1, point 2 is stored in pvars+0x960 and the glow is queued for
   drawing. */
void func_L24_003A88E8(u8 *moby) {
    Obj_003A88E8 *pvars;
    s32 charge;

    pvars = *(Obj_003A88E8 **)(moby + 0x68);
    if (pvars->power_level != 0) {
        pvars->power_frames++;
        if (pvars->power_frames >= 0x1F5) {
            pvars->power_frames = 0;
            pvars->power_level = 0;
        }
    }
    if (pvars->charge_timer > 0) {
        pvars->charge_timer--;
        charge = pvars->charge;
        if (charge >= 2) {
            if (pvars->charge_timer == 0) {
                charge--;
                pvars->charge = charge;
                pvars->charge_timer = 10;
            }
        }
    }
    func_003C2F58(moby, 2, *(u8 **)(moby + 0x68) + 0x960);
    func_L01_00404808(func_L24_003A7F58, moby);
}
/* localdecomp:end func_L24_003A88E8 */

/* localdecomp:start func_L24_003A8998 */
extern u8 D_001A4C60[];
extern u8 *D_001D52FC;
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* Static display mode: when the hero is within pvars+0x958 of it, shows a prompt, and pressing
   triangle steps to the next of its class's animations. */
void func_L24_003A8998(u8 *moby) {
    S_3A8998 *pvars = *(S_3A8998 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        pvars->anim = 0;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_0038CF38(D_001A4C60, moby + 0x10) <= pvars->use_radius) {
            func_L01_00452560(0, 1, 0x16BE, 1, 0, 0, 0);
            if (*(u32 *)(D_001D52FC + 0x1A4) & 0x10) {
                pvars->anim++;
                if (pvars->anim >= *(u8 *)(*(u8 **)(moby + 0x24) + 0xC)) {
                    pvars->anim = 0;
                }
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (moby[0x43] != pvars->anim) {
            func_003C3A10(moby, pvars->anim, 0, 10);
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L24_003A8998 */
