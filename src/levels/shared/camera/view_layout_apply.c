#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00403168 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    s32 w20;
    f32 f24;
} ViewLayout;

typedef struct {
    u8 pad0[0xB0];
    f32 fB0;
    u8 padB4[0x1A0 - 0xB4];
    f32 f1A0;
    f32 f1A4;
    u8 pad1A8[0x210 - 0x1A8];
    f32 f210;
    f32 f214;
    f32 f218;
    f32 f21C;
    u8 pad220[0x240 - 0x220];
    s32 w240;
    s32 w244;
    s32 w248;
    s32 w24C;
    u8 pad250[0x268 - 0x250];
    s32 w268;
} ViewRenderSettings;

extern s16 screen_state_l01[];
extern ViewLayout view_layout_table[];
extern ViewRenderSettings fog_flash_view_settings;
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

extern void func_L01_005195E0_00403168(f32, f32);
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

    w = (s32)((f32)screen_state_l01[0xA8] * layout->f10);
    h = (s32)((f32)screen_state_l01[0xA9] * layout->f14);
    view_rect.w = w;
    view_rect.h = h;
    func_L01_005195E0_00403168((f32)w, (f32)h);

    screen_w = screen_state_l01[0xA8];
    screen_h = screen_state_l01[0xA9];
    view_rect.cx = (s32)(screen_w * (layout->f18 + 0.5f));
    view_rect.cy = (s32)(screen_h * (layout->f1C + 0.5f));
    view_rect.x0 = (view_rect.cx + (0x800 - (screen_w >> 1)) - (view_rect.w >> 1)) * 16;
    view_rect.y0 = (view_rect.cy + (0x800 - (screen_h >> 1)) - (view_rect.h >> 1)) * 16;
    view_rect.x1 = view_rect.x0 + view_rect.w * 16;
    view_rect.y1 = view_rect.y0 + view_rect.h * 16;
    left = (s32)(screen_w * layout->f0);
    right = (s32)(screen_w * layout->f4) - 1;
    top = (s32)(screen_h * layout->f8);
    bottom = (s32)(screen_h * layout->fC) - 1;
    fog_flash_view_settings.w240 = left;
    fog_flash_view_settings.w244 = right;
    fog_flash_view_settings.w248 = top;
    fog_flash_view_settings.w24C = bottom;
    packet_set_scissor(left, right, top, bottom);

    fog_flash_view_settings.w268 = layout->w20;
    fog_flash_view_settings.fB0 = fog_flash_view_settings.fB0 * layout->f24;
    fw = screen_state_l01[0xA8];
    fh = screen_state_l01[0xA9];
    fog_flash_view_settings.f210 = fw * (layout->f10 * 0.5f);
    fog_flash_view_settings.f214 = fh * (layout->f14 * 0.5f);
    fog_flash_view_settings.f218 = fog_flash_view_settings.f210 * 4.0f;
    fog_flash_view_settings.f21C = fog_flash_view_settings.f214 * 4.0f;
    fog_flash_view_settings.f1A0 = fw * layout->f18 + 2048.0f;
    fog_flash_view_settings.f1A4 = fh * layout->f1C + 2048.0f;
    view_projection_setup();
    D_L01_001D7B80 = D_L01_001D7B88[camera_active_index];
    zoom_scaled_distances_set(0);
}
/* localdecomp:end func_L01_00403168 */
