/* PAL mp_core near miss for src/mp_core/190CE8.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * 4 differing words (tools/check.py): the order of four stores into the thread
 * parameters D_001E8240 (retail: gp, entry, priority, stackSize, then stack). All
 * 120 orders of the five assignments were compiled (4 to 11 words), and a
 * ThreadConfig pointer local gives 31. The callees are Sony syscall stubs returning
 * s32. */
#include "common.h"

typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiting;
    s32 field10;
    s32 option;
} SemaphoreConfig_190CE8;

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
} ThreadConfig_190CE8;

typedef struct {
    u8 client[0x24];
    void *server;
    s32 semaphore;
    s32 lock;
    s32 thread;
} Input_190CE8;

extern Input_190CE8 D_001EB760;
extern ThreadConfig_190CE8 D_001E8240;
extern u8 D_001E8560[];
extern u8 D_00247FC0[];
extern char D_001C2750[];
extern void func_001908B0(void);
extern s32 func_00126150(void);
extern s32 func_00126260(SemaphoreConfig_190CE8 *);
extern s32 func_00126060(ThreadConfig_190CE8 *);
extern s32 func_001271D0(s32, s32);
extern s32 func_001260F0(s32, s32);
extern void func_0011E718(const char *, ...);
extern void func_00129490(s32);
extern void func_0011D534(void *, s32, s32);
extern s32 func_00129C38(void *, u32, s32);

void func_00190CF0(s32 priority) {
    SemaphoreConfig_190CE8 sema;
    s32 self;
    s32 thread;

    self = func_00126150();
    D_001E8240.stackSize = 0x1800;
    D_001E8240.entry = func_001908B0;
    D_001E8240.priority = priority;
    D_001E8240.stack = D_001E8560;
    D_001E8240.gp = D_00247FC0;
    sema.maximum = 1;
    sema.initial = 0;
    D_001EB760.semaphore = func_00126260(&sema);
    if (D_001EB760.semaphore == -1) {
        func_0011E718(D_001C2750);
        while (1) {
        }
    }
    thread = func_00126060(&D_001E8240);
    D_001EB760.thread = thread;
    if (thread > 0) {
        func_001271D0(thread, 0);
    }
    func_001260F0(self, func_001260F0(self, 0x1E));
}
