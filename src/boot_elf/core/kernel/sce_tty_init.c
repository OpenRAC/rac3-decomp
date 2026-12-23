#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_tty_init.h"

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

/* localdecomp:start func_001204C0 */
typedef struct {
    volatile s32 f0;
    volatile s32 f4;
    volatile s32 f8;
    volatile s32 fC;
    s32 f10;
    s32 f14;
    void *f18;
} S_1204C0;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 f6;
    u8 f7;
    u32 f8;
} Deci2PacketHeader;
extern S_1204C0 tty_state_001204C0;
extern u8 tty_receive_packet[];

/* Sets up the debug console: opens its debug-link socket with the event handler, resets the
   write state, fills in the outgoing packet header and creates a 256-byte input ring. Returns 1,
   or 0 if the socket cannot be opened. */
s32 sceTtyInit(void)
{
    extern void flush_cache_syscall(s32);
    extern s32 sceDeci2Open(u16, s32, s32);
    extern void sceTtyHandler();
    extern void *tty_queue_init(s32);
    S_1204C0 *state = &tty_state_001204C0;
    Deci2PacketHeader *send_packet;
    Deci2PacketHeader *receive_packet;

    flush_cache_syscall(0);
    state->f0 = sceDeci2Open(0x210, (s32)state, (s32)sceTtyHandler);
    if (state->f0 < 0) {
        return 0;
    }
    state->fC = 0;
    state->f4 = 0;
    state->f8 = 0;
    receive_packet = (Deci2PacketHeader *)((u32)tty_receive_packet | 0x20000000);
    send_packet = (Deci2PacketHeader *)((u32)tty_send_packet | 0x20000000);
    state->f14 = (s32)receive_packet;
    state->f10 = (s32)send_packet;
    send_packet->f4 = 0x210;
    send_packet->f6 = 0x45;
    send_packet->f7 = 0x48;
    send_packet->f2 = 0;
    send_packet->f8 = 0;
    state->f18 = tty_queue_init(0x100);
    return 1;
}
/* localdecomp:end func_001204C0 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0012057C);

/* localdecomp:start func_00120580 */
/* Sends one character out of the serial port, waiting while the transmit FIFO is full. Returns
   the character. */
s32 kputchar(s32 ch) {
    while (*(volatile u32 *)0x1000F130 & 0x8000) {
    }
    *(volatile u8 *)0x1000F180 = ch;
    return ch;
}
/* localdecomp:end func_00120580 */
