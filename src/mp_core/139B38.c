#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00139B38 */
#include "cpu.h"

typedef struct {
    u64 ATE : 1;
    u64 pad : 63;
} Bit_12C638;
typedef struct {
    u64 frame1;
    u64 frame1addr;
    u64 zbuf1;
    u64 zbuf1addr;
    u64 xyoffset1;
    u64 xyoffset1addr;
    u64 scissor1;
    u64 scissor1addr;
    Bit_12C638 prmodecont;
    u64 prmodecontaddr;
    Bit_12C638 colclamp;
    u64 colclampaddr;
    Bit_12C638 dthe;
    u64 dtheaddr;
    u64 test1;
    u64 test1addr;
} DrawEnv_12C638;
short func_00139A70(short psm, short w, short h);

int func_00139B38(DrawEnv_12C638 *draw, short psm, short w, short h, short ztest, short zpsm)
{
    draw->frame1addr = 0x4C;
    draw->frame1 = ((u64)(((w + 63) >> 6) & 0x3F) << 16) | ((u64)(psm & 0xF) << 24);
    draw->zbuf1addr = 0x4E;
    if (ztest == 0) {
        draw->zbuf1 = (u64)func_00139A70(psm, w, h) | ((u64)(zpsm & 0xF) << 24) | ((u64)1 << 32);
    } else {
        draw->zbuf1 = (u64)func_00139A70(psm, w, h) | ((u64)(zpsm & 0xF) << 24);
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
/* localdecomp:end func_00139B38 */
TEXT_FILL(1);
