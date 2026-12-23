#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/init_tlb_functions.h"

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
typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; } FsCallSemaParams;
extern s32 fs_call_sema[];
extern u8 fs_call_sema_name[];
extern s32 create_sema_syscall(void *);
extern void fs_call_sema_init(void);
extern void wait_sema_syscall(s32);
extern s32 fs_call_sema[];
extern u8 fs_server_version[];
extern u8 iop_library_version[];
extern s32 iop_library_version_alt[];
extern s32 func_0011A01C();
extern s32 func_0011A264(s32, s32, s32);
extern s32 fs_initialized[];
extern u8 fs_server_version[];
typedef struct {
    s32 sema;
    void *res;
    s32 x8;
    s32 flags;
    s32 mode;
    char name[0x400];
    s32 fd;
} FsOpenRequest;
typedef struct {
    s32 res;
    s32 flags;
} FsOpenFileSlot;
typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} FsOpenSemaParams;
extern FsOpenRequest fs_request_buffer;
extern u8 fs_file_table[];
extern u8 fs_rpc_client[];
extern u8 fs_reply_buffer[];
extern char fs_open_sema_name[];
extern s32 fs_iob_sema;
extern s32 fs_call_sema_wait(void);
extern s32 sceFsInit(void);
extern s32 lf_version_mismatch(void);
extern void fs_call_sema_signal(void);
extern FsOpenFileSlot *fs_new_iob(void);
extern s32 create_sema_syscall_00123430(FsOpenSemaParams *);
extern s32 delete_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern s32 wait_sema_syscall_00123430(s32);
extern s32 sif_call_rpc_retry(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } FsFileSlot;
typedef struct { s32 x0; void *x4; s32 x8; s32 xC; s32 x10; } FsCloseRequest;
typedef struct { s32 count; s32 max; s32 init; s32 wait; u32 attr; void *option; } FsCloseSemaParams;
extern FsFileSlot *fs_get_iob(s32);
extern s32 fs_call_sema_wait_001236C0(s32);
extern void fs_call_sema_signal(void);
extern s32 create_sema_syscall_001236C0(FsCloseSemaParams *);
extern s32 delete_sema_syscall(s32);
extern s32 sif_call_rpc_retry();
extern FsFileSlot fs_file_table_001236C0[];
extern FsCloseRequest fs_request_buffer_001236C0;
extern u8 fs_rpc_client[];
extern s32 fs_reply_buffer_001236C0[];
extern char fs_close_sema_name[];
extern s32 iop_heap_bound_00123B98[];
extern s32 D_00156480_00123B98[];
extern s32 iop_heap_rpc_client_00123B98[];
extern s32 iop_heap_reply_00123B98[];
extern s32 func_00122810();
extern s32 iop_heap_bound[];
extern u8 iop_heap_rpc_client[];
extern s32 iop_heap_reply[];
extern s32 func_00122810();
extern s32 iop_heap_bound[];
extern u8 iop_heap_rpc_client[];
extern s32 iop_heap_reply[];
typedef struct {
    u8 b[4];
} ModuleLoaderVersion;
extern s32 loadfile_bound[];
extern u8 loadfile_rpc_client[];
extern u8 loadfile_server_version[];
extern u8 loadfile_buffer_123D10[];
extern s32 func_00122630(void *, u32, s32);
extern s32 func_00122810();
extern u8 loadfile_server_version[];
extern u8 iop_library_version[];
extern s32 loadfile_version_alt;
extern s32 func_0011A01C(void *, s32, s32);
extern s32 func_0011A264(s32, s32, s32);
extern s32 loadfile_bound[];
extern u8 loadfile_server_version[];
typedef struct {
    s32 f0;
    s32 f4;
    char path[0xFC];
    char args[0xFC];
} LoadModuleRequest;
typedef struct {
    char b[0xFC];
} ModuleArgsBlock;
extern LoadModuleRequest loadfile_buffer;
extern u8 loadfile_rpc_client[];
extern s32 lf_bind();
extern s32 module_loader_version_mismatch();
extern s32 func_00122810();
extern void func_0011A0B0(void *, void *, s32);
extern s32 _sceSifLoadModuleBuffer(s32, s32, s32, s32 *);
typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    u32 dest;
    s32 cid;
    u32 opt;
    s32 arglen;
    s32 mode;
    char arg[0x50];
} __attribute__((aligned(16))) R_124138;
typedef struct {
    void *src;
    u32 dest;
    s32 size;
    s32 attr;
} SifResetDmaTransfer;
extern void run_callbacks(s32, s32);
extern void sif_stop_dma_syscall(void);
extern u32 sif_get_reg_syscall(s32);
extern void sif_set_reg_syscall_00124138(s32, s32);
extern s32 sif_set_dma_syscall_00124138(SifResetDmaTransfer *, s32);
extern void func_00121F38();
extern R_124138 iop_reset_packet;
extern u32 sif_get_reg_syscall(s32);
extern u32 sif_get_reg_syscall(s32);
extern void libc_glue_tty_reset(void);
extern void run_callbacks(s32, s32);

/* localdecomp:start func_00124488 */
typedef struct {
    s32 number;
    s32 handler;
} TlbSyscallEntry;

extern TlbSyscallEntry tlb_syscall_table[8];
extern s32 tlb_syscall3_entry;
extern u8 tlb_kernel_code[];
extern s32 kernel_get_syscall_entry(s32);
extern void kernel_set_syscall(s32, s32);
extern void tlb_copy_support(u32, void *, s32);
extern void flush_cache_syscall(s32);

/* Installs the TLB system calls: registers a copy call, copies 0x330 bytes of code to 0x80075000
   in kernel memory, flushes the caches, registers the handlers listed in `tlb_syscall_table` and keeps
   the entry address of system call 3 in `tlb_syscall3_entry`. */
void InitTLBFunctions(void) {
    u32 i;

    kernel_set_syscall(tlb_syscall_table[0].number, tlb_syscall_table[0].handler);
    tlb_copy_support(0x80075000, tlb_kernel_code, 0x330);
    flush_cache_syscall(0);
    flush_cache_syscall(2);
    kernel_set_syscall(tlb_syscall_table[1].number, tlb_syscall_table[1].handler);
    kernel_set_syscall(tlb_syscall_table[2].number, tlb_syscall_table[2].handler);
    for (i = 3; i < 8; i++) {
        kernel_set_syscall(tlb_syscall_table[i].number, kernel_get_syscall_entry(tlb_syscall_table[i].number));
    }
    tlb_syscall3_entry = kernel_get_syscall_entry(3);
}
/* localdecomp:end func_00124488 */
