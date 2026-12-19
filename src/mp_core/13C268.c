#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013C268 */
extern s32 func_00129C38(void *, s32, s32);
typedef struct {
    u8 pad[0x24];
    s32 serve;
} Cd_12B1A8;
extern int func_00128BF0();
typedef struct {
    u8 pad[0x24];
    s32 serve;
} Cd_12EC90;

extern s32 D_001A1858;
extern s32 D_001A185C;
extern Cd_12EC90 D_001CC7C0_0013C268[];
extern char D_001B6330[];
extern char D_001B6358[];
extern s32 func_0013D378(void);
extern s32 func_0013C3F0(s32);

s32 func_0013C268(s32 mode) {
    s32 i;
    s32 r;

    D_001A1858 = 1;
    while (1) {
        func_00129C38((Cd_12B1A8 *)&D_001CC7C0_0013C268[0], 0x80000100, 0);
        if (D_001CC7C0_0013C268[0].serve != 0) {
            break;
        }
        i = 0x10000;
        do {
            i--;
        } while (i != -1);
    }
    while (1) {
        func_00129C38((Cd_12B1A8 *)&D_001CC7C0_0013C268[1], 0x80000101, 0);
        if (D_001CC7C0_0013C268[1].serve != 0) {
            break;
        }
        i = 0x10000;
        do {
            i--;
        } while (i != -1);
    }
    r = func_0013D378();
    if ((r >> 8) != 4) {
        if (D_001A185C != 0) {
            func_00128BF0(D_001B6330);
            func_00128BF0(D_001B6358, 4, 0, r >> 8, r & 0xFF);
        }
        return 0;
    }
    return func_0013C3F0(mode);
}
/* localdecomp:end func_0013C268 */
