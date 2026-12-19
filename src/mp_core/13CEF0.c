#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013CEF0 */
extern s32 func_00129E18();
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    u8 pad18[0x80 - 0x18];
} PadBuf_12F860;
extern PadBuf_12F860 D_001CCA00;
extern u8 D_001CC7C0[];
extern void func_0013CB80_0013CEF0(int port, int slot, int n);

int func_0013CEF0(int port, int slot, int a, int b)
{
    PadBuf_12F860 *p;
    int r;

    p = &D_001CCA00;
    p->fC = a;
    p->f10 = b;
    D_001CCA00.f0 = 6;
    p->f4 = port;
    p->f8 = slot;
    if (func_00129E18(D_001CC7C0, 1, 0, p, 0x80, p, 0x80, 0, 0) < 0) {
        return 0;
    }
    r = p->f14;
    if (r == 1) {
        func_0013CB80_0013CEF0(port, slot, 2);
        r = p->f14;
    }
    return r;
}
/* localdecomp:end func_0013CEF0 */

/* localdecomp:start func_0013CFA8 */
/* libpad: set the actuator alignment (scePadSetActAlign-style); 2.9-ee-991111 */
typedef struct { u8 pad0[4]; s32 x4; s32 x8; u8 act[6]; } B_12F918;
typedef struct { u8 pad0[4]; B_12F918 *x4; u8 pad8[0x1C - 8]; } P_12F918;

extern void func_0013C930_0013CFA8(s32, s32, u8 *);
extern s32 func_0013C578(s32, s32);
extern P_12F918 D_001CC810_0013CFA8[][4];

s32 func_0013CFA8(s32 port, s32 slot, u8 *data) {
    u8 info[0x80];
    B_12F918 *buf;
    s32 i;

    func_0013C930_0013CFA8(port, slot, info);
    if (info[0x72] != 1) {
        return 0;
    }
    buf = D_001CC810_0013CFA8[port][slot].x4;
    for (i = 0; i < 6; i++) {
        buf->act[i] = data[i];
    }
    buf->x4 = 1;
    buf->x8 = 6;
    if (func_0013C578(port, slot) != 1) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_0013CFA8 */

/* localdecomp:start func_0013D070 */
typedef struct {
    s32 cmd;
    s32 port;
    s32 slot;
    u8 data[8];
    s32 result;
    u8 pad18[0x80 - 0x18];
} Rb_12F9E0;

extern Rb_12F9E0 D_001CCA00_0013D070;
extern u8 D_001CC7C0[];
extern s32 func_00129E18();
extern s32 func_0013CB80_0013D070(s32, s32, s32);

s32 func_0013D070(s32 port, s32 slot, u8 *data)
{
    s32 i;
    Rb_12F9E0 *b = &D_001CCA00_0013D070;

    b->cmd = 8;
    b->port = port;
    b->slot = slot;
    for (i = 0; i < 6; i++) {
        b->data[i] = data[i];
    }
    if (func_00129E18(D_001CC7C0, 1, 0, b, 0x80, b, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (b->result == 1) {
        func_0013CB80_0013D070(port, slot, 2);
    }
    return b->result;
}
/* localdecomp:end func_0013D070 */

/* localdecomp:start func_0013D148 */
typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} Pd_12F2A0;
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} St_12FAB8;

extern St_12FAB8 D_001CC810_0013D148[2][4];
extern Pd_12F2A0 *func_0013C930(s32, s32, Pd_12F2A0 *);

s32 func_0013D148(s32 port, s32 slot)
{
    u8 buf[0x80];

    if (D_001CC810_0013D148[port][slot].open == 0) {
        return 0;
    }
    func_0013C930(port, slot, (Pd_12F2A0 *)buf);
    if (buf[0x72] != 1) {
        return 0;
    }
    if (buf[0x64] < 2) {
        return 0;
    }
    if (buf[0x66] < 2) {
        return 0;
    }
    return (u64)buf[0x79] + ((u64)buf[0x7A] << 8) + ((u64)buf[0x7B] << 16) + ((u64)buf[0x7C] << 24);
}
/* localdecomp:end func_0013D148 */

/* localdecomp:start func_0013D1F8 */
/* libpad: pad RPC command 10 for a port/slot, then follow-up when it answers 1; 2.9-ee-991111 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; } Q_12FB68;

extern s32 func_00129E18();
extern void func_0013CB80_0013D1F8(s32, s32, s32);
extern Q_12FB68 D_001CCA00_0013D1F8;
extern u8 D_001CC7C0[];

s32 func_0013D1F8(s32 port, s32 slot, s32 arg) {
    D_001CCA00_0013D1F8.x0 = 10;
    D_001CCA00_0013D1F8.x4 = port;
    D_001CCA00_0013D1F8.x8 = slot;
    D_001CCA00_0013D1F8.xC = arg;
    if (func_00129E18(D_001CC7C0, 1, 0, &D_001CCA00_0013D1F8, 0x80, &D_001CCA00_0013D1F8, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (D_001CCA00_0013D1F8.x10 == 1) {
        func_0013CB80_0013D1F8(port, slot, 2);
    }
    return D_001CCA00_0013D1F8.x10;
}
/* localdecomp:end func_0013D1F8 */
