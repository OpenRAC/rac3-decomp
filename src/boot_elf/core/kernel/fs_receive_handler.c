#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/fs_receive_handler.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void interrupt_signal_sema_syscall(s32);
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
extern s32 wait_sema_syscall_0011FA10(s32);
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
extern s32 sif_send_cmd_common();
extern s32 sif_send_cmd_common();
extern void sceSifExitCmd(void);
extern s32 sif_rpc_initialized[];
typedef struct { u8 pad[0x10]; u32 x10; s32 x14; s32 x18; } SifRpcPacket;
typedef struct { u8 pad[0x14]; s32 x14; s32 x18; u8 pad2[8]; s32 x24; } SifRpcData;
typedef struct { u8 pad[0x1C]; u8 *x1C; s32 x20; } SifRpcClientTableView;
typedef struct { u8 pad[0x24]; s32 x24; s32 x28; s32 x2C; } SifRdataRetryBlock;
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
typedef struct {
    u8 pad0[0x10];
    u32 f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
} SifRdataRequest;
typedef struct {
    u8 pad0[0x14];
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
} SifRdataReply;
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 i_set_alarm_001223F8();
extern int sif_rpc_retry_data_reply();
typedef struct SifRpcServer { s32 x0; u8 pad[0x34]; struct SifRpcServer *x38; } SifRpcServer;
typedef struct SifRpcQueue { u8 pad[8]; SifRpcServer *x8; u8 pad2[8]; struct SifRpcQueue *x14; } SifRpcQueue;
typedef struct { u8 pad[0x28]; SifRpcQueue *x28; } SifRpcQueueListView;
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
typedef struct { u8 pad[0x14]; s32 x14; u8 pad18[4]; s32 x1C; s32 x20; } SifBindRequest;
typedef struct { u8 pad[0x14]; s32 x14; u8 pad18[4]; s32 x1C; s32 x20; s32 x24; s32 x28; } SifBindReply;
extern s32 i_set_alarm_00122560(s32, void *, void *);
extern s32 sif_rpc_get_fpacket(SifRpcData *);
extern SifRpcServer *sif_rpc_search_svdata(s32, SifRpcQueueListView *);
extern s32 sif_rpc_retry_bind_reply(s32, s32, s32, s32);
typedef struct {
    void *pkt;
    s32 rpc_id;
    s32 sema;
    s32 xC;
    s32 x10;
    s32 buff;
    s32 gp;
    void *end_func;
    void *end_param;
    s32 server;
} SifRpcClient;
typedef struct {
    u8 pad[0x14];
    void *paddr;
    s32 rpc_id;
    void *client;
    s32 rno;
} SifBindPacket;
typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} SemaCreateParams;
extern u8 sif_rpc_data[];
extern char sif_bind_sema_name[];
extern SifBindPacket *get_available_rpc_packet_00122630(void *);
extern s32 create_sema_syscall_00122630(SemaCreateParams *);
extern s32 delete_sema_syscall(s32);
extern void wait_sema_syscall(s32);
typedef struct {
    void *pkt;
    s32 rpc_id;
    s32 sema;
    u8 pad[0x8];
    s32 buff;
    s32 gp;
    void *end_func;
    void *end_param;
    s32 server;
} Cd_122810;
typedef struct {
    u8 pad[0x14];
    void *paddr;
    s32 rpc_id;
    void *client;
    s32 fno;
    s32 ssize;
    s32 recv;
    s32 rsize;
    s32 rmode;
    s32 server;
} SifCallPacket;
typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} SifSemaphoreParams;
extern u8 sif_rpc_data[];
extern char sif_call_sema_name[];
extern SifCallPacket *get_available_rpc_packet(void *);
extern void func_00121F38(void *, s32);
extern s32 create_sema_syscall_00122810(SifSemaphoreParams *);
extern s32 delete_sema_syscall(s32);
extern void wait_sema_syscall(s32);
typedef struct { u8 pad[0x10]; s32 x10; u8 pad2[4]; s32 x18; } SifRpcPacketStatusView;
typedef struct { SifRpcPacketStatusView *x0; s32 x4; } SifRpcClientPacketView;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; s32 f10; s32 f14; } FsLockSemaParams;
extern s32 fs_iob_sema_00122A68[];
extern s32 D_0013DC94_00122A68[];
extern char D_00150A50_00122A68[];
extern char D_00150A60_00122A68[];
extern int create_sema_syscall();
extern s32 kernel_delay_thread(s32);
extern void fs_init_semaphores(void);
extern s32 wait_sema_syscall_00122C58(s32);
extern s32 signal_sema_syscall(s32);
extern s32 fs_iob_sema;
extern u8 fs_file_table[];

/* localdecomp:start func_00122CC8 */
typedef struct {
    s32 v;
} __attribute__((packed)) Word_122CC8;
typedef struct {
    Word_122CC8 ret;
    Word_122CC8 func;
    Word_122CC8 dest;
    Word_122CC8 size;
} FsReplyHeader;
typedef struct {
    void *dest;
} __attribute__((packed)) RcvPtr_122CC8;
typedef struct {
    Word_122CC8 dest;
    Word_122CC8 size;
} FsReplyBuffer;
typedef struct {
    s32 n1;
    s32 n2;
    u8 *d1;
    u8 *d2;
    u8 buf1[0x40];
    u8 buf2[0x40];
} FsReadReply;
typedef struct {
    u8 b[0x144];
} __attribute__((packed)) Dirent_122CC8;
typedef struct {
    u8 b[0x40];
} __attribute__((packed)) Stat_122CC8;
extern volatile s32 fs_async_sema_table[];
extern u32 fs_last_reply_bank[];
extern s32 fs_reply_banked[];
extern u8 fs_receive_buffer[];

/* Command handler for file I/O replies from the other processor. It copies the result out, then
   handles what the particular call returns (the unaligned ends of a read, a directory entry,
   file status or a buffer), and signals the waiting semaphore. A negative id marks an entry of
   `fs_async_sema_table` to release instead. */
void func_00122CC8(s32 *packet)
{
    extern void func_0011A0B0(void *, void *, s32);
    extern void interrupt_signal_sema_syscall(s32);
    FsReplyHeader header;
    FsReplyHeader *src;
    FsReplyBuffer *bs;
    union {
        RcvPtr_122CC8 p;
        FsReplyBuffer b;
    } u;
    FsReadReply *read_reply;
    u8 *reply;
    u8 *base;
    u8 *dest;
    u8 *uncached_dest;
    u32 *last_bank = fs_last_reply_bank;
    s32 bank_index;
    s32 i;
    s64 ret;
    u32 copy_size;
    u32 addr;

    bank_index = fs_reply_banked[0] != 0 ? packet[3] : 0;
    *last_bank = bank_index;
    base = fs_receive_buffer;
    addr = (u32)base;
    addr += (u32)bank_index * 0x440;
    reply = (u8 *)(addr | 0x20000000);
    src = (FsReplyHeader *)reply;
    header.ret = src->ret;
    header.func = src->func;
    header.dest = src->dest;
    header.size = src->size;
    if (header.ret.v >= 0) {
        func_0011A0B0((void *)header.dest.v, reply + 0x10, header.size.v);
    }
    switch (header.func.v) {
    case 2:
        read_reply = (FsReadReply *)(reply + 0x14);
        if (read_reply->n1 > 0) {
            dest = read_reply->d1;
            uncached_dest = (u8 *)((u32)dest | 0x20000000);
            for (i = 0; i < read_reply->n1; i++) {
                u8 c = read_reply->buf1[i];
                uncached_dest[i] = c;
                dest[i] = c;
            }
        }
        if (read_reply->n2 > 0) {
            dest = read_reply->d2;
            uncached_dest = (u8 *)((u32)dest | 0x20000000);
            for (i = 0; i < read_reply->n2; i++) {
                u8 c = read_reply->buf2[i];
                uncached_dest[i] = c;
                dest[i] = c;
            }
        }
        break;
    case 11:
        if (*(s32 *)header.dest.v > 0) {
            u.p = *(RcvPtr_122CC8 *)(reply + 0x14);
            *(Dirent_122CC8 *)u.p.dest = *(Dirent_122CC8 *)(reply + 0x18);
        }
        break;
    case 12:
        u.p = *(RcvPtr_122CC8 *)(reply + 0x14);
        *(Stat_122CC8 *)u.p.dest = *(Stat_122CC8 *)(reply + 0x18);
        break;
    case 23:
    case 25:
    case 26:
        bs = (FsReplyBuffer *)(reply + 0x14);
        u.b.dest = bs->dest;
        u.b.size = bs->size;
        copy_size = u.b.size.v;
        if (copy_size > 0x400) {
            u.b.size.v = 0x400;
            copy_size = 0x400;
        }
        func_0011A0B0((void *)u.b.dest.v, reply + 0x1C, copy_size);
        break;
    }
    if (header.ret.v < 0) {
        u32 sema_id = 0u - (u32)header.ret.v;
        ret = (s32)sema_id;
        header.ret.v = (s32)sema_id;
        for (i = 0; i < 32; i++) {
            if (((s32 *)fs_async_sema_table)[i] == ret) {
                fs_async_sema_table[i] = -1;
                break;
            }
        }
        return;
    }
    interrupt_signal_sema_syscall(header.ret.v);
}
/* localdecomp:end func_00122CC8 */
