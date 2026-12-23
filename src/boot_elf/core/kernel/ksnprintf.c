#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/ksnprintf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void boot_serial_printf(const char *, ...);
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
    s32 count;
    u32 len;
    s32 xC;
    u8 *ptr;
    u8 *buf;
    ByteRing *ring;
} TtyState;
extern char tty_receive_overflow_message[];
extern char tty_receive_error_message[];
extern char tty_send_error_message[];
extern char tty_unsent_message[];
extern void tty_queue_write_advance();
typedef struct {
    s32 sock;
    s32 len;
    s32 pad8;
    s32 busy;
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
    int f4;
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
extern void deci2Putchar(s32);
extern void serialPutchar(s32);

/* localdecomp:start func_00121718 */
extern s32 kprintf_format_00121718(void *, void *, s32, s32, void *);
extern s32 kprintf_string_putc(void);

/* Formats the trailing arguments according to the format in a2 into the buffer at a0, of size
   a1, and returns the formatter's count. Probably a small snprintf. */
s32 ksnprintf(s32 buffer, s32 size, s32 format, ...) {
    return kprintf_format_00121718(kprintf_string_putc, &buffer, size, format, (char *)__builtin_next_arg(format) - 0x28);
}
/* localdecomp:end func_00121718 */

/* localdecomp:start func_00121760 */
extern s32 deci2_putchar_output();
extern s32 kprintf_format();
extern s32 DIntr();
extern s32 EIntr();
/* printf that writes through the DECI2 putchar callback, with interrupts disabled while it
   formats; they are re-enabled only if they were on before. */
void kprintf(char *format, ...) {
    s32 cursor;
    s32 interrupts_were_on;
    char *args;
    cursor = 0;
    interrupts_were_on = DIntr();
    args = (char *)__builtin_next_arg(format) - 0x38;
    kprintf_format(deci2_putchar_output, &cursor, 0xFFFFFFFF, format, args);
    if (interrupts_were_on != 0) {
        EIntr();
    }
}
/* localdecomp:end func_00121760 */

/* localdecomp:start func_001217E0 */
extern s32 serial_putchar_output();
extern s32 kprintf_format();
extern s32 DIntr();
extern s32 EIntr();
/* printf that writes through the serial putchar callback, with interrupts disabled while it
   formats; they are re-enabled only if they were on before. */
void boot_serial_printf(const char *format, ...) {
    s32 cursor;
    s32 interrupts_were_on;
    char *args;
    cursor = 0;
    interrupts_were_on = DIntr();
    args = (char *)__builtin_next_arg(format) - 0x38;
    kprintf_format(serial_putchar_output, &cursor, 0xFFFFFFFF, format, args);
    if (interrupts_were_on != 0) {
        EIntr();
    }
}
/* localdecomp:end func_001217E0 */
