#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/gs/sce_gs_def_disp_env.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/gs_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern int kprintf();
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);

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
