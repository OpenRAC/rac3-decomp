#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/mc_read.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int mc_sync();
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 sce_cd_sync_s(s32);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 cd_user_callback;
extern void *cd_callback_gp;
extern volatile int cd_callback_thread;
extern volatile int cdvd_callback_semaphore;
extern volatile int cd_ncmd_semaphore;
extern volatile int cdvd_busy;
extern volatile int cd_completed_command;
extern volatile int cd_callback_command;
extern int cd_user_callback;
extern void interrupt_signal_sema_syscall(s32);
#include "structs/kernel_semaphore_params.h"
extern volatile int cdvd_callback_semaphore;
extern volatile int cd_ncmd_semaphore;
extern volatile int cd_scmd_semaphore;
extern volatile int cd_rcmd_semaphore;
extern volatile int cdvd_busy;
extern char cd_ncmd_semaphore_name[];
extern char cd_scmd_semaphore_name[];
extern char cd_rcmd_semaphore_name[];
extern char cd_callback_semaphore_name[];
extern int create_sema_syscall();
extern s32 cd_init_in_progress[];
extern s32 cd_poweroff_handler_installed[];
extern void cd_poweroff_handler(void);
extern void sif_add_cmd_handler();
extern s32 DIntr(void);
extern s32 EIntr(void);
typedef struct { u8 pad[0x24]; s32 x24; } CdNcmdClient;
extern void cd_create_semaphores_0012AEA8(void);
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void kprintf_0012AEA8();
extern s32 sce_cd_sync_s(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern volatile s32 cd_ncmd_semaphore;
extern s32 cd_debug_level;
extern s32 cd_ncmd_current_command;
extern s32 cd_ncmd_bind_state;
extern CdNcmdClient cd_ncmd_client;
extern char cd_ncmd_sema_fail_format[];
extern char cd_ncmd_bind_error_message[];
extern u8 cd_ncmd_reply[];
extern s32 cd_debug_level_0012B138[];
extern u8 cd_scmd_client_0012B138[];
extern char D_00151408_0012B138[];
extern s32 func_00122A10(void *);
extern s32 kernel_delay_thread(s32);
extern void kprintf_0012B1A8(const char *, ...);
typedef struct {
    u8 pad[0x24];
    s32 serve;
} CdScmdClientView;
extern volatile s32 cd_scmd_semaphore;
extern s32 cd_debug_level;
extern s32 cd_scmd_current_command;
extern s32 cd_scmd_bind_state;
extern CdScmdClientView cd_scmd_client_0012B1A8;
extern char cd_scmd_sema_fail_format[];
extern char cd_scmd_bind_error_message[];
extern void cd_create_semaphores_0012B1A8(void);
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void kprintf_0012B1A8(const char *, ...);
extern s32 cd_scmd_sync(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630_0012B1A8(CdScmdClientView *, u32, s32);
typedef struct { u8 pad[0x24]; s32 x24; } CdDiskReadyClient;
extern s32 cd_scmd_sync(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern void kprintf_0012B5E8();
extern void func_00121F38();
extern s32 func_00122810();
extern s32 DIntr(void);
extern void EIntr_0012B5E8(void);
extern void cd_create_semaphores_0012B5E8(void);
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern s32 cd_debug_level;
extern volatile s32 cd_scmd_semaphore;
extern s32 cd_old_disk_ready_used;
extern s32 cd_disk_ready_bind_state;
extern CdDiskReadyClient cd_disk_ready_client;
extern s32 cd_disk_ready_mode;
extern s32 cd_scmd_receive_buffer_0012B5E8[];
extern char cd_old_disk_ready_message[];
extern char cd_disk_ready_bind_error_message[];
extern char cd_disk_ready_ended_message[];
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x40 - 0x28];
} SifRpcClient;
extern int cd_debug_level;
extern volatile int cd_rcmd_semaphore;
extern int cd_old_disk_ready_used;
extern int cd_disk_ready_bind_state;
extern char cd_disk_ready_bind_error_message[];
extern char cd_disk_ready_ended_message[];
extern char cd_new_disk_ready_message[];
extern SifRpcClient cd_disk_ready_client_0012B800;
extern int cd_disk_ready_mode;
extern int cd_disk_ready_reply[];
extern int kprintf();
extern int signal_sema_syscall();
extern int poll_sema_syscall();
extern int func_00121FE8_0012B800();
extern void func_00121F38();
extern int cd_create_semaphores();
extern int sce_cd_disk_ready();
extern int DIntr();
extern int EIntr_0012B800();
extern s32 func_00122630(void *, s32, s32);
extern s32 func_00122810();
extern s32 cd_scmd_receive_buffer_0012BC00[];
extern u8 cd_scmd_client_0012BC00[];
extern s32 cd_scmd_semaphore_0012BC00[];
extern volatile int cd_completed_command;
extern u8 cd_scmd_client[];
extern int cd_scmd_receive_buffer_0012BC98[];
extern int cd_scmd_precheck(int n);
extern s32 cd_scmd_send_buffer;
extern s32 cd_mmode_command;
extern s32 cd_mmode_send_size;
extern s32 cd_mmode_receive_size;
extern u8 cd_scmd_receive_buffer[];
extern u8 cd_scmd_client[];
extern s32 cd_scmd_semaphore_0012BD50;
extern s32 cd_scmd_precheck(s32);
extern void func_00121F38(void *, s32);
extern s32 func_00122810();
extern s32 signal_sema_syscall(s32);
typedef struct {
    u8 b[8];
} CdClock;
extern u8 cd_scmd_receive_buffer[];
extern s32 cd_scmd_semaphore_0012BE28;
extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);
typedef struct {
    s16 inter;
    s16 omode;
    s16 ffmode;
    u16 version;
    int vsc;
    int vscid;
} GsGParam;
GsGParam *sce_gs_get_gparam_0012BEE8(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
extern u8 gs_gparam[];
extern s32 sceOpen(void *, s32);
extern s32 sceRead(s32, void *, s32);
extern void sceClose(s32);
extern s32 libc_atoi(void *);
extern u8 rom_version_path[];
typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
} GsDispEnv;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} GsGParamHead;
extern void *sce_gs_get_gparam(void);
extern void *sce_gs_get_gparam(void);
typedef struct {
    u64 ATE : 1;
    u64 pad : 63;
} GsFlagRegister;
typedef struct {
    u64 frame1;
    u64 frame1addr;
    u64 zbuf1;
    u64 zbuf1addr;
    u64 xyoffset1;
    u64 xyoffset1addr;
    u64 scissor1;
    u64 scissor1addr;
    GsFlagRegister prmodecont;
    u64 prmodecontaddr;
    GsFlagRegister colclamp;
    u64 colclampaddr;
    GsFlagRegister dthe;
    u64 dtheaddr;
    u64 test1;
    u64 test1addr;
} GsDrawEnv;
short sceGszbufaddr(short psm, short w, short h);
extern char gs_put_draw_env_timeout_message[];
extern s32 kprintf_0012C820(char *, ...);
extern long wait_vblank_csr();
extern void wait_vblank_start();
extern int kprintf();
extern char gs_load_image_timeout_message[];
extern void *sce_gs_get_gparam(void);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);
extern s32 add_intc_handler_syscall();
extern void unmask_interrupt_boot();
extern s32 dma_channel_registers[];
typedef struct { u8 b[0x14]; } DmaEnvBuffer;
extern void dma_memclr(void *, s32);
extern s32 sceDmaPutEnv(void *);
extern s32 dma_channel_used[];
typedef struct {
    u8 sts;
    u8 std;
    u8 mfd;
    u8 rcyc;
    u16 express;
    u16 notify;
    u16 sqwc;
    u16 tqwc;
    void *rbadr;
    u32 rbmsk;
} DmaEnv;
extern u8 dma_sts_control_bits[];
extern u8 dma_std_control_bits[];
extern u8 dma_mfd_control_bits[];
extern DmaEnv dma_env_copy;
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} McSemaphoreParams;
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x80 - 0x28];
} McRpcClient;
extern int mc_command_semaphore;
extern int mc_completion_semaphore;
extern char mc_command_semaphore_name[];
extern char mc_completion_semaphore_name[];
extern char mc_bind_error_message[];
extern char mc_old_mcserv_message[];
extern char mc_old_mcman_message[];
extern McRpcClient mc_client;
extern u8 mc_request[];
extern int mc_result_buffer_0012DA60[];
extern int create_sema_syscall();
extern int delete_sema_syscall();
extern int signal_sema_syscall();
extern int wait_sema_syscall();
extern int func_00121FE8_0012DA60();
extern s32 func_00122630(void *, s32, s32);
extern s32 func_00122810();
extern int kprintf();
typedef struct {
    u8 pad0[0x24];
    s32 server;
} McCardRpcClientView;
typedef struct {
    s32 port;
    s32 slot;
    s32 mode;
    u8 padC[0x14 - 0xC];
    char name[0x400];
} McNameRequest;
extern McCardRpcClientView mc_client_12DCA0;
extern McNameRequest mc_name_request;
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern char *func_0011BB58(char *, char *, s32);
extern s32 func_00122810();
extern void mc_command_done();
extern s32 func_0012DCA0();
extern s32 mc_pending_command[];
extern void mc_command_done();
typedef struct {
    s32 x0;
    u8 pad4[0xC];
    s32 x10;
    s32 x14;
    u8 pad18[0x18];
} McSeekRequest;
extern CdScmdClientView mc_client_0012DEC0;
extern McSeekRequest mc_request_0012DEC0;
extern s32 mc_command_semaphore;
extern u8 mc_result_buffer[];
extern void mc_command_done(void);
extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start func_0012E050 */
/* libmc: asynchronous memory card RPC (function 5); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 server; } McReadClientView;
typedef struct {
    s32 fd;
    u8 pad4[0xC - 4];
    s32 size;
    u8 pad10[0x18 - 0x10];
    void *buf;
    void *reply;
} McReadRequest;

extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void func_00121F38();
extern s32 func_00122810();
extern void mc_read_complete();
extern McReadClientView mc_client_0012E050;
extern McReadRequest mc_request_0012E050;
extern u8 mc_async_reply_buffer[];
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;

/* Starts an asynchronous read of size bytes from a memory card file into buf; `mc_read_complete`
   finishes the copy when the reply arrives. Returns 0 if sent, -100, -200 or -91 on failure. */
s32 func_0012E050(s32 fd, void *buf, s32 size) {
    if (mc_client_0012E050.server == 0) {
        return -100;
    }
    if (poll_sema_syscall(mc_command_semaphore) < 0) {
        return -200;
    }
    mc_request_0012E050.fd = fd;
    mc_request_0012E050.buf = buf;
    mc_request_0012E050.size = size;
    mc_request_0012E050.reply = mc_async_reply_buffer;
    func_00121F38(buf, size);
    func_00121F38(mc_async_reply_buffer, 0xC0);
    if (func_00122810(&mc_client_0012E050, 5, 1, &mc_request_0012E050, 0x30, mc_result_buffer, 4, mc_read_complete, mc_async_reply_buffer) != 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 5;
    return 0;
}
/* localdecomp:end func_0012E050 */

/* localdecomp:start func_0012E168 */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} McWriteClientView;

typedef struct {
    s32 fd;
    u8 pad4[0xC - 4];
    s32 tail_size;
    u8 pad10[0x14 - 0x10];
    u32 head_size;
    u8 *tail_addr;
    u8 pad1C[0x20 - 0x1C];
    u8 head_bytes[16];
} McWriteRequest;

extern McWriteClientView mc_client_12E168;
extern McWriteRequest mc_request_12E168;
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void flush_cache_syscall(s32);
extern s32 func_00122810();
extern void mc_command_done();

/* Starts an asynchronous write of size bytes from buf to a memory card file. The bytes before
   the first 16-byte boundary (or the whole write, if 16 bytes or fewer) travel inside the
   request; the rest is sent by address. Returns 0 if sent, -100, -200 or -91 on failure. */
s32 func_0012E168(s32 fd, u8 *buf, s32 size)
{
    u32 i;
    s32 head_size;

    if (mc_client_12E168.server == 0) {
        return -100;
    }
    if (poll_sema_syscall(mc_command_semaphore) < 0) {
        return -200;
    }
    mc_request_12E168.fd = fd;
    if (size < 0x11) {
        mc_request_12E168.head_size = size;
        mc_request_12E168.tail_size = 0;
        mc_request_12E168.tail_addr = 0;
    } else {
        {
            u8 *before_buf = buf - 0x10;
            head_size = (u8 *)((u32)(buf - 1) & ~0xF) - before_buf;
        }
        mc_request_12E168.head_size = head_size;
        mc_request_12E168.tail_size = size - head_size;
        mc_request_12E168.tail_addr = buf + head_size;
    }
    for (i = 0; i < mc_request_12E168.head_size; i++) {
        mc_request_12E168.head_bytes[i] = buf[i];
    }
    flush_cache_syscall(0);
    if (func_00122810(&mc_client_12E168, 6, 1, &mc_request_12E168, 0x30, mc_result_buffer, 4, mc_command_done, 0) != 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 6;
    return 0;
}
/* localdecomp:end func_0012E168 */

/* localdecomp:start func_0012E2E0 */
/* libmc: wait for or poll the pending memory card command (sceMcSync-style); 2.9-ee-991111 */
extern void wait_sema_syscall_0012E2E0(s32);
extern s32 mc_completion_semaphore;

/* Waits for (mode 0) or polls (other modes) the pending memory card command. Stores the command
   number in cmd and, once finished, its result. Returns 1 when finished, 0 while still running
   and -1 if nothing is pending. */
s32 mc_sync(s32 mode, s32 *cmd, s32 *result) {
    s32 busy;

    if (mc_pending_command[0] == 0) {
        return -1;
    }
    busy = 0;
    if (poll_sema_syscall(mc_completion_semaphore) < 0) {
        busy = 1;
    }
    if (mode == 0 && busy) {
        wait_sema_syscall_0012E2E0(mc_completion_semaphore);
        busy = 0;
    }
    /* From here on the flag means the command has finished. */
    busy = !busy;
    if (cmd != 0) {
        *cmd = mc_pending_command[0];
    }
    if (busy != 0) {
        mc_pending_command[0] = 0;
        if (result != 0) {
            *result = *(s32 *)mc_result_buffer;
        }
        signal_sema_syscall(mc_command_semaphore);
    }
    return busy;
}
/* localdecomp:end func_0012E2E0 */
