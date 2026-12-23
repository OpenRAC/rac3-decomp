#include "common.h"

/* localdecomp:start func_L13_00312838 */
typedef struct {
    s32 f0;
    s32 f4;
    char _p8[4];
    s16 fC;
} P_312838;
typedef struct {
    char _p0[0x20];
    u8 f20;
    char _p21[0x30 - 0x21];
    u8 f30;
    char _p31[0x68 - 0x31];
    P_312838 *f68;
} S_312838;

extern u8 D_001A4C60[];
extern s32 D_001A8738[];
extern u16 D_001A8370[];
extern u8 D_00142CBD[];
extern u8 D_0014275D[];
extern s32 D_00142C48[];
extern u8 D_001D5530[] __attribute__((section(".sdata")));
extern s32 D_001D545C;
extern s32 func_00382380(u8 *, s32, s32);
extern void func_L01_0041A5B0(s32, s32);
extern s32 func_L01_004BA800(void);

/* Update of a help trigger moby: while the hero is in the cuboid at pvar +0 and item 0x1D is
   owned, asks once per level for one of two help messages; in the cuboid at pvar +4 it sets
   D_0014275D. It also asks for help message 0xCC8 under further conditions. */
void func_L13_00312838(S_312838 *moby) {
    P_312838 *vars = moby->f68;
    u8 state;

    if (moby->f20 == 0) {
        moby->f30 = 0xFF;
        vars->fC = 0;
        moby->f20 = 1;
    }
    state = moby->f20;
    if (state == 1) {
        if (func_00382380(D_001A4C60, vars->f0, 0)) {
            if (D_00142CBD[0]) {
                if (*(s32 *)(D_001A4C60 + 0x1630) == 0) {
                    if (!(D_001A8738[0] & (state << D_001D545C))) {
                        func_L01_0041A5B0(0x1053, 0xC2);
                    }
                } else {
                    if (!(D_001A8738[3] & (state << D_001D545C))) {
                        func_L01_0041A5B0(0x1054, 0xC3);
                    }
                }
            }
        }
        if (func_00382380(D_001A4C60, vars->f4, 0)) {
            D_0014275D[0] = 1;
        }
        if (D_00142C48[0] & 0x100) {
            if (D_001D5530[0xB] == 0) {
                if (func_L01_004BA800() == 0) {
                    if (D_001A8370[0] == 0) {
                        func_L01_0041A5B0(0xCC8, 0x72);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L13_00312838 */
