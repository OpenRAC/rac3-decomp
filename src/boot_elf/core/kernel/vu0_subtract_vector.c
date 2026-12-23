#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/vu0_subtract_vector.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
extern void func_00121FE8_0012B800();
extern void func_00121F38();
extern void cd_create_semaphores();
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
extern s32 sceClose(s32);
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
extern void kprintf_0012C820(char *, ...);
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
extern int mc_sync();
extern void func_00121FE8_0012DA60();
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
typedef struct { u8 pad[0x24]; s32 x24; } McReadClientView;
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
extern McReadClientView mc_client_0012E050;
extern McReadRequest mc_request_0012E050;
extern u8 mc_async_reply_buffer[];
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
typedef struct {
    u8 pad0[0x24];
    s32 server;
} McWriteClientView;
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
extern void wait_sema_syscall_0012E2E0(s32);
extern s32 mc_completion_semaphore;
typedef struct {
    u8 pad0[0x24];
    s32 server;
} McGetInfoClientView;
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
extern McGetInfoClientView mc_client_0012E400;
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
} McPortSlotClientView;
typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
} McPortSlotRequest;
extern McPortSlotClientView mc_client_12E6D8;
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
} McDeleteClientView;
typedef struct {
    s32 port;
    s32 slot;
    s32 mode;
    u8 padC[0x14 - 0xC];
    char name[0x400];
} McDeleteRequest;
extern McDeleteClientView mc_client_12E7A8;
extern McDeleteRequest mc_name_request_12E7A8;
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
} McUnformatClientView;
typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
} McUnformatRequest;
extern McUnformatClientView mc_client_12E8D8;
extern McUnformatRequest mc_request_12E8D8;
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
} MtapRpcClient;
extern MtapRpcClient mtap_client_short;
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
} PadRpcClient;
extern s32 pad_library_active;
extern s32 pad_debug_enabled;
extern PadRpcClient pad_rpc_clients_0012EC90[];
extern char pad_version_mismatch_message[];
extern char pad_version_format[];
extern s32 sce_pad_get_module_version(void);
extern s32 pad_init_module(s32);
typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} PadDmaData;
typedef struct {
    PadDmaData *area;
    u8 pad4[0x1C - 4];
} PadPortState;
extern PadPortState pad_port_slots[2][4];
extern s32 DIntr(void);
extern s32 EIntr(void);
extern void dcache_writeback_aligned_range(void *, void *);
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadPortOpenState;
extern PadPortOpenState pad_port_slots_0012F470[2][4];
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadRequestSlot;
extern PadRequestSlot pad_port_slots_12F4F0[2][4];
extern s32 DIntr(void);
extern s32 EIntr(void);
extern PadDmaData *sce_pad_get_dma_data(s32, s32, PadDmaData *);
extern void sync_dcache_range(void *, void *);
typedef struct {
    u8 pad[0x30];
    u8 act[8][4];
    u8 pad50[0x14];
    u8 x64;
    u8 pad65[5];
    u8 x6A;
    u8 pad6B[7];
    u8 x72;
    u8 pad73[0xD];
} PadActuatorData;
typedef struct {
    u8 pad[0x10];
    s32 x10;
    u8 pad2[0x8];
} PadActuatorSlot;
extern PadActuatorSlot pad_port_slots_0012F608[][4];
extern void *sce_pad_get_dma_data_0012F608(s32, s32, void *);
typedef struct {
    u8 pad[0x10];
    s32 x10;
    u8 pad2[0x8];
} PadModeSlot;
typedef struct {
    u8 pad[0x50];
    u16 act[0xA];
    u8 x64;
    u8 x65;
    u8 pad66[2];
    u8 x68;
    u8 x69;
    u8 pad6A[7];
    u8 x71;
    u8 x72;
    u8 pad73[0xD];
} PadData;
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    u8 pad18[0x80 - 0x18];
} PadModeRequest;
extern PadModeRequest pad_rpc_buffer;
extern u8 pad_rpc_clients[];
extern s32 sce_pad_set_req_state_0012F860(int port, int slot, int n);
typedef struct { u8 pad0[4]; s32 x4; s32 x8; u8 act[6]; } PadSendBuffer;
typedef struct { u8 pad0[4]; PadSendBuffer *x4; u8 pad8[0x1C - 8]; } PadSendSlot;
extern void *sce_pad_get_dma_data_0012F918(s32, s32, u8 *);
extern s32 pad_send_request(s32, s32);
extern PadSendSlot pad_port_slots_0012F918[][4];
typedef struct {
    s32 cmd;
    s32 port;
    s32 slot;
    u8 data[8];
    s32 result;
    u8 pad18[0x80 - 0x18];
} PadActAlignRequest;
extern PadActAlignRequest pad_rpc_buffer_0012F9E0;
extern u8 pad_rpc_clients[];
extern s32 func_00122810();
extern s32 sce_pad_set_req_state_0012F9E0(s32, s32, s32);
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadPressureSlot;
extern PadPressureSlot pad_port_slots_12FAB8[2][4];
extern PadDmaData *sce_pad_get_dma_data(s32, s32, PadDmaData *);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; } PadButtonMaskRequest;
extern s32 func_00122810();
extern s32 sce_pad_set_req_state_0012FB68(s32, s32, s32);
extern PadButtonMaskRequest pad_rpc_buffer_0012FB68;
extern u8 pad_rpc_clients[];
extern s32 pad_rpc_buffer_0012FCE8[];
extern u8 pad_rpc_clients_0012FCE8[];
typedef struct {
    s32 x0;
    s32 x4;
} PadSetCallbackPacket;
extern s32 pad_callback;
extern PadSetCallbackPacket pad_rpc_buffer_0012FD50;
extern void *pad_callback_gp;
extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 DIntr(void);
extern s32 EIntr(void);

/* localdecomp:start func_0012FE78 */
/* VU0 routine that writes the unit vector of the xyz of the vector at a1 to a0, with w set to 0.
   It takes its arguments straight from the registers. */
void vu0_normalize_vector(void) {
    __asm__ __volatile__(
        "sqc2 $vf9, 0($4)\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "sqc2 $vf6, 0($4)\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "lqc2 $vf4, 0($5)\n"
        "vmul.xyz $vf5, $vf4, $vf4\n"
        "vaddy.x $vf5, $vf5, $vf5y\n"
        "vaddz.x $vf5, $vf5, $vf5z\n"
        "vsqrt Q, $vf5x\n"
        "vwaitq\n"
        "vaddq.x $vf5, $vf0, Q\n"
        "vnop\n"
        "vnop\n"
        "vdiv Q, $vf0w, $vf5x\n"
        "vsub.xyzw $vf6, $vf0, $vf0\n"
        "vwaitq\n"
        "vmulq.xyz $vf6, $vf4, Q\n"
        "sqc2 $vf6, 0($4)\n"
    );
}
/* localdecomp:end func_0012FE78 */

/* localdecomp:start func_0012FED8 */
/* VU0 routine that stores lhs - rhs, all four components, at out. On the way it also overwrites
   the quadword at out+0x30 with whatever VF4 held on entry. */
void vu0_subtract_vector(void *out, void *lhs, void *rhs) {
    __asm__ __volatile__(
        "sq $11, 0x30($4)\n"
        "nop\n"
        "sqc2 $vf4, 0x30($4)\n"
        "nop\n"
        "sqc2 $vf6, 0($4)\n"
        "nop\n"
        "lqc2 $vf4, 0($5)\n"
        "lqc2 $vf5, 0($6)\n"
        "vsub.xyzw $vf6, $vf4, $vf5\n"
        "sqc2 $vf6, 0($4)\n"
        : : "r"(out), "r"(lhs), "r"(rhs) : "memory", "$11");
}
/* localdecomp:end func_0012FED8 */

/* localdecomp:start func_0012FF08 */
/* VU0 routine that stores the vector at in multiplied by scale, all four components, at out. */
void vu0_scale_vector_core(void *out, void *in, f32 scale) {
    __asm__ __volatile__(
        "sqc2 $vf6, 0($4)\n"
        "nop\n"
        "lqc2 $vf4, 0($5)\n"
        "mfc1 $8, $f12\n"
        "qmtc2.ni $8, $vf5\n"
        "vmulx.xyzw $vf6, $vf4, $vf5x\n"
        "sqc2 $vf6, 0($4)\n"
    );
}
/* localdecomp:end func_0012FF08 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012FF28);

/* localdecomp:start func_0012FF40 */
/* Writes the 4x4 identity matrix to the 64 bytes at matrix. */
void func_0012FF40(void *matrix) {
    __asm__ __volatile__(
        "vsub.xyzw $vf4, $vf0, $vf0\n"
        "vadd.w $vf4, $vf4, $vf0\n"
        "vmr32.xyzw $vf5, $vf4\n"
        "vmr32.xyzw $vf6, $vf5\n"
        "vmr32.xyzw $vf7, $vf6\n"
        "sqc2 $vf4, 0x30($4)\n"
        "sqc2 $vf5, 0x20($4)\n"
        "sqc2 $vf6, 0x10($4)\n"
        "sqc2 $vf7, 0x0($4)\n"
    );
}
/* localdecomp:end func_0012FF40 */

ASM_FUNC("asm/boot_elf/handwritten", func_0012FF68);
