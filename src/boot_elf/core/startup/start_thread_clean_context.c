#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/startup/start_thread_clean_context.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int start_thread_clean_context();
/* --- end of declarations from other files --- */

/* declarations of 11FA10.c's earlier functions (tools/port_from_us.py) */
#include "structs/kernel_request.h"
typedef struct {
    s32 x0;
    s32 x4;
    KernelRequest ent[0x200];
} KernelRequestQueue;
extern s32 kernel_request_sema;
extern char kernel_request_error_message[];
extern s32 wait_sema_syscall(s32);
extern void wakeup_thread_syscall(s32);
extern void rotate_thread_ready_queue_syscall(s32);
extern void suspend_thread_syscall(s32);
extern void boot_serial_printf(const char *, ...);
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
extern int kernel_request_thread_id;
extern int kernel_request_sema;
extern int kernel_request_queue[];
extern u8 kernel_request_stack[];
extern u8 boot_gp[];
extern char kernel_request_name[];
extern int create_sema_syscall();
extern int delete_sema_syscall();
extern int create_thread_syscall();
extern int get_thread_id_syscall();
extern int change_thread_priority_syscall();
extern void topThread();

/* localdecomp:start func_0011FD40 */
#include "structs/kernel_thread_status.h"

extern s32 interrupts_disabled_boot(void);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 refer_thread_status_syscall(s32, KernelThreadStatus *);
extern s32 start_thread_syscall(s32, s32);

/* Starts a dormant thread with a freshly cleared register context at the top of its stack, with
   arg stored as its first argument. Returns -1 if `interrupts_disabled_boot` returns non-zero, interrupts are
   already disabled or the thread is not dormant, or returns the status query's error. */
s32 start_thread_clean_context(s32 thread_id, s32 arg) {
    KernelThreadStatus info;
    s32 result;
    u8 *context;

    if (interrupts_disabled_boot() != 0) {
        return -1;
    }
    if (DIntr() == 0) {
        return -1;
    }
    result = refer_thread_status_syscall(thread_id, &info);
    if (result < 0) {
        EIntr();
        return result;
    }
    /* 0x10 is the dormant thread status. */
    if (info.status != 0x10) {
        EIntr();
        return -1;
    }
    context = info.stack + info.stackSize - 0x2A0;
    __asm__ __volatile__(
        "sq $0, 0x0(%0)\n"
        "sq $0, 0x10(%0)\n"
        "sq $0, 0x20(%0)\n"
        "sq $0, 0x30(%0)\n"
        "sq $0, 0x40(%0)\n"
        "sq $0, 0x50(%0)\n"
        "sq $0, 0x60(%0)\n"
        "sq $0, 0x70(%0)\n"
        "sq $0, 0x80(%0)\n"
        "sq $0, 0x90(%0)\n"
        "sq $0, 0xA0(%0)\n"
        "sq $0, 0xB0(%0)\n"
        "sq $0, 0xC0(%0)\n"
        "sq $0, 0xD0(%0)\n"
        "sq $0, 0xE0(%0)\n"
        "sq $0, 0xF0(%0)\n"
        "sq $0, 0x100(%0)\n"
        "sq $0, 0x110(%0)\n"
        "sq $0, 0x120(%0)\n"
        "sq $0, 0x130(%0)\n"
        "sq $0, 0x140(%0)\n"
        "sq $0, 0x150(%0)\n"
        "sq $0, 0x160(%0)\n"
        "sq $0, 0x170(%0)\n"
        "sq $0, 0x180(%0)\n"
        "sq $0, 0x190(%0)\n"
        "sq $0, 0x1A0(%0)\n"
        "sq $0, 0x1B0(%0)\n"
        "sq $0, 0x200(%0)\n"
        "sq $0, 0x210(%0)\n"
        "sq $0, 0x220(%0)\n"
        "sq $0, 0x230(%0)\n"
        "sq $0, 0x240(%0)\n"
        "sq $0, 0x250(%0)\n"
        "sq $0, 0x260(%0)\n"
        "sq $0, 0x270(%0)\n"
        "sll $8, %1, 0\n"
        "sd $8, 0x40(%0)\n"
        "lw $8, 0x1C0(%0)\n"
        "sd $8, 0x1C0(%0)\n"
        "sd $0, 0x1C8(%0)\n"
        "lw $8, 0x1D0(%0)\n"
        "sd $8, 0x1D0(%0)\n"
        "sd $0, 0x1D8(%0)\n"
        "lw $8, 0x1E0(%0)\n"
        "sd $8, 0x1E0(%0)\n"
        "sd $0, 0x1E8(%0)\n"
        "lw $8, 0x1F0(%0)\n"
        "sd $8, 0x1F0(%0)\n"
        "sd $0, 0x1F8(%0)\n"
        : : "r"(context), "r"(arg) : "$8", "memory");
    EIntr();
    return start_thread_syscall(thread_id, arg);
}
/* localdecomp:end func_0011FD40 */
