#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_read.h"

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

LINKER_REMNANT("asm/boot_elf/remnants", func_00123838);

/* localdecomp:start func_00123840 */
typedef struct {
    s32 x0;
    void *x4;
    s32 x8;
    s32 xC;
    void *x10;
    s32 x14;
    s32 x18;
    s32 x1C;
} FsReadRequest;
typedef struct {
    s32 count;
    s32 max;
    s32 init;
    s32 wait;
    u32 attr;
    void *option;
} Q_123840;
extern s32 create_sema_syscall_00123840(Q_123840 *);
extern s32 fs_call_sema_wait_00123840(s32);
extern FsReadRequest fs_request_buffer_00123840;
extern s32 fs_async_sema_table[];
extern s32 D_0013DC94_00123840[];
extern s32 fs_reply_buffer_00123840[];
extern char fs_read_sema_name[];

/* Reads up to size bytes from descriptor fd into buf through the file server. If the file was
   opened with flag 0x8000 it returns 0 without waiting; otherwise it returns the server's
   result. Returns -9 if the descriptor is not open and -11 if the request fails. */
s32 sceRead(s32 fd, void *buf, s32 size) {
    FsFileSlot *file;
    Q_123840 sema_param;
    s32 reply;
    s32 sema;
    s32 accepted;
    s32 flags;
    s32 async;
    s32 i;
    s32 sema_id;
    s32 *slot;
    FsReadRequest *request = &fs_request_buffer_00123840;

    file = fs_get_iob(fd);
    fs_call_sema_wait_00123840(2);
    if (fs_initialized[0] == 0 || file == 0 || (flags = file->x4) == 0) {
        fs_call_sema_signal();
        return -9;
    }
    request->xC = file->x0;
    request->x1C = file - fs_file_table_001236C0;
    sema_param.max = 1;
    sema_param.option = fs_read_sema_name;
    request->x10 = buf;
    request->x14 = size;
    sema_param.init = 0;
    sema = create_sema_syscall_00123840(&sema_param);
    request->x4 = &reply;
    request->x8 = 4;
    request->x0 = sema;
    if (flags & 0x8000) {
        wait_sema_syscall(D_0013DC94_00123840[0]);
        /* Dead initialisation: slot is set again in the loop and flow deletes this store. Until then its
         * high(`fs_async_sema_table`) is the first one after the call, and gcse's PRE reuses it for the loop test that
         * jump.c copies above the loop, so the lui leads i = 0 as in retail. Dead initialisers kept for
         * gcse/cse: rac3 func_L01_0036B670 (#254), func_L05_0032A4D8. */
        /* FAKEMATCH: dead store of slot; gcse PRE reuses its high(`fs_async_sema_table`) so the lui leads i = 0 */
        slot = fs_async_sema_table;
        /* FAKEMATCH: nested do { } while (0) groups keep the async copy below the call (sched barriers) */
        do { /* nested do-while(0) groups: their loop notes keep the async copy below the call and after
              * i = 0 (sched1/sched2 barriers; reorg then fills the first bne slot with it) and weight its
              * references for global.c's priority (async in $s2, s in $s3), as in rac2
              * src/pal/game/002CD520-hud-g8.c */
            i = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; i < 0x20; i++) {
            if (fs_async_sema_table[i] == -1) {
                slot = &fs_async_sema_table[i];
                sema_id = request->x0;
                *slot = sema_id;
                request->x0 = -sema_id;
                break;
            }
        }
        signal_sema_syscall(D_0013DC94_00123840[0]);
    } else {
        /* Dead store (flow deletes it): high(`fs_reply_buffer`) computed here, before async = 0, is what gcse's PRE
         * copies for the receive buffer of `sif_call_rpc_retry` below. Without it PRE inserts that high part on
         * the edge into the join, after async = 0, and the schedulers' LUID tie-break keeps async = 0 first.
         * A dead store kept for a pass: rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c. */
        /* FAKEMATCH: dead store of slot; its high(`fs_reply_buffer`) comes before async = 0 for gcse PRE */
        slot = fs_reply_buffer_00123840;
        async = 0;
    }
    if (!(flags & 0x20000000)) {
        func_00121F38(buf, size);
    }
    func_00121F38(request, 0x20);
    if (sif_call_rpc_retry(fs_rpc_client, 2, 0, &fs_request_buffer_00123840, 0x20, fs_reply_buffer_00123840, 4, 0, 0, async) < 0) {
        delete_sema_syscall(sema);
        fs_call_sema_signal();
        return -11;
    }
    accepted = *(s32 *)((u32)fs_reply_buffer_00123840 | 0x20000000);
    fs_call_sema_signal();
    if (accepted == 0) {
        delete_sema_syscall(sema);
        return -11;
    }
    if (async) {
        delete_sema_syscall(sema);
        return 0;
    }
    wait_sema_syscall(sema);
    delete_sema_syscall(sema);
    return reply;
}
/* localdecomp:end func_00123840 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00123AB0);

LINKER_REMNANT("asm/boot_elf/remnants", func_00123B08);

/* localdecomp:start func_00123B10 */
typedef struct { u8 pad[0x24]; s32 f24; } Q_123B10;
extern Q_123B10 iop_heap_rpc_client;
extern s32 iop_heap_bound;
/* Binds to the IOP heap server (RPC id 0x80000003), retrying until the server appears, and marks
   it bound. Returns 0, or -1 if binding fails. */
s32 sce_sif_init_iop_heap(void) {
    extern s32 func_00122630(Q_123B10 *, s32, s32);
    s32 i;

    while (1) {
        if (func_00122630(&iop_heap_rpc_client, 0x80000003, 0) < 0) {
            return -1;
        }
        if (iop_heap_rpc_client.f24 != 0) {
            iop_heap_bound = 0;
            break;
        }
        i = 0x100000;
        while (--i != -1) {
        }
    }
    return 0;
}
/* localdecomp:end func_00123B10 */
