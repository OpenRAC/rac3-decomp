#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_match_loading_screen */
/* log: */
typedef int u128_t __attribute__((mode(TI)));
__asm__(".extern mp_screen_width, 16");
extern s32 mp_screen_width;
__asm__(".extern mp_screen_height, 16");
extern s32 mp_screen_height;
extern s32 mp_preview_half_width;
extern s32 mp_preview_half_width_ready;
extern s32 mp_preview_half_height;
extern s32 mp_preview_half_height_ready;
extern s32 mp_match_panel_crop;
extern f32 mp_map_backdrop_opacity;
extern u8 mp_preview_rotation[];
extern u8 mp_view_rotation[];
extern void mp_euler_rows(void *, void *);
extern void mp_build_view_matrices(void);
extern void mp_begin_texture_chain(s32);
extern void mp_scroll_map_backdrop(s32);
extern void mp_darken_picture(s32, s32, s32, s32);
extern long mp_effect_tex0(s32);
extern void mp_draw_glyph_quad(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void mp_draw_loading_grid(s32);
extern void mp_draw_loading_rules(void);
extern void mp_draw_match_loading_caption(s32 *, s32 *);
extern void mp_draw_loading_tip(void);
extern void mp_draw_loading_weapons(void);
extern void mp_link_texture_chain(void);

/* mp_draw_match_loading_screen: Set up the preview camera. Draw the scrolling map under the
   four panel tiles, then add the rules, loading caption, tip and weapon icons. */
void mp_draw_match_loading_screen(void) {
    mp_euler_rows(mp_view_rotation, mp_preview_rotation);
    *(u128_t *)(mp_view_rotation - 0x20) = *(u128_t *)(mp_preview_rotation - 0x10);
    mp_build_view_matrices();
    if (mp_preview_half_width_ready == 0) {
        mp_preview_half_width_ready = 1;
        mp_preview_half_width = mp_screen_width >> 1;
    }
    if (mp_preview_half_height_ready == 0) {
        mp_preview_half_height_ready = 1;
        mp_preview_half_height = mp_screen_height >> 1;
    }
    mp_begin_texture_chain(1);
    mp_scroll_map_backdrop(*(s32 *)(mp_preview_rotation - 0x24) + 0x1A);
    mp_darken_picture(0, 0, 0, (s32)(mp_map_backdrop_opacity * 128.0f));
    mp_draw_glyph_quad(0, 0, mp_preview_half_width, mp_preview_half_height, 0, mp_match_panel_crop, 0x100, 0x100 - mp_match_panel_crop, (s32)0x80808080, mp_effect_tex0(0x18));
    mp_draw_glyph_quad(mp_preview_half_width, 0, mp_preview_half_width, mp_preview_half_height, 0, mp_match_panel_crop, 0x100, 0x100 - mp_match_panel_crop, (s32)0x80808080, mp_effect_tex0(0x19));
    mp_draw_glyph_quad(0, mp_preview_half_height, mp_preview_half_width, mp_preview_half_height, 0, 0, 0x100, 0x100 - mp_match_panel_crop, (s32)0x80808080, mp_effect_tex0(0x16));
    mp_draw_glyph_quad(mp_preview_half_width, mp_preview_half_height, mp_preview_half_width, mp_preview_half_height, 0, 0, 0x100, 0x100 - mp_match_panel_crop, (s32)0x80808080, mp_effect_tex0(0x17));
    mp_draw_loading_grid(10);
    mp_draw_loading_rules();
    mp_draw_match_loading_caption(&mp_preview_half_width, &mp_preview_half_height);
    mp_draw_loading_tip();
    mp_draw_loading_weapons();
    mp_link_texture_chain();
}
/* localdecomp:end mp_draw_match_loading_screen */
