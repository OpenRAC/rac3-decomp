#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/serial_putchar.h"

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

/* localdecomp:start func_00120668 */
extern s32 kputchar(s32);
/* Sends a character to the serial port, expanding a newline into CR LF. */
void serialPutchar(s32 ch) {
    if (ch == '\n') {
        kputchar('\r');
        kputchar('\n');
    } else {
        kputchar(ch);
    }
}
/* localdecomp:end func_00120668 */

/* localdecomp:start func_001206A0 */
/* Converts a double, given as its raw bits, to an integer without floating-point instructions,
   ignoring the sign. Returns 0 for tiny values and 9999 for large ones; a fraction rounds up
   only from three quarters. */
int kprintf_ftoi(long double_bits) {
    unsigned long bits = double_bits;
    long exponent = (long)((bits << 1) >> 53);
    exponent -= 1075;
    if (exponent < -53) return 0;
    if (exponent >= 13) return 9999;
    bits = (bits << 12) >> 12;
    bits |= 1UL << 52;
    if (exponent < 0) {
        exponent = -exponent;
        bits >>= (int)(exponent - 2);
        if ((bits & 3) == 3) bits = (bits >> 2) + 1;
        else bits >>= 2;
    } else {
        bits <<= (int)exponent;
    }
    { int result = bits; return result; }
}
/* localdecomp:end func_001206A0 */

/* localdecomp:start func_00120730 */
typedef s32 (*Out_00120730)(s32, s32 *, s32);
extern double D_00150868;
extern double D_00150870;
extern double D_00150878;
extern char float_mantissa_format[];
extern char float_positive_exponent_format[];
extern char float_negative_exponent_format[];
extern s32 kprintf_ftoi(long);
extern s32 format_to_output(Out_00120730, s32, s32 *, char *, ...);

/* Prints a double in scientific form through a character callback: a minus sign if needed, the
   value scaled into 0.1 to 1 as six digits, then the decimal exponent. Returns the number of
   characters written, or 0 if there is no room. */
s32 printf_float_exponent(Out_00120730 put_char, s32 cookie, s32 *room, double value) {
    s32 exponent = 0;
    s32 written = 0;
    s32 digits;

    if (*room == 0) {
        return 0;
    }
    if (value < 0.0) {
        value = 0.0 - value;
        put_char(cookie, room, '-');
        *room -= 1;
        written = 1;
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            exponent--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exponent++;
        }
    }
    digits = kprintf_ftoi((unsigned long)(value * 1000000.0));
    written += format_to_output(put_char, cookie, room, float_mantissa_format, digits);
    if (exponent >= 0) {
        written += format_to_output(put_char, cookie, room, float_positive_exponent_format, exponent);
    } else {
        written += format_to_output(put_char, cookie, room, float_negative_exponent_format, exponent);
    }
    return written;
}
/* localdecomp:end func_00120730 */
