#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012AA38 */
extern s32 D_0019DD94[];
typedef struct {
    s32 sema;
    void *res;
    s32 x8;
    s32 flags;
    s32 mode;
    char name[0x400];
    s32 fd;
} OpenArg_123430;

typedef struct {
    s32 res;
    s32 flags;
} Fd_123430;

typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} Sema_123430;

extern OpenArg_123430 D_001C5300;
extern u8 D_001C6800[];
extern u8 D_001C6A00[];
extern u8 D_001C5F40[];
extern char D_001B4380[];
extern s32 D_0019DDA0;
extern s32 func_0012A6E0(void);
extern void func_0012A768(void);
extern s32 func_0012A970(void);
extern void func_0012A710(void);
extern Fd_123430 *func_0012A0E8(void);
extern s32 func_00126260_0012AA38(Sema_123430 *);
extern s32 func_00126270(s32);
extern s32 func_00126280(s32);
extern s32 func_001262A0_0012AA38(s32);
extern s32 func_0012A170(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);

s32 func_0012AA38(const char *name, s32 flags, ...) {
    char *ap;
    OpenArg_123430 *arg;
    Fd_123430 *fd;
    s32 idx;
    s32 i;
    s32 s;
    s32 ok;
    s32 mode;
    Sema_123430 sp;
    s32 res[4];

    arg = &D_001C5300;
    ((s32 (*)(s32))func_0012A6E0)(0);
    if (D_0019DD94[0] == 0) {
        func_0012A768();
    }
    if (func_0012A970() != 0) {
        func_0012A710();
        return 0xFFFEFFFC;
    }
    fd = func_0012A0E8();
    if (fd == 0) {
        func_0012A710();
        return -0x13;
    }
    ap = (char *)__builtin_next_arg(flags)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    mode = *(s32 *)ap;
    i = 0;
    if ((arg->name[0] = name[0]) != 0) {
        while (++i < 0x400) {
            if ((arg->name[i] = name[i]) == 0) break;
        }
    }
    if (i == 0x400) {
        arg->name[0x3FF] = 0;
    }
    idx = ((u8 *)fd - D_001C6800) >> 4;
    arg->flags = flags & 0x7FFFFFFF;
    arg->mode = mode;
    sp.option = 1;
    sp.name = D_001B4380;
    arg->fd = idx;
    sp.init_count = 0;
    s = func_00126260_0012AA38(&sp);
    arg->res = res;
    arg->sema = s;
    arg->x8 = 4;
    if (func_0012A170(D_001C6A00, 0, 0, &D_001C5300, 0x418, D_001C5F40, 4, 0, 0, 0) < 0) {
        func_00126270(s);
        func_0012A710();
        return -0xB;
    }
    ok = *(s32 *)((u32)D_001C5F40 | 0x20000000);
    func_0012A710();
    if (ok == 0) {
        func_00126270(s);
        return -0xB;
    }
    func_001262A0_0012AA38(s);
    func_00126270(s);
    if (res[0] < 0) {
        func_001262A0_0012AA38(D_0019DDA0);
        fd->flags = 0;
        func_00126280(D_0019DDA0);
        return res[0];
    }
    ok = idx;
    func_001262A0_0012AA38(D_0019DDA0);
    fd->res = res[0];
    fd->flags |= flags;
    func_00126280(D_0019DDA0);
    return ok;
}
/* localdecomp:end func_0012AA38 */

/* localdecomp:start func_0012ACC8 */
extern void func_001262A0(s32);
/* libkernl: file I/O RPC close; 2.9-ee-991111. func_001230D8 takes an argument here, the file declares it (void). */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } F_1236C0;
typedef struct { s32 x0; void *x4; s32 x8; s32 xC; s32 x10; } P_1236C0;
typedef struct { s32 count; s32 max; s32 init; s32 wait; u32 attr; void *option; } Q_1236C0;

extern F_1236C0 *func_0012A260(s32);
extern s32 func_0012A6E0_0012ACC8(s32);
extern void func_0012A710(void);
extern s32 func_00126260_0012ACC8(Q_1236C0 *);
extern s32 func_00126270(s32);
extern s32 func_0012A170();
extern F_1236C0 D_001C6800_0012ACC8[];
extern P_1236C0 D_001C5300_0012ACC8;
extern u8 D_001C6A00[];
extern s32 D_001C5F40_0012ACC8[];
extern char D_001B4398[];

s32 func_0012ACC8(s32 fd) {
    F_1236C0 *f;
    Q_1236C0 q;
    s32 res;
    s32 s;
    s32 r;
    P_1236C0 *p = &D_001C5300_0012ACC8;

    f = func_0012A260(fd);
    func_0012A6E0_0012ACC8(1);
    if (D_0019DD94[0] == 0 || f == 0 || f->x4 == 0) {
        func_0012A710();
        return -9;
    }
    p->xC = f->x0;
    p->x10 = f - D_001C6800_0012ACC8;
    q.max = 1;
    q.init = 0;
    q.option = D_001B4398;
    s = func_00126260_0012ACC8(&q);
    p->x0 = s;
    p->x4 = &res;
    p->x8 = 4;
    if (func_0012A170(D_001C6A00, 1, 0, p, 0x14, D_001C5F40_0012ACC8, 4, 0, 0, 0) < 0) {
        func_00126270(s);
        func_0012A710();
        return -11;
    }
    f->x4 = 0;
    r = *(s32 *)((u32)D_001C5F40_0012ACC8 | 0x20000000);
    func_0012A710();
    if (r == 0) {
        func_00126270(s);
        return -11;
    }
    func_001262A0(s);
    func_00126270(s);
    if (res < 0) {
        return res;
    }
    return 0;
}
/* localdecomp:end func_0012ACC8 */
