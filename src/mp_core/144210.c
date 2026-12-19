#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void func_001443D0();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00144210 */
extern s32 func_00126E38(s32);
extern s32 func_00126DD0(s32);
extern s32 func_00125F90(s32, s32);
extern s32 func_0012CD60(void);
extern s32 func_00147778();
extern s32 func_001433D0(s32, s32 *);
int func_0012CD60(void);
int func_0012CDB0(void);
typedef struct Ipu_00136B90 {
    volatile s32 done;
    s32 err;
    s32 size;
    s32 addr;
    s32 n;
} Ipu_00136B90;
typedef struct Mp_00136B90 {
    u8 pad0[0x868];
    void *f868;
} Mp_00136B90;
extern s32 func_00125F80();
extern void func_001448A8();
extern char D_001B69B8[];

void func_00144210(Mp_00136B90 *mp, u32 addr, s32 size)
{
    s32 cmd[8];
    Ipu_00136B90 st;
    s32 id;
    s32 di;

    st.n = size / 0x3FF + 1;
    st.size = size;
    st.addr = (addr + 0xFFC00) & 0xFFFFFFF;
    st.err = 0;
    st.done = 0;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    id = func_00125F80(3, func_001448A8, 0, &st);
    *(volatile u32 *)0x1000E010 = 8;
    func_00126E38(3);
    di = func_0012CD60();
    {
        volatile u32 *madr = (volatile u32 *)0x1000B010;
        volatile u32 *qwc = (volatile u32 *)0x1000B020;
        volatile u32 *chcr = (volatile u32 *)0x1000B000;
        *madr = addr & 0xFFFFFFF;
        *qwc = 0xFFC0;
        *chcr = 0x100;
    }
    if (di) {
        func_0012CDB0();
    }
    *(volatile u32 *)0x10002000 = 0x700003FF;
    cmd[0] = 4;
    func_001433D0((s32)mp->f868, cmd);
    while (st.done < st.n) {
    }
    if (st.err) {
        func_00147778(mp, D_001B69B8);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    func_00126DD0(3);
    func_00125F90(3, id);
}
/* localdecomp:end func_00144210 */

/* localdecomp:start func_001443D0 */
extern void func_001264E0(s32);

extern s32 func_00125F80();
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} Cb_136D50;
typedef struct {
    u32 size;
    u32 addr;
} Rec_136D50;
typedef struct {
    u32 addr;
    u8 pad4[0xC - 4];
    s32 w;
    s32 h;
} Src_136D50;
typedef struct {
    u8 padEC[0xEC];
    u32 fEC;
    u8 padF0[0x828 - 0xF0];
    s32 f828;
    u32 f82C;
    u8 pad830[0x868 - 0x830];
    s32 f868;
} Ctx_136D50;

static inline void cmd_136D50(Ctx_136D50 *ctx, u32 c)
{
    u32 type;

    *(volatile u32 *)0x10002000 = c;
    type = c & 0xF0000000;
    ctx->f82C = type;
    if (type == 0x20000000 || type == 0x30000000 || type == 0x40000000) {
        ctx->f828 = 0;
    } else {
        ctx->f828 = 1;
    }
}
static inline void csc_136D50(Ctx_136D50 *ctx, u32 out, s32 nmb)
{
    s32 di;
    s32 event[8];
    u32 qw = (u32)nmb << 6;

    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    di = func_0012CD60();
    *(volatile u32 *)0x1000B010 = out & 0xFFFFFFF;
    *(volatile u32 *)0x1000B020 = qw;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (di) {
        func_0012CDB0();
    }
    cmd_136D50(ctx, nmb | 0x70000000);
    event[0] = 4;
    func_001433D0(ctx->f868, event);
    while ((*(volatile u32 *)0x1000B000 >> 8) & 1) {
    }
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
}

void func_001443D0(Ctx_136D50 *ctx, Src_136D50 *src)
{
    extern void func_001264E0(s32);
    extern s32 func_00125F80();
    extern s32 func_00126E38(s32);
    extern s32 func_00126DD0(s32);
    extern s32 func_00125F90(s32, s32);
    extern void func_00144210();
    extern void func_001449F0();
    Cb_136D50 cb;
    Rec_136D50 rec;
    s32 nmb;
    s32 small;
    s32 h;
    s32 di;
    u32 mask;
    u32 lim;

    cb.type = 2;
    nmb = src->w * src->h;
    func_001433D0(ctx->f868, (s32 *)&cb);
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        *(volatile u32 *)0x10002010 = 0x40000000;
    }
    small = nmb < 0x400;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = 0;
    ctx->f828 = 1;
    ctx->f82C = 0;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    func_001264E0(0);
    mask = 0xFFFFFFF;
    rec.addr = src->addr & mask;
    rec.size = nmb * 0x18;
    lim = 0xFFFF;
    if (lim < rec.size) {
        h = func_00125F80(4, func_001449F0, 0, &rec);
        *(volatile u32 *)0x1000E010 = 0x10;
        func_00126E38(4);
        di = func_0012CD60();
        *(volatile u32 *)0x1000B410 = rec.addr;
        *(volatile u32 *)0x1000B420 = lim;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (di) {
            func_0012CDB0();
        }
        rec.addr = (rec.addr + 0xFFFF0) & mask;
        rec.size = rec.size - lim;
        if (small) {
            csc_136D50(ctx, ctx->fEC, nmb);
        } else {
            func_00144210(ctx, ctx->fEC, nmb);
        }
        func_00126DD0(4);
        func_00125F90(4, h);
    } else {
        di = func_0012CD60();
        *(volatile u32 *)0x1000B410 = src->addr & mask;
        *(volatile u32 *)0x1000B420 = rec.size;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (di) {
            func_0012CDB0();
        }
        rec.size = 0;
        if (small) {
            csc_136D50(ctx, ctx->fEC, nmb);
        } else {
            func_00144210(ctx, ctx->fEC, nmb);
        }
    }
    cb.type = 3;
    func_001433D0(ctx->f868, (s32 *)&cb);
}
/* localdecomp:end func_001443D0 */
