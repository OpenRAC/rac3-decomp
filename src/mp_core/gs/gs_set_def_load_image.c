#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_gs_set_def_load_image */
typedef int Q_139EA0 __attribute__((mode(TI)));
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
} GifTag_139EA0;
typedef struct {
    GifTag_139EA0 setupTag;
    long bitbltbuf;
    long bitbltbufaddr;
    long trxpos;
    long trxposaddr;
    long trxreg;
    long trxregaddr;
    long trxdir;
    long trxdiraddr;
    GifTag_139EA0 imageTag;
} UploadPacket_139EA0;
extern char mp_gs_image_too_large[];
/* sce_gs_set_def_load_image: Build an image upload packet for a rectangle at x and y of the
 * given width and height, destination base, bufferWidth and format. Return six quadwords or
 * zero if the image count exceeds 15 bits. */
int sce_gs_set_def_load_image(UploadPacket_139EA0 *packet, short basePage, short bufferWidth, short format, short x, short y, short width, short height) {
    extern void func_00128BF0_00139EA0(const char *, ...);
    int quadwords;
    quadwords = 0;
    switch (format) {
    case 0:
    case 0x30:
        quadwords = (width * height) >> 2;
        break;
    case 1:
    case 0x31:
        quadwords = (width * height * 3) >> 4;
        break;
    case 2:
    case 10:
    case 0x32:
    case 0x3A:
        quadwords = (width * height) >> 3;
        break;
    case 0x13:
    case 0x1B:
        quadwords = (width * height) >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        quadwords = (width * height) >> 5;
        break;
    }
    if (quadwords > 0x7FFF) {
        func_00128BF0_00139EA0(mp_gs_image_too_large);
        return 0;
    }
    *(Q_139EA0 *)&packet->imageTag = 0;
    *(Q_139EA0 *)&packet->setupTag = 0;
    packet->imageTag.loops = quadwords;
    packet->setupTag.loops = 4;
    packet->setupTag.registerCount = 1;
    /* Register 0xE is the packed address and data format for the four GS writes. */
    packet->setupTag.firstRegister = 0xE;
    packet->bitbltbuf = ((long)basePage << 32) | ((long)bufferWidth << 48) | ((long)format << 56);
    packet->bitbltbufaddr = 0x50;
    packet->trxpos = ((long)x << 32) | ((long)y << 48);
    packet->trxposaddr = 0x51;
    packet->trxreg = (long)width | ((long)height << 32);
    packet->trxregaddr = 0x52;
    packet->trxdir = 0;
    packet->trxdiraddr = 0x53;
    packet->imageTag.endOfPacket = 1;
    packet->imageTag.encoding = 2;
    CpuSync();
    return 6;
}
/* localdecomp:end sce_gs_set_def_load_image */
TEXT_FILL(1);
