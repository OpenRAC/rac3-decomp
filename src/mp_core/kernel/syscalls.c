#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00126150(void);
extern void func_001262A0(s32);
extern void func_00126280(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00125E28);
LINKER_REMNANT("asm/mp_core/remnants", func_00125E30);
ASM_FUNC("asm/mp_core/handwritten", func_00125E40);
ASM_FUNC("asm/mp_core/handwritten", func_00125E50);
/* set_crt_mode: Set interlace, video standard and field mode during graphics reset. */
ASM_FUNC("asm/mp_core/handwritten", func_00125E60);
ASM_FUNC("asm/mp_core/handwritten", func_00125E70);
/* exit_system_call: Terminate the program with the supplied exit status. */
ASM_FUNC("asm/mp_core/handwritten", func_00125E80);
ASM_FUNC("asm/mp_core/handwritten", func_00125E90);
/* load_exec_system_call: Transfer control to the program named by path with the prepared
 * argument count and block. */
ASM_FUNC("asm/mp_core/handwritten", func_00125EA0);
ASM_FUNC("asm/mp_core/handwritten", func_00125EB0);
ASM_FUNC("asm/mp_core/handwritten", func_00125EC0);
ASM_FUNC("asm/mp_core/handwritten", func_00125ED0);
ASM_FUNC("asm/mp_core/handwritten", func_00125EE0);
ASM_FUNC("asm/mp_core/handwritten", func_00125EF0);
ASM_FUNC("asm/mp_core/handwritten", func_00125F00);
ASM_FUNC("asm/mp_core/handwritten", func_00125F10);
ASM_FUNC("asm/mp_core/handwritten", func_00125F20);
ASM_FUNC("asm/mp_core/handwritten", func_00125F30);
/* add_intc_handler: Register a handler at the requested position for an interrupt cause and
 * return its ID. */
ASM_FUNC("asm/mp_core/handwritten", func_00125F40);
/* add_intc_handler_arg: Register an interrupt handler with a caller argument and return its
 * ID. */
ASM_FUNC("asm/mp_core/handwritten", func_00125F50);
/* remove_intc_handler: Remove a handler by interrupt cause and ID. */
ASM_FUNC("asm/mp_core/handwritten", func_00125F60);
/* add_dmac_handler: Register a handler on a DMA channel and return its ID. */
ASM_FUNC("asm/mp_core/handwritten", func_00125F70);
/* add_dmac_handler_arg: Install a DMA channel handler with a caller argument and return its
 * ID. */
ASM_FUNC("asm/mp_core/handwritten", func_00125F80);
/* remove_dmac_handler: Remove the handler with the specified ID from a DMA channel. */
ASM_FUNC("asm/mp_core/handwritten", func_00125F90);
/* enable_intc: Unmask the selected interrupt cause and return the kernel status. */
ASM_FUNC("asm/mp_core/handwritten", func_00125FA0);
/* disable_intc: Mask the selected interrupt cause and return the kernel status. */
ASM_FUNC("asm/mp_core/handwritten", func_00125FB0);
/* enable_dmac: Enable interrupts for a DMA channel and return the kernel status. */
ASM_FUNC("asm/mp_core/handwritten", func_00125FC0);
/* disable_dmac: Disable interrupts for a DMA channel and return the kernel status. */
ASM_FUNC("asm/mp_core/handwritten", func_00125FD0);
/* set_alarm: Arrange a callback with its argument after the given delay and return the alarm
 * ID. */
ASM_FUNC("asm/mp_core/handwritten", func_00125FE0);
ASM_FUNC("asm/mp_core/handwritten", func_00125FF0);
ASM_FUNC("asm/mp_core/handwritten", func_00126000);
ASM_FUNC("asm/mp_core/handwritten", func_00126010);
ASM_FUNC("asm/mp_core/handwritten", func_00126020);
ASM_FUNC("asm/mp_core/handwritten", func_00126030);
ASM_FUNC("asm/mp_core/handwritten", func_00126040);
ASM_FUNC("asm/mp_core/handwritten", func_00126050);
/* create_thread: Create a dormant thread from its parameters and return the thread ID or an
 * error. */
ASM_FUNC("asm/mp_core/handwritten", func_00126060);
/* delete_thread: Delete a thread by ID and return the kernel result. */
ASM_FUNC("asm/mp_core/handwritten", func_00126070);
/* start_thread: Start the specified thread with its argument and return the kernel status. */
ASM_FUNC("asm/mp_core/handwritten", func_00126080);
ASM_FUNC("asm/mp_core/handwritten", func_00126090);
/* exit_thread: End the calling thread. This is the resolver thread's final call. */
ASM_FUNC("asm/mp_core/handwritten", func_001260A0);
/* terminate_thread: Stop the thread with the given ID and return the kernel status. */
ASM_FUNC("asm/mp_core/handwritten", func_001260B0);
ASM_FUNC("asm/mp_core/handwritten", func_001260C0);
ASM_FUNC("asm/mp_core/handwritten", func_001260D0);
ASM_FUNC("asm/mp_core/handwritten", func_001260E0);
/* change_thread_priority: Set the priority of the specified thread and return the kernel
 * status. */
ASM_FUNC("asm/mp_core/handwritten", func_001260F0);
ASM_FUNC("asm/mp_core/handwritten", func_00126100);
/* rotate_thread_ready_queue: Rotate runnable threads at the supplied priority. */
ASM_FUNC("asm/mp_core/handwritten", func_00126110);
ASM_FUNC("asm/mp_core/handwritten", func_00126120);
ASM_FUNC("asm/mp_core/handwritten", func_00126130);
ASM_FUNC("asm/mp_core/handwritten", func_00126140);
/* get_thread_id: Return the calling thread's ID for ownership checks. */
ASM_FUNC("asm/mp_core/handwritten", func_00126150);
/* refer_thread_status: Fill the status record for a thread ID and return a negative result on
 * failure. */
ASM_FUNC("asm/mp_core/handwritten", func_00126160);
ASM_FUNC("asm/mp_core/handwritten", func_00126170);
/* sleep_thread: Block the current thread until a wakeup and return the kernel result. */
ASM_FUNC("asm/mp_core/handwritten", func_00126180);
/* wakeup_thread: Wake a thread by ID and return the kernel result. */
ASM_FUNC("asm/mp_core/handwritten", func_00126190);
/* interrupt_wakeup_thread: Wake a thread by ID from interrupt context. */
ASM_FUNC("asm/mp_core/handwritten", func_001261A0);
ASM_FUNC("asm/mp_core/handwritten", func_001261B0);
ASM_FUNC("asm/mp_core/handwritten", func_001261C0);
/* suspend_thread: Suspend a thread by ID and return the kernel result. */
ASM_FUNC("asm/mp_core/handwritten", func_001261D0);
ASM_FUNC("asm/mp_core/handwritten", func_001261E0);
/* resume_thread: Resume the thread identified by the argument. The keyboard client expects
 * its thread ID back, paired with the suspend call in src/mp_core/input/resume_polling.c. */
ASM_FUNC("asm/mp_core/handwritten", func_001261F0);
ASM_FUNC("asm/mp_core/handwritten", func_00126200);
ASM_FUNC("asm/mp_core/handwritten", func_00126210);
ASM_FUNC("asm/mp_core/handwritten", func_00126220);
ASM_FUNC("asm/mp_core/handwritten", func_00126230);
/* end_of_heap: Return the address limit of the runtime heap. */
ASM_FUNC("asm/mp_core/handwritten", func_00126240);
ASM_FUNC("asm/mp_core/handwritten", func_00126250);
/* create_sema: Create a semaphore from its count parameters and return its ID or an error. */
ASM_FUNC("asm/mp_core/handwritten", func_00126260);
/* delete_sema: Delete the semaphore identified by the caller and return the kernel status. */
ASM_FUNC("asm/mp_core/handwritten", func_00126270);
/* signal_sema: Signal the semaphore by ID to release a waiter. */
ASM_FUNC("asm/mp_core/handwritten", func_00126280);
/* interrupt_signal_sema: Signal a semaphore by ID from a completion interrupt. */
ASM_FUNC("asm/mp_core/handwritten", func_00126290);
/* wait_sema: Wait for a count on the given semaphore and return the kernel result. */
ASM_FUNC("asm/mp_core/handwritten", func_001262A0);
/* poll_sema: Try to take the given semaphore without blocking. Return a negative result when
 * unavailable. */
ASM_FUNC("asm/mp_core/handwritten", func_001262B0);
ASM_FUNC("asm/mp_core/handwritten", func_001262C0);
/* refer_sema_status: Fill the status record for a semaphore ID and return a negative result
 * on failure. */
ASM_FUNC("asm/mp_core/handwritten", func_001262D0);
ASM_FUNC("asm/mp_core/handwritten", func_001262E0);
ASM_FUNC("asm/mp_core/handwritten", func_001262F0);
/* set_osd_config_param: Apply the console settings supplied in a packed record. */
ASM_FUNC("asm/mp_core/handwritten", func_00126300);
/* get_osd_config_param: Read the console settings into the supplied packed record. */
ASM_FUNC("asm/mp_core/handwritten", func_00126310);
ASM_FUNC("asm/mp_core/handwritten", func_00126320);
ASM_FUNC("asm/mp_core/handwritten", func_00126330);
ASM_FUNC("asm/mp_core/handwritten", func_00126340);
ASM_FUNC("asm/mp_core/handwritten", func_00126350);
ASM_FUNC("asm/mp_core/handwritten", func_00126360);
ASM_FUNC("asm/mp_core/handwritten", func_00126370);
ASM_FUNC("asm/mp_core/handwritten", func_00126380);
ASM_FUNC("asm/mp_core/handwritten", func_00126390);
ASM_FUNC("asm/mp_core/handwritten", func_001263A0);
ASM_FUNC("asm/mp_core/handwritten", func_001263B0);
ASM_FUNC("asm/mp_core/handwritten", func_001263C0);
ASM_FUNC("asm/mp_core/handwritten", func_001263D0);
ASM_FUNC("asm/mp_core/handwritten", func_001263E0);
ASM_FUNC("asm/mp_core/handwritten", func_001263F0);
ASM_FUNC("asm/mp_core/handwritten", func_00126400);
ASM_FUNC("asm/mp_core/handwritten", func_00126410);
ASM_FUNC("asm/mp_core/handwritten", func_00126420);
ASM_FUNC("asm/mp_core/handwritten", func_00126430);
ASM_FUNC("asm/mp_core/handwritten", func_00126440);
ASM_FUNC("asm/mp_core/handwritten", func_00126450);
ASM_FUNC("asm/mp_core/handwritten", func_00126460);
ASM_FUNC("asm/mp_core/handwritten", func_00126470);
ASM_FUNC("asm/mp_core/handwritten", func_00126480);
ASM_FUNC("asm/mp_core/handwritten", func_00126490);
ASM_FUNC("asm/mp_core/handwritten", func_001264A0);
ASM_FUNC("asm/mp_core/handwritten", func_001264B0);
ASM_FUNC("asm/mp_core/handwritten", func_001264C0);
ASM_FUNC("asm/mp_core/handwritten", func_001264D0);
/* flush_cache: Perform the cache operation selected by the caller before handing memory to
 * hardware. */
ASM_FUNC("asm/mp_core/handwritten", func_001264E0);
ASM_FUNC("asm/mp_core/handwritten", func_001264F0);
ASM_FUNC("asm/mp_core/handwritten", func_00126500);
ASM_FUNC("asm/mp_core/handwritten", func_00126510);
ASM_FUNC("asm/mp_core/handwritten", func_00126520);
/* sif_stop_dma: Stop transfers over the system interface. */
ASM_FUNC("asm/mp_core/handwritten", func_00126530);
ASM_FUNC("asm/mp_core/handwritten", func_00126540);
ASM_FUNC("asm/mp_core/handwritten", func_00126550);
ASM_FUNC("asm/mp_core/handwritten", func_00126560);
/* get_osd_config_param2: Read a range of extended console settings into the caller's buffer. */
ASM_FUNC("asm/mp_core/handwritten", func_00126570);
/* gs_get_imr: Return the graphics interrupt mask. */
ASM_FUNC("asm/mp_core/handwritten", func_00126580);
ASM_FUNC("asm/mp_core/handwritten", func_00126590);
/* gs_put_imr: Write the supplied graphics interrupt mask. */
ASM_FUNC("asm/mp_core/handwritten", func_001265A0);
ASM_FUNC("asm/mp_core/handwritten", func_001265B0);
ASM_FUNC("asm/mp_core/handwritten", func_001265C0);
/* set_vsync_flag: Register the flag and result pointers used while awaiting vertical blank. */
ASM_FUNC("asm/mp_core/handwritten", func_001265D0);
ASM_FUNC("asm/mp_core/handwritten", func_001265E0);
ASM_FUNC("asm/mp_core/handwritten", func_001265F0);
/* sif_dma_status: Return the state of a SIF transfer by ID. A negative result ends polling. */
ASM_FUNC("asm/mp_core/handwritten", func_00126600);
ASM_FUNC("asm/mp_core/handwritten", func_00126610);
/* sif_set_dma: Submit an array of SIF transfers and its count. Return the transfer ID or
 * zero. */
ASM_FUNC("asm/mp_core/handwritten", func_00126620);
/* sif_set_dma_interrupt: Submit a transfer list and count from interrupt context and return
 * the transfer ID. */
ASM_FUNC("asm/mp_core/handwritten", func_00126630);
/* sif_set_d_chain: Arm the SIF receive DMA chain. */
ASM_FUNC("asm/mp_core/handwritten", func_00126640);
/* sif_set_d_chain_interrupt: Rearm the SIF receive chain from interrupt context. */
ASM_FUNC("asm/mp_core/handwritten", func_00126650);
/* sif_set_reg: Publish the supplied value in the selected SIF register. */
ASM_FUNC("asm/mp_core/handwritten", func_00126660);
/* sif_get_reg: Return the value of a SIF register selected by number. */
ASM_FUNC("asm/mp_core/handwritten", func_00126670);
ASM_FUNC("asm/mp_core/handwritten", func_00126680);
/* deci2_call: Submit a debug service operation number and argument block. Return the service
 * result. */
ASM_FUNC("asm/mp_core/handwritten", func_00126690);
ASM_FUNC("asm/mp_core/handwritten", func_001266A0);
ASM_FUNC("asm/mp_core/handwritten", func_001266B0);
/* get_memory_size: Return the amount of system memory in bytes. */
ASM_FUNC("asm/mp_core/handwritten", func_001266C0);
/* init_tlb: Initialize the processor's translation lookaside buffer. */
ASM_FUNC("asm/mp_core/handwritten", func_001266D0);
