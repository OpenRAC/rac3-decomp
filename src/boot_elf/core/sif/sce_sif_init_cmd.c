#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_sif_init_cmd.h"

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
} TtyReceiveRingView;
typedef struct {
    u8 pad0[0x18];
    TtyReceiveRingView *f18;
} TtyStateRingView;
extern TtyStateRingView tty_state_001203F0;
extern void tty_queue_read_advance();
extern int deci2_line_length;
extern char deci2_line_buffer[];
extern s32 kputs();
extern void deci2Putchar(s32);
extern void serialPutchar(s32);
extern s32 kprintf_format_00121718(void *, void *, s32, s32, void *);
extern void kprintf_string_putc(void);
extern s32 deci2_putchar_output();
extern s32 kprintf_format();
extern s32 DIntr();
extern s32 EIntr();
extern s32 serial_putchar_output();
extern s32 kprintf_format();
extern s32 DIntr();
extern s32 EIntr();
typedef struct { u8 pad[0x10]; s32 x10; s32 x14; } SifSetSregPacket;
typedef struct { u8 pad[0x1C]; s32 *x1C; } SifSregCmdData;
typedef struct { u8 pad[0x10]; s32 x10; } SifChangeAddrPacket;
typedef struct { u8 pad[0x8]; s32 x8; } SifAddrCmdData;
extern s32 sif_sreg[];

/* localdecomp:start func_001218B8 */
typedef struct {
    void *f0;
    void *f4;
    s32 f8;
    void *fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 *f1C;
} SifCmdData;
typedef struct {
    void (*fn)(void *, void *);
    void *arg;
    s32 pad;
} SifCmdHandler;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    void *f10;
} SifCmdInitPacket;
extern s32 sif_cmd_initialized[];
extern s32 sif_sreg[];
extern s32 sif_cmd_dma_handler_id[];
extern u8 sif_cmd_receive_buffer[];
extern u8 sif_cmd_send_buffer[];
extern SifCmdData sif_cmd_data;
extern SifCmdHandler sif_cmd_system_table[];
extern SifCmdInitPacket sif_cmd_init_packet;
extern s32 DIntr(void);
extern s32 EIntr(void);
extern void flush_cache_syscall(s32);
extern void sif_set_d_chain_syscall(void);
extern s32 add_dmac_handler_syscall(s32, void *, s32);
extern s32 unmask_dma_interrupt_boot(s32);
extern u32 sif_get_reg_syscall();
extern s32 sif_set_reg_syscall(s32, s32);
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
extern void sif_cmd_change_addr();
extern void sif_cmd_set_sreg();
extern void sif_cmd_interrupt_handler();

/* Initializes SIF commands once: sets up the send and receive buffers (through uncached
   addresses), the handler tables and software registers, installs the DMA channel 5 handler,
   then exchanges buffer addresses with the other processor. If register 0x80000000 already holds
   an address, it only sends that one a notice with the local buffer. */
void func_001218B8(void)
{
    s32 i;
    s32 remote_address;

    DIntr();
    if (sif_cmd_initialized[0] != 0) {
        EIntr();
        return;
    }
    sif_cmd_initialized[0] = 1;
    sif_cmd_data.f0 = (void *)((u32)sif_cmd_receive_buffer | 0x20000000);
    sif_cmd_data.f4 = (void *)((u32)sif_cmd_send_buffer | 0x20000000);
    sif_cmd_data.f8 = 0;
    sif_cmd_data.fC = sif_cmd_system_table;
    sif_cmd_data.f10 = 0x20;
    sif_cmd_data.f14 = 0;
    sif_cmd_data.f18 = 0;
    sif_cmd_data.f1C = sif_sreg;
    for (i = 0; i < 0x20; i++) {
        sif_cmd_system_table[i].fn = 0;
        sif_cmd_system_table[i].arg = 0;
    }
    for (i = 0; i < 0x20; i++) {
        sif_sreg[i] = 0;
    }
    sif_cmd_system_table[0].fn = sif_cmd_change_addr;
    sif_cmd_system_table[1].fn = sif_cmd_set_sreg;
    sif_cmd_system_table[0].arg = &sif_cmd_data;
    sif_cmd_system_table[1].arg = &sif_cmd_data;
    EIntr();
    flush_cache_syscall(0);
    if (*(volatile u32 *)0x1000E010 & 0x20) {
        *(volatile u32 *)0x1000E010 = 0x20;
    }
    if (!(*(volatile u32 *)0x1000C000 & 0x100)) {
        sif_set_d_chain_syscall();
    }
    sif_cmd_dma_handler_id[0] = add_dmac_handler_syscall(5, sif_cmd_interrupt_handler, 0);
    unmask_dma_interrupt_boot(5);
    remote_address = sif_get_reg_syscall(0x80000000);
    sif_cmd_data.f8 = remote_address;
    if (remote_address != 0) {
        sif_cmd_init_packet.f10 = sif_cmd_receive_buffer;
        sceSifSendCmd(0x80000000, (s32)&sif_cmd_init_packet, 0x14, 0, 0, 0);
        return;
    }
    while (!(sif_get_reg_syscall(4) & 0x20000)) {
    }
    remote_address = sif_get_reg_syscall(2);
    sif_cmd_data.f8 = remote_address;
    sif_set_reg_syscall(0x80000000, remote_address);
    sif_set_reg_syscall(0x80000001, (s32)&sif_cmd_data);
    sif_cmd_init_packet.f10 = sif_cmd_receive_buffer;
    sif_cmd_init_packet.fC = 0;
    sceSifSendCmd(0x80000002, (s32)&sif_cmd_init_packet, 0x14, 0, 0, 0);
}
/* localdecomp:end func_001218B8 */
