#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0059D6B0 */
__asm__(".extern D_L39_0024CAD0, 16");
extern int *draw_chain_next_mp;
extern int *D_L39_0024CAD0_sda;
extern void sce_gs_set_def_load_image(void *, short, short, int, int, int, short, short);
extern void mp_flush_cache(int);
extern void sce_gs_exec_load_image(void *, int);

/* Uploads an image of 2^width_log2 by 2^height_log2 pixels in pixel format psm from source to
   VRAM block gs_block. A nonzero immediate transfers it at once; otherwise the transfer is
   appended to the DMA chain. */
void gs_upload_image_mp(int source, int gs_block, int psm, int width_log2, int height_log2, int immediate)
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
        draw_chain_next_mp[0] = 0x10000006;
        draw_chain_next_mp[1] = 0;
        draw_chain_next_mp[2] = 0;
        draw_chain_next_mp[3] = 0x50000006;
        packet = draw_chain_next_mp + 4;
        D_L39_0024CAD0_sda = draw_chain_next_mp + 28;
    } else {
        packet = load_image;
    }
    sce_gs_set_def_load_image(packet, (short)gs_block, (short)buffer_width, (short)psm, 0, 0,
            (short)(1 << width_log2), (short)(1 << height_log2));
    if (immediate == 0) {
        D_L39_0024CAD0_sda[0] = 0x30000000 | qword_count;
        draw_chain_next_mp[1] = source;
        draw_chain_next_mp[2] = 0;
        draw_chain_next_mp[3] = 0x50000000 | qword_count;
        D_L39_0024CAD0_sda = draw_chain_next_mp + 4;
    } else {
        mp_flush_cache(0);
        sce_gs_exec_load_image(packet, source);
    }
}
/* localdecomp:end func_L39_0059D6B0 */

LINKER_REMNANT("asm/levels", func_L39_0059D820);
