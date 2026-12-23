#include "common.h"

/* localdecomp:start func_L13_003B70E8 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} P_3B70E8;
typedef struct {
    char _p0[0x20];
    u8 f20;
    char _p21[0x68 - 0x21];
    P_3B70E8 *f68;
    char _p6C[0xB0 - 0x6C];
    u8 fB0;
} M_3B70E8;
typedef struct {
    char _p0[0x30];
    u8 f30;
} T_3B70E8;

extern s32 D_L13_001D6694;
extern s32 D_L13_001D6690;
extern u8 D_00142C44[];
extern s32 D_001D545C;
extern char *D_L13_001DF59C;
extern char *D_L13_001DF680;
extern u8 D_001BBC40[];
extern s16 D_001A7464[];
extern u8 D_00142713[];
extern void func_L01_00456230(void *, s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_0039EF28(void);

/* Update of a level event moby: on entry it triggers the moby at pvar +0, or moves the hero to
   the cuboid at pvar +8 if the event's progress flag is already set. When the flag becomes set
   it triggers the moby at pvar +4, sets D_00142713 and refreshes the objectives. Does nothing
   during cutscenes. */
void func_L13_003B70E8(M_3B70E8 *moby) {
    P_3B70E8 *vars = moby->f68;
    s32 state;
    unsigned long bits;

    if (D_L13_001D6694 == 1 || D_L13_001D6694 == 2) {
        return;
    }
    if (D_L13_001D6690 == 1) {
        return;
    }
    if (D_L13_001D6690 == 2) {
        return;
    }
    state = moby->f20;
    switch (state) {
    case 0:
        bits = D_00142C44[0];
        if (!(bits >> 7)) {
            T_3B70E8 *t = (T_3B70E8 *)(D_L13_001DF59C + (vars->f0 << 8));
            t->f30 = 0xFF;
            func_L01_00456230(t, 1);
        }
        if (D_001BBC40[moby->fB0 + (D_001D545C << 4)] & 0x80) {
            char *e = D_L13_001DF680 + (vars->f8 << 7);
            func_L01_004F50C8(e + 0x30, e + 0x70, 0, 1);
            func_L01_004450F0(moby, 2, -1);
        } else {
            D_001A7464[0] = 1;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (D_001BBC40[moby->fB0 + (D_001D545C << 4)] & 0x80) {
            T_3B70E8 *t = (T_3B70E8 *)(D_L13_001DF59C + (vars->f4 << 8));
            func_L01_00456230(t, 1);
            t->f30 = 0xFF;
            D_001A7464[0] = 0;
            D_00142713[0] = state;
            func_0039EF28();
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L13_003B70E8 */
