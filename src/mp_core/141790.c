#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00141790 */
extern s32 func_0012CD60(void);
extern void func_0012CDB0_00141790(void);
extern s32 func_00147778();
/* libmpeg: sequence header (sizes, bit rate, the two quantiser matrices); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0xE8];
    s32 xE8;            /* 0xE8 */
    u8 padEC[0x134 - 0xEC];
    u32 x134;           /* 0x134 horizontal size */
    s32 x138;           /* 0x138 vertical size */
    u8 pad13C[0x144 - 0x13C];
    u32 x144;           /* 0x144 bit rate */
    u32 x148;           /* 0x148 vbv buffer size */
    u8 pad14C[0x828 - 0x14C];
    s32 x828;           /* 0x828 */
    u32 x82C;           /* 0x82C */
    u8 pad830[0x850 - 0x830];
    u32 x850;           /* 0x850 load intra matrix */
    u32 x854;           /* 0x854 load non-intra matrix */
    u8 pad858[0x868 - 0x858];
    void *x868;         /* 0x868 */
} S_134110;

typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} Cb_134110;

static __inline__ void cmd_134110(S_134110 *p, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    p->x82C = cmd & 0xF0000000;
    if (p->x82C == 0x20000000 || p->x82C == 0x30000000 || p->x82C == 0x40000000) {
        p->x828 = 0;
    } else {
        p->x828 = 1;
    }
}

static __inline__ void defmat_134110(S_134110 *p, u8 *mat, u32 cmd) {
    extern s32 func_001433D0();
    extern void func_00142248_00141790();
    Cb_134110 cb;
    s32 r;

    cb.type = 2;
    func_001433D0(p->x868, &cb);
    func_00142248_00141790(p);
    *(volatile u32 *)0x10002000 = 0;
    func_00142248_00141790(p);
    r = func_0012CD60();
    *(volatile u32 *)0x1000B410 = (u32)mat & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B420 = 4;
    *(volatile u32 *)0x1000B400 = 0x101;
    if (r) {
        func_0012CDB0_00141790();
    }
    cmd_134110(p, cmd);
    func_00142248_00141790(p);
    cb.type = 3;
    func_001433D0(p->x868, &cb);
}

void func_00141790(S_134110 *p) {
    extern u32 func_0013FF08();
    extern void func_00142248_00141790();
    extern void func_00142078();
    extern void func_00141478();
    extern char D_001B6618[];
    extern u8 D_001A1940[];
    extern u8 D_001A1980[];
    u32 v;

    p->xE8 = 0;
    v = func_0013FF08(p, 32);
    p->x134 = v >> 20;
    p->x138 = (v >> 8) & 0xFFF;
    if (p->x138 > 2800) {
        func_00147778(p, D_001B6618);
    }
    v = func_0013FF08(p, 30);
    p->x144 = v >> 12;
    p->x148 = (v >> 1) & 0x3FF;
    if ((p->x850 = func_0013FF08(p, 1)) != 0) {
        func_00142248_00141790(p);
        cmd_134110(p, 0x50000000);
        func_00142248_00141790(p);
    } else {
        defmat_134110(p, D_001A1940, 0x50000000);
    }
    if ((p->x854 = func_0013FF08(p, 1)) != 0) {
        func_00142248_00141790(p);
        cmd_134110(p, 0x58000000);
        func_00142248_00141790(p);
    } else {
        defmat_134110(p, D_001A1980, 0x58000000);
    }
    func_00142078(p);
    func_00141478(p->x868);
}
/* localdecomp:end func_00141790 */
