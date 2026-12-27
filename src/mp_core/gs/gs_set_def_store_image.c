#include "common.h"
#include "cpu.h"
#include "vu0.h"
#include "structs/mp_gs_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_gs_set_def_store_image */
typedef struct {
    u32 vifCommands[4];
    GifTag tag;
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

/*
 * Build a GS readback packet for the source base, bufferWidth and format. Select the width by
 * height rectangle at x and y. Return the packet length of seven quadwords.
 */
int sce_gs_set_def_store_image(GsStoreImagePacket *packet, short basePage, short bufferWidth, short format, short x, short y, short width, short height)
{
    packet->vifCommands[0] = 0;
    packet->finish = 0;
    packet->vifCommands[1] = 0x06008000;
    packet->vifCommands[2] = 0x13000000;
    packet->vifCommands[3] = 0x50000006;
    *(vu0_q *)&packet->tag = 0;
    packet->tag.loops = 5;
    packet->tag.endOfPacket = 1;
    packet->tag.registerCount = 1;
    packet->tag.firstRegister = 0xE;
    packet->bitbltbuf = basePage | ((long)bufferWidth << 16) | ((long)format << 24);
    packet->bitbltbufaddr = 0x50;
    packet->trxpos = x | ((long)y << 16);
    packet->trxposaddr = 0x51;
    packet->trxreg = width | ((long)height << 32);
    packet->trxregaddr = 0x52;
    packet->finishaddr = 0x61;
    /* Direction one copies GS local memory back to the host. */
    packet->trxdir = 1;
    packet->trxdiraddr = 0x53;
    CpuSync();
    return 7;
}
/* localdecomp:end sce_gs_set_def_store_image */
