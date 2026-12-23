#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sif_send_cmd_common.h"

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
extern void boot_serial_printf(const char *, ...);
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
extern s32 kprintf_string_putc(void);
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
extern s32 mask_dma_interrupt_boot(s32);
extern s32 remove_dmac_handler_syscall(s32, s32);
extern s32 sif_cmd_dma_handler_id[];
extern s32 sif_cmd_initialized[];
typedef struct { s32 a; s32 b; s32 c; } SifCmdHandlerEntry;
extern SifCmdHandlerEntry *sif_cmd_system_table_ptr[];
extern SifCmdHandlerEntry *sif_cmd_user_table_ptr[];

/* localdecomp:start func_00121C38 */
typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    void *dest;
    s32 cid;
    u32 opt;
} SifCmdHeader;

typedef struct {
    u32 src;
    u32 dest;
    s32 size;
    s32 attr;
} SifDmaTransfer;

extern void *sif_cmd_remote_buffer;
extern void func_00121F38(void *, s32);
extern s32 sif_set_dma_interrupt_syscall(SifDmaTransfer *, s32);
extern s32 sif_set_dma_syscall(SifDmaTransfer *, s32);

/* Sends a SIF command packet of 16 to 112 bytes, optionally with a data block copied from src to
   dest on the other side. Mode bit 0 uses the interrupt-context DMA call and bit 2 writes src
   back from the data cache first. Returns the DMA call's result, or 0 if the packet size is out
   of range. */
s32 sif_send_cmd_common(s32 cid, s32 mode, SifCmdHeader *packet, s32 packet_size, s32 src, s32 dest, s32 size)
{
    SifDmaTransfer transfers[2];
    s32 transfer_count;

    if ((u32)(packet_size - 16) > 0x60) {
        return 0;
    }
    transfer_count = 0;
    if (size > 0) {
        transfer_count = 1;
        transfers[0].src = (u32)src;
        transfers[0].dest = (u32)dest;
        transfers[0].size = size;
        transfers[0].attr = 0;
        packet->dest = (void *)dest;
        packet->dsize = size;
        if (mode & 4) {
            func_00121F38((void *)src, size);
        }
    } else {
        packet->dsize = 0;
        packet->dest = 0;
    }
    transfers[transfer_count].src = (u32)packet;
    transfers[transfer_count].dest = (u32)sif_cmd_remote_buffer;
    transfers[transfer_count].size = packet_size;
    packet->cid = cid;
    packet->psize = packet_size;
    transfers[transfer_count].attr = 0x44;
    transfer_count++;
    func_00121F38(packet, packet_size);
    if (mode & 1) {
        return sif_set_dma_interrupt_syscall(transfers, transfer_count);
    }
    return sif_set_dma_syscall(transfers, transfer_count);
}
/* localdecomp:end func_00121C38 */
