#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_dma_reset.h"
#include "structs/boot_elf_records.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);
extern s32 dma_channel_registers[];

/* localdecomp:start func_0012D678 */
/* libdma: sceDmaReset; 2.9-ee-991111 */
typedef struct {
    /* 0x00 */ u8 b[0x14];
} DmaEnvBuffer;

extern void dma_memclr(void *, s32);
extern s32 sceDmaPutEnv_0012D678(void *);

extern s32 dma_channel_used[];

/* Resets the DMA controller: clears the registers of each channel in use and applies an all-zero
   environment, then enables DMA again if mode is 1. Returns whether DMA was enabled beforehand. */
s32 sce_dma_reset_boot(s32 mode) {
    DmaEnvBuffer env;
    s32 was_enabled;
    s32 i;

    was_enabled = *(volatile u32 *)0x1000E000 & 1;
    for (i = 0; i < 10; i++) {
        if (dma_channel_used[i] != 0) {
            struct DmaChannelRegister *channel_regs = (struct DmaChannelRegister *)dma_channel_registers[i];
            channel_regs->unk_00 = 0;
            channel_regs->unk_30 = 0;
            channel_regs->unk_10 = 0;
            channel_regs->unk_50 = 0;
            channel_regs->unk_40 = 0;
            channel_regs->unk_80 = 0;
        }
    }
    *(volatile u32 *)0x1000E010 = 0xFF1F;
    *(u32 *)0x1000E010 &= 0xFF1F0000;
    dma_memclr(&env, 0x14);
    sceDmaPutEnv_0012D678(&env);
    if (mode == 1) {
        *(volatile u32 *)0x1000E000 |= 1;
    }
    return was_enabled;
}
/* localdecomp:end func_0012D678 */

/* localdecomp:start func_0012D758 */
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

/* Applies a DMA environment to the controller registers and saves a copy of it. Returns 0, or -1
   to -4 if the STS, STD, MFD or release cycle field is out of range. */
s32 sceDmaPutEnv(DmaEnv *env)
{
    u32 ctrl;
    u32 pcr;
    u32 sqwc;
    u32 rbor;
    u32 rbsr;

    ctrl = *(volatile u32 *)0x1000E000;
    pcr = *(volatile u32 *)0x1000E020;
    sqwc = *(volatile u32 *)0x1000E030;
    rbor = *(volatile u32 *)0x1000E050;
    rbsr = *(volatile u32 *)0x1000E040;
    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcyc >= 7) {
        return -4;
    }
    ctrl = (ctrl & ~0x30) | (dma_sts_control_bits[env->sts] << 4);
    ctrl = (ctrl & ~0xC0) | (dma_std_control_bits[env->std] << 6);
    ctrl = (ctrl & ~0xC) | (dma_mfd_control_bits[env->mfd] << 2);
    if (env->rcyc != 0) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->rcyc - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (u32)env->rbadr;
    rbsr = env->rbmsk;
    *(volatile u32 *)0x1000E000 = ctrl;
    *(volatile u32 *)0x1000E020 = pcr;
    *(volatile u32 *)0x1000E030 = sqwc;
    *(volatile u32 *)0x1000E050 = rbor;
    *(volatile u32 *)0x1000E040 = rbsr;
    dma_env_copy = *env;
    return 0;
}
/* localdecomp:end func_0012D758 */
