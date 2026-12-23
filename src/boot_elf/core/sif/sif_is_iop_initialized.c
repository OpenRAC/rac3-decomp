#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sif_is_iop_initialized.h"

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
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; u8 x10[0x10]; } S_120038;
extern S_120038 tty_input_ring;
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
} St_120278;
extern volatile St_120278 tty_state;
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
typedef struct { s32 a; s32 b; s32 c; } E_121BE8;
extern E_121BE8 *sif_cmd_system_table_ptr[];
extern E_121BE8 *sif_cmd_user_table_ptr[];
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
typedef struct { u8 pad[0x14]; s32 x14; s32 x18; u8 pad2[8]; s32 x24; } S_122278;
typedef struct { u8 pad[0x1C]; u8 *x1C; s32 x20; } S_1222A8;
typedef struct { u8 pad[0x24]; s32 x24; s32 x28; s32 x2C; } S_1223B8;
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
s32 sif_rpc_get_fpacket(S_122278 *p);
s32 sif_rpc_get_fpacket_by_index(S_1222A8 *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void i_set_alarm_001223F8();
extern int sif_rpc_retry_data_reply();
typedef struct SifRpcServer { s32 x0; u8 pad[0x34]; struct SifRpcServer *x38; } SifRpcServer;
typedef struct SifRpcQueue { u8 pad[8]; SifRpcServer *x8; u8 pad2[8]; struct SifRpcQueue *x14; } SifRpcQueue;
typedef struct { u8 pad[0x28]; SifRpcQueue *x28; } S_1224D0;
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
typedef struct { u8 pad[0x14]; s32 x14; u8 pad18[4]; s32 x1C; s32 x20; } SifBindRequest;
typedef struct { u8 pad[0x14]; s32 x14; u8 pad18[4]; s32 x1C; s32 x20; s32 x24; s32 x28; } SifBindReply;
extern void i_set_alarm_00122560(s32, void *, void *);
extern s32 sif_rpc_get_fpacket(S_122278 *);
extern SifRpcServer *sif_rpc_search_svdata(s32, S_1224D0 *);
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
} Sema_122810;
extern u8 sif_rpc_data[];
extern char sif_call_sema_name[];
extern SifCallPacket *get_available_rpc_packet(void *);
extern void func_00121F38(void *, s32);
extern s32 create_sema_syscall_00122810(Sema_122810 *);
extern s32 delete_sema_syscall(s32);
extern void wait_sema_syscall(s32);
typedef struct { u8 pad[0x10]; s32 x10; u8 pad2[4]; s32 x18; } T_122A10;
typedef struct { T_122A10 *x0; s32 x4; } S_122A10;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; s32 f10; s32 f14; } S_122A68;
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
typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; } S_00123080;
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
} Fd_123430;
typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} Sema_123430;
extern FsOpenRequest fs_request_buffer;
extern u8 fs_file_table[];
extern u8 fs_rpc_client[];
extern u8 fs_reply_buffer[];
extern char fs_open_sema_name[];
extern s32 fs_iob_sema;
extern s32 fs_call_sema_wait(void);
extern void sceFsInit(void);
extern s32 lf_version_mismatch(void);
extern void fs_call_sema_signal(void);
extern Fd_123430 *fs_new_iob(void);
extern s32 create_sema_syscall_00123430(Sema_123430 *);
extern s32 delete_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern s32 wait_sema_syscall_00123430(s32);
extern s32 sif_call_rpc_retry(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } FsFileSlot;
typedef struct { s32 x0; void *x4; s32 x8; s32 xC; s32 x10; } FsCloseRequest;
typedef struct { s32 count; s32 max; s32 init; s32 wait; u32 attr; void *option; } Q_1236C0;
extern FsFileSlot *fs_get_iob(s32);
extern s32 fs_call_sema_wait_001236C0(s32);
extern void fs_call_sema_signal(void);
extern s32 create_sema_syscall_001236C0(Q_1236C0 *);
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
} M_124138;
extern void run_callbacks(s32, s32);
extern void sif_stop_dma_syscall(void);
extern u32 sif_get_reg_syscall(s32);
extern void sif_set_reg_syscall_00124138(s32, s32);
extern s32 sif_set_dma_syscall_00124138(M_124138 *, s32);
extern void func_00121F38();
extern R_124138 iop_reset_packet;

/* localdecomp:start func_00124290 */
extern u32 sif_get_reg_syscall(s32);
/* Returns 1 if bit 0x10000 of SIF register 4 is set, otherwise 0. Register 4 is probably the
   flag word the IOP posts, and this bit says its SIF is initialized. */
s32 sif_is_iop_initialized(void) {
    u32 flag = sif_get_reg_syscall(4) & 0x10000;
    return flag != 0;
}
/* localdecomp:end func_00124290 */

/* localdecomp:start func_001242B8 */
extern u32 sif_get_reg_syscall(s32);
extern void libc_glue_tty_reset(void);
extern void run_callbacks(s32, s32);
/* Checks bit 0x40000 of SIF register 4, probably the IOP's boot-finished flag. If it is set,
   marks the debug console as uninitialized, runs both tables of callbacks with event 1 and
   returns 1; otherwise returns 0. */
s32 sif_iop_sync(void) {
    if (sif_get_reg_syscall(4) & 0x40000) {
        libc_glue_tty_reset();
        run_callbacks(1, 1);
        run_callbacks(0, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_001242B8 */

/* localdecomp:start func_00124308 */
extern char iop_reboot_command_prefix[];
extern char iop_reboot_too_long_message[];
/* Reboots the IOP with the image named by path: joins the command prefix in `iop_reboot_command_prefix` and path
   into one command line and passes it to the IOP reset. Returns 0 without resetting if the
   result would not fit in 80 bytes. */
s32 sce_sif_reboot_iop(char *path) {
    extern void kprintf(char *, ...);
    extern void func_00121FE8(s32);
    extern void func_00122188(void);
    extern s32 func_00124138(const char *, s32);
    char command[0x50];
    char *prefix = iop_reboot_command_prefix;
    char *end = path;
    char *out;
    while (*end) {
        end++;
    }
    if ((unsigned int)(end + 11 - path) > 80) {
        kprintf(iop_reboot_too_long_message, path);
        return 0;
    }
    func_00121FE8(0);
    func_00122188();
    out = command;
    while (*prefix) {
        *out++ = *prefix++;
    }
    while (*path) {
        *out++ = *path++;
    }
    *out = 0;
    return func_00124138(command, 0);
}
/* localdecomp:end func_00124308 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00124418);

ASM_FUNC("asm/boot_elf/handwritten", func_00124420);
