#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L24_00358F70 */
/* Sets up a four-vertex quad. With set_uv non-zero it writes only the texture coordinates of the
   rectangle left..right by top..bottom; otherwise it writes the vertex x and z from that
   rectangle and sets every vertex's y. */
void quad_set_rect(struct QuadSetRectRecord *quad, s32 set_uv, f32 left, f32 right, f32 top, f32 bottom, f32 depth) {
    s32 i;
    if (set_uv != 0) {
        quad->left_50 = left;
        quad->right_58 = right;
        quad->top_54 = top;
        quad->bottom_64 = bottom;
        quad->left_60 = left;
        quad->right_68 = right;
        quad->top_5C = top;
        quad->bottom_6C = bottom;
        return;
    }
    for (i = 3; i >= 0; i--) {
        ((f32 *)quad)[i * 4 + 1] = depth;
    }
    quad->left_0 = left;
    quad->right_10 = right;
    quad->top_8 = top;
    quad->bottom_28 = bottom;
    quad->left_20 = left;
    quad->right_30 = right;
    quad->top_18 = top;
    quad->bottom_38 = bottom;
}
/* localdecomp:end func_L24_00358F70 */

LINKER_REMNANT("asm/levels", func_L24_00358FE0);

/* localdecomp:start func_L24_00358FE8 */
/* Fills a quad draw-settings block with its default register values (blend, sampling, test) and
   texture number 22. */
void quad_settings_init(struct QuadSettingsRecord *settings) {
    settings->unk_00 = 0x8000000044UL;
    settings->unk_08 = 0;
    settings->unk_18 = 0xFF9000000260UL;
    settings->unk_10 = 13835;
    settings->unk_20 = 22;
}
/* localdecomp:end func_L24_00358FE8 */

/* localdecomp:start func_L24_00359020 */
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, long);

/* Copies a draw-settings block into a quad's packet, looking up the texture from its number, and
   sets GS register 0x47 (the pixel test) from the block. */
void quad_apply_settings(long *settings, struct QuadApplySettingsRecord *quad) {
    quad->unk_88 = settings[0];
    quad->unk_70 = settings[1];
    quad->tex0 = fx_tex0(*(s32 *)&settings[4]);
    quad->unk_80 = settings[3];
    packet_set_gs_register(71, settings[2]);
}
/* localdecomp:end func_L24_00359020 */
