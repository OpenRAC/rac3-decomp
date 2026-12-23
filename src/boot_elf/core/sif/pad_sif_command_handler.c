#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/pad_sif_command_handler.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef struct {
    u32 src;
    u32 dest;
    s32 size;
    s32 attr;
} SifDmaTransfer;
extern s32 sif_set_dma_syscall(SifDmaTransfer *, s32);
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
typedef struct { u8 pad[0x24]; s32 x24; } S_12AEA8;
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
extern S_12AEA8 cd_ncmd_client;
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
} Cd_12B1A8;
extern volatile s32 cd_scmd_semaphore;
extern s32 cd_debug_level;
extern s32 cd_scmd_current_command;
extern s32 cd_scmd_bind_state;
extern Cd_12B1A8 cd_scmd_client_0012B1A8;
extern char cd_scmd_sema_fail_format[];
extern char cd_scmd_bind_error_message[];
extern void cd_create_semaphores_0012B1A8(void);
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void kprintf_0012B1A8(const char *, ...);
extern s32 cd_scmd_sync(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630_0012B1A8(Cd_12B1A8 *, u32, s32);
typedef struct { u8 pad[0x24]; s32 x24; } S_12B5E8;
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
extern S_12B5E8 cd_disk_ready_client;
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
} Gs_12C4B0;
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
typedef struct { u8 b[0x14]; } E_12D678;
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
} Cd_12DA60;
extern int mc_command_semaphore;
extern int mc_completion_semaphore;
extern char mc_command_semaphore_name[];
extern char mc_completion_semaphore_name[];
extern char mc_bind_error_message[];
extern char mc_old_mcserv_message[];
extern char mc_old_mcman_message[];
extern Cd_12DA60 mc_client;
extern u8 mc_request[];
extern int mc_result_buffer_0012DA60[];
extern int create_sema_syscall();
extern int delete_sema_syscall();
extern int signal_sema_syscall();
extern int wait_sema_syscall();
extern int mc_sync();
extern int func_00121FE8_0012DA60();
extern s32 func_00122630(void *, s32, s32);
extern s32 func_00122810();
extern int kprintf();
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12DCA0;
typedef struct {
    s32 port;
    s32 slot;
    s32 mode;
    u8 padC[0x14 - 0xC];
    char name[0x400];
} McNameRequest;
extern Cd_12DCA0 mc_client_12DCA0;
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
extern Cd_12B1A8 mc_client_0012DEC0;
extern McSeekRequest mc_request_0012DEC0;
extern s32 mc_command_semaphore;
extern u8 mc_result_buffer[];
extern void mc_command_done(void);
extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);
typedef struct { u8 pad[0x24]; s32 x24; } C_12E050;
typedef struct {
    s32 x0;
    u8 pad4[0xC - 4];
    s32 xC;
    u8 pad10[0x18 - 0x10];
    void *x18;
    void *x1C;
} McReadRequest;
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void func_00121F38();
extern s32 func_00122810();
extern void mc_read_complete();
extern C_12E050 mc_client_0012E050;
extern McReadRequest mc_request_0012E050;
extern u8 mc_async_reply_buffer[];
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E168;
typedef struct {
    s32 fd;
    u8 pad4[0xC - 4];
    s32 rest;
    u8 pad10[0x14 - 0x10];
    u32 head;
    u8 *tail;
    u8 pad1C[0x20 - 0x1C];
    u8 data[16];
} McWriteRequest;
extern Cd_12E168 mc_client_12E168;
extern McWriteRequest mc_request_12E168;
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void flush_cache_syscall(s32);
extern s32 func_00122810();
extern void mc_command_done();
extern void wait_sema_syscall_0012E2E0(s32);
extern s32 mc_completion_semaphore;
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E400;
typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    void *f1C;
} McGetInfoRequest;
extern Cd_12E400 mc_client_0012E400;
extern McGetInfoRequest mc_request_0012E400;
extern u8 mc_async_reply_buffer[];
extern u8 mc_result_buffer[];
extern s32 *mc_info_type_out;
extern s32 *mc_info_free_out;
extern s32 *mc_info_format_out;
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void func_00121F38(void *, s32);
extern s32 func_00122810();
extern void mc_get_info_complete();
typedef struct {
    int port;
    int slot;
    int mode;
    int maxent;
    void *table;
    char name[0x400];
} McDirRequest;
extern McDirRequest mc_name_request_0012E580;
extern int poll_sema_syscall();
extern int func_0011BB58_0012E580();
extern void func_00121F38();
extern void mc_command_done();
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E6D8;
typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
} McPortSlotRequest;
extern Cd_12E6D8 mc_client_12E6D8;
extern McPortSlotRequest mc_request_12E6D8;
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern s32 func_00122810();
extern void mc_command_done();
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E7A8;
typedef struct {
    s32 port;
    s32 slot;
    s32 mode;
    u8 padC[0x14 - 0xC];
    char name[0x400];
} Rpc_12E7A8;
extern Cd_12E7A8 mc_client_12E7A8;
extern Rpc_12E7A8 mc_name_request_12E7A8;
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern char *func_0011BB58(char *, char *, s32);
extern s32 func_00122810();
extern void mc_command_done();
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E8D8;
typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
} Rpc_12E8D8;
extern Cd_12E8D8 mc_client_12E8D8;
extern Rpc_12E8D8 mc_request_12E8D8;
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern s32 func_00122810();
extern void mc_command_done();
extern s32 func_00122810();
extern s32 mtap_client[];
extern s32 mtap_packet[];
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x28 - 0x28];
} Cd_12EA38;
extern Cd_12EA38 mtap_client_short;
extern u8 mtap_shared_buffer[];
extern char mtap_bind_failed_message[];
extern char mtap_version_mismatch_message[];
extern char mtap_version_format[];
extern int mtap_get_module_version(void);
extern void debug_print_stub();
extern s32 mtap_set_buffer();
extern s32 func_0011A264();
extern u8 mtap_packet_short[];
extern u8 mtap_port_open_error_message[];
extern s32 mtap_packet_0012EBB8[];
extern u8 mtap_client_0012EBB8[];
extern u8 D_00151AC0_0012EBB8[];
extern s32 func_00122810();
extern s32 mtap_client[];
extern s32 mtap_packet[];
extern u8 mtap_module_version_error_message[];
extern void debug_print_stub();
typedef struct {
    u8 pad[0x24];
    s32 serve;
} Cd_12EC90;
extern s32 pad_library_active;
extern s32 pad_debug_enabled;
extern Cd_12EC90 pad_rpc_clients_0012EC90[];
extern char pad_version_mismatch_message[];
extern char pad_version_format[];
extern s32 sce_pad_get_module_version(void);
extern s32 pad_init_module(s32);

/* localdecomp:start func_0012EDD0 */
typedef struct PadSifCommandPacket {
    u8 pad0[0xC];
    s32 arg;
} PadSifCommandPacket;
extern s32 pad_callback;
extern void *pad_callback_gp;

/* Handler for the pad library's SIF command: calls the registered callback, if any, with the
   packet's argument, with the global pointer switched for the call. */
void pad_sif_command_handler(PadSifCommandPacket *packet) {
    void (*callback)(s32) = (void (*)(s32))pad_callback;

    if (callback != 0) {
        void *saved_gp = CpuLoadGp(&pad_callback_gp);
        callback(packet->arg);
        CpuSetGp(saved_gp);
    }
    CpuSync();
    CpuEnableInt();
}
/* localdecomp:end func_0012EDD0 */

/* localdecomp:start func_0012EE18 */
typedef struct { u8 pad[0x10]; s32 a, b, c; } Slot_0012EE18;
extern Slot_0012EE18 pad_port_slots_0012EE18[2][4];
typedef struct { s32 command, a, b, result; void *start; s32 mode; s32 pad[26]; } PadInitPacket;
extern s32 pad_rpc_buffer_0012EF10[];
extern u8 pad_rpc_clients_0012EF10[];
extern s32 D_00141564;
extern s32 pad_callback;
/* Clears the pad slot table, initializes the IOP pad module (RPC command 16) and registers
   `pad_sif_command_handler` as the SIF command handler. Returns the module's result, or 0 if the RPC call
   fails. */
s32 pad_init_module(s32 unused) {
    extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);
    extern s32 DIntr(void);
    extern s32 EIntr(void);
    extern void sif_add_cmd_handler();
    extern void pad_sif_command_handler();
    s32 i, interrupts_were_on;
    for (i = 0; i < 4; i++) {
        pad_port_slots_0012EE18[0][i].a = 0;
        pad_port_slots_0012EE18[0][i].c = 0;
        pad_port_slots_0012EE18[0][i].b = 0;
        pad_port_slots_0012EE18[1][i].a = 0;
        pad_port_slots_0012EE18[1][i].c = 0;
        pad_port_slots_0012EE18[1][i].b = 0;
    }
    ((PadInitPacket *)pad_rpc_buffer_0012EF10)->start = 0;
    ((PadInitPacket *)pad_rpc_buffer_0012EF10)->command = 16;
    ((PadInitPacket *)pad_rpc_buffer_0012EF10)->mode = D_00141564;
    if (func_00122810(pad_rpc_clients_0012EF10, 1, 0, (void *)pad_rpc_buffer_0012EF10, 128, (void *)pad_rpc_buffer_0012EF10, 128, 0, 0) < 0) return 0;
    pad_callback = 0;
    interrupts_were_on = DIntr();
    sif_add_cmd_handler(0x80000019, pad_sif_command_handler, 0);
    if (interrupts_were_on == 1) EIntr();
    return ((PadInitPacket *)pad_rpc_buffer_0012EF10)->result;
}
/* localdecomp:end func_0012EE18 */

/* localdecomp:start func_0012EF10 */
extern s32 pad_rpc_buffer_0012EF10[];
extern u8 pad_rpc_clients_0012EF10[];
extern s32 pad_library_active;
extern s32 sce_pad_set_callback(s32);
extern void sif_remove_cmd_handler(u32);
/* Shuts the pad library down: sends RPC command 0xF, removes the SIF command handler and, if the
   module reports 1, clears the library's active flag. Returns the module's result, or 0 if the
   RPC call fails. */
s32 sce_pad_shutdown_module(void) {
    s32 status;
    sce_pad_set_callback(0);
    pad_rpc_buffer_0012EF10[0] = 0xF;
    if (func_00122810(pad_rpc_clients_0012EF10, 1, 0, pad_rpc_buffer_0012EF10, 0x80, pad_rpc_buffer_0012EF10, 0x80, 0, 0) < 0) {
        return 0;
    }
    sif_remove_cmd_handler(0x80000019);
    status = pad_rpc_buffer_0012EF10[3];
    if (status == 1) {
        pad_library_active = 0;
    }
    return status;
}
/* localdecomp:end func_0012EF10 */

/* localdecomp:start func_0012EFA0 */
typedef struct { u32 f0; s32 *request; u8 *iop_buffer; s32 dma_id; u8 pad10[0xC]; } Slot_12EFA0;
typedef struct { Slot_12EFA0 s[4]; } Chan_12EFA0;
typedef struct { u32 src; u32 dest; s32 size; s32 attr; } Dma_12EFA0;
extern Chan_12EFA0 pad_port_slots_0012EFA0[];
extern s32 pad_debug_enabled;
extern char pad_dma_failed_message[];

/* Sends a pad slot's 32-byte request block to the IOP by DMA, bumping its sequence number and
   alternating between two IOP buffers. Returns 1 if queued, 0 if the previous transfer is still
   pending or the DMA cannot be started. */
s32 pad_send_request(s32 port, s32 slot) {
    extern s32 sif_dma_status_syscall(s32);
    extern void sync_dcache_range(void *, void *);
    extern s32 sif_set_dma_syscall();
    Dma_12EFA0 transfers[16];
    s32 *request;
    s32 sequence;
    s32 transfer_id;
    u8 *iop_dest;
    request = pad_port_slots_0012EFA0[port].s[slot].request;
    if (pad_port_slots_0012EFA0[port].s[slot].dma_id != 0) {
        if (sif_dma_status_syscall(pad_port_slots_0012EFA0[port].s[slot].dma_id) >= 0) {
            if (pad_debug_enabled != 0) {
                kprintf(pad_dma_failed_message);
            }
            return 0;
        }
    }
    sequence = *request + 1;
    iop_dest = pad_port_slots_0012EFA0[port].s[slot].iop_buffer;
    *request = sequence;
    iop_dest += (sequence & 1) << 5;
    sync_dcache_range(request, (u8 *)request + 0x1F);
    transfers[0].dest = (u32)iop_dest;
    transfers[0].src = (u32)request;
    transfers[0].size = 0x20;
    transfers[0].attr = 0;
    transfer_id = sif_set_dma_syscall(transfers, 1);
    if (transfer_id == 0) {
        if (pad_debug_enabled != 0) {
            kprintf(pad_dma_failed_message);
        }
        return 0;
    }
    pad_port_slots_0012EFA0[port].s[slot].dma_id = transfer_id;
    return 1;
}
/* localdecomp:end func_0012EFA0 */

/* localdecomp:start func_0012F0B8 */
typedef struct {
    u8 pad0[0x58];
    s32 x58;
    u8 pad5C[4];
    s32 x60;
    u8 pad64[3];
    u8 b67;
    u8 pad68[8];
    u8 b70;
    u8 b71;
    u8 pad72[0xE];
} PadData;
typedef struct {
    PadData *pad_area;       /* 0x00 the pad area (64-byte aligned, two Cmd_12F0B8) */
    void *request;              /* 0x04 this slot's entry in `pad_request_blocks` */
    void *iop_buffer;           /* 0x08 the IOP's buffer, from the RPC reply */
    s32 dma_id;
    s32 is_open;                    /* 0x10 open */
    u8 pad14[8];
} PadPortSlot;
typedef struct { PadPortSlot s[4]; } PadPort;
extern PadPort pad_port_slots[];
extern u8 pad_rpc_clients[];
extern s32 pad_request_blocks[][4][8];
extern s32 pad_rpc_buffer[];
extern s32 pad_debug_enabled;
extern char pad_unaligned_buffer_message[];
extern char pad_already_open_message[];
/* libpad's port open, like ps2sdk's padPortOpen; the RPC reply's buffer is read as a pointer
   (*(void **)&req[5]), and the slot's fields are pointers: their alias sets order the tail's stores. */
s32 sce_pad_port_open(s32 port, s32 slot, PadData *pad_area) {
    s32 i;
    PadData *data;
    s32 *packet;
    s32 *request;
    if ((u32)pad_area & 0x3F) {
        if (pad_debug_enabled != 0) {
            kprintf(pad_unaligned_buffer_message, pad_area);
        }
        return 0;
    }
    if (pad_port_slots[port].s[slot].is_open == 1) {
        if (pad_debug_enabled != 0) {
            kprintf(pad_already_open_message, port, slot);
        }
        return 0;
    }
    data = pad_area;
    for (i = 0; i < 2; i++) {
        data->x58 = 0;
        data->b70 = 5;
        data->b71 = 2;
        data->b67 = 0;
        func_0011A264(data, 0xFF, 0x20);
        data->x60 = 0;
        data++;
    }
    packet = pad_rpc_buffer;
    packet[0] = 1;
    packet[1] = port;
    packet[2] = slot;
    packet[4] = (s32)pad_area;
    if (func_00122810(pad_rpc_clients, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        return 0;
    }
    request = pad_request_blocks[port][slot];
    pad_port_slots[port].s[slot].is_open = 1;
    pad_port_slots[port].s[slot].pad_area = pad_area;
    pad_port_slots[port].s[slot].iop_buffer = *(void **)&packet[5];
    pad_port_slots[port].s[slot].request = request;
    *request = 0;
    pad_port_slots[port].s[slot].dma_id = 0;
    return packet[3];
}
/* localdecomp:end func_0012F0B8 */
