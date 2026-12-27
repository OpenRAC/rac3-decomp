#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/gs/sce_gs_put_disp_env.h"
#include "cpu.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/gs_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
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

/* localdecomp:start func_0012C4B0 */
typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
} GsDispEnv;

typedef struct {
    s16 inter;
    s16 omode;
    s16 ffmode;
    s16 version;
} GsGParamHead;

extern void *sce_gs_get_gparam(void);

/* Writes a display environment to the GS display registers. GS revision 1 uses read circuit 1;
   other revisions use read circuit 2 and also set SMODE2. */
void sce_gs_put_disp_env(GsDispEnv *disp)
{
    GsGParamHead *gparam = sce_gs_get_gparam();

    if (gparam->version == 1) {
        *(volatile u64 *)0x12000000 = disp->pmode;
        *(volatile u64 *)0x12000070 = disp->dispfb;
        *(volatile u64 *)0x12000080 = disp->display;
        *(volatile u64 *)0x120000C0 = disp->bgcolor;
    } else {
        *(volatile u64 *)0x12000000 = disp->pmode;
        *(volatile u64 *)0x12000020 = disp->smode2;
        *(volatile u64 *)0x12000090 = disp->dispfb;
        *(volatile u64 *)0x120000A0 = disp->display;
        *(volatile u64 *)0x120000E0 = disp->bgcolor;
    }
}
/* localdecomp:end func_0012C4B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012C56C);

/* localdecomp:start func_0012C570 */

/* Returns the default Z buffer address, in GS pages, for a w by h frame of pixel format psm: it
   follows one frame buffer in interlaced field mode and two otherwise. */
s16 sceGszbufaddr(s16 psm, s16 w, s16 h)
{
    u64 *gparam;
    s32 pages_wide;
    s32 pages_high;

    gparam = sce_gs_get_gparam();
    pages_wide = (w + 63) / 64;
    if (psm & 2) {
        pages_high = (h + 63) / 64;
    } else {
        pages_high = (h + 31) / 32;
    }
    if ((*gparam & 0x0000FFFF0000FFFFULL) == 1) {
        return pages_wide * pages_high;
    }
    return pages_wide * pages_high * 2;
}
/* localdecomp:end func_0012C570 */

/* localdecomp:start func_0012C638 */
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

/* Builds the default drawing environment (frame and Z buffers, offset, scissor, dithering and
   depth test) for a w by h frame. A ztest of 0 disables Z writes. Returns 8, the number of
   register entries. */
int sceGsSetDefDrawEnv(GsDrawEnv *draw, short psm, short w, short h, short ztest, short zpsm)
{
    draw->frame1addr = 0x4C;
    draw->frame1 = ((u64)(((w + 63) >> 6) & 0x3F) << 16) | ((u64)(psm & 0xF) << 24);
    draw->zbuf1addr = 0x4E;
    if (ztest == 0) {
        draw->zbuf1 = sceGszbufaddr(psm, w, h) | ((u64)(zpsm & 0xF) << 24) | ((u64)1 << 32);
    } else {
        draw->zbuf1 = sceGszbufaddr(psm, w, h) | ((u64)(zpsm & 0xF) << 24);
    }
    draw->xyoffset1addr = 0x18;
    draw->xyoffset1 = ((0x800L - (short)(w >> 1)) << 4) | ((0x800L - (short)(h >> 1)) << 36);
    draw->scissor1addr = 0x40;
    draw->scissor1 = ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48);
    draw->prmodecontaddr = 0x1A;
    draw->prmodecont.ATE = 1;
    draw->colclampaddr = 0x46;
    draw->colclamp.ATE = 1;
    draw->dtheaddr = 0x45;
    if (psm & 2) {
        draw->dthe.ATE = 1;
    } else {
        draw->dthe.ATE = 0;
    }
    draw->test1addr = 0x47;
    if (ztest) {
        draw->test1 = ((u64)(ztest & 3) << 17) | 0x10000;
    } else {
        draw->test1 = 0x30000;
    }
    CpuSync();
    return 8;
}
/* localdecomp:end func_0012C638 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012C81C);

/* localdecomp:start func_0012C820 */
extern char gs_put_draw_env_timeout_message[];
extern s32 kprintf(char *, ...);

/* Sends a GIF packet to the graphics synthesizer over DMA channel 2; the low 15 bits of its
   first word give the number of data quadwords. Returns 0, or -1 if the channel stays busy. */
s32 sceGsPutDrawEnv(u64 *tag)
{
    u32 spins = 0;

    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (spins++ > 0x1000000) {
            kprintf(gs_put_draw_env_timeout_message);
            return -1;
        }
    }
    *(volatile u32 *)0x1000A020 = (s32)(*tag & 0x7FFF) + 1;
    if (((u32)tag & 0x70000000) == 0x70000000) {
        *(volatile u32 *)0x1000A010 = ((u32)tag & 0x0FFFFFFF) | 0x80000000;
    } else {
        *(volatile u32 *)0x1000A010 = (u32)tag & 0x0FFFFFFF;
    }
    *(volatile u32 *)0x1000A000 = 0x101;
    return 0;
}
/* localdecomp:end func_0012C820 */

/* localdecomp:start func_0012C908 */
/* libgraph: 2.9-ee-991111, @ee29 -O2 -G0 */
extern long wait_vblank_csr();
extern void wait_vblank_start();

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} SceGsPutDispEnvGparam;


/* Waits for the next vertical blank. Returns the current field (0 or 1) when interlaced, and 1
   otherwise. With a VSync callback installed it polls the GS status register rather than waiting
   on the interrupt. */
s32 sce_gs_sync_v(void)
{
    SceGsPutDispEnvGparam *gparam;
    gparam = sce_gs_get_gparam();
    if (gparam->unk_08 == 0)
    {
        wait_vblank_start();
        if (*(s16 *)gparam != 1)
        {
            return 1;
        }
        return (s32)((*(volatile unsigned long *)0x12001000 >> 13) & 1);
    }
    else
    {
        long csr = wait_vblank_csr();
        long field = (csr >> 13) & 1;
        if (*(s16 *)gparam != 1)
        {
            return 1;
        }
        return field;
    }
}
/* localdecomp:end func_0012C908 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012C99C);
