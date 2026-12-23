#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005EBCB8 (src/levels/shared/L39_005EB698.c) */
extern s32 gui_context_index(void);
typedef struct { u8 pad[0x74]; s32 t[4][4]; } S_005EBAF0_A;
extern s32 camera_options_mode_us[] __attribute__((section(".sdata")));
extern S_005EBAF0_A mp_player_settings_us;

/* localdecomp:start func_L39_005E9748 */
extern s32 camera_options_mode_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00243E0C, 4");
__asm__(".extern D_L39_00243E10, 4");
__asm__(".extern D_L39_00243E14, 4");
extern f32 camera_slider_left_x_us;
extern f32 D_L39_00243E10;
extern f32 D_L39_00243E14;
extern s32 gui_context_index(void);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);

void camera_options_update_slider_us(void) {
    f32 v[2];
    s32 i;
    f32 q;
    f32 s;
    f32 k1;
    f32 k2;
    f32 z;
    i = gui_context_index();
    k1 = 0.012f;
    k2 = 0.007f;
    z = 0.0f;
    v[0] = z;
    v[1] = z;
    q = (f32)mp_player_settings_us.t[camera_options_mode_us[i]][i] / 100.0f;
    gui_element_get_position(0x54003D, &v[0], &v[1]);
    s = camera_slider_left_x_us + D_L39_00243E14;
    v[0] = s + k2 + (D_L39_00243E10 - s - k1) * q;
    gui_element_set_position(0x54003D, v[0], v[1]);
}
/* localdecomp:end func_L39_005E9748 */
