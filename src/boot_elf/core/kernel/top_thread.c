#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/top_thread.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011FA10 */

typedef struct {
    s32 read_index;
    s32 unk_04;
    KernelRequest ent[0x200];
} KernelRequestQueue;

extern s32 kernel_request_sema;
extern char kernel_request_error_message[];
extern s32 wait_sema_syscall(s32);
extern void wakeup_thread_syscall(s32);
extern void rotate_thread_ready_queue_syscall(s32);
extern void suspend_thread_syscall(s32);
extern void boot_serial_printf(const char *, ...);

/* Thread body that serves a ring of deferred requests: waits on the semaphore, takes the next
   entry and calls one of three kernel routines on its id according to its type, reporting
   unknown types. Never returns. */
void topThread(KernelRequestQueue *queue) {
    s32 index;

    while (1) {
        wait_sema_syscall(kernel_request_sema);
        index = queue->read_index & 0x1FF;
        queue->read_index = index + 1;
        switch (queue->ent[index].type) {
        case 0:
            wakeup_thread_syscall(queue->ent[index].id);
            break;
        case 1:
            rotate_thread_ready_queue_syscall(queue->ent[index].id);
            break;
        case 2:
            suspend_thread_syscall(queue->ent[index].id);
            break;
        default:
            boot_serial_printf(kernel_request_error_message);
            break;
        }
    }
}
/* localdecomp:end func_0011FA10 */

/* localdecomp:start func_0011FAE8 */
extern int kernel_request_thread_id;
extern int kernel_request_sema;
extern int kernel_request_queue[];
extern u8 kernel_request_stack[];
extern u8 boot_gp[];
extern char kernel_request_name[];
extern int create_sema_syscall();
extern int delete_sema_syscall();
extern int create_thread_syscall();
extern int start_thread_clean_context();
extern int get_thread_id_syscall();
extern int change_thread_priority_syscall();
extern void topThread();

/* Creates the request semaphore and the thread that serves the request queue, empties the queue,
   starts the thread and changes the calling thread's priority to 1. Returns the thread id, or -1
   if it already exists or cannot be created. */
int init_thread(void)
{
    KernelThreadParams thread_param;
    KernelSemaphoreParams sema_param;

    if (kernel_request_thread_id > 0) {
        return -1;
    }
    sema_param.max_count = 0xFF;
    sema_param.init_count = 0;
    sema_param.option = (u32)kernel_request_name;
    kernel_request_sema = create_sema_syscall(&sema_param);
    if (kernel_request_sema < 0) {
        return -1;
    }
    thread_param.entry = topThread;
    thread_param.stack = kernel_request_stack;
    thread_param.stackSize = 0x400;
    thread_param.gpReg = boot_gp;
    thread_param.initPriority = 0;
    thread_param.option = (u32)kernel_request_name;
    kernel_request_thread_id = create_thread_syscall(&thread_param);
    if (kernel_request_thread_id < 0) {
        delete_sema_syscall(kernel_request_sema);
        return -1;
    }
    kernel_request_queue[0] = 0;
    kernel_request_queue[1] = 0;
    start_thread_clean_context(kernel_request_thread_id, kernel_request_queue);
    change_thread_priority_syscall(get_thread_id_syscall(), 1);
    return kernel_request_thread_id;
}
/* localdecomp:end func_0011FAE8 */
