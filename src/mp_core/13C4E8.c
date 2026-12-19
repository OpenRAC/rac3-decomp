#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00126B28(void *, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013C4E8 */
extern s32 func_00129E18();
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 D_001CCA00_0013C4E8[];
extern u8 D_001CC7C0_0013C4E8[];
extern s32 D_001A1858;
extern s32 func_0013D3E0(s32);
extern void func_00129090(u32);
s32 func_0013C4E8(void) {
    s32 r;
    func_0013D3E0(0);
    D_001CCA00_0013C4E8[0] = 0xF;
    if (func_00129E18(D_001CC7C0_0013C4E8, 1, 0, D_001CCA00_0013C4E8, 0x80, D_001CCA00_0013C4E8, 0x80, 0, 0) < 0) {
        return 0;
    }
    func_00129090(0x80000019);
    r = D_001CCA00_0013C4E8[3];
    if (r == 1) {
        D_001A1858 = 0;
    }
    return r;
}
/* localdecomp:end func_0013C4E8 */

/* localdecomp:start func_0013C578 */
typedef struct {
    u32 src;
    u32 dest;
    s32 size;
    s32 attr;
} Dma_121C38;
extern s32 func_00126620(Dma_121C38 *, s32);
extern int func_00128BF0();
typedef struct { u32 f0; s32 *f4; u8 *f8; s32 fC; u8 pad10[0xC]; } Slot_12EFA0;
typedef struct { Slot_12EFA0 s[4]; } Chan_12EFA0;
typedef struct { u32 src; u32 dest; s32 size; s32 attr; } Dma_12EFA0;
extern Chan_12EFA0 D_001CC810_0013C578[];
extern s32 D_001A185C;
extern char D_001B6380[];

s32 func_0013C578(s32 ch, s32 n) {
    extern s32 func_00126600(s32);
    extern void func_00126B28(void *, void *);
    extern s32 func_00126620();
    Dma_12EFA0 dmat[16];
    s32 *q;
    s32 v;
    s32 id;
    u8 *buf;
    q = D_001CC810_0013C578[ch].s[n].f4;
    if (D_001CC810_0013C578[ch].s[n].fC != 0) {
        if (func_00126600(D_001CC810_0013C578[ch].s[n].fC) >= 0) {
            if (D_001A185C != 0) {
                func_00128BF0(D_001B6380);
            }
            return 0;
        }
    }
    v = *q + 1;
    buf = D_001CC810_0013C578[ch].s[n].f8;
    *q = v;
    buf += (v & 1) << 5;
    func_00126B28(q, (u8 *)q + 0x1F);
    dmat[0].dest = (u32)buf;
    dmat[0].src = (u32)q;
    dmat[0].size = 0x20;
    dmat[0].attr = 0;
    id = func_00126620(dmat, 1);
    if (id == 0) {
        if (D_001A185C != 0) {
            func_00128BF0(D_001B6380);
        }
        return 0;
    }
    D_001CC810_0013C578[ch].s[n].fC = id;
    return 1;
}
/* localdecomp:end func_0013C578 */

/* localdecomp:start func_0013C690 */
extern s32 func_0011D534();
typedef struct {
    u8 pad0[0x58];
    s32 x58;
    u8 pad5C[4];
    s32 x60;
    u8 pad64[3];
    u8 b67;
    u8 pad68[8];
    u8 b70;
    u8 b71;
    u8 pad72[0xE];
} Cmd_12F0B8;
typedef struct {
    Cmd_12F0B8 *f0;             /* 0x00 the pad area (64-byte aligned, two Cmd_12F0B8) */
    void *f4;                   /* 0x04 this slot's entry in D_001CC900 */
    void *f8;                   /* 0x08 the IOP's buffer, from the RPC reply */
    s32 fC;
    s32 f10;                    /* 0x10 open */
    u8 pad14[8];
} Slot_12F0B8;
typedef struct { Slot_12F0B8 s[4]; } Chan_12F0B8;
extern Chan_12F0B8 D_001CC810[];
extern u8 D_001CC7C0[];
extern s32 D_001CC900[][4][8];
extern s32 D_001CCA00[];
extern s32 D_001A185C;
extern char D_001B63A0[];
extern char D_001B63D0[];
/* libpad's port open, like ps2sdk's padPortOpen; the RPC reply's buffer is read as a pointer
   (*(void **)&req[5]), and the slot's fields are pointers: their alias sets order the tail's stores. */
s32 func_0013C690(s32 ch, s32 n, Cmd_12F0B8 *buf) {
    s32 i;
    Cmd_12F0B8 *c;
    s32 *req;
    s32 *q;
    if ((u32)buf & 0x3F) {
        if (D_001A185C != 0) {
            func_00128BF0(D_001B63A0, buf);
        }
        return 0;
    }
    if (D_001CC810[ch].s[n].f10 == 1) {
        if (D_001A185C != 0) {
            func_00128BF0(D_001B63D0, ch, n);
        }
        return 0;
    }
    c = buf;
    for (i = 0; i < 2; i++) {
        c->x58 = 0;
        c->b70 = 5;
        c->b71 = 2;
        c->b67 = 0;
        func_0011D534(c, 0xFF, 0x20);
        c->x60 = 0;
        c++;
    }
    req = D_001CCA00;
    req[0] = 1;
    req[1] = ch;
    req[2] = n;
    req[4] = (s32)buf;
    if (func_00129E18(D_001CC7C0, 1, 0, req, 0x80, req, 0x80, 0, 0) < 0) {
        return 0;
    }
    q = D_001CC900[ch][n];
    D_001CC810[ch].s[n].f10 = 1;
    D_001CC810[ch].s[n].f0 = buf;
    D_001CC810[ch].s[n].f8 = *(void **)&req[5];
    D_001CC810[ch].s[n].f4 = q;
    *q = 0;
    D_001CC810[ch].s[n].fC = 0;
    return req[3];
}
/* localdecomp:end func_0013C690 */
