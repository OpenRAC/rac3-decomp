#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_00358F70 */
/* Sets up a four-vertex quad. With set_uv non-zero it writes only the texture coordinates of the
   rectangle left..right by top..bottom; otherwise it writes the vertex x and z from that
   rectangle and sets every vertex's y. */
void quad_set_rect(f32 *quad, s32 set_uv, f32 left, f32 right, f32 top, f32 bottom, f32 depth) {
    s32 i;
    if (set_uv != 0) {
        quad[20] = left;
        quad[22] = right;
        quad[21] = top;
        quad[25] = bottom;
        quad[24] = left;
        quad[26] = right;
        quad[23] = top;
        quad[27] = bottom;
        return;
    }
    for (i = 3; i >= 0; i--) {
        quad[i * 4 + 1] = depth;
    }
    quad[0] = left;
    quad[4] = right;
    quad[2] = top;
    quad[10] = bottom;
    quad[8] = left;
    quad[12] = right;
    quad[6] = top;
    quad[14] = bottom;
}
/* localdecomp:end func_L24_00358F70 */

LINKER_REMNANT("asm/levels", func_L24_00358FE0);

/* localdecomp:start func_L24_00358FE8 */
/* Fills a quad draw-settings block with its default register values (blend, sampling, test) and
   texture number 22. */
void quad_settings_init(u8 *settings) {
    *(unsigned long *)(settings + 0) = 0x8000000044UL;
    *(unsigned long *)(settings + 8) = 0;
    *(unsigned long *)(settings + 24) = 0xFF9000000260UL;
    *(unsigned long *)(settings + 16) = 13835;
    *(s32 *)(settings + 32) = 22;
}
/* localdecomp:end func_L24_00358FE8 */

/* localdecomp:start func_L24_00359020 */
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, long);

/* Copies a draw-settings block into a quad's packet, looking up the texture from its number, and
   sets GS register 0x47 (the pixel test) from the block. */
void quad_apply_settings(long *settings, u8 *quad) {
    *(long *)(quad + 136) = settings[0];
    *(long *)(quad + 112) = settings[1];
    *(long *)(quad + 120) = fx_tex0(*(s32 *)(settings + 4));
    *(long *)(quad + 128) = settings[3];
    packet_set_gs_register(71, settings[2]);
}
/* localdecomp:end func_L24_00359020 */
