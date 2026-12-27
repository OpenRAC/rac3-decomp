#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "structs/globals_ui.h"
#include "structs/render_types.h"
#include "structs/ui_types.h"

LINKER_REMNANT("asm/levels", func_L01_004208C8);

/* localdecomp:start func_L01_004208E0 */


extern MapSpriteRecord *hud_sprite_records;
extern struct HudSpriteTextures *hud_sprite_textures;
extern s32 dma_packet_cursor;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern s32 hud_sprite_depth;
extern long hud_texture_tex0(int);


/* Draws a HUD sprite as a textured rectangle with subpixel (1/16 pixel) position and size,
   tinted by col with alpha a. */
void DrawHudSpriteSubpixel(int sprite, int x, int y, int w, int h, int alpha, unsigned int rgb) {
    struct HudSpriteTextures *texture = &hud_sprite_textures[hud_sprite_records[sprite].hud_sprite_texture_index];
    int texture_width = 1 << texture->log2_width;
    int texture_height = 1 << texture->log2_height;
    struct DrawHudSpriteSubpixelPacket *packet;

    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x10000005;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000005;
    packet = (u8 *)dma_packet_cursor + 0x10;
    dma_packet_cursor = (s32)packet;
    packet->unk_00 = 0x7400000000008001UL;
    packet->unk_08 = 0x5353106;
    *(long *)&packet->unk_10 = hud_texture_tex0(sprite);
    *(long *)&packet->unk_18 = 342;
    *(long *)&packet->unk_20 = (u8)rgb | (long)(rgb & 0xFF00) | ((long)(u8)(rgb >> 16) << 16) | ((long)alpha << 24);
    *(long *)&packet->unk_28 = 0;
    *(long *)&packet->unk_30 = (x + screen_offset_x - 8) | ((long)(y + screen_offset_y - 8) << 16) | ((long)hud_sprite_depth << 32);
    *(long *)&packet->unk_38 = (texture_height << 20) + (texture_width << 4);
    *(long *)&packet->unk_40 = (x + w + screen_offset_x - 8) | ((long)(y + h + screen_offset_y - 8) << 16) | ((long)hud_sprite_depth << 32);
    packet->unk_48 = 0;
    dma_packet_cursor = dma_packet_cursor + 0x50;
}
/* localdecomp:end func_L01_004208E0 */

LINKER_REMNANT("asm/levels", func_L01_00420AE0);
