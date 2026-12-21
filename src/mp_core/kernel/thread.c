#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start thread_request_init */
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
    int maximum;
    int initial;
    int waitingThreads;
    u32 attr;
    u32 option;
} SemaParam_11FAE8;
extern int mp_thread_worker_id;
extern int mp_thread_request_sema;
extern int mp_thread_request_queue[];
extern u8 mp_thread_worker_stack[];
extern u8 mp_global_pointer[];
extern char mp_thread_worker_option[];
extern int func_00126260();
extern int func_00126270();
extern int func_00126060();
extern int thread_start_clean();
extern int func_00126150();
extern int func_001260F0();
extern void thread_request_worker();

/* thread_request_init: Create the worker semaphore and stack backed thread, start it with the
 * empty queue and raise the caller's priority. Return the worker ID or -1. */
int thread_request_init(void)
{
    ThreadParam_11FAE8 thread;
    SemaParam_11FAE8 semaphore;

    if (mp_thread_worker_id > 0) {
        return -1;
    }
    semaphore.maximum = 0xFF;
    semaphore.initial = 0;
    semaphore.option = (u32)mp_thread_worker_option;
    mp_thread_request_sema = func_00126260(&semaphore);
    if (mp_thread_request_sema < 0) {
        return -1;
    }
    thread.entry = thread_request_worker;
    thread.stack = mp_thread_worker_stack;
    thread.stackSize = 0x400;
    thread.gpReg = mp_global_pointer;
    thread.initPriority = 0;
    thread.option = (u32)mp_thread_worker_option;
    mp_thread_worker_id = func_00126060(&thread);
    if (mp_thread_worker_id < 0) {
        func_00126270(mp_thread_request_sema);
        return -1;
    }
    mp_thread_request_queue[0] = 0;
    mp_thread_request_queue[1] = 0;
    thread_start_clean(mp_thread_worker_id, mp_thread_request_queue);
    func_001260F0(func_00126150(), 1);
    return mp_thread_worker_id;
}
/* localdecomp:end thread_request_init */

/* deferred_thread_wakeup: Request a wakeup by thread ID from an RPC or timer callback. */
ASM_FUNC("asm/mp_core/handwritten", func_00127068);
LINKER_REMNANT("asm/mp_core/remnants", func_00127100);
/* delay_thread_us: Delay the current thread by a microsecond count. The RPC wait loop
 * multiplies milliseconds by 1000. */
ASM_FUNC("asm/mp_core/handwritten", func_00127108);
extern s32 func_00126CF0(void);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_00126080(s32, s32);
extern s32 func_00126160(s32, ThreadStatus *);

/* localdecomp:start thread_start_clean */
/* Restarts a dormant thread (status 0x10) with a fresh register context: the 0x2A0-byte frame at
 * the top of its stack is cleared but for the four doublewords at 0x1C0-0x1F0, which keep their low
 * word, sign-extended, and the argument goes in the saved $a0 (0x40). Interrupts are off meanwhile
 * (func_0012CD60 / func_0012CDB0); then func_00126080 starts the thread. */
/* thread_start_clean: Reset the saved frame of a dormant thread and start it with argument.
 * Return the start result, a status query error or -1 if the state prevents a restart. */
int thread_start_clean(s32 threadId, s32 argument) {
    ThreadStatus status;
    s32 result;
    u8 *frame;

    if (func_00126CF0() != 0) {
        return -1;
    }
    if (func_0012CD60() == 0) {
        return -1;
    }
    result = func_00126160(threadId, &status);
    if (result < 0) {
        func_0012CDB0();
        return result;
    }
    if (status.status != 0x10) {
        func_0012CDB0();
        return -1;
    }
    frame = status.stack + status.field0C - 0x2A0;
    /* FAKEMATCH: asm body: the context reset, one block in retail: the sq $0 stores in address order,
     * then the fix-ups through $8, never scheduled into the code around them. The compiler cannot emit
     * sq $0 from C, and with qzero() for the stores it folds ctx into the first one's address
     * (sq $0, -0x2A0 before the addiu); the fix-ups as C get scheduled among the stores, with the
     * argument stored straight from $s2 (36 words in all). */
    __asm__ volatile(
        "sq $0, 0x0(%0)\n\t"
        "sq $0, 0x10(%0)\n\t"
        "sq $0, 0x20(%0)\n\t"
        "sq $0, 0x30(%0)\n\t"
        "sq $0, 0x40(%0)\n\t"
        "sq $0, 0x50(%0)\n\t"
        "sq $0, 0x60(%0)\n\t"
        "sq $0, 0x70(%0)\n\t"
        "sq $0, 0x80(%0)\n\t"
        "sq $0, 0x90(%0)\n\t"
        "sq $0, 0xA0(%0)\n\t"
        "sq $0, 0xB0(%0)\n\t"
        "sq $0, 0xC0(%0)\n\t"
        "sq $0, 0xD0(%0)\n\t"
        "sq $0, 0xE0(%0)\n\t"
        "sq $0, 0xF0(%0)\n\t"
        "sq $0, 0x100(%0)\n\t"
        "sq $0, 0x110(%0)\n\t"
        "sq $0, 0x120(%0)\n\t"
        "sq $0, 0x130(%0)\n\t"
        "sq $0, 0x140(%0)\n\t"
        "sq $0, 0x150(%0)\n\t"
        "sq $0, 0x160(%0)\n\t"
        "sq $0, 0x170(%0)\n\t"
        "sq $0, 0x180(%0)\n\t"
        "sq $0, 0x190(%0)\n\t"
        "sq $0, 0x1A0(%0)\n\t"
        "sq $0, 0x1B0(%0)\n\t"
        "sq $0, 0x200(%0)\n\t"
        "sq $0, 0x210(%0)\n\t"
        "sq $0, 0x220(%0)\n\t"
        "sq $0, 0x230(%0)\n\t"
        "sq $0, 0x240(%0)\n\t"
        "sq $0, 0x250(%0)\n\t"
        "sq $0, 0x260(%0)\n\t"
        "sq $0, 0x270(%0)\n\t"
        "sll $8, %1, 0\n\t"
        "sd $8, 0x40(%0)\n\t"
        "lw $8, 0x1C0(%0)\n\t"
        "sd $8, 0x1C0(%0)\n\t"
        "sd $0, 0x1C8(%0)\n\t"
        "lw $8, 0x1D0(%0)\n\t"
        "sd $8, 0x1D0(%0)\n\t"
        "sd $0, 0x1D8(%0)\n\t"
        "lw $8, 0x1E0(%0)\n\t"
        "sd $8, 0x1E0(%0)\n\t"
        "sd $0, 0x1E8(%0)\n\t"
        "lw $8, 0x1F0(%0)\n\t"
        "sd $8, 0x1F0(%0)\n\t"
        "sd $0, 0x1F8(%0)"
        : : "r"(frame), "r"(argument) : "$8", "memory");
    func_0012CDB0();
    return func_00126080(threadId, argument);
}
/* localdecomp:end thread_start_clean */
