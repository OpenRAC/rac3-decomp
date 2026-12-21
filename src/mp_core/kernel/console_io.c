#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 console_stat();
extern s32 console_is_terminal();
extern s32 console_read();
extern s32 console_signal(s32, s32);
extern s32 console_process_id(void);
extern s32 console_write();
/* --- end of declarations from other files --- */

extern s32 mp_console_ready;

/* localdecomp:start console_reset */
/* console_reset: Forget the open debug console after IOP synchronization so the next read or
 * write reopens it. */
void console_reset(void) {
    mp_console_ready = 0;
}
/* localdecomp:end console_reset */

/* localdecomp:start mp_wait_vblank_start */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

/* mp_wait_vblank_start: Clear the pending vertical blank interrupt, poll for the next one and
 * acknowledge it. Restore the prior interrupt state around each write. */
void mp_wait_vblank_start(void)
{
    s32 restoreInterrupts;

    restoreInterrupts = func_0012CD60();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    /* Bit 2 in INTC_STAT marks the start of vertical blank. */
    while (!(*(volatile u32 *)0x1000F000 & 4)) {
    }
    restoreInterrupts = func_0012CD60();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (restoreInterrupts) {
        func_0012CDB0();
    }
}
/* localdecomp:end mp_wait_vblank_start */

/* localdecomp:start wait_vblank_flag */
#include "cpu.h"
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void func_001265D0(volatile s32 *flag, volatile long *out);

/* wait_vblank_flag: Register a kernel flag and wait for it or the vertical blank interrupt.
 * Acknowledge the interrupt and return the kernel's saved result. */
long wait_vblank_flag(void)
{
    volatile s32 signalled;
    volatile long result;
    s32 restoreInterrupts;

    signalled = 0;
    func_001265D0(&signalled, &result);
    restoreInterrupts = func_0012CD60();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    while ((*(volatile u32 *)0x1000F000 & 4) == 0) {
        if (signalled != 0) {
            break;
        }
    }
    restoreInterrupts = func_0012CD60();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    return result;
}
/* localdecomp:end wait_vblank_flag */

/* localdecomp:start console_write */
extern s32 mp_console_ready;
/* console_write: Write up to count bytes from buffer to standard output or error. Open the
 * debug channel on demand. Return the consumed count or -1. */
s32 console_write(s32 descriptor, const void *buffer, s32 count)
{
    extern s32 console_open(void);
    extern s32 console_send(s8 *buf, s32 len);

    if ((u32)(descriptor - 1) < 2) {
        if (mp_console_ready == 0) {
            if (console_open() == 0) {
                return -1;
            }
            mp_console_ready = 1;
        }
        return console_send((s8 *)buffer, count);
    }
    return -1;
}
/* localdecomp:end console_write */

/* localdecomp:start console_read */
/* console_read: Read up to count bytes from standard input into buffer. Return the byte count
 * or -1 for another descriptor or setup failure. */
s32 console_read(s32 descriptor, void *buffer, s32 count)
{
    extern s32 console_open(void);
    extern int console_receive(char *buf, int n);

    if (descriptor == 0) {
        if (mp_console_ready == 0) {
            if (console_open() == 0) {
                return -1;
            }
            mp_console_ready = 1;
        }
        return console_receive((char *)buffer, count);
    }
    return -1;
}
/* localdecomp:end console_read */

extern void *libc_context_slot(void);

/* localdecomp:start func_00126920 */
/* console_open_stub: Reject file opens regardless of path, flags and mode. Write error 5
 * through the runtime slot and return -1. */
s32 func_00126920(const char *path, s32 flags, s32 mode) {
    *(s32 *)libc_context_slot() = 5;
    return -1;
}
/* localdecomp:end func_00126920 */

/* localdecomp:start console_close_stub */
#include "cpu.h"
/* console_close_stub: Return -1 for the descriptor close request. The stub takes no
 * arguments. */
s32 console_close_stub(void) {
    return -1;
}
/* localdecomp:end console_close_stub */

/* localdecomp:start console_seek_stub */
/* console_seek_stub: Return -1 for all descriptor seeks. Console streams cannot reposition. */
s32 console_seek_stub(void) {
    return -1;
}
/* localdecomp:end console_seek_stub */

/* sbrk: Move the program break by the signed byte increment. Heap growth expects the old
 * break or -1. */
ASM_FUNC("asm/mp_core/handwritten", func_00126958);

/* localdecomp:start console_is_terminal */
#include "cpu.h"
/* console_is_terminal: Always return one so character streams use line buffering. */
s32 console_is_terminal(void) {
    return 1;
}
/* localdecomp:end console_is_terminal */

/* localdecomp:start console_stat */
typedef struct { s32 deviceAndInode; s32 mode; u8 pad[0x40]; long reserved48; } DeviceStatus_11F5A8;
/* console_stat: Report a character device in status for any descriptor. Clear the word at
 * offset 0x48 and return zero. */
s32 console_stat(s32 descriptor, DeviceStatus_11F5A8 *status) {
    status->mode = 0x2000;
    status->reserved48 = 0;
    return 0;
}
/* localdecomp:end console_stat */

/* localdecomp:start console_process_id */
/* console_process_id: Return the runtime's sole process ID, one, for signal delivery. */
s32 console_process_id(void) {
    return 1;
}
/* localdecomp:end console_process_id */

/* localdecomp:start console_signal */
extern void runtime_exit(s32);
/* console_signal: Exit with signalNumber as status if process is the runtime's own ID. Return
 * zero for other IDs. */
s32 console_signal(s32 process, s32 signalNumber) {
    if (process == 1) {
        runtime_exit(signalNumber);
    }
    return 0;
}
/* localdecomp:end console_signal */

extern void *libc_context_slot(void);

/* localdecomp:start runtime_io_error */
/* runtime_io_error: Set the runtime slot to error 5 and return -1 for an unsupported
 * operation. */
s32 runtime_io_error(void) {
    *(s32 *)libc_context_slot() = 5;
    return -1;
}
/* localdecomp:end runtime_io_error */
