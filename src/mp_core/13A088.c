#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013A088 */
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
} Tag_12C9A0;
typedef struct {
    u32 vifcode[4];
    Tag_12C9A0 tag;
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
} Store_12CB88;

int func_0013A088(Store_12CB88 *sp, short sbp, short sbw, short spsm, short x, short y, short w, short h)
{
    sp->vifcode[0] = 0;
    sp->finish = 0;
    sp->vifcode[1] = 0x06008000;
    sp->vifcode[2] = 0x13000000;
    sp->vifcode[3] = 0x50000006;
    *(Q_12C9A0 *)&sp->tag = 0;
    sp->tag.nloop = 5;
    sp->tag.eop = 1;
    sp->tag.nreg = 1;
    sp->tag.regs0 = 0xE;
    sp->bitbltbuf = (long)sbp | ((long)sbw << 16) | ((long)spsm << 24);
    sp->bitbltbufaddr = 0x50;
    sp->trxpos = (long)x | ((long)y << 16);
    sp->trxposaddr = 0x51;
    sp->trxreg = (long)w | ((long)h << 32);
    sp->trxregaddr = 0x52;
    sp->finishaddr = 0x61;
    sp->trxdir = 1;
    sp->trxdiraddr = 0x53;
    CpuSync();
    return 7;
}
/* localdecomp:end func_0013A088 */
