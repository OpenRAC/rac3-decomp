#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/gs/sce_gs_set_def_load_image.h"
#include "cpu.h"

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

/* localdecomp:start func_0012C9A0 */
typedef int Q_12C9A0 __attribute__((mode(TI)));
typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs0 : 4;
    unsigned long regs1 : 60;
} GsGifTag;
typedef struct {
    GsGifTag tag0;
    long bitbltbuf;
    long bitbltbufaddr;
    long trxpos;
    long trxposaddr;
    long trxreg;
    long trxregaddr;
    long trxdir;
    long trxdiraddr;
    GsGifTag tag1;
} GsLoadImagePacket;
extern char gs_load_image_too_big_message[];
/* Builds the GIF packet that uploads a w by h image to GS memory at buffer dbp, position (x, y).
   Returns 6, the register count, or 0 if the image is too big for one transfer. */
int sceGsSetDefLoadImage(GsLoadImagePacket *load, short dbp, short dbw, short dpsm, short x, short y, short w, short h) {
    extern int kprintf();
    int qwc;
    qwc = 0;
    switch (dpsm) {
    case 0:
    case 0x30:
        qwc = (w * h) >> 2;
        break;
    case 1:
    case 0x31:
        qwc = (w * h * 3) >> 4;
        break;
    case 2:
    case 10:
    case 0x32:
    case 0x3A:
        qwc = (w * h) >> 3;
        break;
    case 0x13:
    case 0x1B:
        qwc = (w * h) >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        qwc = (w * h) >> 5;
        break;
    }
    if (qwc > 0x7FFF) {
        kprintf(gs_load_image_too_big_message);
        return 0;
    }
    *(Q_12C9A0 *)&load->tag1 = 0;
    *(Q_12C9A0 *)&load->tag0 = 0;
    load->tag1.nloop = qwc;
    load->tag0.nloop = 4;
    load->tag0.nreg = 1;
    load->tag0.regs0 = 0xE;
    load->bitbltbuf = ((long)dbp << 32) | ((long)dbw << 48) | ((long)dpsm << 56);
    load->bitbltbufaddr = 0x50;
    load->trxpos = ((long)x << 32) | ((long)y << 48);
    load->trxposaddr = 0x51;
    load->trxreg = (long)w | ((long)h << 32);
    load->trxregaddr = 0x52;
    load->trxdir = 0;
    load->trxdiraddr = 0x53;
    load->tag1.eop = 1;
    load->tag1.flg = 2;
    CpuSync();
    return 6;
}
/* localdecomp:end func_0012C9A0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012CB84);

/* localdecomp:start func_0012CB88 */
typedef struct {
    u32 vifcode[4];
    GsGifTag tag;
    long bitbltbuf;
    long bitbltbufaddr;
    long trxpos;
    long trxposaddr;
    long trxreg;
    long trxregaddr;
    long finish;
    long finishaddr;
    long trxdir;
    long trxdiraddr;
} GsStoreImagePacket;

/* Builds the packet that copies a w by h rectangle of GS memory back to main memory, from buffer
   sbp at position (x, y). Returns 7, the register count. */
int sceGsSetDefStoreImage(GsStoreImagePacket *store, short sbp, short sbw, short spsm, short x, short y, short w, short h)
{
    store->vifcode[0] = 0;
    store->finish = 0;
    store->vifcode[1] = 0x06008000;
    store->vifcode[2] = 0x13000000;
    store->vifcode[3] = 0x50000006;
    *(Q_12C9A0 *)&store->tag = 0;
    store->tag.nloop = 5;
    store->tag.eop = 1;
    store->tag.nreg = 1;
    store->tag.regs0 = 0xE;
    store->bitbltbuf = (long)sbp | ((long)sbw << 16) | ((long)spsm << 24);
    store->bitbltbufaddr = 0x50;
    store->trxpos = (long)x | ((long)y << 16);
    store->trxposaddr = 0x51;
    store->trxreg = (long)w | ((long)h << 32);
    store->trxregaddr = 0x52;
    store->finishaddr = 0x61;
    store->trxdir = 1;
    store->trxdiraddr = 0x53;
    CpuSync();
    return 7;
}
/* localdecomp:end func_0012CB88 */
