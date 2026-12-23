#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_open.h"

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

/* localdecomp:start func_00123430 */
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

/* Opens the file name on the IOP file server, initializing file I/O if needed; a third argument
   gives the mode. Waits for the reply and returns a descriptor (the file slot index) or a
   negative error: 0xFFFEFFFC for a server version mismatch, -0x13 with no free slot, -0xB if the
   request fails, or the server's own error. */
s32 sceOpen(const char *name, s32 flags, ...) {
    char *args;
    FsOpenRequest *request;
    Fd_123430 *file;
    s32 slot;
    s32 i;
    s32 sema;
    s32 result;
    s32 mode;
    Sema_123430 sema_param;
    s32 reply[4];

    request = &fs_request_buffer;
    ((s32 (*)(s32))fs_call_sema_wait)(0);
    if (fs_initialized[0] == 0) {
        sceFsInit();
    }
    if (lf_version_mismatch() != 0) {
        fs_call_sema_signal();
        return 0xFFFEFFFC;
    }
    file = fs_new_iob();
    if (file == 0) {
        fs_call_sema_signal();
        return -0x13;
    }
    args = (char *)__builtin_next_arg(flags)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    mode = *(s32 *)args;
    i = 0;
    if ((request->name[0] = name[0]) != 0) {
        while (++i < 0x400) {
            if ((request->name[i] = name[i]) == 0) break;
        }
    }
    if (i == 0x400) {
        request->name[0x3FF] = 0;
    }
    slot = ((u8 *)file - fs_file_table) >> 4;
    request->flags = flags & 0x7FFFFFFF;
    request->mode = mode;
    sema_param.option = 1;
    sema_param.name = fs_open_sema_name;
    request->fd = slot;
    sema_param.init_count = 0;
    sema = create_sema_syscall_00123430(&sema_param);
    request->res = reply;
    request->sema = sema;
    request->x8 = 4;
    if (sif_call_rpc_retry(fs_rpc_client, 0, 0, &fs_request_buffer, 0x418, fs_reply_buffer, 4, 0, 0, 0) < 0) {
        delete_sema_syscall(sema);
        fs_call_sema_signal();
        return -0xB;
    }
    result = *(s32 *)((u32)fs_reply_buffer | 0x20000000);
    fs_call_sema_signal();
    if (result == 0) {
        delete_sema_syscall(sema);
        return -0xB;
    }
    wait_sema_syscall_00123430(sema);
    delete_sema_syscall(sema);
    if (reply[0] < 0) {
        wait_sema_syscall_00123430(fs_iob_sema);
        file->flags = 0;
        signal_sema_syscall(fs_iob_sema);
        return reply[0];
    }
    result = slot;
    wait_sema_syscall_00123430(fs_iob_sema);
    file->res = reply[0];
    file->flags |= flags;
    signal_sema_syscall(fs_iob_sema);
    return result;
}
/* localdecomp:end func_00123430 */

/* localdecomp:start func_001236C0 */
/* libkernl: file I/O RPC close; 2.9-ee-991111. `fs_call_sema_wait` takes an argument here, the file declares it (void). */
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

/* Closes descriptor fd: sends the request to the file server, waits for the reply and frees the
   file slot. Returns 0, -9 if the descriptor is not open, -11 if the request fails, or the
   server's negative result. */
s32 sceClose(s32 fd) {
    FsFileSlot *file;
    Q_1236C0 sema_param;
    s32 reply;
    s32 sema;
    s32 accepted;
    FsCloseRequest *request = &fs_request_buffer_001236C0;

    file = fs_get_iob(fd);
    fs_call_sema_wait_001236C0(1);
    if (fs_initialized[0] == 0 || file == 0 || file->x4 == 0) {
        fs_call_sema_signal();
        return -9;
    }
    request->xC = file->x0;
    request->x10 = file - fs_file_table_001236C0;
    sema_param.max = 1;
    sema_param.init = 0;
    sema_param.option = fs_close_sema_name;
    sema = create_sema_syscall_001236C0(&sema_param);
    request->x0 = sema;
    request->x4 = &reply;
    request->x8 = 4;
    if (sif_call_rpc_retry(fs_rpc_client, 1, 0, request, 0x14, fs_reply_buffer_001236C0, 4, 0, 0, 0) < 0) {
        delete_sema_syscall(sema);
        fs_call_sema_signal();
        return -11;
    }
    file->x4 = 0;
    accepted = *(s32 *)((u32)fs_reply_buffer_001236C0 | 0x20000000);
    fs_call_sema_signal();
    if (accepted == 0) {
        delete_sema_syscall(sema);
        return -11;
    }
    wait_sema_syscall(sema);
    delete_sema_syscall(sema);
    if (reply < 0) {
        return reply;
    }
    return 0;
}
/* localdecomp:end func_001236C0 */
