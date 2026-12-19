#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } F_12AE40;
typedef struct { s32 x0; void *x4; s32 x8; s32 xC; s32 x10; s32 x14; s32 x18; s32 x1C; } P_12AE40;
typedef struct { s32 count; s32 max; s32 init; s32 wait; u32 attr; void *option; } Q_12AE40;

extern s32 D_0019DD94[];
extern s32 D_0019DDA4[];
extern s32 D_0019DD10[];
extern F_12AE40 D_001C6800[];
extern P_12AE40 D_001C5300;
extern u8 D_001C6A00[];
extern s32 D_001C5F40[];
extern char D_001B43B0[];
extern char D_001B43C8[];
extern F_12AE40 *func_0012A260(s32);
extern s32 func_0012A6E0();
extern void func_0012A710(void);
extern s32 func_00126260();
extern s32 func_00126270();
extern s32 func_00126280();
extern s32 func_001262A0();
extern s32 func_0012A170();
extern void func_001293E0();

/* localdecomp:start func_0012AE40 */
s32 func_0012AE40(s32 fd, s32 offset, s32 whence) {
    F_12AE40 *f;
    Q_12AE40 q;
    s32 res;
    s32 s;
    s32 r;
    s32 flags;
    s32 async;
    s32 i;
    s32 t;
    s32 *slot;
    P_12AE40 *p = &D_001C5300;

    f = func_0012A260(fd);
    func_0012A6E0(4);
    if (D_0019DD94[0] == 0 || f == 0 || (flags = f->x4) == 0) {
        func_0012A710();
        return -9;
    }
    p->xC = f->x0;
    p->x10 = offset;
    p->x14 = whence;
    p->x18 = f - D_001C6800;
    q.max = 1;
    q.option = D_001B43B0;
    q.init = 0;
    s = func_00126260(&q);
    p->x4 = &res;
    p->x8 = 4;
    p->x0 = s;
    if (flags & 0x8000) {
        func_001262A0(D_0019DDA4[0]);
        /* FAKEMATCH: dead store of slot; gcse PRE reuses its high(D_0019DD10) so the lui leads
         * i = 0, and the nested do { } while (0) groups keep the async copy below the call and
         * give async $s2, s $s3 (global.c priority), as in boot_elf func_00123840 */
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
        /* FAKEMATCH: dead stores of slot (flow deletes them): their high(D_001C6A00) and
         * high(D_001C5F40) come before async = 0 for gcse PRE, as in boot_elf func_00123840 */
        slot = (s32 *)D_001C6A00;
        slot = D_001C5F40;
        async = 0;
    }
    if (func_0012A170(D_001C6A00, 4, 0, &D_001C5300, 0x1C, D_001C5F40, 4, 0, 0, async) < 0) {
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
/* localdecomp:end func_0012AE40 */
/* localdecomp:start func_0012B080 */
s32 func_0012B080(s32 fd, void *buf, s32 size) {
    F_12AE40 *f;
    Q_12AE40 q;
    s32 res;
    s32 s;
    s32 r;
    s32 flags;
    s32 async;
    s32 i;
    s32 t;
    s32 *slot;
    P_12AE40 *p = &D_001C5300;

    f = func_0012A260(fd);
    func_0012A6E0(2);
    if (D_0019DD94[0] == 0 || f == 0 || (flags = f->x4) == 0) {
        func_0012A710();
        return -9;
    }
    p->xC = f->x0;
    p->x1C = f - D_001C6800;
    q.max = 1;
    q.option = D_001B43C8;
    p->x10 = (s32)buf;
    p->x14 = size;
    q.init = 0;
    s = func_00126260(&q);
    p->x4 = &res;
    p->x8 = 4;
    p->x0 = s;
    if (flags & 0x8000) {
        func_001262A0(D_0019DDA4[0]);
        /* FAKEMATCH: dead store of slot; gcse PRE reuses its high(D_0019DD10) so the lui leads
         * i = 0, and the nested do { } while (0) groups keep the async copy below the call and
         * give async $s2, s $s3 (global.c priority), as in boot_elf func_00123840 */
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
        /* FAKEMATCH: dead store of slot; its high(D_001C5F40) comes before async = 0 for gcse PRE */
        slot = D_001C5F40;
        async = 0;
    }
    if (!(flags & 0x20000000)) {
        func_001293E0(buf, size);
    }
    func_001293E0(p, 0x20);
    if (func_0012A170(D_001C6A00, 2, 0, &D_001C5300, 0x20, D_001C5F40, 4, 0, 0, async) < 0) {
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
/* localdecomp:end func_0012B080 */
