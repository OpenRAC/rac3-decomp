#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_00240B88;
extern s32 D_00240BC8;
extern s32 D_00240BF8;
extern void (*D_00240BD0)(s32, long);
typedef struct {
    void (*function)(s32, long);
    long argument;
} RpcCallback;

extern RpcCallback D_00240BD0_00193888 __attribute__((section(".sdata")));
extern u32 D_00240140[] __attribute__((section(".sdata")));
extern u8 D_00240144[] __attribute__((section(".sdata")));
extern s32 D_00240180[] __attribute__((section(".sdata")));
extern u8 D_00240100[] __attribute__((section(".sdata")));
extern char D_00240D00[];
extern char D_00240D30[];
extern char D_00240C78[];
extern void func_0011E718(const char *, ...);
extern s32 func_00194A38(s32);
extern void func_00126B28(void *, void *);
extern s32 func_0012A018(void *);
extern s32 func_00193590(void);
extern void func_001264E0(s32);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start func_00193888 */
void func_00193888(void *source, s32 count, void (*callback)(s32, long), long cookie)
{
    D_00240B88 = 0;
    if (D_00240BC8) {
        if (!D_00240BF8) {
            func_0011E718(D_00240D00);
        }
        return;
    }
    if (func_00194A38(1) == 1) {
        if (!D_00240BF8) {
            func_0011E718(D_00240D30);
        }
        return;
    }
    D_00240140[0] = -1u;
    func_00126B28(D_00240140, D_00240144);
    D_00240180[0] = (s32)source;
    D_00240180[1] = count;
    D_00240BD0 = callback;
    D_00240BD0_00193888.argument = cookie;
    while (func_0012A018(D_00240100)) {
        if (!D_00240BF8) {
            func_0011E718(D_00240C78);
        }
        func_00193590();
        func_001264E0(0);
    }
    D_00240BC8 = 1;
    func_00129E18(D_00240100, 3, 1, D_00240180, 8, D_00240140, 4, 0, 0);
}
/* localdecomp:end func_00193888 */
