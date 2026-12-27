#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/gs/sce_gs_set_def_load_image.h"
#include "cpu.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
#include "vu0.h"
extern int kprintf();
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);

/* localdecomp:start func_0012C9A0 */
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
    *(vu0_q *)&load->tag1 = 0;
    *(vu0_q *)&load->tag0 = 0;
    load->tag1.nloop = qwc;
    load->tag0.nloop = 4;
    load->tag0.nreg = 1;
    load->tag0.regs0 = 0xE;
    load->bitbltbuf = ((long)dbp << 32) | ((long)dbw << 48) | ((long)dpsm << 56);
    load->bitbltbufaddr = 0x50;
    load->trxpos = ((long)x << 32) | ((long)y << 48);
    load->trxposaddr = 0x51;
    load->trxreg = w | ((long)h << 32);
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
    *(vu0_q *)&store->tag = 0;
    store->tag.nloop = 5;
    store->tag.eop = 1;
    store->tag.nreg = 1;
    store->tag.regs0 = 0xE;
    store->bitbltbuf = sbp | ((long)sbw << 16) | ((long)spsm << 24);
    store->bitbltbufaddr = 0x50;
    store->trxpos = x | ((long)y << 16);
    store->trxposaddr = 0x51;
    store->trxreg = w | ((long)h << 32);
    store->trxregaddr = 0x52;
    store->finishaddr = 0x61;
    store->trxdir = 1;
    store->trxdiraddr = 0x53;
    CpuSync();
    return 7;
}
/* localdecomp:end func_0012CB88 */
