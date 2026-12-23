#include "common.h"

/* localdecomp:start func_L39_0059D6B0 */
__asm__(".extern D_L39_0024CAD0, 16");
extern int *D_L39_0024CAD0;
extern int *D_L39_0024CAD0_sda;
extern void func_00139EA0(void *, short, short, int, int, int, short, short);
extern void func_001264E0(int);
extern void func_0013A1C8(void *, int);

/* Uploads an image of 2^width_log2 by 2^height_log2 pixels in pixel format psm from source to
   VRAM block gs_block. A nonzero immediate transfers it at once; otherwise the transfer is
   appended to the DMA chain. */
void func_L39_0059D6B0(int source, int gs_block, int psm, int width_log2, int height_log2, int immediate)
{
    char load_image[96];
    void *packet;
    int buffer_width;
    int qword_count;
    qword_count = 1 << (width_log2 + height_log2 - 4);
    buffer_width = (1 << width_log2) >> 6;
    if (buffer_width <= 0)
        buffer_width = 1;
    if (immediate == 0) {
        D_L39_0024CAD0[0] = 0x10000006;
        D_L39_0024CAD0[1] = 0;
        D_L39_0024CAD0[2] = 0;
        D_L39_0024CAD0[3] = 0x50000006;
        packet = D_L39_0024CAD0 + 4;
        D_L39_0024CAD0_sda = D_L39_0024CAD0 + 28;
    } else {
        packet = load_image;
    }
    func_00139EA0(packet, (short)gs_block, (short)buffer_width, (short)psm, 0, 0,
            (short)(1 << width_log2), (short)(1 << height_log2));
    if (immediate == 0) {
        D_L39_0024CAD0_sda[0] = 0x30000000 | qword_count;
        D_L39_0024CAD0[1] = source;
        D_L39_0024CAD0[2] = 0;
        D_L39_0024CAD0[3] = 0x50000000 | qword_count;
        D_L39_0024CAD0_sda = D_L39_0024CAD0 + 4;
    } else {
        func_001264E0(0);
        func_0013A1C8(packet, source);
    }
}
/* localdecomp:end func_L39_0059D6B0 */

LINKER_REMNANT("asm/levels", func_L39_0059D820);
