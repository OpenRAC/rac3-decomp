#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00152968(DmeLock *lock);
extern s32 func_001529B0(DmeLock *lock);
extern s32 func_001529F8(DmeLock *, u32 *);
extern s32 func_00152AA8(DmeLock *, u32 *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiting;
    u32 attributes;
    u32 option;
} DmeSemaParam;

extern s32 func_00126150(void);
extern s32 func_00126260(DmeSemaParam *);
extern s32 func_00126270(s32);
extern s32 func_00126280(s32);
extern s32 func_001262A0(s32);
extern s32 func_00152B60(DmeLock *);
extern s32 func_00152BB8(DmeLock *);
extern s32 func_00152BE8(DmeLock *);
extern s32 func_00152C20(DmeLock *);
extern s32 func_00152C50(s32 *);

/* localdecomp:start func_00152968 */
s32 func_00152968(DmeLock *lock) {
    s32 status;

    if (!lock) {
        return 2;
    }
    lock->isInitialized = 0;
    lock->depth = 0;
    lock->owner = 0;
    status = func_00152B60(lock);
    if (status) {
        return status;
    }
    lock->isInitialized = 1;
    return 0;
}
/* localdecomp:end func_00152968 */

/* localdecomp:start func_001529B0 */
s32 func_001529B0(DmeLock *lock) {
    s32 status;

    if (!lock) {
        return 2;
    }
    if (lock->isInitialized != 1) {
        return 2;
    }
    status = func_00152BB8(lock);
    if (status) {
        return status;
    }
    lock->isInitialized = 0;
    return 0;
}
/* localdecomp:end func_001529B0 */

/* localdecomp:start func_001529F8 */
s32 func_001529F8(DmeLock *lock, u32 *depth) {
    s32 thread;
    s32 status;

    if (!lock) {
        return 2;
    }
    if (lock->isInitialized != 1) {
        return 2;
    }
    status = func_00152C50(&thread);
    if (status) {
        return status;
    }
    if (lock->depth && thread == lock->owner) {
        lock->depth++;
    } else {
        status = func_00152BE8(lock);
        if (status) {
            return status;
        }
        status = func_00152C50(&lock->owner);
        if (status) {
            return status;
        }
        lock->depth++;
    }
    if (depth) {
        *depth = lock->depth;
    }
    return 0;
}
/* localdecomp:end func_001529F8 */

LINKER_REMNANT("asm/mp_core/remnants", func_00152AA0);

/* localdecomp:start func_00152AA8 */
s32 func_00152AA8(DmeLock *lock, u32 *depth) {
    s32 thread;
    s32 status;

    if (!lock) {
        return 2;
    }
    if (lock->isInitialized != 1) {
        return 2;
    }
    status = func_00152C50(&thread);
    if (status) {
        return status;
    }
    if (thread != lock->owner) {
        return 4;
    }
    if (!lock->depth) {
        return 5;
    }
    lock->depth--;
    if (depth) {
        *depth = lock->depth;
    }
    if (!lock->depth) {
        lock->owner = 0;
        status = func_00152C20(lock);
        if (status) {
            return status;
        }
    }
    return 0;
}
/* localdecomp:end func_00152AA8 */

LINKER_REMNANT("asm/mp_core/remnants", func_00152B50);

/* localdecomp:start func_00152B60 */
s32 func_00152B60(DmeLock *lock) {
    DmeSemaParam param;
    s32 semaphore;

    if (!lock) {
        return 2;
    }
    lock->field10 = 0;
    param.maximum = 1;
    param.initial = 1;
    semaphore = func_00126260(&param);
    if (semaphore == -1) {
        return 1;
    }
    lock->semaphore = semaphore;
    return 0;
}
/* localdecomp:end func_00152B60 */

/* localdecomp:start func_00152BB8 */
s32 func_00152BB8(DmeLock *lock) {
    if (!lock) {
        return 2;
    }
    return func_00126270(lock->semaphore) == -1;
}
/* localdecomp:end func_00152BB8 */

/* localdecomp:start func_00152BE8 */
s32 func_00152BE8(DmeLock *lock) {
    if (!lock) {
        return 2;
    }
    return func_001262A0(lock->semaphore) == -1;
}
/* localdecomp:end func_00152BE8 */

LINKER_REMNANT("asm/mp_core/remnants", func_00152C18);

/* localdecomp:start func_00152C20 */
s32 func_00152C20(DmeLock *lock) {
    if (!lock) {
        return 2;
    }
    return func_00126280(lock->semaphore) == -1;
}
/* localdecomp:end func_00152C20 */

/* localdecomp:start func_00152C50 */
s32 func_00152C50(s32 *thread) {
    if (!thread) {
        return 2;
    }
    *thread = func_00126150();
    return 0;
}
/* localdecomp:end func_00152C50 */
