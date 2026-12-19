#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00126F78 */
typedef struct {
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    u32 attr;
    u32 option;
    u8 pad24[0x30 - 0x24];
} ThreadParam_11FAE8;
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_11FAE8;
extern int D_0019DD00;
extern int D_001C2F00;
extern int D_001C2F08[];
extern u8 D_001C2B00[];
extern u8 D_00247FC0[];
extern char D_001B4038[];
extern int func_00126260();
extern int func_00126270();
extern int func_00126060();
extern int func_001271D0();
extern int func_00126150();
extern int func_001260F0();
extern void func_00126EA0();

int func_00126F78(void)
{
    ThreadParam_11FAE8 tp;
    SemaParam_11FAE8 sp;

    if (D_0019DD00 > 0) {
        return -1;
    }
    sp.max_count = 0xFF;
    sp.init_count = 0;
    sp.option = (u32)D_001B4038;
    D_001C2F00 = func_00126260(&sp);
    if (D_001C2F00 < 0) {
        return -1;
    }
    tp.entry = func_00126EA0;
    tp.stack = D_001C2B00;
    tp.stackSize = 0x400;
    tp.gpReg = D_00247FC0;
    tp.initPriority = 0;
    tp.option = (u32)D_001B4038;
    D_0019DD00 = func_00126060(&tp);
    if (D_0019DD00 < 0) {
        func_00126270(D_001C2F00);
        return -1;
    }
    D_001C2F08[0] = 0;
    D_001C2F08[1] = 0;
    func_001271D0(D_0019DD00, D_001C2F08);
    func_001260F0(func_00126150(), 1);
    return D_0019DD00;
}
/* localdecomp:end func_00126F78 */
