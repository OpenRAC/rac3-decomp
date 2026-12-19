#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiting;
    s32 field10;
    s32 option;
} SemaphoreConfig;

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
    u8 pad18[0x30 - 0x18];
} ThreadConfig;

extern s32 D_002414D0;
extern s32 D_002414D4;
extern s32 D_00240480;
extern s32 D_00240484;
extern u8 D_0022D280[];
extern u8 D_00247FC0[] __attribute__((section(".sdata")));
extern void func_001951A0(void);
extern void func_00195260(void);
extern s32 func_00126150(void);
extern s32 func_00126260(SemaphoreConfig *);
extern s32 func_001260F0(s32, s32);
extern s32 func_00126060(ThreadConfig *);
extern s32 func_001271D0(s32, s32);
extern s32 func_00138190(void (*)(void), s32);

/* localdecomp:start func_00195280 */
void func_00195280(void)
{
    ThreadConfig thread;
    SemaphoreConfig sema;

    D_002414D0 = func_00126150();
    sema.maximum = 1;
    sema.initial = 0;
    sema.option = 0;
    D_00240480 = func_00126260(&sema);
    func_001260F0(func_00126150(), 2);
    thread.stackSize = 0x2000;
    thread.entry = func_001951A0;
    thread.gp = D_00247FC0;
    thread.stack = D_0022D280;
    thread.priority = 1;
    D_00240484 = func_00126060(&thread);
    func_001271D0(D_00240484, D_00240480);
    D_002414D4 = D_00240480;
    func_00138190(func_00195260, D_00240480);
}
/* localdecomp:end func_00195280 */
