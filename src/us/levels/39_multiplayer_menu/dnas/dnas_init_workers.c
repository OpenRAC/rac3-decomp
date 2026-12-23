#include "common.h"
#include "dnas.h"

/* the first library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L39_004BD150(s32, s32, s32, u32);

/* NTSC-U counterpart of func_L39_004B3230 (src/levels/39_multiplayer_menu/L39_004B3230.c). */
/* localdecomp:start func_L39_004B3030 */
typedef struct {
    u16 flags;             /* 0x00 */
    u16 pad2;
    u8 *unk4;              /* 0x04 */
    s32 unk8;
    u8 *unkC;              /* 0x0C */
    s32 version;           /* 0x10 */
} S_004B3230_arg;

typedef struct {
    u32 unk0;
    s32 unk4;
} S_004B3230_opt;

typedef struct {
    u8 host[0x200];        /* 0x000 */
    u8 pad200[0x404 - 0x200];
    s32 unk404;            /* 0x404 */
    u8 pad408[0x410 - 0x408];
    long unk410;           /* 0x410 */
    s32 unk418;            /* 0x418 */
    s32 unk41C;            /* 0x41C */
    void *unk420;            /* 0x420 */
    s32 unk424;            /* 0x424 */
    s32 unk428;            /* 0x428 */
    u8 pad42C[0x434 - 0x42C];
    u8 unk434[0x10688 - 0x434];
    unsigned long flags;   /* 0x10688 */
    u8 pad10690[0x1069C - 0x10690];
    void *unk1069C;        /* 0x1069C */
    u8 pad106A0[4];
    void *unk106A4;        /* 0x106A4 */
    u8 pad106A8[4];
    void *unk106AC;        /* 0x106AC */
    u8 pad106B0[0x106BC - 0x106B0];
    s32 sema[8];           /* 0x106BC */
    s32 unk106DC;          /* 0x106DC */
    u8 pad106E0[0x10710 - 0x106E0];
    void *unk10710[9];     /* 0x10710 */
    s32 unk10734;          /* 0x10734 */
    s32 unk10738;          /* 0x10738 */
} S_004B3230;

extern s32 D_L39_004540AC;
extern S_004B3230 D_L39_004540B0_004B3230;
extern u8 D_L39_003D2C00[];
extern u8 D_L39_003D3000[];
extern u8 D_L39_003DB038[];
extern u8 D_L39_003E3470[];
extern char D_L39_00474AF0[];
extern char D_L39_00474B08[];
extern char D_L39_00474B20[];
extern char D_L39_00474B38[];
extern char D_L39_00474B50[];
extern char D_L39_00474B68[];
extern char D_L39_00474B80[];
extern char D_L39_00474B98[];
extern char D_L39_00474BB0[];
extern char D_L39_00474BC8[];
extern s32 func_L39_004B7218(void);
extern s32 func_L39_004B4008(u8 *);
extern s32 func_L39_004B4110(u8 *);
extern long func_0012E188(u32, s32);
extern s32 func_L39_004CCB18(s32);
extern s32 func_L39_004CC9D8(s32);
extern s32 func_L39_004B7F90(void **);
extern s32 func_L39_004B2F00(s32, s32, s32);
extern void func_00120D28(void *, void *, s32);
extern s32 func_U_L39_004D5288(s32, s32, s32);
extern s32 func_L39_004B2F60(s32, s32, s32, s32, s32, s32);
extern s32 func_U_L39_004D5950(void);
extern s32 func_L39_004D59E8(void);
extern void *func_L39_004B7DF0(u32, u32);
extern s32 func_001262A0(s32);
extern void func_001260B0(s32);
extern void func_00126070(s32);
extern s32 func_00126270(s32);
extern void func_L39_004B7880(void *);
extern void func_L39_004B74F8(void);

s32 func_L39_004B3030(S_004B3230_arg *arg, s32 a1, s32 a2, s32 a3,
                       s32 a4, s32 a5, S_004B3230_opt *opt) {
    u8 *b;
    u32 i;
    s32 ret;
    char *gate;
    char *ts;

    if (a3 > 0 || a3 < -0x41F) {
        return -9;
    }
    if (D_L39_004540AC > 0) {
        return -7;
    }
    if (arg->version != 0x10000) {
        return -5;
    }
    if (func_L39_004B7218() < 0) {
        ret = -1;
        goto fail;
    }
    b = (u8 *)&D_L39_004540B0_004B3230;
    for (i = 0; i <= 0x1073F; i++) {
        b[i] = 0;
    }
    func_L39_004B4008(arg->unk4);
    func_L39_004B4110(arg->unkC);
    if (opt != 0) {
        if (opt->unk0 > 0xE10) {
            ret = -10;
            goto fail;
        }
        D_L39_004540B0_004B3230.unk410 = func_0012E188(opt->unk0, 0);
    }
    D_L39_004540B0_004B3230.unk428 = a4;
    if (a4 > 0) {
        ret = func_L39_004CCB18((s32)D_L39_004540B0_004B3230.unk434);
        if (ret < 0) {
            goto fail;
        }
    } else {
        ret = func_L39_004CC9D8((s32)D_L39_004540B0_004B3230.unk434);
        if (ret < 0) {
            goto fail;
        }
    }
    D_L39_004540B0_004B3230.flags = (D_L39_004540B0_004B3230.flags & ~1) | (arg->flags & 1);
    func_L39_004B7F90(D_L39_004540B0_004B3230.unk10710);
    D_L39_004540B0_004B3230.sema[0] = func_L39_004B2F00(0, 0xFF, (s32)D_L39_00474AF0);
    if (D_L39_004540B0_004B3230.sema[0] < 0) {
        ret = D_L39_004540B0_004B3230.sema[0];
        goto fail;
    }
    D_L39_004540B0_004B3230.sema[1] = func_L39_004B2F00(0, 0xFF, (s32)D_L39_00474B08);
    if (D_L39_004540B0_004B3230.sema[1] < 0) {
        ret = D_L39_004540B0_004B3230.sema[1];
        goto fail;
    }
    D_L39_004540B0_004B3230.sema[2] = func_L39_004B2F00(0, 0xFF, (s32)D_L39_00474B20);
    if (D_L39_004540B0_004B3230.sema[2] < 0) {
        ret = D_L39_004540B0_004B3230.sema[2];
        goto fail;
    }
    D_L39_004540B0_004B3230.sema[3] = func_L39_004B2F00(1, 0xFF, (s32)D_L39_00474B38);
    if (D_L39_004540B0_004B3230.sema[3] < 0) {
        ret = D_L39_004540B0_004B3230.sema[3];
        goto fail;
    }
    D_L39_004540B0_004B3230.sema[4] = func_L39_004B2F00(0, 0xFF, (s32)D_L39_00474B50);
    if (D_L39_004540B0_004B3230.sema[4] < 0) {
        ret = D_L39_004540B0_004B3230.sema[4];
        goto fail;
    }
    D_L39_004540B0_004B3230.sema[5] = func_L39_004B2F00(0, 0xFF, (s32)D_L39_00474B68);
    if (D_L39_004540B0_004B3230.sema[5] < 0) {
        ret = D_L39_004540B0_004B3230.sema[5];
        goto fail;
    }
    D_L39_004540B0_004B3230.sema[6] = func_L39_004B2F00(0, 0xFF, (s32)D_L39_00474B80);
    if (D_L39_004540B0_004B3230.sema[6] < 0) {
        ret = D_L39_004540B0_004B3230.sema[6];
        goto fail;
    }
    if (opt != 0) {
        D_L39_004540B0_004B3230.sema[7] = func_L39_004B2F00(0, 0xFF, (s32)D_L39_00474B98);
    if (D_L39_004540B0_004B3230.sema[7] < 0) {
        ret = D_L39_004540B0_004B3230.sema[7];
        goto fail;
    }
    }
    if (a2 > 0) {
        D_L39_004540B0_004B3230.unk10734 = a2;
    }
    if (a3 != 0) {
        D_L39_004540B0_004B3230.unk10738 = a3;
    }
    D_L39_004540B0_004B3230.unk404 = 0;
    DNAS_BEGIN(func_L39_004B3030, 0, func_L39_004BD150);
    gate = DNAS_STRING("gate1.us.dnas.playstation.org");
    ts = DNAS_STRING("ts01.us.dnas.playstation.org");
    if (D_L39_004540B0_004B3230.unk10734 > 0) {
        func_00120D28(D_L39_004540B0_004B3230.host, ts, 0x200);
    } else {
        func_00120D28(D_L39_004540B0_004B3230.host, gate, 0x200);
    }
    DNAS_END(func_L39_004B3030, 0, func_L39_004BD150);
    ret = -107;
    D_L39_004540B0_004B3230.unk1069C = D_L39_003D2C00;
    D_L39_004540B0_004B3230.unk106A4 = D_L39_003D3000;
    D_L39_004540B0_004B3230.unk106AC = D_L39_003DB038;
    if (func_U_L39_004D5288(0, -1, 0) < 0) {
        goto fail;
    }
    if (opt != 0) {
        D_L39_004540B0_004B3230.unk424 = (s32)D_L39_003E3470;
        D_L39_004540B0_004B3230.unk41C = func_L39_004B2F60((s32)func_U_L39_004D5950, (s32)D_L39_003E3470, 0x1000, opt->unk4, 0, (s32)D_L39_00474BB0);
        if (D_L39_004540B0_004B3230.unk41C < 0) {
            ret = D_L39_004540B0_004B3230.unk41C;
            goto fail;
        }
    }
    if ((D_L39_004540B0_004B3230.unk420 = func_L39_004B7DF0(0x10, 0x10000)) == 0) {
        ret = -2;
        goto fail;
    }
    D_L39_004540B0_004B3230.unk418 = func_L39_004B2F60((s32)func_L39_004D59E8, (s32)D_L39_004540B0_004B3230.unk420, 0x10000, a1, 0, (s32)D_L39_00474BC8);
    if (D_L39_004540B0_004B3230.unk418 < 0) {
        ret = D_L39_004540B0_004B3230.unk418;
        goto fail;
    }
    func_001262A0(D_L39_004540B0_004B3230.sema[0]);
    if (D_L39_004540B0_004B3230.unk106DC < 0) {
        ret = D_L39_004540B0_004B3230.unk106DC;
        goto fail;
    }
    D_L39_004540AC = 1;
    return 0;

fail:
    if (D_L39_004540B0_004B3230.unk418 > 0) {
        func_001260B0(D_L39_004540B0_004B3230.unk418);
        func_00126070(D_L39_004540B0_004B3230.unk418);
    }
    if (D_L39_004540B0_004B3230.unk420 != 0) {
        func_L39_004B7880(D_L39_004540B0_004B3230.unk420);
    }
    if (D_L39_004540B0_004B3230.sema[0] > 0) func_00126270(D_L39_004540B0_004B3230.sema[0]);
    if (D_L39_004540B0_004B3230.sema[1] > 0) func_00126270(D_L39_004540B0_004B3230.sema[1]);
    if (D_L39_004540B0_004B3230.sema[2] > 0) func_00126270(D_L39_004540B0_004B3230.sema[2]);
    if (D_L39_004540B0_004B3230.sema[3] > 0) func_00126270(D_L39_004540B0_004B3230.sema[3]);
    if (D_L39_004540B0_004B3230.sema[4] > 0) func_00126270(D_L39_004540B0_004B3230.sema[4]);
    if (D_L39_004540B0_004B3230.sema[5] > 0) func_00126270(D_L39_004540B0_004B3230.sema[5]);
    if (D_L39_004540B0_004B3230.sema[6] > 0) func_00126270(D_L39_004540B0_004B3230.sema[6]);
    if (opt != 0) {
        if (D_L39_004540B0_004B3230.unk41C > 0) {
            func_001260B0(D_L39_004540B0_004B3230.unk41C);
            func_00126070(D_L39_004540B0_004B3230.unk41C);
        }
        if (D_L39_004540B0_004B3230.sema[7] > 0) func_00126270(D_L39_004540B0_004B3230.sema[7]);
    }
    func_L39_004B74F8();
    return ret;
}
/* localdecomp:end func_L39_004B3030 */
