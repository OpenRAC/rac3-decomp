#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The keyboard library state (D_001EB760) and its per-port devices. */
typedef struct {
    u8 data[12];
    u16 type;
    u16 pad;
} KbEvent_00191010;

typedef struct {
    u16 flags;
    u16 count;
    KbEvent_00191010 ev[1];
} KbOut_00191010;

typedef struct {
    u8 pad0[0x10];
    s32 err;
    s32 handle;
    s32 id;
    s32 state;
    u8 pad20[6];
    u16 count;
    KbEvent_00191010 ev[10];
    KbEvent_00191010 last;
    unsigned long time;
    u8 padE0[0x30];
} KbDev_00191010;

typedef struct {
    u8 pad0[0x2C];
    s32 sema;
    u8 pad30[4];
    s32 inited;
    s32 x38;
    s32 x3C;
    s32 ndev;
    s32 x44;
    u8 pad48[0x10];
    s32 opened;
    u8 pad5c[4];
    s32 repeat;
    u8 pad64[0xC];
    unsigned long interval;
    s32 delay;
    void *tbl;
    unsigned long (*time)(void);
    s32 ntbl;
    KbDev_00191010 dev[1];
} Kb_00191010;

extern Kb_00191010 D_001EB760;
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

/* localdecomp:start func_00190EF0 */
s32 func_00190EF0(s32 id, s32 *out) {
    KbDev_00191010 *dev;
    s32 i;

    if (id > D_001EB760.ndev || id < 0 || out == 0) {
        return 0x80000004;
    }
    *out = -1;
    for (i = 0; i < D_001EB760.ndev; i++) {
        dev = &D_001EB760.dev[i];
        if (dev->id == id) {
            if (dev->state == 4) {
                return 0x80000005;
            }
            if (dev->state == 6) {
                return 0x80000006;
            }
            if (dev->state == 2) {
                func_001262A0(D_001EB760.sema);
                dev->handle = i + 1;
                dev->state = 4;
                D_001EB760.opened++;
                func_00126280(D_001EB760.sema);
                *out = dev->handle;
                return 0;
            }
        }
    }
    return 0x80000002;
}
/* localdecomp:end func_00190EF0 */
/* localdecomp:start func_00191010 */
extern s32 func_00190C90(void *);
extern void func_00190CD8(void *);

s32 func_00191010(s32 port, KbOut_00191010 *out) {
    KbDev_00191010 *dev;
    s32 r;
    s32 i;
    unsigned long now;

    port--;
    if (port > D_001EB760.ndev || port < 0 || out == 0) {
        return 0x80000004;
    }
    dev = &D_001EB760.dev[port];
    switch (dev->state) {
    case 4:
        r = 1;
        break;
    case 1:
    case 2:
        r = 0x8000000F;
        break;
    case 6:
        r = 0x80000006;
        break;
    default:
        r = 0x80000000;
        break;
    }
    if (r != 1) {
        return r;
    }
    if (dev->err != 0) {
        return dev->err;
    }
    now = D_001EB760.time();
    func_001262A0(D_001EB760.sema);
    out->count = dev->count;
    if (dev->count != 0) {
        for (i = 0; i < dev->count; i++) {
            out->ev[i] = dev->ev[i];
        }
        dev->last = dev->ev[dev->count - 1];
        dev->time = now + D_001EB760.delay;
    } else if (D_001EB760.repeat != 0 && dev->last.type == 1 && now >= dev->time &&
               func_00190C90(&dev->last) == 0) {
        out->ev[0] = dev->last;
        out->count = 1;
        out->ev[0].type = 3;
        dev->time = now + D_001EB760.interval;
    }
    out->flags = 0;
    func_00190CD8(dev);
    func_00126280(D_001EB760.sema);
    return 0;
}
/* localdecomp:end func_00191010 */
/* localdecomp:start func_00191258 */
extern u32 func_00191DB8();

s32 func_00191258(s32 port, KbOut_00191010 *in, s32 *out) {
    s32 r;
    s32 i;
    s32 n = 0;

    port--;
    if (port > D_001EB760.ndev || port < 0 || in == 0 || out == 0) {
        return 0x80000004;
    }
    out[0] = 0;
    switch ((D_001EB760.dev + port)->state) {
    case 4:
        r = 1;
        break;
    case 1:
    case 2:
        r = 0x8000000F;
        break;
    case 6:
        r = 0x80000006;
        break;
    default:
        r = 0x80000000;
        break;
    }
    if (r != 1) {
        return r;
    }
    if (in->flags & 0x8000) {
        return 0x8000000E;
    }
    for (i = 0; i < in->count; i++) {
        switch (in->ev[i].type) {
        case 2:
            break;
        case 1:
        case 3:
            if (n >= 5) {
                return 0x8000000D;
            }
            out[1 + n++] = func_00191DB8(&in->ev[i], D_001EB760.tbl, D_001EB760.ntbl);
            break;
        }
    }
    out[0] = n;
    return 0;
}
/* localdecomp:end func_00191258 */
LINKER_REMNANT("asm/mp_core/remnants", func_00191438);
/* localdecomp:start func_00191448 */
typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    void *option;
} SemaParam_00191448;

extern char D_001C2798[];
extern char D_001C2810[];
extern char D_001C2858[];
extern KbEvent_00191010 D_1A34B0[];
extern s32 func_0011E718(const char *, ...);
extern s32 func_00126260(void *);
extern void func_00191BE0(void *, s32, s32);
extern s32 func_00190DF8(void);
extern void func_001919F0(void);
extern long func_001919B8(void);
extern void func_00190CF0(s32);

s32 func_00191448(s32 ndev, s32 b, s32 prio, unsigned long (*tf)(void)) {
    SemaParam_00191448 sp;

    if (D_001EB760.inited != 0) {
        func_0011E718(D_001C2810);
        return 0x80000000;
    }
    func_0011E718(D_001C2858, 1, 8, 1, prio);
    if (b >= 5) {
        b = 4;
    }
    if (ndev >= 5) {
        ndev = 4;
    }
    D_001EB760.ndev = ndev;
    D_001EB760.x44 = b;
    D_001EB760.interval = 100;
    D_001EB760.delay = 500;
    D_001EB760.repeat = 1;
    if (D_1A34B0 != 0) {
        D_001EB760.ntbl = 0x4B;
        D_001EB760.tbl = D_1A34B0;
        func_00191BE0(D_1A34B0, 0, 0x4A);
    }
    D_001EB760.x38 = 0;
    D_001EB760.x3C = 0;
    sp.init_count = 1;
    sp.max_count = 1;
    D_001EB760.sema = func_00126260(&sp);
    if (D_001EB760.sema == -1) {
        func_0011E718(D_001C2798);
        while (1) {
        }
    }
    func_00190DF8();
    if (tf == 0) {
        func_001919F0();
        D_001EB760.time = (unsigned long (*)(void))func_001919B8;
    } else {
        D_001EB760.time = tf;
    }
    func_00190CF0(prio);
    D_001EB760.inited = 1;
    return 0;
}
/* localdecomp:end func_00191448 */
LINKER_REMNANT("asm/mp_core/remnants", func_001915E0);
