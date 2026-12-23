#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_deci2_open.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
extern int start_thread_clean_context();
extern int get_thread_id_syscall();
extern int change_thread_priority_syscall();
extern void topThread();
#include "structs/kernel_thread_status.h"
extern s32 interrupts_disabled_boot(void);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 refer_thread_status_syscall(s32, KernelThreadStatus *);
extern s32 start_thread_syscall(s32, s32);

/* localdecomp:start func_0011FEB8 */
#include "cpu.h"

extern void interrupt_signal_sema_syscall(s32);

/* Passes its fourth argument to `interrupt_signal_sema_syscall`, synchronizes, enables interrupts and returns 0;
   the other arguments are unused. */
s32 alarm_signal_sema_handler(s32 arg0, s32 arg1, s32 arg2, s32 value) {
    interrupt_signal_sema_syscall(value);
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_0011FEB8 */

/* localdecomp:start func_0011FEE0 */
extern s32 deci2_call_syscall(s32, s32 *);
extern u8 deci2_open_work_buffer[];
/* Opens a debug-link socket for a protocol number with the given handler, passing opt to it.
   Returns the socket number, negative on failure. */
s32 sceDeci2Open(u16 protocol, s32 opt, s32 handler) {
    s32 params[4];
    params[0] = protocol;
    params[1] = opt;
    params[2] = handler;
    params[3] = (s32)deci2_open_work_buffer | 0x20000000;
    return deci2_call_syscall(1, params);
}
/* localdecomp:end func_0011FEE0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011FF28);

/* localdecomp:start func_0011FF30 */
extern s32 deci2_call_syscall(s32, s32 *);
/* Asks the debug link to send what the socket has queued to the destination node. Returns the
   call's result. */
s32 sceDeci2ReqSend(s32 socket, s8 destination) {
    s32 params[4];
    params[0] = socket;
    params[1] = destination;
    return deci2_call_syscall(3, params);
}
/* localdecomp:end func_0011FF30 */

/* localdecomp:start func_0011FF60 */
extern s32 deci2_call_syscall(s32, s32 *);
/* Debug-link call number 4 on a socket, probably the poll that lets a pending send make
   progress. Returns the call's result. */
s32 sceDeci2Poll(s32 socket) {
    s32 params[4];
    params[0] = socket;
    return deci2_call_syscall(4, params);
}
/* localdecomp:end func_0011FF60 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011FF88);

/* localdecomp:start func_0011FF90 */
extern s32 deci2_call_syscall(s32, s32 *);
/* Receives up to length bytes from a debug-link socket into dest, from inside the socket's
   handler. Returns the number of bytes received, negative on failure. */
s32 isceDeci2ExRecv(s32 socket, s32 dest, u16 length) {
    s32 params[4];
    params[0] = socket;
    params[1] = dest;
    params[2] = length;
    return deci2_call_syscall(-5, params);
}
/* localdecomp:end func_0011FF90 */

/* localdecomp:start func_0011FFC8 */
extern s32 deci2_call_syscall(s32, s32 *);
/* Sends up to length bytes from src on a debug-link socket, from inside the socket's handler.
   Returns the number of bytes sent, negative on failure. */
s32 func_0011FFC8(s32 socket, s32 src, u16 length) {
    s32 params[4];
    params[0] = socket;
    params[1] = src;
    params[2] = length;
    return deci2_call_syscall(-6, params);
}
/* localdecomp:end func_0011FFC8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00120000);

LINKER_REMNANT("asm/boot_elf/remnants", func_00120008);

/* localdecomp:start func_00120010 */
extern s32 deci2_call_syscall(s32, s32 *);
/* Prints a string through the debug-link kernel call. */
s32 kputs(s32 string) {
    s32 params[4];
    params[0] = string;
    return deci2_call_syscall(0x10, params);
}
/* localdecomp:end func_00120010 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00120034);

/* localdecomp:start func_00120038 */
typedef struct { s32 size; s32 count; s32 read; s32 write; u8 data[0x10]; } TtyInputRingHeader;
extern TtyInputRingHeader tty_input_ring;
/* Initializes the byte ring queue as empty with the given capacity and returns it. */
TtyInputRingHeader *tty_queue_init(s32 size) {
    tty_input_ring.size = size;
    tty_input_ring.count = 0;
    tty_input_ring.write = (s32)tty_input_ring.data;
    tty_input_ring.read = (s32)tty_input_ring.data;
    return &tty_input_ring;
}
/* localdecomp:end func_00120038 */

/* localdecomp:start func_00120060 */
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } ByteRing;
/* Commits one byte just stored in the ring queue: increments the count and advances the write
   pointer, wrapping at the end. */
void tty_queue_write_advance(ByteRing *ring) {
    ring->count++;
    ring->wr++;
    if (ring->wr == ring->buf + ring->size) {
        ring->wr = ring->buf;
    }
}
/* localdecomp:end func_00120060 */

/* localdecomp:start func_001200A0 */
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_1200A0;
/* Removes one byte from the ring queue: decrements the count and advances the read pointer,
   wrapping at the end. */
void tty_queue_read_advance(R_1200A0 *ring) {
    ring->count--;
    ring->rd++;
    if (ring->rd == ring->buf + ring->size) {
        ring->rd = ring->buf;
    }
}
/* localdecomp:end func_001200A0 */
