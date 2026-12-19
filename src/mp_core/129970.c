#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct Pkt_129970 {
    u8 pad0[0x14];
    struct Pkt_129970 *x14;
    s32 x18;
    void *x1C;
    s32 x20;
    s32 x24;
    s32 x28;
} Pkt_129970;

typedef struct {
    Pkt_129970 *pkt;
    s32 x4;
    s32 sema;
} Rd_129970;

typedef struct {
    s32 count;
    s32 max;
    s32 init;
    s32 wait;
    u32 attr;
    void *option;
} Q_129970;

extern u8 D_001C5280[];
extern char D_001B42A8[];
extern void *func_00129658();
extern void func_00129700();
extern s32 func_00129218(s32, s32, s32, s32, s32, s32);
extern s32 func_00126260();
extern s32 func_00126270();
extern s32 func_001262A0();

/* localdecomp:start func_00129970 */
s32 func_00129970(Rd_129970 *rd, s32 src, s32 dest, s32 size, u32 mode) {
    Pkt_129970 *p;
    Q_129970 q;

    p = func_00129658(D_001C5280);
    if (p == 0) {
        return -1;
    }
    rd->pkt = p;
    rd->x4 = p->x18;
    p->x20 = src;
    p->x24 = dest;
    p->x28 = size;
    p->x14 = p;
    p->x1C = rd;
    if (!(mode & 1)) {
        q.max = 1;
        q.option = D_001B42A8;
        q.init = 0;
        if ((rd->sema = func_00126260(&q)) < 0) {
            func_00129700(p);
            return -3;
        }
        if (func_00129218(0x8000000C, (s32)p, 0x40, 0, 0, 0) == 0) {
            func_00129700(p);
            func_00126270(rd->sema);
            return -2;
        }
        func_001262A0(rd->sema);
        func_00126270(rd->sema);
    } else {
        rd->sema = -1;
        if (func_00129218(0x8000000C, (s32)p, 0x40, 0, 0, 0) == 0) {
            func_00129700(p);
            return -2;
        }
    }
    return 0;
}
/* localdecomp:end func_00129970 */
