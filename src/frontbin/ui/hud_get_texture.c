#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_get_texture.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 hud_get_texture(s32, s32);
extern s32 hud_get_texture();
/* --- end of declarations from other files --- */

/* declarations of 396690.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void hud_widgets_draw(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } HudAnimDef;
extern HudAnimDef *hud_anim_defs[];
s32 hud_anim_find(s32);

typedef struct { u8 p0[0x18]; void (*f18)(void *); u8 p1c[0x74]; } HudWidgetDraw;
extern HudWidgetDraw front_hud_widget_slots[];
extern s32 front_gui_hidden;
extern s32 front_letterbox_requested;
extern s32 front_hud_draw_depth;
extern s32 front_hud_fade_level_timer;
extern s32 front_hud_fade_level;
extern s32 D_001D9E00;
extern s32 game_mode;

/* localdecomp:start func_00396968 */
typedef struct { s16 a; s16 b; } HudTexPair;
typedef struct { s32 w; s32 pad; } HudImageWord;
extern u8 front_hud_icon_lookup_failed;
extern HudTexPair *hud_frame_refs[];
extern HudImageWord *hud_image_pages[];
extern HudImageWord *hud_palette_pages[];
/* Looks up icon_id in the HUD animation table and returns the texture index of its frame, or 0
   if there is no such frame or either of its images is not loaded (top bit set). Once a lookup
   returns -1, `front_hud_icon_lookup_failed` latches and every later call returns 0. */
s32 hud_get_texture(s32 icon_id, s32 frame) {
    s32 entry_index;
    s32 texture;
    u32 mask;
    HudAnimDef *entry;
    HudTexPair *pair;
    if (front_hud_icon_lookup_failed == 0) {
        entry_index = hud_anim_find(icon_id);
        front_hud_icon_lookup_failed = (u32)entry_index >> 31;
        entry = (HudAnimDef *)((entry_index << 3) + (s32)hud_anim_defs[0]);
        if (entry->x0 != 0xFFFF && frame < entry->x2) {
            texture = entry->x4 + frame;
            pair = (HudTexPair *)((texture << 2) + (s32)hud_frame_refs[0]);
            if ((hud_palette_pages[0][pair->a].w & 0x80000000) == 0) {
                return (hud_image_pages[0][pair->b].w & 0x80000000) ? 0 : texture;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00396968 */
