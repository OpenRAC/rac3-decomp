#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L01_004208C8);

/* localdecomp:start func_L01_004208E0 */
typedef struct {
    s16 h0;
    s16 texture;
} HudSpriteRecord;

typedef struct {
    u8 pad0[6];
    u8 log2_width;
    u8 log2_height;
} HudSpriteTextureSize;

extern HudSpriteRecord *hud_sprite_records;
extern HudSpriteTextureSize *hud_sprite_textures;
extern s32 dma_packet_cursor;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern s32 hud_sprite_depth;
extern long hud_texture_tex0(int);

/* Draws a HUD sprite as a textured rectangle with subpixel (1/16 pixel) position and size,
   tinted by col with alpha a. */
void DrawHudSpriteSubpixel(int sprite, int x, int y, int w, int h, int alpha, unsigned int rgb) {
    HudSpriteTextureSize *texture = &hud_sprite_textures[hud_sprite_records[sprite].texture];
    int texture_width = 1 << texture->log2_width;
    int texture_height = 1 << texture->log2_height;
    u8 *packet;

    *(s32 *)(dma_packet_cursor + 0) = 0x10000005;
    *(s32 *)(dma_packet_cursor + 4) = 0;
    *(s32 *)(dma_packet_cursor + 8) = 0;
    *(s32 *)(dma_packet_cursor + 0xC) = 0x50000005;
    packet = (u8 *)dma_packet_cursor + 0x10;
    dma_packet_cursor = (s32)packet;
    *(long *)(packet + 0) = 0x7400000000008001UL;
    *(long *)(packet + 8) = 0x5353106;
    *(long *)(packet + 0x10) = hud_texture_tex0(sprite);
    *(long *)(packet + 0x18) = 342;
    *(long *)(packet + 0x20) = (long)(u8)rgb | (long)(rgb & 0xFF00) | ((long)(u8)(rgb >> 16) << 16) | ((long)alpha << 24);
    *(long *)(packet + 0x28) = 0;
    *(long *)(packet + 0x30) = (x + screen_offset_x - 8) | ((long)(y + screen_offset_y - 8) << 16) | ((long)hud_sprite_depth << 32);
    *(long *)(packet + 0x38) = (texture_height << 20) + (texture_width << 4);
    *(long *)(packet + 0x40) = (x + w + screen_offset_x - 8) | ((long)(y + h + screen_offset_y - 8) << 16) | ((long)hud_sprite_depth << 32);
    *(long *)(packet + 0x48) = 0;
    dma_packet_cursor = dma_packet_cursor + 0x50;
}
/* localdecomp:end func_L01_004208E0 */

LINKER_REMNANT("asm/levels", func_L01_00420AE0);
