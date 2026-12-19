#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012C570 */
/* libkernl: IOP reset request (sceSifResetIop-style packet over SIF DMA); 2.9-ee-991111 */
typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    u32 dest;
    s32 cid;
    u32 opt;
    s32 arglen;
    s32 mode;
    char arg[0x50];
} __attribute__((aligned(16))) R_124138;

typedef struct {
    void *src;
    u32 dest;
    s32 size;
    s32 attr;
} M_124138;

extern void func_0012E6C0(s32, s32);
extern void func_00126530(void);
extern u32 func_00126670(s32);
extern void func_00126660_0012C570(s32, s32);
extern s32 func_00126620_0012C570(M_124138 *, s32);
extern void func_001293E0();
extern R_124138 D_001C6F00;

s32 func_0012C570(const char *arg, s32 mode) {
    M_124138 dmat;
    u32 dest;
    s32 i;

    func_0012E6C0(0, 0);
    func_0012E6C0(1, 0);
    func_00126530();
    dest = func_00126670(0x80000000);
    D_001C6F00.mode = mode;
    for (i = 0; arg[i] != 0; i++) {
        D_001C6F00.arg[i] = arg[i];
    }
    D_001C6F00.dest = 0;
    D_001C6F00.arglen = i;
    D_001C6F00.cid = 0x80000003;
    D_001C6F00.dsize = 0;
    D_001C6F00.psize = 0x68;
    dmat.src = &D_001C6F00;
    dmat.dest = dest;
    dmat.size = 0x68;
    dmat.attr = 0x44;
    func_001293E0(&D_001C6F00, 0x68);
    func_00126660_0012C570(4, 0x40000);
    if (func_00126620_0012C570(&dmat, 1) != 0) {
        func_00126660_0012C570(4, 0x10000);
        func_00126660_0012C570(4, 0x20000);
        func_00126660_0012C570(0x80000002, 0);
        func_00126660_0012C570(0x80000000, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0012C570 */
