#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of func_003E5128 (boot_elf): 0.13 -> 0.1335 */
#include "common.h"





typedef struct { u8 pad[0x20]; u8 x20; } HudHealthItemFlags;
extern HudHealthItemFlags D_142CA0[];
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern u8 hud_health_layout_current_us;
extern u8 hud_health_layout_changed_us;
extern s32 func_U_00392D38(void);
extern s32 gui_model_set_model(s32, s32, s32);
extern u8 hud_health_layout_current_us;
extern u8 hud_health_layout_changed_us;
extern s32 func_U_00392D38(void);
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
/* localdecomp:start func_U_003E4FE0 */
__asm__(".extern D_U_001D959D, 1");
__asm__(".extern D_U_001D959C, 1");
void hud_health_refresh_layout_boot_us(s32 arg0) {
    HudHealthItemFlags *g = D_142CA0;
    s32 a, b;
    hud_health_layout_changed_us = (g->x20 != hud_health_layout_current_us);
    if (hud_health_layout_changed_us) {
        a = g->x20 ? 0x8E : 0x8C;
        b = g->x20 ? 0x8F : 0x8D;
        hud_health_layout_current_us = g->x20 != 0;
        gui_model_set_model(0x90002, func_U_00392D38(), a);
        gui_model_set_model(0x90001, func_U_00392D38(), b);
        gui_element_set_position_by_id(0x9000C, g->x20 ? 0.4025f : 0.4285f, 0.1315f);
        gui_element_set_size_by_id(0x9000C, 0.6f, 0.6f);
        gui_element_set_position_by_id(0x90007, g->x20 ? 0.4394f : 0.464136f, 0.133499995f);
    }
}
/* localdecomp:end func_U_003E4FE0 */
