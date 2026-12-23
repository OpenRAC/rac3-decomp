#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00677D08.c, which this file was cut from */
extern void texture_paging_begin_mp(s32);
extern void dma_close_draw_section(void);

/* localdecomp:start func_L39_0067A4E0 */
/* log: */
typedef int u128_t __attribute__((mode(TI)));
__asm__(".extern D_00240300, 16");
extern s32 mp_screen_width;
__asm__(".extern D_00240304, 16");
extern s32 mp_screen_height;
extern s32 mp_match_preview_half_width;
extern s32 mp_match_preview_half_width_ready;
extern s32 mp_match_preview_half_height;
extern s32 mp_match_preview_half_height_ready;
extern s32 mp_match_preview_v_crop;
extern f32 mp_match_loading_dim;
extern u8 D_L39_00352D10[];
extern u8 D_L39_0024DE20[];
extern void mat3_from_euler_vu0(void *, void *);
extern void view_matrices_update(void);
extern void texture_paging_begin_mp(s32);
extern void scroll_map_backdrop_mp(s32);
extern void screen_fill_rgba_mp(s32, s32, s32, s32);
extern long texture_tex0_get(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void draw_loading_grid_mp(s32);
extern void draw_loading_rules_mp(void);
extern void draw_match_loading_caption_mp(s32 *, s32 *);
extern void draw_loading_tip_mp(void);
extern void draw_loading_weapons_mp(void);
extern void dma_close_draw_section(void);

/* Draws one frame of the match loading screen: the scrolling map, the four-part map preview, the
   panel lines, rules, caption, tip and weapon icons. */
void draw_match_loading_screen_mp(void) {
    mat3_from_euler_vu0(D_L39_0024DE20, D_L39_00352D10);
    *(u128_t *)(D_L39_0024DE20 - 0x20) = *(u128_t *)(D_L39_00352D10 - 0x10);
    view_matrices_update();
    if (mp_match_preview_half_width_ready == 0) {
        mp_match_preview_half_width_ready = 1;
        mp_match_preview_half_width = mp_screen_width >> 1;
    }
    if (mp_match_preview_half_height_ready == 0) {
        mp_match_preview_half_height_ready = 1;
        mp_match_preview_half_height = mp_screen_height >> 1;
    }
    texture_paging_begin_mp(1);
    scroll_map_backdrop_mp(*(s32 *)(D_L39_00352D10 - 0x24) + 0x1A);
    screen_fill_rgba_mp(0, 0, 0, (s32)(mp_match_loading_dim * 128.0f));
    fx_screen_rect_textured(0, 0, mp_match_preview_half_width, mp_match_preview_half_height, 0, mp_match_preview_v_crop, 0x100, 0x100 - mp_match_preview_v_crop, (s32)0x80808080, texture_tex0_get(0x18));
    fx_screen_rect_textured(mp_match_preview_half_width, 0, mp_match_preview_half_width, mp_match_preview_half_height, 0, mp_match_preview_v_crop, 0x100, 0x100 - mp_match_preview_v_crop, (s32)0x80808080, texture_tex0_get(0x19));
    fx_screen_rect_textured(0, mp_match_preview_half_height, mp_match_preview_half_width, mp_match_preview_half_height, 0, 0, 0x100, 0x100 - mp_match_preview_v_crop, (s32)0x80808080, texture_tex0_get(0x16));
    fx_screen_rect_textured(mp_match_preview_half_width, mp_match_preview_half_height, mp_match_preview_half_width, mp_match_preview_half_height, 0, 0, 0x100, 0x100 - mp_match_preview_v_crop, (s32)0x80808080, texture_tex0_get(0x17));
    draw_loading_grid_mp(10);
    draw_loading_rules_mp();
    draw_match_loading_caption_mp(&mp_match_preview_half_width, &mp_match_preview_half_height);
    draw_loading_tip_mp();
    draw_loading_weapons_mp();
    dma_close_draw_section();
}
/* localdecomp:end func_L39_0067A4E0 */

/* localdecomp:start func_L39_0067A6D0 */
/* Returns the bit number of a weapon in the match's enabled-weapon mask for a weapon id, or -1
   for any other id. */
s32 weapon_mask_bit_mp(s32 weapon_id) {
    s32 bit = -1;
    switch (weapon_id) {
    case 3:
        bit = 0;
        break;
    case 1:
        bit = 1;
        break;
    case 2:
        bit = 2;
        break;
    case 4:
        bit = 3;
        break;
    case 5:
        bit = 4;
        break;
    case 6:
        bit = 5;
        break;
    case 9:
        bit = 6;
        break;
    case 7:
        bit = 7;
        break;
    case 10:
        bit = 8;
        break;
    }
    return bit;
}
/* localdecomp:end func_L39_0067A6D0 */
