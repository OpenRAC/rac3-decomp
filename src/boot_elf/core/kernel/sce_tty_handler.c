#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_tty_handler.h"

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

/* localdecomp:start func_001200E0 */
typedef struct {
    s32 fd;
    volatile s32 count;
    volatile u32 len;
    volatile s32 busy;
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

/* Event handler for the console's debug-link socket. On read events it collects the incoming
   packet and, once complete, copies its payload into the input ring; on write events it sends
   the next chunk, and on completion it marks the writer idle. */
void sceTtyHandler(s32 event, s32 length, TtyState *state) {
    s32 sent;
    u32 offset;
    u16 *header;

    switch (event) {
    case 1:
    case 2:
        if (length != 0) {
            if (state->len + length > 0x140) {
                boot_serial_printf(tty_receive_overflow_message);
            }
            offset = state->len;
            length = isceDeci2ExRecv(state->fd, (s32)(state->buf + offset), length & 0xFFFF);
            if (length < 0) {
                boot_serial_printf(tty_receive_error_message);
            }
            state->len += length;
        } else {
            header = (u16 *)state->buf;
            /* The payload follows a 12-byte packet header whose first halfword is the total
               length. */
            for (length = 0xC; length < header[0]; length++) {
                *state->ring->wr = state->buf[length];
                tty_queue_write_advance(state->ring);
            }
            state->len = 0;
        }
        break;
    case 3:
        sent = func_0011FFC8(state->fd, (s32)state->ptr, state->count & 0xFFFF);
        if (sent < 0) {
            boot_serial_printf(tty_send_error_message, sent);
            goto end;
        }
        state->ptr += sent;
        state->count -= sent;
        break;
    case 4:
        if (state->count != 0) {
            boot_serial_printf(tty_unsent_message, state->count);
        }
    end:
        state->busy = 0;
        break;
    }
}
/* localdecomp:end func_001200E0 */

/* localdecomp:start func_00120278 */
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

/* Writes text to the debug console: copies it into the send packet, turning newlines into CR LF,
   and waits until the send completes. At most 256 bytes go out per call. Returns the number of
   source characters taken, or -1 if a write is already busy or the send fails. */
s32 func_00120278(s8 *text, s32 length)
{
    s32 count = 0;
    s32 payload_length = 0;
    s32 interrupts_were_on;
    s8 *packet;
    s8 *cursor;

    if (tty_state.busy != 0) {
        return -1;
    }
    interrupts_were_on = DIntr();
    packet = (s8 *)((u32)tty_send_packet | 0x20000000);
    tty_state.busy = 1;
    tty_state.pkt = packet;
    cursor = packet + 0xC;
    while (--length != -1) {
        if (*text == '\n') {
            *cursor++ = '\r';
            if (++payload_length >= 0x100) {
                break;
            }
        }
        *cursor++ = *text++;
        count++;
        if (++payload_length >= 0x100) {
            break;
        }
    }
    tty_state.len = payload_length + 0xC;
    *(u16 *)packet = tty_state.len;
    if (sceDeci2ReqSend(tty_state.sock, packet[7]) < 0) {
        tty_state.busy = 0;
        if (interrupts_were_on != 0) {
            EIntr();
        }
        return -1;
    }
    while (tty_state.busy != 0) {
        ((void (*)(s32))sceDeci2Poll)(tty_state.sock);
    }
    if (interrupts_were_on != 0) {
        EIntr();
    }
    return count;
}
/* localdecomp:end func_00120278 */

/* localdecomp:start func_001203F0 */
typedef struct {
    int f0;
    volatile int f4;
    u8 *f8;
} TtyReceiveRingView;
typedef struct {
    u8 pad0[0x18];
    TtyReceiveRingView *f18;
} TtyStateRingView;
extern TtyStateRingView tty_state_001203F0;
extern void tty_queue_read_advance();

/* Reads from the console's input ring into buf, waiting for each byte, until n bytes are read or
   a line ending arrives. Returns the number of bytes stored. */
int sceTtyRead(char *buf, int max_length)
{
    int i;

    for (i = 0; i < max_length; i++) {
        while (tty_state_001203F0.f18->f4 == 0) {
        }
        buf[i] = *tty_state_001203F0.f18->f8;
        tty_queue_read_advance(tty_state_001203F0.f18);
        if (buf[i] == '\n' || buf[i] == '\r') {
            return i + 1;
        }
    }
    return i;
}
/* localdecomp:end func_001203F0 */
