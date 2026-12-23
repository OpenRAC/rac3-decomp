#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x30];
    u8 v30[0x0E];
    u8 b3E;
    u8 p3F[0x5E - 0x3F];
    u8 b5E;
    u8 b5F;
    u8 p60[0x160 - 0x60];
    u8 v160[0x304 - 0x160];
    s32 i304;
    f32 f308;
} S_Vars3A1638;
typedef struct {
    u8 p0[0x20]; u8 state;
    u8 p21[0x68 - 0x21]; S_Vars3A1638 *vars;
} S_Moby3A1638;
typedef struct {
    u8 pad0[16];
    u8 pos[33];
    u8 b49;
    u8 pad32[61];
    u8 b111;
    u8 pad70[38];
    u16 h150;
} Moby_3A1DD8;

/* localdecomp:start func_L08_003A3380 */


extern s32 func_L08_003A34C8(S_Moby3A1638 *);
extern s32 func_L01_00452FB0(S_Moby3A1638 *, void *, s32, s32, s32);
extern void func_L02_003A5138_003A3380(S_Moby3A1638 *);
extern s32 func_L01_00452860(S_Moby3A1638 *, void *, s32);
extern void func_L08_003A37A0(S_Moby3A1638 *);
extern void func_L01_00456BD0(S_Moby3A1638 *, s32);
extern void func_L01_00456C98(S_Moby3A1638 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame update of an enemy moby: sets it up in state 0, handles hits and infection, runs the
   death routine when its damage record says so, and picks its team and target. Returns 1 when
   the moby was killed or is not wanted, else 0. */
s32 func_L08_003A3380(S_Moby3A1638 *moby) {
    S_Vars3A1638 *pvars = moby->vars;

    if (moby->state == 0) {
        if (func_L08_003A34C8(moby) != 0) {
            return 1;
        }
    }
    if (pvars->b3E == 2) goto special;
    if (func_L01_00452FB0(moby, pvars->v160, 0, 0, 0) != 0) {
        func_L02_003A5138_003A3380(moby);
    }
    func_L01_00452860(moby, pvars->v30, 0);
    if (pvars->b5E != 0) {
special:
        func_L08_003A37A0(moby);
        return 1;
    }
    /* The byte at +0x5F is probably the infected flag: it moves the enemy to another team and
       changes which teams it targets. */
    if (pvars->b5F != 0) {
        func_L01_00456BD0(moby, 5);
        func_L01_00456C98(moby, pvars->i304, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f308, 10.0f, 1.0f);
    } else {
        func_L01_00456BD0(moby, 3);
        func_L01_00456C98(moby, pvars->i304, 0, 0, 0, 0, 1, 0, 0, 0, pvars->f308, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L08_003A3380 */
