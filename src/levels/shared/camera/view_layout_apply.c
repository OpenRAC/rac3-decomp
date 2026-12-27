#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/view_layout_apply.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L01_00403168 */
typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    s32 unk_20;
    f32 unk_24;
} ViewLayout;


extern s16 screen_state_l01[];
extern ViewLayout view_layout_table[];
extern struct FogFlashViewSettings fog_flash_view_settings;
typedef struct {
    s32 w;
    s32 h;
    s32 cx;
    s32 cy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} ViewRect;
extern ViewRect view_rect __attribute__((section(".sdata")));
extern s32 camera_active_index;
__asm__(".extern D_L01_001D52F0, 16");
extern s32 D_L01_001D7B88[] __attribute__((section(".sdata")));
extern s32 D_L01_001D7B80;

extern void gui_set_screen_size_forward_l01(f32, f32);
extern void packet_set_scissor(s32, s32, s32, s32);
extern void view_projection_setup(void);
extern void zoom_scaled_distances_set(s32);

/* Sets up the screen for view layout idx: the viewport size and rectangle, the scissor, and the
   view's center, half sizes and zoom. */
void view_layout_apply(s32 layout_index) {
    ViewLayout *layout = &view_layout_table[layout_index];
    s32 w, h;
    s32 left, right, top, bottom;
    s16 screen_w, screen_h;
    f32 fw, fh;

    w = (s32)((f32)screen_state_l01[0xA8] * layout->unk_10);
    h = (s32)((f32)screen_state_l01[0xA9] * layout->unk_14);
    view_rect.w = w;
    view_rect.h = h;
    gui_set_screen_size_forward_l01((f32)w, (f32)h);

    screen_w = screen_state_l01[0xA8];
    screen_h = screen_state_l01[0xA9];
    view_rect.cx = (s32)(screen_w * (layout->unk_18 + 0.5f));
    view_rect.cy = (s32)(screen_h * (layout->unk_1C + 0.5f));
    view_rect.x0 = (view_rect.cx + (0x800 - (screen_w >> 1)) - (view_rect.w >> 1)) * 16;
    view_rect.y0 = (view_rect.cy + (0x800 - (screen_h >> 1)) - (view_rect.h >> 1)) * 16;
    view_rect.x1 = view_rect.x0 + view_rect.w * 16;
    view_rect.y1 = view_rect.y0 + view_rect.h * 16;
    left = (s32)(screen_w * layout->unk_00);
    right = (s32)(screen_w * layout->unk_04) - 1;
    top = (s32)(screen_h * layout->unk_08);
    bottom = (s32)(screen_h * layout->unk_0C) - 1;
    fog_flash_view_settings.unk_240 = left;
    fog_flash_view_settings.unk_244 = right;
    fog_flash_view_settings.top = top;
    fog_flash_view_settings.bottom = bottom;
    packet_set_scissor(left, right, top, bottom);

    fog_flash_view_settings.unk_268 = layout->unk_20;
    fog_flash_view_settings.unk_B0 = fog_flash_view_settings.unk_B0 * layout->unk_24;
    fw = screen_state_l01[0xA8];
    fh = screen_state_l01[0xA9];
    fog_flash_view_settings.unk_210 = fw * (layout->unk_10 * 0.5f);
    fog_flash_view_settings.unk_214 = fh * (layout->unk_14 * 0.5f);
    fog_flash_view_settings.unk_218 = fog_flash_view_settings.unk_210 * 4.0f;
    fog_flash_view_settings.unk_21C = fog_flash_view_settings.unk_214 * 4.0f;
    fog_flash_view_settings.unk_1A0 = fw * layout->unk_18 + 2048.0f;
    fog_flash_view_settings.unk_1A4 = fh * layout->unk_1C + 2048.0f;
    view_projection_setup();
    D_L01_001D7B80 = D_L01_001D7B88[camera_active_index];
    zoom_scaled_distances_set(0);
}
/* localdecomp:end func_L01_00403168 */
