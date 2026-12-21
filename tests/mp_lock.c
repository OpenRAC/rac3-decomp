/* Run the DME recursive lock code with simulated PS2 thread and semaphore calls. */
#include <assert.h>
#include <stddef.h>
#include "src/mp_core/dme/session_slot.c"
#include "src/mp_core/dme/dispatch.c"

DmeRuntime runtime;
DmeRuntime *dme_runtime = &runtime;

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
    assert(dme_lock() == 43);
    assert(dme_lock_init(NULL) == 2);
    assert(dme_lock_init(lock) == 0);
    runtime.lockReady = 1;
    assert(dme_lock() == 0);
    assert(dme_lock_enter(lock, &depth) == 0);
    assert(depth == 2 && waits == 1);
    current = 2;
    assert(dme_lock_leave(lock, NULL) == 4 && lock->depth == 2);
    current = 1;
    assert(dme_lock_leave(lock, &depth) == 0);
    assert(depth == 1 && releases == 0);
    assert(dme_unlock() == 0);
    assert(releases == 1 && lock->owner == 0 && lock->depth == 0);
    assert(dme_lock_destroy(lock) == 0 && lock->isInitialized == 0);
    assert(dme_lock() == 2);
    return 0;
}
