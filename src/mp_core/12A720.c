#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012A720 */
typedef struct Cb_00123118 {
    void (*fn)(void *);
    void *arg;
} Cb_00123118;
extern void *D_001C6AC0;

void func_0012A720(void *data, Cb_00123118 *cb) {
    void (*fn)(void *) = cb->fn;

    if (fn != 0) {
        void *old = CpuLoadGp(&D_001C6AC0);
        fn(cb->arg);
        CpuSetGp(old);
    }
    CpuSync();
    CpuEnableInt();
}
/* localdecomp:end func_0012A720 */

/* localdecomp:start func_0012A768 */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
extern void func_0012A070(void);
extern s32 func_001262A0_0012A768(s32);
extern s32 func_00126280(s32);
extern s32 D_0019DDA0;
extern u8 D_001C6800[];
typedef struct {
    void (*cb)(void *);
    void *data;
} RpcCb_123160;
typedef struct {
    char b[4];
} W4_123160;
extern RpcCb_123160 D_001C6A80;
extern char D_001C6A40[];
extern char D_001C6A00[];
extern char D_001C5F40[];
extern char D_001C5F80[];
extern char *D_001C52C0[];
extern char D_001C6A28[];
extern s32 D_0019DD94;
extern s32 D_0019DD98[];

s32 func_0012A768(void)
{
    extern void func_00129490(s32);
    extern s32 func_0012CD60(void);
    extern s32 func_0012CDB0(void);
    extern void func_00129018();
    extern void func_0012A2D0();
    extern void func_0012A720();
    extern s32 func_00129C38();
    extern void func_0012A070(void);
    extern s32 func_0012A170();
    s32 r, i;
    char *p;
    W4_123160 w;

    RpcCb_123160 *rq = &D_001C6A80;
    func_00129490(0);
    D_001C6A80.cb = 0;
    rq->data = 0;
    r = func_0012CD60();
    func_00129018(0x80000011, func_0012A2D0, D_001C6A40);
    func_00129018(0x80000013, func_0012A720, rq);
    if (r != 0) {
        func_0012CDB0();
    }
    for (;;) {
        r = func_00129C38(D_001C6A00, 0x80000001, 0);
        if (r < 0) {
            return -0x16;
        }
        if (*(s32 *)(D_001C6A00 + 0x24) != 0) {
            break;
        }
        for (i = 0x100000; i != -1; i--) {
        }
    }
    func_0012A070();
    func_001262A0_0012A768(D_0019DDA0);
    for (p = (char *)D_001C6800; p < (char *)D_001C6800 + 0x200; p += 0x10) {
        *(s32 *)(p + 4) = 0;
    }
    func_00126280(D_0019DDA0);
    D_001C52C0[0] = D_001C5F80;
    D_001C52C0[1] = D_001C5F80 + 0x440;
    r = func_0012A170(D_001C6A00, 0xFF, 0, D_001C52C0, 8, D_001C5F40, 8, 0, 0, 0);
    if (r < 0) {
        return (s32)0xFFFEFFFF;
    }
    *(W4_123160 *)D_001C6A28 = *(W4_123160 *)((u32)D_001C5F40 | 0x20000000);
    w = *(W4_123160 *)((u32)(D_001C5F40 + 4) | 0x20000000);
    D_0019DD98[0] = (*(s32 *)&w == 2);
    D_0019DD94 = 1;
    return 0;
}
/* localdecomp:end func_0012A768 */
