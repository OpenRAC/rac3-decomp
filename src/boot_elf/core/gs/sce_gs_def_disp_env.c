#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/gs/sce_gs_def_disp_env.h"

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
GsGParam *sce_gs_get_gparam(void);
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

ASM_FUNC("asm/boot_elf/handwritten", func_0012C128);

/* localdecomp:start func_0012C138 */
/* libgraph sceGsSetDefDispEnv (graph003.o), as rac1-decomp and rac2-decomp have it */
typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
} SceGsDispEnv;
extern char sce_gs_disp_env_mode_error[];

/* Fills disp with the default display registers for a w by h frame buffer of pixel format psm,
   shifted by dx and dy, according to the current video mode (2 is NTSC, 3 is PAL, 0x50 is 480p).
   Prints an error for any other mode. */
void sceGsDefDispEnv(SceGsDispEnv *disp, s16 psm, s16 w, s16 h, s16 dx, s16 dy) {
    extern s32 checkModelVersion(void);
    extern void gs_get_display_offsets_syscall(s32, s32 *, s32 *, s32 *, s32 *);
    GsGParam *gparam;
    int offset_x, offset_y, offset_x2, offset_y2;
    int mode;
    short omode;
    unsigned short interlace;

    gparam = sce_gs_get_gparam();
    if (gparam->omode != 2 && gparam->omode != 3 && checkModelVersion() != 0) {
        gs_get_display_offsets_syscall(gparam->omode, &offset_x, &offset_y, &offset_x2, &offset_y2);
    } else {
        offset_y2 = 0;
        offset_x2 = 0;
        offset_y = 0;
        offset_x = 0;
    }
    interlace = gparam->inter;
    disp->pmode = 0x66;
    if (gparam->inter != 0) {
        if (gparam->ffmode != 0) {
            disp->smode2 = 3;
        } else {
            disp->smode2 = 1;
        }
    } else {
        disp->smode2 = 2;
    }
    disp->dispfb = ((unsigned long)(psm & 0xF) << 15) | ((unsigned long)(((w + 63) >> 6) & 0x3F) << 9);
    omode = gparam->omode;
    if (omode == 2) {
        if ((short)interlace == 1) {
            int mag_h = (w + 2559) / w;
            unsigned long display_x = (unsigned long)offset_x + 636;
            disp->display =
                ((((unsigned long)(mag_h - 1) << 23) |
                  (((dx * mag_h + display_x) & 0xFFF) | ((unsigned long)(gparam->ffmode ? (h << 1) - 1 : h - 1) << 44))) |
                 (((unsigned long)(dy + offset_y + 50) & 0xFFF) << 12)) |
                ((unsigned long)(mag_h * w - 1) << 32);
        } else {
            int mag_h = (w + 2559) / w;
            unsigned long display_x = (unsigned long)offset_x + 636;
            mag_h = (w + 2559) / w;
            disp->display = ((((unsigned long)((w + 2559) / w - 1) << 23) |
                              (((dx * ((w + 2559) / w) + display_x) & 0xFFF) | ((unsigned long)(h - 1) << 44))) |
                             (((unsigned long)(dy + offset_y + 25) & 0xFFF) << 12)) |
                            ((unsigned long)((w + 2559) / w * w - 1) << 32);
        }
    } else if (omode == 3) {
        if ((short)interlace == 1) {
            int mag_h = (w + 2559) / w;
            unsigned long display_x = (unsigned long)offset_x + 656;
            disp->display =
                ((((unsigned long)(mag_h - 1) << 23) |
                  (((dx * mag_h + display_x) & 0xFFF) | ((unsigned long)(gparam->ffmode ? (h << 1) - 1 : h - 1) << 44))) |
                 (((unsigned long)(dy + offset_y + 72) & 0xFFF) << 12)) |
                ((unsigned long)(mag_h * w - 1) << 32);
        } else {
            int mag_h = (w + 2559) / w;
            unsigned long display_x = (unsigned long)offset_x + 656;
            mag_h = (w + 2559) / w;
            disp->display = ((((unsigned long)((w + 2559) / w - 1) << 23) |
                              (((dx * ((w + 2559) / w) + display_x) & 0xFFF) | ((unsigned long)(h - 1) << 44))) |
                             (((unsigned long)(dy + offset_y + 36) & 0xFFF) << 12)) |
                            ((unsigned long)((w + 2559) / w * w - 1) << 32);
        }
    } else if (omode == 0x50) {
        unsigned long display_x = (unsigned long)(dx * 2) + 232;
        disp->display =
            ((((unsigned long)(h - 1) << 44) | ((((720 - w) / 2 * 2 + (unsigned long)offset_x + display_x) & 0xFFF) | 0x800000)) |
             (((unsigned long)(dy + offset_y + 35) & 0xFFF) << 12)) |
            ((unsigned long)(w * 2 - 1) << 32);
    } else {
        kprintf(sce_gs_disp_env_mode_error);
    }
    disp->bgcolor = 0;
}
/* localdecomp:end func_0012C138 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0012C4AC);
