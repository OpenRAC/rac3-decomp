#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/gs/sce_gs_reset_graph.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/gs_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 signal_sema_syscall(s32);
extern s32 sif_call_rpc();
extern int signal_sema_syscall();
extern u8 cd_scmd_client[];
extern int cd_scmd_precheck(int n);
extern u8 cd_scmd_receive_buffer[];
extern s32 cd_scmd_precheck(s32);

/* localdecomp:start func_0012BE28 */

extern s32 cd_scmd_semaphore;
extern s32 sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* Reads the console's real-time clock into clock (8 bytes). Returns the drive's result, or 0 if
   the request could not be sent. */
s32 boot_sce_cd_read_clock(CdClock *clock) {
    s32 result;

    if (cd_scmd_precheck(0xF) == 0) {
        return 0;
    }
    if (sif_call_rpc(&cd_scmd_client, 1, 0, 0, 0, cd_scmd_receive_buffer, 0x10, 0, 0) < 0) {
        signal_sema_syscall(cd_scmd_semaphore);
        return 0;
    }
    *clock = *(CdClock *)((u32)(cd_scmd_receive_buffer + 4) | 0x20000000);
    result = *(s32 *)((u32)cd_scmd_receive_buffer | 0x20000000);
    signal_sema_syscall(cd_scmd_semaphore);
    return result;
}
/* localdecomp:end func_0012BE28 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0012BEE4);

/* localdecomp:start func_0012BEE8 */
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);

/* Resets or reconfigures the graphics synthesizer. Mode 0 resets the GS, stores the video
   settings, removes any VSync callback and sets up the video output; mode 1 only flushes the GS;
   mode 5 changes the video settings without a reset. */
void sceGsResetGraph(short mode, short inter, short omode, short ffmode)
{
    GsGParam *gparam;

    switch (mode) {
    case 0:
        gparam = sce_gs_get_gparam();
        *(volatile u64 *)0x12001000 = 0x200;
        gparam->inter = inter;
        gparam->omode = omode;
        gparam->version = (*(volatile u64 *)0x12001000 >> 16) & 0xFF;
        gs_put_imr_syscall(0xFF00);
        gparam->ffmode = ffmode != 0;
        if (gparam->vsc) {
            mask_interrupt_boot(2);
            remove_intc_handler_syscall(2, gparam->vscid);
            gparam->vsc = 0;
            gparam->vscid = 0;
        }
        set_crt_mode_syscall(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    case 1:
        *(volatile u64 *)0x12001000 = 0x100;
        break;
    case 5:
        gparam = sce_gs_get_gparam();
        gparam->inter = inter;
        gparam->omode = omode;
        gparam->ffmode = ffmode != 0;
        gparam->version = (*(volatile u64 *)0x12001000 >> 16) & 0xFF;
        set_crt_mode_syscall(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    }
}
/* localdecomp:end func_0012BEE8 */
