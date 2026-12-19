#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 x0;
    void *x4;
    s32 x8;
    char name[0x400];
    u8 arg[0x400];
    s32 cmd;
    u32 arglen;
    void *buf;
    u32 buflen;
} P_12B610;
typedef struct { s32 count; s32 max; s32 init; s32 wait; u32 attr; void *option; } Q_12B610;

extern s32 D_0019DD94[];
extern P_12B610 D_001C5300;
extern u8 D_001C6A00[];
extern s32 D_001C5F40[];
extern char D_001B4548[];
extern s32 func_0012A6E0();
extern void func_0012A710(void);
extern void func_0012A768(void);
extern s32 func_00126260();
extern s32 func_00126270();
extern s32 func_001262A0();
extern s32 func_0012A170();
extern void func_001293E0();

/* localdecomp:start func_0012B2F0 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } F_12B2F0;
/* The write request (RPC 3): the bytes before the first 16-byte boundary of the buffer
 * travel inside it (x18 = their count), the rest by DMA. */
typedef struct {
    s32 x0;
    void *x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    u8 x1C[16];
    s32 x2C;
} P_12B2F0;

extern s32 D_0019DDA4[];
extern s32 D_0019DD10[];
extern F_12B2F0 D_001C6800[];
extern char D_001B43E0[];
extern F_12B2F0 *func_0012A260(s32);
extern s32 func_00126280();

s32 func_0012B2F0(s32 fd, void *buf, s32 size) {
    F_12B2F0 *f;
    Q_12B610 q;
    s32 res;
    s32 s;
    s32 r;
    s32 flags;
    s32 async;
    s32 i;
    s32 head;
    s32 n;
    u32 start;
    s32 *slot;
    s32 t;
    P_12B2F0 *p = (P_12B2F0 *)&D_001C5300;

    f = func_0012A260(fd);
    func_0012A6E0(3);
    if (D_0019DD94[0] == 0 || f == 0 || (flags = f->x4) == 0) {
        func_0012A710();
        return -9;
    }
    p->xC = f->x0;
    p->x2C = f - D_001C6800;
    q.max = 1;
    q.option = D_001B43E0;
    p->x14 = size;
    p->x10 = (s32)buf;
    q.init = 0;
    s = func_00126260(&q);
    p->x4 = &res;
    p->x8 = 4;
    p->x0 = s;
    if (flags & 0x8000) {
        func_001262A0(D_0019DDA4[0]);
        /* FAKEMATCH: as in func_0012B080 (12AE40.c), the dead store of slot and the nested
         * do { } while (0) groups put the lui of D_0019DD10 before i = 0 */
        slot = D_0019DD10;
        do {
            i = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; i < 0x20; i++) {
            if (D_0019DD10[i] == -1) {
                slot = &D_0019DD10[i];
                t = p->x0;
                *slot = t;
                p->x0 = -t;
                break;
            }
        }
        func_00126280(D_0019DDA4[0]);
    } else {
        /* FAKEMATCH: dead store; it makes buf & 0xF available here, so gcse PRE computes it
         * before async = 0 */
        head = (u32)buf & 0xF;
        async = 0;
    }
    if (((u32)buf & 0xF) == 0) {
        head = 0;
    } else {
        start = (u32)buf - 16;
        head = (((u32)buf >> 4) << 4) - start;
    }
    if (size < head) {
        head = size;
    }
    if (!(flags & 0x20000000)) {
        func_001293E0(buf, size);
    }
    buf = (void *)((u32)buf | 0x20000000);
    p->x18 = head;
    for (n = 0; n < head; n++) {
        p->x1C[n] = ((u8 *)buf)[n];
    }
    if (func_0012A170(D_001C6A00, 3, 0, &D_001C5300, 0x30, D_001C5F40, 4, 0, 0, async) < 0) {
        func_00126270(s);
        func_0012A710();
        return -11;
    }
    r = *(s32 *)((u32)D_001C5F40 | 0x20000000);
    func_0012A710();
    if (r == 0) {
        func_00126270(s);
        return -11;
    }
    if (async) {
        func_00126270(s);
        return 0;
    }
    func_001262A0(s);
    func_00126270(s);
    return res;
}
/* localdecomp:end func_0012B2F0 */
LINKER_REMNANT("asm/mp_core/remnants", func_0012B5B0);
/* localdecomp:start func_0012B610 */
s32 func_0012B610(const char *name, s32 cmd, void *arg, u32 arglen, void *buf, u32 buflen) {
    Q_12B610 q;
    s32 res;
    s32 s;
    s32 r;
    s32 i;
    s32 n;
    P_12B610 *p = &D_001C5300;

    func_0012A6E0(0x17);
    if (D_0019DD94[0] == 0) {
        func_0012A768();
    }
    for (i = 0; i < 0x400; i++) {
        if ((p->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        p->name[0x3FF] = 0;
    }
    if (arglen > 0x400 || buflen > 0x400) {
        func_0012A710();
        return -22;
    }
    if (cmd == 0x4601) {
        if (((s32 *)arg)[1] == 0) {
            func_0012A710();
            return 0;
        }
        if (((s32 *)arg)[3] == 0) {
            func_0012A710();
            return -22;
        }
    }
    for (i = 0; i < arglen; i++) {
        p->arg[i] = ((u8 *)arg)[i];
    }
    p->arglen = arglen;
    p->cmd = cmd;
    q.max = 1;
    q.option = D_001B4548;
    q.init = 0;
    s = func_00126260(&q);
    p->x4 = &res;
    p->x8 = 4;
    p->x0 = s;
    p->buf = buf;
    p->buflen = buflen;
    if (cmd == 0x4601) {
        n = 0x1C;
        func_001293E0(((void **)arg)[2], ((s32 *)arg)[1] * ((s32 *)arg)[3]);
    } else {
        n = 0x17;
    }
    func_001293E0(&D_001C5300, 0x81C);
    if (func_0012A170(D_001C6A00, n, 0, &D_001C5300, 0x81C, D_001C5F40, 4, 0, 0, 0) < 0) {
        func_00126270(s);
        func_0012A710();
        return -11;
    }
    r = *(s32 *)((u32)D_001C5F40 | 0x20000000);
    func_0012A710();
    if (r == 0) {
        func_00126270(s);
        return -11;
    }
    func_001262A0(s);
    func_00126270(s);
    return res;
}
/* localdecomp:end func_0012B610 */
