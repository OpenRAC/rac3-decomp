#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 type;
    u8 threadOrPriority;
} ThreadRequest_126EA0;

typedef struct {
    u32 readIndex;
    u32 pad4;
    ThreadRequest_126EA0 requests[0x200];
} ThreadQueue_126EA0;

extern s32 mp_thread_request_sema;
extern char mp_thread_bad_request[];
extern s32 func_001262A0();
extern void func_00126110();
extern void func_00126190();
extern void func_001261D0();
extern void serial_printf(const char *, ...);

/* interrupts_disabled: Return nonzero if interrupts are already disabled. The thread launcher
 * rejects this state. */
ASM_FUNC("asm/mp_core/handwritten", func_00126CF0);
/* mask_interrupt: Disable the selected interrupt before removing its handler and report the
 * previous state. */
ASM_FUNC("asm/mp_core/handwritten", func_00126D00);
/* unmask_interrupt: Enable the selected interrupt after handler installation. */
ASM_FUNC("asm/mp_core/handwritten", func_00126D68);
/* mask_dma_interrupt: Disable the selected DMA interrupt while preserving processor interrupt
 * state. */
ASM_FUNC("asm/mp_core/handwritten", func_00126DD0);
/* unmask_dma_interrupt: Enable the selected DMA interrupt while preserving processor
 * interrupt state. */
ASM_FUNC("asm/mp_core/handwritten", func_00126E38);
/* localdecomp:start thread_request_worker */
/* thread_request_worker: Wait for requests in queue and wake a thread, rotate a ready queue
 * or suspend a thread. This worker runs indefinitely. */
void thread_request_worker(ThreadQueue_126EA0 *queue) {
    u32 index;

    for (;;) {
        func_001262A0(mp_thread_request_sema);
        /* Wrap the consumer index across 512 two byte requests. */
        index = queue->readIndex & 0x1FF;
        queue->readIndex = index + 1;
        switch (queue->requests[index].type) {
        case 0:
            func_00126190(queue->requests[index].threadOrPriority);
            break;
        case 1:
            func_00126110(queue->requests[index].threadOrPriority);
            break;
        case 2:
            func_001261D0(queue->requests[index].threadOrPriority);
            break;
        default:
            serial_printf(mp_thread_bad_request);
            break;
        }
    }
}
/* localdecomp:end thread_request_worker */
