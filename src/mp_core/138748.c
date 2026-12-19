#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad[0x24];
    s32 serve;
} RpcClient_138748;

extern s32 D_0019FC10;
extern volatile s32 D_0019FC20;
extern volatile s32 D_0019FC24;
extern volatile s32 D_0019FC28;
extern volatile s32 D_0019FC2C;
extern s32 D_0019FC38;
extern s32 D_0019FC3C;
extern s32 D_0019FC44;
extern s32 D_0019FC48;
extern s32 D_0019FC4C;
extern s32 D_0019FC50;
extern s32 D_0019FC54;
extern s32 D_0019FC58;
extern s32 D_0019FC5C;
extern s32 D_001A0E00[];
extern RpcClient_138748 D_001CAFE8;
extern s32 D_001CB040[];
extern char D_001B5C28[];
extern char D_001B5C48[];
extern s32 func_00138580(s32);
extern void func_00129490(s32);
extern s32 func_00129C38(void *, u32, s32);
extern void func_00128BF0(const char *, ...);
extern void func_001293E0(void *, s32);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void func_001380F0(void);
extern void func_00138008(void);
extern void func_00138268(void);

typedef struct { u8 pad[0x24]; s32 serve; } RpcClient_138A30;
extern s32 D_0019FC40;
extern RpcClient_138A30 D_001CB010;
extern s32 D_001CB050;
extern char D_001B5C58[];
extern char D_001B5C70[];
extern char D_001B5C90[];
extern s32 func_0012CD60(void);
extern void func_0012CDB0(void);
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);


/* localdecomp:start func_00138748 */
s32 func_00138748(s32 mode) {
    s32 r;
    s32 ret;
    s32 i;
    s32 status;
    s32 a;
    s32 b;
    s32 *rb;

    if (func_00138580(1) != 0) {
        return 0;
    }
    func_00129490(0);
    D_0019FC24 = 1;
    D_0019FC4C = -1;
    D_0019FC3C = -1;
    D_0019FC54 = -1;
    D_0019FC50 = -1;
    D_0019FC58 = -1;
    D_0019FC48 = -1;
    /* FAKEMATCH: volatile access orders this store for sched1, as in its boot_elf twin func_0012B300 */
    *(volatile s32 *)&D_0019FC38 = 0;
    D_0019FC5C++;
    while (1) {
        r = func_00129C38(&D_001CAFE8, 0x80000592, 0);
        if (r < 0) {
            if (D_0019FC10 > 0) {
                func_00128BF0(D_001B5C28, r, D_0019FC5C);
            }
            i = 0x100000;
            do {
                i--;
            } while (i != -1);
            continue;
        }
        if (D_001CAFE8.serve != 0) {
            D_0019FC58 = 0;
            D_001CB040[0] = mode;
            func_001293E0(D_001CB040, 4);
            rb = D_001A0E00;
            if (func_00129E18(&D_001CAFE8, 0, 0, D_001CB040, 4, rb, 0x10, 0, 0) < 0) {
                D_0019FC24 = 0;
                return 0;
            }
            break;
        }
        i = 0x100000;
        do {
            i--;
        } while (i != -1);
    }
    a = *(s32 *)((u32)&rb[1] | 0x20000000);
    b = *(s32 *)((u32)&rb[2] | 0x20000000);
    status = *(s32 *)((u32)&rb[3] | 0x20000000);
    ret = 1;
    if (status != 0xFF) {
        if (status == 0xFE) {
            D_0019FC10 = 1;
        } else if (a / 256 < 2 || b / 256 < 2) {
            ret = 2;
        }
    }
    D_0019FC24 = 0;
    switch (mode) {
    case 5:
        if (D_0019FC10 > 0) {
            func_00128BF0(D_001B5C48);
        }
        func_001380F0();
        D_0019FC28 = -1;
        D_0019FC2C = -1;
        D_0019FC20 = -1;
        D_0019FC44 = 0;
        break;
    case 0:
    case 1:
    default:
        func_00138008();
        func_00138268();
        D_0019FC44 = 1;
        break;
    }
    return ret;
}
/* localdecomp:end func_00138748 */
/* localdecomp:start func_00138A30 */
s32 func_00138A30(s32 mode) {
    s32 ei;
    s32 r;

    if (D_0019FC10 > 0) {
        func_00128BF0(D_001B5C58);
    }
    ei = func_0012CD60();
    D_0019FC40 = 1;
    if (ei) {
        func_0012CDB0();
    }
    func_00138008();
    if (D_0019FC2C != func_001262B0(D_0019FC2C)) {
        return 6;
    }
    if (func_00138580(1) != 0) {
        func_00126280(D_0019FC2C);
        return mode != 8 ? 6 : -1;
    }
    func_00129490(0);
    if (D_0019FC50 < 0) {
        while (1) {
            s32 i;
            if (func_00129C38(&D_001CB010, 0x8000059A, 0) < 0) {
                if (D_0019FC10 > 0) {
                    func_00128BF0(D_001B5C70);
                }
                i = 0x100000;
                while (--i != -1) {
                }
            } else if (D_001CB010.serve != 0) {
                D_0019FC50 = 0;
                break;
            } else {
                i = 0x100000;
                while (--i != -1) {
                }
            }
        }
    }
    D_001CB050 = mode;
    func_001293E0(&D_001CB050, 4);
    if (func_00129E18(&D_001CB010, 0, 0, &D_001CB050, 4, D_001A0E00, 4, 0, 0) < 0) {
        func_00126280(D_0019FC2C);
        return mode != 8 ? 6 : -1;
    }
    if (D_0019FC10 > 0) {
        func_00128BF0(D_001B5C90);
    }
    r = *(s32 *)((u32)D_001A0E00 | 0x20000000);
    func_00126280(D_0019FC2C);
    return r;
}
/* localdecomp:end func_00138A30 */
