#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/deci2_putchar_output.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef s32 (*Out_00120730)(s32, s32 *, s32);
extern s32 format_to_output(Out_00120730, s32, s32 *, char *, ...);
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
extern s32 deci2_call_syscall(s32, s32 *);
extern u8 deci2_open_work_buffer[];
extern s32 deci2_call_syscall(s32, s32 *);
extern s32 deci2_call_syscall(s32, s32 *);
extern s32 deci2_call_syscall(s32, s32 *);
extern s32 deci2_call_syscall(s32, s32 *);
extern s32 deci2_call_syscall(s32, s32 *);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; u8 x10[0x10]; } TtyInputRingHeader;
extern TtyInputRingHeader tty_input_ring;
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } ByteRing;
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_1200A0;
typedef struct {
    s32 fd;
    volatile s32 count;
    volatile u32 len;
    volatile s32 xC;
    u8 *ptr;
    u8 *buf;
    ByteRing *ring;
} TtyState;
extern char tty_receive_overflow_message[];
extern char tty_receive_error_message[];
extern char tty_send_error_message[];
extern char tty_unsent_message[];
extern void tty_queue_write_advance();
extern void boot_serial_printf(const char *, ...);
typedef struct {
    s32 sock;
    volatile s32 len;
    s32 pad8;
    volatile s32 busy;
    s8 *pkt;
} TtySendState;
extern volatile TtySendState tty_state;
extern u8 tty_send_packet[];
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 sceDeci2ReqSend(s32, s8);
extern s32 sceDeci2Poll(s32);
typedef struct {
    int f0;
    volatile int f4;
    u8 *f8;
} Ring_1203F0;
typedef struct {
    u8 pad0[0x18];
    Ring_1203F0 *f18;
} Sio_1203F0;
extern Sio_1203F0 tty_state_001203F0;
extern void tty_queue_read_advance();
extern int deci2_line_length;
extern char deci2_line_buffer[];
extern s32 kputs();

/* localdecomp:start func_00121678 */
extern void deci2Putchar(s32);
/* Character output callback for the formatter: sends c through `deci2Putchar` (the DECI2 putchar)
   unless it is 0. Always returns 1; the first two arguments are unused. */
s32 deci2_putchar_output(s32 cursor, s32 remaining, s32 ch) {
    if (ch != 0) {
        deci2Putchar(ch);
    }
    return 1;
}
/* localdecomp:end func_00121678 */

/* localdecomp:start func_001216A0 */
extern void serialPutchar(s32);
/* Character output callback for the formatter: sends c through `serialPutchar` (the serial
   putchar) unless it is 0. Always returns 1; the first two arguments are unused. */
s32 serial_putchar_output(s32 cursor, s32 remaining, s32 ch) {
    if (ch != 0) {
        serialPutchar(ch);
    }
    return 1;
}
/* localdecomp:end func_001216A0 */

/* localdecomp:start func_001216C8 */
typedef char *va_list_1216C8;
/* Runs the formatter with the trailing arguments, sending characters to out with context ctx and
   a limit of *remaining. Subtracts the number of characters produced from *remaining and returns
   that number. */
s32 format_to_output(Out_00120730 out, s32 ctx, s32 *remaining, char *fmt, ...) {
    extern s32 kprintf_format();
    va_list_1216C8 ap;
    s32 written;
    ap = (char *)__builtin_next_arg(fmt)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    written = kprintf_format(out, ctx, *remaining, fmt, ap);
    *remaining -= written;
    return written;
}
/* localdecomp:end func_001216C8 */
