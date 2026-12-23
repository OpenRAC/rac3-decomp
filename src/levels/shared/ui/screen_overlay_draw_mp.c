#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/screen_overlay_draw_mp.h"

typedef struct { u8 p0[8]; s32 w8; } MpVramLayoutView;

/* localdecomp:start func_L39_0058B0D8 */
extern MpVramLayoutView mp_vram_layout;
extern s16 mp_video_state[];
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);

/* Draws a full-screen rectangle from a settings block: the color at +4 (nothing if its alpha is
   zero) with the blend register value at +8, and depth writes off. */
void screen_overlay_draw_mp(char *effect) {
    if (*(unsigned long *)(effect + 8) != 0) {
        packet_set_gs_register(0x42, *(unsigned long *)(effect + 8) & 0xFF000000FFUL);
    }
    if (*(s32 *)(effect + 4) & 0xFF000000) {
        packet_set_gs_register(0x4E, ((long)(mp_vram_layout.w8 >> 13) | 0x1000000) | (1L << 32));
        fx_screen_rect(0, mp_video_state[0xA9], 0, mp_video_state[0xA8], *(u32 *)(effect + 4));
        packet_set_gs_register(0x4E, (mp_vram_layout.w8 >> 13) | 0x1000000);
    }
    if (*(unsigned long *)(effect + 8) != 0) {
        packet_set_gs_register(0x42, 0x8000000044UL);
    }
}
/* localdecomp:end func_L39_0058B0D8 */

/* localdecomp:start func_L39_0058B1B8 */
__asm__(".extern D_L39_0024CAD0_b, 4");
extern u32 *draw_chain_next_mp;
extern u32 *draw_chain_next_mp_b;
extern u8 mp_darken_packet[];

/* Blends the color r, g, b with alpha a over the whole screen, with depth writes off and the
   blend mode currently set. */
void screen_fill_rgba_mp(s32 r, s32 g, s32 b, s32 a) {
    packet_set_gs_register(0x4E, ((long)(mp_vram_layout.w8 >> 13) | 0x31000000) | (1L << 32));
    packet_set_gs_register(1, r | ((long)g << 8) | ((long)b << 16) | ((long)a << 24));
    draw_chain_next_mp[0] = 0x30000014;
    draw_chain_next_mp[1] = (u32)mp_darken_packet;
    draw_chain_next_mp[2] = 0;
    draw_chain_next_mp[3] = 0x50000014;
    draw_chain_next_mp_b = draw_chain_next_mp + 4;
    packet_set_gs_register(0x4E, 0x31000000 | (mp_vram_layout.w8 >> 13));
}
/* localdecomp:end func_L39_0058B1B8 */
