#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00142BE0 */
#include "cpu.h"
typedef struct Rec_00142BE0 {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ long v18;
    /* 0x20 */ long v20;
    /* 0x28 */ s32 state;
    /* 0x2C */ s32 f2C;
    /* 0x30 */ s32 f30;
    /* 0x34 */ s32 f34;
    /* 0x38 */ s32 f38;
    /* 0x3C */ s32 f3C;
    /* 0x40 */ s32 f40;
    /* 0x44 */ s32 f44;
    /* 0x48 */ s32 f48;
    /* 0x4C */ s32 f4C;
    /* 0x50 */ s32 f50;
    /* 0x54 */ s32 f54;
    /* 0x58 */ s32 f58;
    /* 0x5C */ s32 f5C;
    /* 0x60 */ s32 f60;
} Rec_00142BE0;

typedef struct Obj_00142BE0 {
    /* 0x000 */ u8 pad0[0xB4];
    /* 0x0B4 */ s32 cntA;
    /* 0x0B8 */ s32 cntB;
    /* 0x0BC */ u8 pad1[0xFC - 0xBC];
    /* 0x0FC */ s32 flagFC;
    /* 0x100 */ u8 pad2[0x14C - 0x100];
    /* 0x14C */ s32 f14C;
    /* 0x150 */ u8 pad3[0x158 - 0x150];
    /* 0x158 */ s32 f158;
    /* 0x15C */ s32 f15C;
    /* 0x160 */ s32 mode;
    /* 0x164 */ u8 pad4[0x184 - 0x164];
    /* 0x184 */ s32 type;
    /* 0x188 */ s32 f188;
    /* 0x18C */ u8 pad5[0x194 - 0x18C];
    /* 0x194 */ s32 f194;
    /* 0x198 */ s32 f198;
    /* 0x19C */ s32 f19C;
    /* 0x1A0 */ s32 f1A0;
    /* 0x1A4 */ s32 f1A4;
    /* 0x1A8 */ s32 f1A8;
    /* 0x1AC */ s32 f1AC;
    /* 0x1B0 */ s32 f1B0;
    /* 0x1B4 */ s32 flag1B4;
    /* 0x1B8 */ s32 flag1B8;
    /* 0x1BC */ u8 pad6[0x1C8 - 0x1BC];
    /* 0x1C8 */ Rec_00142BE0 *r1C8;
    /* 0x1CC */ Rec_00142BE0 *r1CC;
    /* 0x1D0 */ Rec_00142BE0 *r1D0;
    /* 0x1D4 */ Rec_00142BE0 *r1D4;
    /* 0x1D8 */ Rec_00142BE0 *r1D8;
    /* 0x1DC */ Rec_00142BE0 *r1DC;
    /* 0x1E0 */ Rec_00142BE0 *r1E0;
    /* 0x1E4 */ Rec_00142BE0 *r1E4;
    /* 0x1E8 */ Rec_00142BE0 *r1E8;
    /* 0x1EC */ Rec_00142BE0 *r1EC;
    /* 0x1F0 */ Rec_00142BE0 *r1F0;
    /* 0x1F4 */ Rec_00142BE0 *r1F4;
    /* 0x1F8 */ u8 pad7[0x838 - 0x1F8];
    /* 0x838 */ long v838;
    /* 0x840 */ long v840;
} Obj_00142BE0;

s32 func_00142BE0(Obj_00142BE0 *p, s32 arg1) {
    Rec_00142BE0 *rec;
    s32 ret;
    s32 n;
    Rec_00142BE0 *tmp;
    Rec_00142BE0 *cur;
    s32 type;
    s32 mode;

    rec = 0;
    ret = 0;
    type = p->type;
    mode = p->mode;
    n = (type == 3) ? 2 : 4;
    if (mode == 3) {
        p->r1D0 = p->r1D4;
        p->r1E0 = p->r1E4;
        p->r1F0 = p->r1F4;
        if (p->cntA + p->cntB >= n) {
            p->flagFC = 0;
            p->flag1B8 = 0;
            p->flag1B4 = 0;
        }
        if ((p->flagFC != 0 || p->flag1B8 != 0) && p->flag1B4 == 0) {
            Rec_00142BE0 *ra = p->r1C8;
            Rec_00142BE0 *rb = p->r1D8;
            Rec_00142BE0 *rc;
            ra->state = 0;
            rc = p->r1E8;
            rb->state = 0;
            rc->state = 0;
            type = p->type;
        }
        p->flagFC = 0;
        p->flag1B8 = 0;
        if (type == 3) {
            if (p->r1C8->state == 1 || p->flag1B4 != 0) {
                if (p->r1CC->state == 1) {
                    ret = 1;
                }
            }
        } else {
            if ((p->r1D8->state == 1 && p->r1E8->state == 1) || p->flag1B4 != 0) {
                if (p->r1DC->state == 1) {
                    if (p->r1EC->state == 1) {
                        ret = 1;
                    }
                }
            }
        }
    } else {
        if (arg1 == 0) {
            tmp = p->r1C8;
            p->r1C8 = p->r1CC;
            p->r1CC = tmp;
            tmp = p->r1D8;
            p->r1D8 = p->r1DC;
            p->r1DC = tmp;
            tmp = p->r1E8;
            p->r1E8 = p->r1EC;
            p->r1EC = tmp;
        }
        p->r1D0 = p->r1CC;
        p->r1E0 = p->r1DC;
        p->r1F0 = p->r1EC;
        if (type == 3) {
            if (mode != 2 || p->r1C8->state == 1) {
                ret = 1;
            }
        } else {
            cur = (type == 1) ? p->r1F0 : p->r1E0;
            if (mode != 2 || (arg1 != 0 && cur->state == 1) ||
                (p->r1D8->state == 1 && p->r1E8->state == 1)) {
                ret = 1;
            }
        }
    }
    switch (type) {
    case 3:
        rec = p->r1D0;
        break;
    case 1:
        rec = p->r1E0;
        break;
    case 2:
        rec = p->r1F0;
        break;
    }
    rec->state = 0;
    {
        long la = p->v838;
        s32 sa = p->mode;
        rec->v18 = la;
        rec->f2C = sa;
    }
    {
        long lb = p->v840;
        s32 sb = p->type;
        rec->v20 = lb;
        rec->f30 = sb;
    }
    rec->f34 = p->f14C;
    rec->f38 = p->f198;
    rec->f3C = p->f188;
    rec->f40 = p->f194;
    rec->f44 = p->f19C;
    rec->f48 = p->f1A0;
    rec->f4C = p->f1A4;
    rec->f50 = p->f1A8;
    rec->f54 = p->f1AC;
    rec->f58 = p->f1B0;
    rec->f5C = p->f158;
    rec->f60 = p->f15C;
    return ret;
}
/* localdecomp:end func_00142BE0 */

/* localdecomp:start func_00142E98 */

typedef struct Ctx_135818 {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    u8 padC[0x18 - 0xC];
    s32 (*fn)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 fC0;
    u8 padC4[0x128 - 0xC4];
    s32 f128;
    s32 pad12C;
    s32 f130;
    u8 pad134[0x184 - 0x134];
    s32 f184;
    u8 pad188[0x878 - 0x188];
    s32 f878;
} Ctx_135818;
typedef struct S_135818 {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x40 - 0xC];
    Ctx_135818 *ctx;
} S_135818;

s32 func_00142E98(S_135818 *s, s32 b, s32 c) {
    extern s32 func_00143588(Ctx_135818 *);
    extern void func_00144180(Ctx_135818 *, s32, s32);
    Ctx_135818 *ctx = s->ctx;
    s32 r16 = 0;
    s32 r19;
    s32 loc[8];

    if (c == -1 || b < c) {
        if (ctx->f8 == 0) {
            s->f8 = 0;
            ctx->f8 = 1;
        }
        {
            s32 v;
            s32 t = func_00142BE0((Obj_00142BE0 *)ctx, 0);
            v = 0;
            if (t != 0) {
                v = func_00143588(ctx) != 0;
            }
            r19 = v;
        }
    } else {
        r19 = func_00142BE0((Obj_00142BE0 *)ctx, 0);
        loc[0] = 1;
        if (s != 0) {
            Ctx_135818 *t = s->ctx;
            if (t != 0) {
                s32 (*fn)(void *, s32 *, s32) = t->fn;
                if (fn != 0) {
                    s32 old;
                    s32 cur;
                    s32 r;
                    old = (s32)CpuSwapGp((void *)t->gp);
                    r = fn(s, loc, *(s32 *)((u8 *)t + loc[0] * 12 + 0x10));
                    cur = (s32)CpuSwapGp((void *)old);
                }
            }
        }
        r16 = 1;
    }
    if (ctx->f878 != 0) {
        return 0;
    }
    func_00144180(ctx, ctx->f128, ctx->f4);
    if (ctx->f184 != 3 && r16 == 0) {
        ctx->f130 = ctx->f130 == 0;
    }
    s->f8 = ctx->f128 - ctx->fC0;
    if (ctx->f130 == 0) {
        ctx->f128 += 1;
        ctx->f4 += 1;
    }
    return r19;
}
/* localdecomp:end func_00142E98 */

/* localdecomp:start func_00143008 */
typedef struct Ctx_135988 {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x18 - 0xC];
    s32 (*fn)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 fC0;
    u8 padC4[0xE8 - 0xC4];
    s32 fE8;
    u8 padEC[0x128 - 0xEC];
    s32 f128;
    s32 pad12C;
    s32 f130;
    u8 pad134[0x184 - 0x134];
    s32 f184;
    u8 pad188[0x878 - 0x188];
    s32 f878;
} Ctx_135988;
typedef struct S_135988 {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x40 - 0xC];
    Ctx_135988 *ctx;
} S_135988;

s32 func_00143008(S_135988 *s, s32 b, s32 c) {
    extern s32 func_00143588(Ctx_135988 *);
    extern s32 func_00142288(Ctx_135988 *);
    extern s32 func_001440C0(S_135988 *);
    extern void func_00144180(Ctx_135988 *, s32, s32);
    Ctx_135988 *ctx = s->ctx;
    s32 r19 = 0;
    s32 r20;
    s32 want;
    s32 loc[8];

    ctx->f130 = 0;
    if (c == -1 || b < c) {
        r19 = 1;
    }
    if (ctx->f8 == 0) {
        s->f8 = 0;
        ctx->f8 = 1;
    }
    if (func_00142BE0((Obj_00142BE0 *)ctx, 0) != 0 && r19 != 0) {
        func_00143588(ctx);
    }
    if (ctx->f878 != 0) {
        return 0;
    }
    ctx->f130 = 1;
    if (func_00142288(ctx) == 0) {
        func_001440C0(s);
        ctx->f0 = 1;
        return 0;
    }
    want = (ctx->fE8 ^ 1) != 0 ? 1 : 2;
    if (ctx->f184 != want) {
        return -1;
    }
    {
        s32 t = 0;
        if (func_00142BE0((Obj_00142BE0 *)ctx, 1) != 0) {
            t = 1;
        }
        r20 = 0;
        if (t != 0 && r19 != 0) {
            if (func_00143588(ctx) != 0) {
                r20 = 1;
            }
        }
    }
    if (ctx->f878 != 0) {
        return 0;
    }
    func_00144180(ctx, ctx->f128, ctx->f4);
    ctx->f130 = 0;
    s->f8 = ctx->f128 - ctx->fC0;
    ctx->f128 += 1;
    ctx->f4 += 1;
    if (r19 == 0) {
        loc[0] = 1;
        if (s != 0) {
            Ctx_135988 *t = s->ctx;
            if (t != 0) {
                s32 (*fn)(void *, s32 *, s32) = t->fn;
                if (fn != 0) {
                    s32 old;
                    s32 cur;
                    s32 r;
                    old = (s32)CpuSwapGp((void *)t->gp);
                    r = fn(s, loc, *(s32 *)((u8 *)t + loc[0] * 12 + 0x10));
                    cur = (s32)CpuSwapGp((void *)old);
                }
            }
        }
    }
    return r20;
}
/* localdecomp:end func_00143008 */

/* localdecomp:start func_001431D0 */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void func_00147C18(void);
s32 func_001431D0(void) {
    s32 s = func_0012CD60();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 &= 0xFFFFFEFF;
    *(volatile u32 *)0x1000B400 &= 0xFFFFFEFF;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (s) {
        func_0012CDB0();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    func_00147C18();
    return 1;
}
/* localdecomp:end func_001431D0 */

/* localdecomp:start func_00143280 */
s32 func_00143280(void) {
    return 1;
}
/* localdecomp:end func_00143280 */
