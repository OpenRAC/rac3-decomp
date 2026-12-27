#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"

/* localdecomp:start func_L39_00605878 */
typedef struct {
    u32 rgb : 24;
    u32 alpha : 8;
} QuickSelectSpriteColour;

typedef struct {
    u8 pad0[0x5C8];
    u32 col0;
    u8 pad5CC[0x2C];
    u32 col1;
    u8 pad5FC[0x68];
    u8 elem[8][0x30];
} QuickSelectRadialMenuMp;

extern s32 *mp_local_player_count;
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void widget_set_position(void *, f32, f32, f32, f32);
extern void widget_set_size(void *, f32, f32, f32, f32);
extern s32 widget_get_color_mp(void *);

extern f32 D_001D9F60_sda;
__asm__(".extern D_001D9F60_sda, 4");
extern s32 D_001D9F64_sda;
__asm__(".extern D_001D9F64_sda, 4");
extern s32 D_001D9F68_sda;
__asm__(".extern D_001D9F68_sda, 4");
extern f32 D_001D9F6C_sda;
__asm__(".extern D_001D9F6C_sda, 4");
extern f32 D_001D9F70_sda;
__asm__(".extern D_001D9F70_sda, 4");
extern f32 D_001D9F74_sda;
__asm__(".extern D_001D9F74_sda, 4");
extern s32 D_001D9F78_sda;
__asm__(".extern D_001D9F78_sda, 4");
extern s32 D_001D9F7C_sda;
__asm__(".extern D_001D9F7C_sda, 4");
extern s32 D_001D9F80_sda;
__asm__(".extern D_001D9F80_sda, 4");
extern s32 D_001D9F84_sda;
__asm__(".extern D_001D9F84_sda, 4");
extern f32 D_001D9F88_sda;
__asm__(".extern D_001D9F88_sda, 4");
extern f32 D_001D9F8C_sda;
__asm__(".extern D_001D9F8C_sda, 4");
extern f32 D_001D9F90_sda;
__asm__(".extern D_001D9F90_sda, 4");
extern s32 D_001D9F94_sda;
__asm__(".extern D_001D9F94_sda, 4");
extern s32 D_001D9F98_sda;
__asm__(".extern D_001D9F98_sda, 4");
extern s32 D_001D9F9C_sda;
__asm__(".extern D_001D9F9C_sda, 4");

/* Positions, sizes and colors the eight ring sprites of the radial menu, with a smaller layout
   when three or more players share the screen. */
void quick_select_layout_mp(QuickSelectRadialMenuMp *menu) {
    s32 i;
    s32 a;
    s32 b;
    s32 h;
    s32 d;
    f32 e;
    f32 f;
    f32 g;
    f32 angle;
    f32 x;
    f32 y;

    for (i = 0; i < 8; i++) {
        a = D_001D9F80_sda;
        if (*mp_local_player_count >= 3) {
            D_001D9F60_sda = 18.0f;
            a = D_001D9F64_sda;
            b = D_001D9F68_sda;
            e = D_001D9F6C_sda;
            f = D_001D9F70_sda;
            g = D_001D9F74_sda;
            h = D_001D9F78_sda;
            d = D_001D9F7C_sda;
        } else {
            b = D_001D9F84_sda;
            e = D_001D9F88_sda;
            f = D_001D9F8C_sda;
            g = D_001D9F90_sda;
            h = D_001D9F94_sda;
            d = D_001D9F98_sda;
        }
        angle = angle_add((f32)i * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(h + a + (s32)(e * fast_cos(angle) * f));
        y = (f32)(d + b + (s32)(e * fast_sin(angle) * g));
        widget_set_position(&menu->elem[i], x, y, 0.0f, 0.0f);
        widget_set_size(&menu->elem[i], D_001D9F60_sda, D_001D9F60_sda, 0.0f, 0.0f);
        ((QuickSelectSpriteColour *)widget_get_color_mp(&menu->elem[i]))->rgb = D_001D9F9C_sda;
    }
    ((QuickSelectSpriteColour *)widget_get_color_mp(&menu->col0))->rgb = 0x6EC8FF;
    ((QuickSelectSpriteColour *)widget_get_color_mp(&menu->col1))->rgb = 0x6EC8FF;
}
/* localdecomp:end func_L39_00605878 */

/* localdecomp:start func_L39_00605AA8 */
/* from the frontend's `weapon_panel_reset_wheel_front` (first half) */
extern void widget_set_visible(void *, s32);
extern void tween_play(void *, s32);
extern void tween_jump_to_end(void *);

/* Stores arg1 as the menu's state and, if an entry was selected, clears it, plays the six tweens
   backwards and repositions the side widgets for the number of players. */
void quick_select_close_mp(struct QuickSelectCloseMenu *menu, s32 state) {
    u8 *fx_f;
    u8 *fx_e;
    u8 *fx_d;
    u8 *fx_c;
    u8 *fx_a;
    u8 *fx_b;

    menu->unk_B38 = state;
    if (menu->unk_B3C != 0) {
        menu->unk_B3C = 0;
        widget_set_visible(&menu->unk_00[1576], 0);
        fx_a = menu->unk_7E8;
        tween_play(fx_a, 1);
        fx_b = menu->unk_870;
        tween_play(fx_b, 1);
        fx_c = menu->unk_8F8;
        tween_play(fx_c, 1);
        fx_d = menu->unk_980;
        tween_play(fx_d, 1);
        fx_e = menu->unk_A08;
        tween_play(fx_e, 1);
        fx_f = menu->unk_A90;
        tween_play(fx_f, 1);
        tween_jump_to_end(fx_a);
        tween_jump_to_end(fx_b);
        tween_jump_to_end(fx_c);
        tween_jump_to_end(fx_d);
        tween_jump_to_end(fx_e);
        tween_jump_to_end(fx_f);
        if (*mp_local_player_count >= 3) {
            widget_set_position(&menu->unk_00[1360], 89.0f, 245.0f, 0.0f, 0.0f);
            widget_set_position(&menu->unk_00[1420], 89.0f, 245.0f, 0.0f, 0.0f);
            widget_set_position(&menu->unk_00[1480], 24.0f, 161.0f, 0.0f, 0.0f);
            widget_set_position(&menu->unk_00[1528], 23.0f, 161.0f, 0.0f, 0.0f);
            widget_set_size(&menu->unk_00[1480], 20.0f, 20.0f, 0.0f, 0.0f);
            widget_set_size(&menu->unk_00[1528], 20.0f, 20.0f, 0.0f, 0.0f);
        } else if (*mp_local_player_count >= 2) {
            widget_set_position(&menu->unk_00[1360], 78.0f, 256.0f, 0.0f, 0.0f);
            widget_set_position(&menu->unk_00[1420], 78.0f, 256.0f, 0.0f, 0.0f);
            widget_set_position(&menu->unk_00[1480], 59.0f, 151.0f, 0.0f, 0.0f);
            widget_set_position(&menu->unk_00[1528], 59.0f, 151.0f, 0.0f, 0.0f);
            widget_set_size(&menu->unk_00[1480], 24.0f, 24.0f, 0.0f, 0.0f);
            widget_set_size(&menu->unk_00[1528], 24.0f, 24.0f, 0.0f, 0.0f);
        } else {
            widget_set_position(&menu->unk_00[1360], 52.0f, 281.0f, 0.0f, 0.0f);
            widget_set_position(&menu->unk_00[1420], 52.0f, 281.0f, 0.0f, 0.0f);
            widget_set_position(&menu->unk_00[1480], 24.0f, 278.0f, 0.0f, 0.0f);
            widget_set_position(&menu->unk_00[1528], 23.0f, 277.0f, 0.0f, 0.0f);
            widget_set_size(&menu->unk_00[1480], 32.0f, 32.0f, 0.0f, 0.0f);
            widget_set_size(&menu->unk_00[1528], 32.0f, 32.0f, 0.0f, 0.0f);
        }
    }
}
/* localdecomp:end func_L39_00605AA8 */
