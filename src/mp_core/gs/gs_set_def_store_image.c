#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_gs_set_def_store_image */
typedef int Q_12C9A0 __attribute__((mode(TI)));
typedef struct {
    unsigned long loops : 15;
    unsigned long endOfPacket : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long usePrimitive : 1;
    unsigned long primitive : 11;
    unsigned long encoding : 2;
    unsigned long registerCount : 4;
    unsigned long firstRegister : 4;
    unsigned long otherRegisters : 60;
} GifTag_12C9A0;
typedef struct {
    u32 vifCommands[4];
    GifTag_12C9A0 tag;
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
} ReadbackPacket_12CB88;

/* sce_gs_set_def_store_image: Build a GS readback packet for the source base, bufferWidth and
 * format. Select the width by height rectangle at x and y. Return the packet length of seven
 * quadwords. */
int sce_gs_set_def_store_image(ReadbackPacket_12CB88 *packet, short basePage, short bufferWidth, short format, short x, short y, short width, short height)
{
    packet->vifCommands[0] = 0;
    packet->finish = 0;
    packet->vifCommands[1] = 0x06008000;
    packet->vifCommands[2] = 0x13000000;
    packet->vifCommands[3] = 0x50000006;
    *(Q_12C9A0 *)&packet->tag = 0;
    packet->tag.loops = 5;
    packet->tag.endOfPacket = 1;
    packet->tag.registerCount = 1;
    packet->tag.firstRegister = 0xE;
    packet->bitbltbuf = (long)basePage | ((long)bufferWidth << 16) | ((long)format << 24);
    packet->bitbltbufaddr = 0x50;
    packet->trxpos = (long)x | ((long)y << 16);
    packet->trxposaddr = 0x51;
    packet->trxreg = (long)width | ((long)height << 32);
    packet->trxregaddr = 0x52;
    packet->finishaddr = 0x61;
    /* Direction one copies GS local memory back to the host. */
    packet->trxdir = 1;
    packet->trxdiraddr = 0x53;
    CpuSync();
    return 7;
}
/* localdecomp:end sce_gs_set_def_store_image */
