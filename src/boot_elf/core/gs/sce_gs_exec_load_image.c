#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/gs/sce_gs_exec_load_image.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/gs_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern int kprintf();
GsGParam *sce_gs_get_gparam_0012BEE8(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
extern void *sce_gs_get_gparam(void);
short sceGszbufaddr(short psm, short w, short h);

/* localdecomp:start func_0012CCC8 */
extern char gs_load_image_timeout_message[];

/* Uploads an image to GS memory: sends the 6-quadword setup packet over DMA channel 2, then the
   pixel data, whose size comes from the packet. Returns 0 once the data transfer has started, or
   -1 on timeout. */
int sceGsExecLoadImage(u64 *load_packet, u64 *image)
{
    u32 spins;

    spins = 0;
    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (spins++ > 0x1000000) {
            goto timeout;
        }
    }
    *(volatile u32 *)0x1000A020 = 6;
    if (((u32)load_packet & 0x70000000) == 0x70000000) {
        *(volatile u32 *)0x1000A010 = ((u32)load_packet & 0x0FFFFFFF) | 0x80000000;
    } else {
        *(volatile u32 *)0x1000A010 = (u32)load_packet & 0x0FFFFFFF;
    }
    *(volatile u32 *)0x1000A000 = 0x101;
    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (spins++ > 0x1000000) {
            goto timeout;
        }
    }
    *(volatile u32 *)0x1000A020 = load_packet[10] & 0x7FFF;
    if (((u32)image & 0x70000000) != 0x70000000) {
        goto other;
    }
    *(volatile u32 *)0x1000A010 = ((u32)image & 0x0FFFFFFF) | 0x80000000;
    goto kick;
timeout:
    kprintf(gs_load_image_timeout_message);
    return -1;
other:
    *(volatile u32 *)0x1000A010 = (u32)image & 0x0FFFFFFF;
kick:
    *(volatile u32 *)0x1000A000 = 0x101;
    return 0;
}
/* localdecomp:end func_0012CCC8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012CE44);

/* localdecomp:start func_0012CE48 */
/* libgraph sceGsExecStoreImage (graph018.o), as rac1-decomp has it (src/core/gs/store_image.c) */
typedef int Q_12CE48 __attribute__((mode(TI)));
typedef struct {
    unsigned long SBP : 14;
    unsigned long p14 : 2;
    unsigned long SBW : 6;
    unsigned long p22 : 2;
    unsigned long SPSM : 6;
    unsigned long p30 : 2;
    unsigned long DBP : 14;
    unsigned long p46 : 2;
    unsigned long DBW : 6;
    unsigned long p54 : 2;
    unsigned long DPSM : 6;
    unsigned long p62 : 2;
} GsBitBltBuf;
typedef struct {
    unsigned long RRW : 12;
    unsigned long p12 : 20;
    unsigned long RRH : 12;
    unsigned long p44 : 20;
} GsTrxReg;
typedef struct {
    unsigned int vifcode[4];
    unsigned long giftag[2];
    GsBitBltBuf bitbltbuf;
    long bitbltbufaddr;
    unsigned long trxpos;
    long trxposaddr;
    GsTrxReg trxreg;
    long trxregaddr;
    unsigned long finish;
    long finishaddr;
    unsigned long trxdir;
    long trxdiraddr;
} StoreImage_12CE48 __attribute__((aligned(16)));

extern char gs_store_image_dma_timeout_message[];
extern char gs_store_image_gs_timeout_message[];
extern char gs_store_image_fifo_dma_timeout_message[];
extern char gs_store_image_vif1_data_message[];
extern Q_12CE48 gs_path3_unmask_packet;

/* Copies a rectangle of GS memory into dstaddr using a packet built by `sceGsSetDefStoreImage`. Most data
   arrives by DMA, the last quadwords and bytes are read from the VIF1 FIFO, and padding rows are
   drained. Returns 0, or -1 on timeout. */
int sce_gs_exec_store_image_boot(StoreImage_12CE48 *store, Q_12CE48 *dstaddr) {
    extern int gs_get_imr_syscall();
    extern void kprintf_0012CE48();
    extern u64 gs_put_imr_syscall_0012CE48();
    unsigned int spins = 0;
    int dma_qwords = 0, fifo_qwords = 0, tail_bytes = 0, drain_qwords = 0;
    int w, h, psm, bytes, i, n;
    u64 old_imr;
    int padded_h;
    union {
        Q_12CE48 q;
        unsigned char c[16];
    } buf;

    w = store->trxreg.RRW;
    h = store->trxreg.RRH;
    psm = store->bitbltbuf.SPSM;
    padded_h = 0;
    switch (psm) {
        case 0x00:
        case 0x30:
            bytes = w * h * 4;
            tail_bytes = bytes & 0xF;
            dma_qwords = (bytes >> 4) & ~7u;
            fifo_qwords = (bytes >> 4) & 7;
            if (!tail_bytes) {
                padded_h = h;
                drain_qwords = 0;
            } else {
                padded_h = (h + 3) & ~3;
                n = w * padded_h;
                drain_qwords = (n >> 2) - dma_qwords - fifo_qwords - 1;
            }
            break;
        case 0x01:
        case 0x31:
            bytes = w * h * 3;
            tail_bytes = bytes & 0xF;
            dma_qwords = (bytes >> 4) & ~7u;
            fifo_qwords = (bytes >> 4) & 7;
            if (!tail_bytes) {
                padded_h = h;
                drain_qwords = 0;
            } else {
                padded_h = (h + 15) & ~15;
                n = w * padded_h;
                n = ((n * 3) >> 4) - dma_qwords;
                drain_qwords = n - fifo_qwords - 1;
            }
            break;
        case 0x02:
        case 0x0A:
        case 0x32:
        case 0x3A:
            bytes = w * h * 2;
            tail_bytes = bytes & 0xF;
            fifo_qwords = (bytes >> 4) & 7;
            dma_qwords = (bytes >> 4) & ~7u;
            if (!tail_bytes) {
                padded_h = h;
                drain_qwords = 0;
            } else {
                padded_h = (h + 7) & ~7u;
                n = w * padded_h;
                drain_qwords = (n >> 3) - dma_qwords - fifo_qwords - 1;
            }
            break;
        case 0x13:
        case 0x1B:
            bytes = w * h;
            tail_bytes = bytes & 0xF;
            fifo_qwords = (bytes >> 4) & 7;
            dma_qwords = (bytes >> 4) & ~7u;
            if (!tail_bytes) {
                padded_h = h;
                drain_qwords = 0;
            } else {
                padded_h = (h + 7) & ~7u;
                n = w * padded_h;
                drain_qwords = (n >> 4) - dma_qwords - fifo_qwords - 1;
            }
            break;
        case 0x14:
        case 0x24:
        case 0x2C:
            bytes = (w * h) >> 1;
            tail_bytes = bytes & 0xF;
            fifo_qwords = (bytes >> 4) & 7;
            dma_qwords = (bytes >> 4) & ~7u;
            if (!tail_bytes) {
                padded_h = h;
                drain_qwords = 0;
            } else {
                padded_h = (h + 7) & ~7u;
                n = w * padded_h;
                drain_qwords = (n >> 5) - dma_qwords - fifo_qwords - 1;
            }
            break;
    }

    if (tail_bytes) {
        *(long *)((unsigned int)&store->trxreg | 0x20000000) = store->trxreg.RRW | ((long)padded_h << 32);
    }

    while (*(volatile int *)0x10009000 & 0x100) {
        if (spins++ > 0x1000000) {
            kprintf_0012CE48(gs_store_image_dma_timeout_message);
            return -1;
        }
    }

    old_imr = gs_put_imr_syscall_0012CE48(gs_get_imr_syscall() | 0x200);
    *(volatile long *)0x12001000 = 2;
    *(volatile int *)0x10009020 = 7;
    if (((unsigned int)store & 0x70000000) == 0x70000000) {
        *(volatile int *)0x10009010 = ((unsigned int)store & 0x0FFFFFFF) | 0x80000000;
    } else {
        *(volatile int *)0x10009010 = (unsigned int)store & 0x0FFFFFFF;
    }
    *(volatile int *)0x10009000 = 0x101;
    while (*(volatile int *)0x10009000 & 0x100) {
        if (spins++ > 0x1000000) {
            kprintf_0012CE48(gs_store_image_dma_timeout_message);
            return -1;
        }
    }

    while (!(*(volatile long *)0x12001000 & 2)) {
        if (spins++ > 0x1000000) {
            kprintf_0012CE48(gs_store_image_gs_timeout_message);
            *(volatile Q_12CE48 *)0x10005000 = gs_path3_unmask_packet;
            return -1;
        }
    }

    *(volatile int *)0x10003C00 = 0x800000;
    *(volatile long *)0x12001040 = 1;

    if (dma_qwords) {
        *(volatile int *)0x10009020 = dma_qwords;
        if (((unsigned int)dstaddr & 0x70000000) == 0x70000000) {
            *(volatile int *)0x10009010 = ((unsigned int)dstaddr & 0x0FFFFFFF) | 0x80000000;
        } else {
            *(volatile int *)0x10009010 = (unsigned int)dstaddr & 0x0FFFFFFF;
        }
        *(volatile int *)0x10009000 = 0x100;
        while (*(volatile int *)0x10009000 & 0x100) {
            if (spins++ > 0x1000000) {
                kprintf_0012CE48(gs_store_image_fifo_dma_timeout_message);
                *(volatile long *)0x12001000 = 0x100;
                *(volatile long *)0x12001040 = 0;
                *(volatile int *)0x10003000 = 1;
                *(volatile int *)0x10003C10 = 1;
                return -1;
            }
        }
    }

    for (i = 0; i < fifo_qwords; i++) {
        while (!(*(volatile int *)0x10003C00 & 0x1F000000)) {
            if (spins++ > 0x1000000) {
                kprintf_0012CE48(gs_store_image_vif1_data_message);
                *(volatile long *)0x12001000 = 0x100;
                *(volatile long *)0x12001040 = 0;
                *(volatile int *)0x10003000 = 1;
                *(volatile int *)0x10003C10 = 1;
                return -1;
            }
        }
        dstaddr[dma_qwords + i] = *(volatile Q_12CE48 *)0x10005000;
    }

    if (tail_bytes) {
        while (!(*(volatile int *)0x10003C00 & 0x1F000000)) {
            if (spins++ > 0x1000000) {
                kprintf_0012CE48(gs_store_image_vif1_data_message);
                *(volatile long *)0x12001000 = 0x100;
                *(volatile long *)0x12001040 = 0;
                *(volatile int *)0x10003000 = 1;
                *(volatile int *)0x10003C10 = 1;
                return -1;
            }
        }
        buf.q = *(volatile Q_12CE48 *)0x10005000;
        for (i = 0; i < tail_bytes; i++) {
            ((unsigned char *)&dstaddr[dma_qwords + fifo_qwords])[i] = buf.c[i];
        }
        for (i = 0; i < drain_qwords; i++) {
            while (!(*(volatile int *)0x10003C00 & 0x1F000000)) {
                if (spins++ > 0x1000000) {
                    kprintf_0012CE48(gs_store_image_vif1_data_message);
                    *(volatile long *)0x12001000 = 0x100;
                    *(volatile long *)0x12001040 = 0;
                    *(volatile int *)0x10003000 = 1;
                    *(volatile int *)0x10003C10 = 1;
                    return -1;
                }
            }
            buf.q = *(volatile Q_12CE48 *)0x10005000;
        }
    }

    *(volatile int *)0x10003C00 = 0;
    *(volatile long *)0x12001040 = 0;
    gs_put_imr_syscall_0012CE48(old_imr);
    {
        Q_12CE48 t = gs_path3_unmask_packet;
        *(volatile long *)0x12001000 = 2;
        *(volatile Q_12CE48 *)0x10005000 = t;
    }
    return 0;
}
/* localdecomp:end func_0012CE48 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0012D4D4);

/* localdecomp:start func_0012D4D8 */
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);
extern s32 add_intc_handler_syscall();
extern void unmask_interrupt_boot();

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 callback;
    /* 0x0C */ s32 unk_0C;
} SceGsExecLoadImageGparam;

/* Installs callback as the handler for the vertical blank start interrupt, or removes the
   current one when callback is 0. Returns the previous callback. */
s32 sceGsSyncVCallback(s32 callback) {
    SceGsExecLoadImageGparam *gparam;
    s32 old_callback;
    gparam = sce_gs_get_gparam();
    old_callback = gparam->callback;
    if (callback == 0) {
        mask_interrupt_boot(2);
        remove_intc_handler_syscall(2, gparam->unk_0C);
        gparam->unk_0C = 0;
        gparam->callback = 0;
    } else {
        if (old_callback != 0) {
            mask_interrupt_boot(2);
            remove_intc_handler_syscall(2, gparam->unk_0C);
        }
        gparam->callback = callback;
        gparam->unk_0C = add_intc_handler_syscall(2, callback, -1);
        unmask_interrupt_boot(2);
    }
    return old_callback;
}
/* localdecomp:end func_0012D4D8 */
