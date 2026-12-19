/* Run the DME recursive lock code with simulated PS2 thread and semaphore calls. */
#include <assert.h>
#include <stddef.h>
#include "src/mp_core/150550.c"
#include "src/mp_core/152968.c"

DmeRuntime runtime;
DmeRuntime *D_001A1B38 = &runtime;

static s32 current = 1;
static int waits, releases;

s32 func_00126150(void) {
    return current;
}

s32 func_00126260(DmeSemaParam *param) {
    assert(param->maximum == 1 && param->initial == 1);
    return 42;
}

s32 func_00126270(s32 handle) {
    assert(handle == 42);
    return 0;
}

s32 func_001262A0(s32 handle) {
    assert(handle == 42);
    ++waits;
    return 0;
}

s32 func_00126280(s32 handle) {
    assert(handle == 42);
    ++releases;
    return 0;
}

int main(void) {
    DmeLock *lock = &runtime.lock;
    u32 depth;

    assert(offsetof(DmeLock, semaphore) == 0xC);
    assert(func_00150550() == 43);
    assert(func_00152968(NULL) == 2);
    assert(func_00152968(lock) == 0);
    runtime.lockReady = 1;
    assert(func_00150550() == 0);
    assert(func_001529F8(lock, &depth) == 0);
    assert(depth == 2 && waits == 1);
    current = 2;
    assert(func_00152AA8(lock, NULL) == 4 && lock->depth == 2);
    current = 1;
    assert(func_00152AA8(lock, &depth) == 0);
    assert(depth == 1 && releases == 0);
    assert(func_00150590() == 0);
    assert(releases == 1 && lock->owner == 0 && lock->depth == 0);
    assert(func_001529B0(lock) == 0 && lock->isInitialized == 0);
    assert(func_00150550() == 2);
    return 0;
}
