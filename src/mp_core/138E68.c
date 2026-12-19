#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00138E68 */
extern volatile int D_0019FC28;
extern volatile int D_0019FC34;
extern volatile int D_0019FC60;
typedef struct { u8 pad[0x24]; s32 x24; } S_12AEA8;
extern s32 func_00126280(s32);
extern volatile s32 D_0019FC28;
extern s32 D_0019FC10;
extern S_12AEA8 D_001A0DD0;
extern void func_001293E0();
extern s32 func_00129E18();
extern int D_0019FC10;
extern int func_00128BF0();
extern int func_00126280();
typedef struct Cmd_0012BA20 {
    s32 lsn;
    s32 sectors;
    s32 buf;
    u8 mode[3];
    u8 pad_f;
    void *dma;
    void *result;
} Cmd_0012BA20;
extern volatile s32 D_0019FC38;
extern Cmd_0012BA20 D_0019FD00;
extern u8 D_001A0D00[];
extern s32 D_001A0DC0;
extern char D_001B5CC0[];
extern char D_001B5CD8[];

s32 func_00138E68(s32 lsn, s32 sectors, s32 buf, u8 *mode)
{
    extern s32 func_00138448();
    extern s32 func_001382F0();
    extern void func_00137F50();
    Cmd_0012BA20 *c = &D_0019FD00;
    s32 size;

    if (!(D_0019FC38 & 1)) {
        if (func_00138448() == 6) {
            return 0;
        }
    }
    if (!func_001382F0(4)) {
        return 0;
    }
    c->lsn = lsn;
    c->sectors = sectors;
    c->buf = buf;
    c->mode[0] = mode[0];
    c->mode[1] = mode[1];
    c->mode[2] = mode[2];
    c->dma = D_001A0D00;
    c->result = &D_001A0DC0;
    switch (mode[2]) {
    case 1:
        size = sectors * 0x918;
        break;
    case 2:
        size = sectors * 0x924;
        break;
    case 0:
    default:
        size = sectors << 11;
        break;
    }
    D_001A0DC0 = 0;
    if (!(D_0019FC38 & 2)) {
        func_001293E0(buf, size);
    }
    func_001293E0(D_001A0D00, 0x90);
    func_001293E0(c, 0x18);
    func_001293E0(&D_001A0DC0, 4);
    if (D_0019FC10 > 0) {
        func_00128BF0(D_001B5CC0);
    }
    D_0019FC60 = 1;
    D_0019FC34 = 1;
    if (func_00129E18(&D_001A0DD0, 1, 1, c, 0x18, 0, 0, func_00137F50, D_001A0D00) < 0) {
        D_0019FC60 = 0;
        D_0019FC34 = 0;
        func_00126280(D_0019FC28);
        return 0;
    }
    if (D_0019FC10 > 0) {
        func_00128BF0(D_001B5CD8);
    }
    return 1;
}
/* localdecomp:end func_00138E68 */
