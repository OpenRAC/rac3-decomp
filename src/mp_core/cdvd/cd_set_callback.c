#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start cd_set_callback */
extern s32 sce_cd_sync(s32);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 mp_cd_callback;
extern void *mp_cd_callback_gp;

/* cd_set_callback: Replace the disc completion callback and save its global pointer. Return
 * the previous callback or zero if a command is still busy. */
s32 cd_set_callback(s32 callback) {
    s32 previous;
    s32 restoreInterrupts;

    if (sce_cd_sync(1) != 0) {
        return 0;
    }
    restoreInterrupts = func_0012CD60();
    previous = mp_cd_callback;
    mp_cd_callback = callback;
    *(void * volatile *)&mp_cd_callback_gp = CpuGp();
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
    return previous;
}
/* localdecomp:end cd_set_callback */

/* localdecomp:start cd_command_complete */
extern volatile int mp_cd_worker_active;
extern volatile int mp_cd_callback_sema;
extern volatile int mp_cd_normal_lock;
extern volatile int mp_cd_busy;
extern volatile int mp_cd_command;
extern volatile int mp_cd_completed_command;
extern int mp_cd_callback;
extern void func_00126290(s32);

/* cd_command_complete: Record the completed command and release the command semaphore. Wake
 * the callback worker if needed or clear the busy flag immediately. */
void cd_command_complete(s32 *command) {
    u64 workerActive;

    mp_cd_command = command[0];
    mp_cd_completed_command = mp_cd_command;
    /* Command 11 clears the busy state without posting either semaphore. */
    if (mp_cd_command == 11) {
        mp_cd_command = 0;
        mp_cd_busy = 0;
        return;
    }
    func_00126290(mp_cd_normal_lock);
    workerActive = mp_cd_worker_active;
    if (workerActive != 0 && mp_cd_callback != 0) {
        func_00126290(mp_cd_callback_sema);
    } else {
        mp_cd_busy = 0;
    }
    mp_cd_command = 0;
}
/* localdecomp:end cd_command_complete */

LINKER_REMNANT("asm/mp_core/remnants", func_00137F48);

/* localdecomp:start cd_finish_read */
typedef struct {
    s32 headSize;
    s32 tailSize;
    u8 *headDestination;
    u8 *tailDestination;
    u8 head[64];
    u8 tail[64];
} ReadEdges_00137F50;
extern s32 mp_cd_command_00137F48;
extern void cd_command_complete(s32 *);

/* cd_finish_read: Copy the two partial cache lines from reply into the read buffer through
 * both cached and uncached addresses. Then report command completion. */
void cd_finish_read(ReadEdges_00137F50 *reply) {
    ReadEdges_00137F50 *uncached = (ReadEdges_00137F50 *)((u32)reply | 0x20000000);
    u8 *destination;
    u8 *uncachedDestination;
    s32 index;

    if (uncached->headSize > 0) {
        uncachedDestination = (u8 *)((u32)uncached->headDestination | 0x20000000);
        destination = uncached->headDestination;
        for (index = 0; index < uncached->headSize; index++) {
            u8 byte = uncached->head[index];
            uncachedDestination[index] = byte;
            destination[index] = byte;
        }
    }
    if (uncached->tailSize > 0) {
        uncachedDestination = (u8 *)((u32)uncached->tailDestination | 0x20000000);
        destination = uncached->tailDestination;
        for (index = 0; index < uncached->tailSize; index++) {
            u8 byte = uncached->tail[index];
            uncachedDestination[index] = byte;
            destination[index] = byte;
        }
    }
    cd_command_complete(&mp_cd_command_00137F48);
}
/* localdecomp:end cd_finish_read */

/* localdecomp:start cd_init_semaphores */
typedef struct {
    int count;
    int maximum;
    int initial;
    int waitingThreads;
    u32 attributes;
    u32 option;
} SemaParam_12AC40;
extern volatile int mp_cd_callback_sema;
extern volatile int mp_cd_normal_lock;
extern volatile int mp_cd_special_lock;
extern volatile int mp_cd_ready_lock;
extern volatile int mp_cd_busy;
extern char mp_cd_normal_lock_option[];
extern char mp_cd_special_lock_option[];
extern char mp_cd_ready_lock_option[];
extern char mp_cd_callback_option[];
extern int func_00126260();

/* cd_init_semaphores: Create the three binary command locks and an initially empty semaphore
 * for disc completion callbacks. Clear the busy state. */
void cd_init_semaphores(void)
{
    SemaParam_12AC40 params;

    if (mp_cd_normal_lock != -1 && mp_cd_special_lock != -1 && mp_cd_ready_lock != -1) {
        return;
    }
    params.initial = 1;
    params.maximum = 1;
    params.option = (u32)mp_cd_normal_lock_option;
    mp_cd_normal_lock = func_00126260(&params);
    params.option = (u32)mp_cd_special_lock_option;
    mp_cd_special_lock = func_00126260(&params);
    params.option = (u32)mp_cd_ready_lock_option;
    mp_cd_ready_lock = func_00126260(&params);
    params.option = (u32)mp_cd_callback_option;
    params.initial = 0;
    mp_cd_callback_sema = func_00126260(&params);
    mp_cd_busy = 0;
}
/* localdecomp:end cd_init_semaphores */
