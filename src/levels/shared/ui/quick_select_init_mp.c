#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/quick_select_init_mp.h"
#include "structs/ui_types.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_006044E0 */

extern u8 quick_select_mp_back_ammo_name[];
extern u8 quick_select_mp_outline_ammo_name[];
extern u8 quick_select_mp_weapon_xp_name[];
extern u8 quick_select_mp_ammo_text_name[];
extern u8 quick_select_mp_ammo_icon_name[];
extern u8 quick_select_mp_back_bolt_name[];
extern u8 quick_select_mp_outline_bolt_name[];
extern u8 quick_select_mp_bolt_text_name[];
extern u8 quick_select_mp_bolt_icon_name[];
extern u8 quick_select_mp_back_name[];
extern u8 quick_select_mp_border_name[];
extern u8 quick_select_mp_selection_name[];
extern u8 quick_select_mp_icon_fields_name[];
extern u8 quick_select_mp_icon_back_name[];
extern u8 quick_select_mp_trim_name[];
extern u8 quick_select_mp_swap_background_name[];
extern u8 quick_select_mp_swap_trim_name[];
extern u8 quick_select_mp_swap_button_name[];
extern u8 quick_select_mp_swap_button_shadow_name[];
extern u8 quick_select_mp_slot_model_format_name[];
extern u8 quick_select_mp_slot_icon_format_name[];
extern s32 quick_select_mp_icon_initial_center_x;
extern s32 quick_select_mp_icon_initial_center_y;
extern f32 quick_select_mp_icon_initial_radius;
extern f32 quick_select_mp_icon_initial_scale_x;
extern f32 quick_select_mp_icon_initial_scale_y;
extern s32 quick_select_mp_icon_initial_offset_x;
extern s32 quick_select_mp_icon_initial_offset_y;
extern s32 quick_select_mp_icon_center_x;
extern s32 quick_select_mp_icon_center_y;
extern f32 quick_select_mp_icon_radius;
extern f32 quick_select_mp_icon_scale_x;
extern f32 quick_select_mp_icon_scale_y;
extern s32 quick_select_mp_icon_offset_x;
extern s32 quick_select_mp_icon_offset_y;
extern s32 quick_select_mp_icon_color;
extern s32 mp_player_settings[];
__asm__(".extern D_L39_00245634, 4");
__asm__(".extern D_L39_00245638, 4");
__asm__(".extern D_L39_0024563C, 4");
__asm__(".extern D_L39_00245640, 4");
__asm__(".extern D_L39_00245644, 4");
__asm__(".extern D_L39_00245648, 4");
__asm__(".extern D_L39_0024564C, 4");
__asm__(".extern D_L39_00245650, 4");
__asm__(".extern D_L39_00245654, 4");
__asm__(".extern D_L39_00245658, 4");
__asm__(".extern D_L39_0024565C, 4");
__asm__(".extern D_L39_00245660, 4");
__asm__(".extern D_L39_00245664, 4");
__asm__(".extern D_L39_00245668, 4");
__asm__(".extern D_L39_0024566C, 4");


extern void mp_memset(void *, s32, s32);
extern void mp_sprintf();
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 widget_get_size_mp(void *);
extern s32 *widget_get_color_mp();
extern void widget_set_position(void *, f32, f32, f32, f32);
extern void widget_share_size_front(void *, s32);
extern void widget_share_visibility(void *, s32);
extern void widget_set_size(void *, f32, f32, f32, f32);
extern void widget3d_init();
extern void widget3d_set_model(u8 *, u8 *, s32);
extern void sprite_widget_init();
extern void sprite_widget_set_sprite(u8 *, s32, s32);
extern void text_widget_init();
extern void text_widget_set_alignment(void *, s32);
extern void level_text_widget_set_text(void *, s32);
extern void *pool_l39_alloc();
extern s32 placement_new(s32, s32);

extern void tween_init(GuiTween *);
extern void hud_anim_set_property(void *, s32);
extern void tween_set_interpolator(void *, s32);
extern u8 tween_set_running(void *, u8);
extern void tween_set_key(QuickSelectInitView *, s32, f32, f32, f32, f32, f32);
extern void tween_set_tangents(TweenTangentPairMp *, s32, f32, f32);
extern void tween_set_key_count(void *, s32);
extern void tween_play(u8 *, s32);
extern void tween_set_mode(void *, s32);
extern void tween_set_speed(void *, f32);

typedef void (*Init_003AD7D8)(void *, s32);

/* Builds one player's radial selection menu: its models, text, sprites, eight slots placed
   around a circle and the tweens that animate them. */
void quick_select_init_mp(QuickSelectMenuBuildMp *menu, u8 *archive_base, s32 pool) {
    char buf[16];
    s32 j;
    f32 *block;
    f32 x, y, angle;
    s32 col;
    f32 fcf;

    menu->unk_B40 = 0;
    menu->unk_B44 = 0;
    widget3d_init(&menu->back_ammo, quick_select_mp_back_ammo_name, pool);
    widget3d_set_model((u8 *)&menu->back_ammo, archive_base + 0x7090, 0);
    widget_set_position(&menu->back_ammo, 10.0f, 10.0f, 0.0f, 0.0f);
    menu->back_ammo.flag3A = 1;
    widget3d_init(&menu->outline_ammo, quick_select_mp_outline_ammo_name, pool);
    widget_set_position(&menu->outline_ammo, 10.0f, 10.0f, 0.0f, 0.0f);
    widget3d_set_model((u8 *)&menu->outline_ammo, archive_base + 0x7090, 0);
    menu->outline_ammo.flag3A = 1;
    widget3d_init(&menu->weapon_xp, quick_select_mp_weapon_xp_name, pool);
    widget_set_position(&menu->weapon_xp, 10.0f, 18.5f, 0.0f, 0.0f);
    widget3d_set_model((u8 *)&menu->weapon_xp, archive_base + 0x7090, 0);
    menu->weapon_xp.flag3A = 1;

    mp_memset(menu->bufB4, 0, 0x18);
    text_widget_init(&menu->ammo_text, quick_select_mp_ammo_text_name, pool);
    widget_set_size(&menu->ammo_text, 0.9f, 0.0f, 0.0f, 0.0f);
    level_text_widget_set_text(&menu->ammo_text, (s32)menu->bufB4);
    widget_set_position(&menu->ammo_text, 64.0f, 15.0f, 0.0f, 0.0f);
    text_widget_set_alignment(&menu->ammo_text, 0);
    sprite_widget_init(&menu->ammo_icon, quick_select_mp_ammo_icon_name, pool);
    widget_set_size(&menu->ammo_icon, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(&menu->ammo_icon, 20.0f, 15.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&menu->ammo_icon) = 0x60F0F0B0;

    widget3d_init(&menu->back_bolt, quick_select_mp_back_bolt_name, pool);
    widget_set_position(&menu->back_bolt, 498.0f, 10.0f, 0.0f, 0.0f);
    widget3d_set_model((u8 *)&menu->back_bolt, archive_base + 0x7090, 0);
    widget3d_init(&menu->outline_bolt, quick_select_mp_outline_bolt_name, pool);
    widget_set_position(&menu->outline_bolt, 498.0f, 10.0f, 0.0f, 0.0f);
    widget3d_set_model((u8 *)&menu->outline_bolt, archive_base + 0x7090, 0);

    mp_memset(menu->buf1B8, 0, 0x18);
    text_widget_init(&menu->bolt_text, quick_select_mp_bolt_text_name, pool);
    widget_set_size(&menu->bolt_text, 0.9f, 0.0f, 0.0f, 0.0f);
    level_text_widget_set_text(&menu->bolt_text, (s32)menu->buf1B8);
    widget_set_position(&menu->bolt_text, 440.0f, 15.0f, 0.0f, 0.0f);
    text_widget_set_alignment(&menu->bolt_text, 2);
    sprite_widget_init(&menu->bolt_icon, quick_select_mp_bolt_icon_name, pool);
    widget_set_size(&menu->bolt_icon, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(&menu->bolt_icon, 457.0f, 15.0f, 0.0f, 0.0f);
    sprite_widget_set_sprite((u8 *)&menu->bolt_icon, 0x7567, 0);

    if (pool != 0) {
        block = (f32 *)placement_new(0x10, (s32)pool_l39_alloc(pool));
        menu->visibility = block;
        block[1] = 0.0f;
        block[2] = 0.0f;
        block[3] = 0.0f;
        block[0] = 0.0f;
    }

    col = 0x1465B7;
    widget3d_init(&menu->back, quick_select_mp_back_name, pool);
    widget3d_set_model((u8 *)&menu->back, archive_base + 0x7090, 0x29);
    widget_set_size(&menu->back, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(&menu->back, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&menu->back) = col;
    widget_share_visibility(&menu->back, (s32)menu->visibility);
    menu->back.flag3A = 1;

    col = 0x2299DE;
    widget3d_init(&menu->border, quick_select_mp_border_name, pool);
    widget3d_set_model((u8 *)&menu->border, archive_base + 0x7090, 0x25);
    widget_set_size(&menu->border, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(&menu->border, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&menu->border) = col;
    widget_share_visibility(&menu->border, (s32)menu->visibility);
    menu->border.flag3A = 1;

    col = 0xFFFEED;
    widget3d_init(&menu->selection, quick_select_mp_selection_name, pool);
    widget3d_set_model((u8 *)&menu->selection, archive_base + 0x7090, 0x2A);
    widget_set_position(&menu->selection, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&menu->selection) = col;
    widget_set_visible(&menu->selection, 0);
    menu->selection.flag3A = 1;

    col = 0x8000FFFF;
    widget3d_init(&menu->icon_fields, quick_select_mp_icon_fields_name, pool);
    widget3d_set_model((u8 *)&menu->icon_fields, archive_base + 0x7090, 0x27);
    widget_set_position(&menu->icon_fields, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&menu->icon_fields) = col;
    widget_share_visibility(&menu->icon_fields, (s32)menu->visibility);
    menu->icon_fields.flag3A = 1;

    col = 0x80FFFF00;
    widget3d_init(&menu->icon_back, quick_select_mp_icon_back_name, pool);
    widget3d_set_model((u8 *)&menu->icon_back, archive_base + 0x7090, 0x28);
    widget_set_position(&menu->icon_back, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&menu->icon_back) = col;
    widget_share_visibility(&menu->icon_back, (s32)menu->visibility);
    menu->icon_back.flag3A = 1;

    col = 0x800000FF;
    widget3d_init(&menu->trim, quick_select_mp_trim_name, pool);
    widget3d_set_model((u8 *)&menu->trim, archive_base + 0x7090, 0x26);
    widget_set_position(&menu->trim, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&menu->trim) = col;
    widget_share_visibility(&menu->trim, (s32)menu->visibility);
    menu->trim.flag3A = 1;

    col = 0x800000FF;
    widget3d_init(&menu->swap_background, quick_select_mp_swap_background_name, pool);
    widget3d_set_model((u8 *)&menu->swap_background, archive_base + 0x7090, 0x8B);
    widget_set_position(&menu->swap_background, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&menu->swap_background) = col;
    widget_share_visibility(&menu->swap_background, (s32)menu->visibility);
    menu->swap_background.flag3A = 1;
    block = (f32 *)widget_get_size_mp(&menu->swap_background);
    *block = -*block;

    col = 0x800000FF;
    widget3d_init(&menu->swap_trim, quick_select_mp_swap_trim_name, pool);
    widget3d_set_model((u8 *)&menu->swap_trim, archive_base + 0x7090, 0x8A);
    widget_set_position(&menu->swap_trim, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&menu->swap_trim) = col;
    widget_share_visibility(&menu->swap_trim, (s32)menu->visibility);
    menu->swap_trim.flag3A = 1;
    block = (f32 *)widget_get_size_mp(&menu->swap_trim);
    *block = -*block;

    sprite_widget_init(&menu->swap_button, quick_select_mp_swap_button_name, pool);
    widget_set_size(&menu->swap_button, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(&menu->swap_button, 24.0f, 278.0f, 0.0f, 0.0f);
    sprite_widget_set_sprite((u8 *)&menu->swap_button, 0xED51, 0);
    widget_set_visible(&menu->swap_button, 0);
    *(s32 *)widget_get_color_mp(&menu->swap_button) = 0xF0F0B0;

    sprite_widget_init(&menu->swap_button_shadow, quick_select_mp_swap_button_shadow_name, pool);
    widget_set_size(&menu->swap_button_shadow, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(&menu->swap_button_shadow, 23.0f, 277.0f, 0.0f, 0.0f);
    sprite_widget_set_sprite((u8 *)&menu->swap_button_shadow, 0xED56, 0);
    widget_set_visible(&menu->swap_button_shadow, 0);
    *(s32 *)widget_get_color_mp(&menu->swap_button_shadow) = 0xF0F0B0;

    {
    s32 i;
    for (i = 0; i < 8; i++) {
        col = 0x1465B7;
        mp_sprintf(buf, quick_select_mp_slot_model_format_name, i);
        widget3d_init(&menu->items[i], buf, pool);
        widget3d_set_model((u8 *)&menu->items[i], archive_base + 0x7090, i + 3);
        widget_set_size(&menu->items[i], 1.0f, 1.0f, 0.0f, 0.0f);
        widget_set_position(&menu->items[i], 125.0f, 208.0f, 0.0f, 0.0f);
        widget_share_visibility(&menu->items[i], (s32)menu->visibility);
        menu->items[i].flag3A = 1;
        *(s32 *)widget_get_color_mp(&menu->items[i]) = col;

        col = 0xF0F0B0;
        mp_sprintf(buf, quick_select_mp_slot_icon_format_name, i);
        sprite_widget_init(&menu->rings[i], buf, pool);
        widget_set_visible(&menu->rings[i], 0);
        angle = angle_add((f32)i * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(quick_select_mp_icon_initial_offset_x + quick_select_mp_icon_initial_center_x + (s32)(quick_select_mp_icon_initial_radius * fast_cos(angle) * quick_select_mp_icon_initial_scale_x));
        y = (f32)(quick_select_mp_icon_initial_offset_y + quick_select_mp_icon_initial_center_y + (s32)(quick_select_mp_icon_initial_radius * fast_sin(angle) * quick_select_mp_icon_initial_scale_y));
        widget_set_position(&menu->rings[i], x, y, 0.0f, 0.0f);
        widget_set_size(&menu->rings[i], 32.0f, 32.0f, 0.0f, 0.0f);
        *(s32 *)widget_get_color_mp(&menu->rings[i]) = col;
    }
    }

    {
        s32 *q = (s32 *)widget_get_color_mp(&menu->swap_button);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }
    {
        s32 *q = (s32 *)widget_get_color_mp(&menu->swap_button_shadow);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }

    for (j = 0; j < 8; j++) {
        angle = angle_add((f32)j * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(quick_select_mp_icon_offset_x + quick_select_mp_icon_center_x + (s32)(quick_select_mp_icon_radius * fast_cos(angle) * quick_select_mp_icon_scale_x));
        y = (f32)(quick_select_mp_icon_offset_y + quick_select_mp_icon_center_y + (s32)(quick_select_mp_icon_radius * fast_sin(angle) * quick_select_mp_icon_scale_y));
        widget_set_position(&menu->rings[j], x, y, 0.0f, 0.0f);
        widget_set_size(&menu->rings[j], 32.0f, 32.0f, 0.0f, 0.0f);
        {
            s32 *q = (s32 *)widget_get_color_mp(&menu->rings[j]);
            *q = (*q & 0xFF000000) | (quick_select_mp_icon_color & 0xFFFFFF);
        }
    }

    for (j = 1; j < 8; j++) {
        widget_share_size_front(&menu->items[j], widget_get_size_mp(&menu->items[0]));
        widget_share_size_front(&menu->rings[j], widget_get_size_mp(&menu->rings[0]));
    }
    widget_share_size_front(&menu->back, widget_get_size_mp(&menu->items[0]));

    ((Init_003AD7D8)tween_init)(&menu->fx7E8, pool);
    tween_set_key_count(&menu->fx7E8, 3);
    *(u32 *)&fcf = 0x442D00;
    tween_set_key((QuickSelectInitView *)&menu->fx7E8, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x331465B7;
    tween_set_key((QuickSelectInitView *)&menu->fx7E8, 1, 0.3f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x331465B7;
    tween_set_key((QuickSelectInitView *)&menu->fx7E8, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    tween_set_tangents((TweenTangentPairMp *)&menu->fx7E8, 1, 0.0f, 2.0f);
    hud_anim_set_property(&menu->fx7E8, (s32)widget_get_color_mp(&menu->items[0]));
    tween_set_mode(&menu->fx7E8, 0);
    tween_set_interpolator(&menu->fx7E8, (s32)&menu->unk_B1C);
    tween_play((u8 *)&menu->fx7E8, -1);
    tween_set_speed(&menu->fx7E8, mp_player_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&menu->fx7E8, 0);

    ((Init_003AD7D8)tween_init)(&menu->fx870, pool);
    tween_set_key_count(&menu->fx870, 3);
    tween_set_key((QuickSelectInitView *)&menu->fx870, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tween_set_key((QuickSelectInitView *)&menu->fx870, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_key((QuickSelectInitView *)&menu->fx870, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_anim_set_property(&menu->fx870, widget_get_size_mp(&menu->items[0]));
    tween_set_mode(&menu->fx870, 0);
    tween_set_interpolator(&menu->fx870, (s32)&menu->unk_B18);
    tween_play((u8 *)&menu->fx870, -1);
    tween_set_speed(&menu->fx870, mp_player_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&menu->fx870, 0);

    ((Init_003AD7D8)tween_init)(&menu->fxA08, pool);
    tween_set_key_count(&menu->fxA08, 3);
    *(u32 *)&fcf = 0xF0F0B0;
    tween_set_key((QuickSelectInitView *)&menu->fxA08, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0xF0F0B0;
    tween_set_key((QuickSelectInitView *)&menu->fxA08, 1, 0.5f, fcf, 0.0f, 0.0f, 0.0f);
    tween_set_tangents((TweenTangentPairMp *)&menu->fxA08, 0, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x80FFFFFF;
    tween_set_key((QuickSelectInitView *)&menu->fxA08, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    tween_set_tangents((TweenTangentPairMp *)&menu->fxA08, 1, 0.0f, 0.0f);
    hud_anim_set_property(&menu->fxA08, (s32)widget_get_color_mp(&menu->rings[0]));
    tween_set_mode(&menu->fxA08, 0);
    tween_set_interpolator(&menu->fxA08, (s32)&menu->unk_B1C);
    tween_play((u8 *)&menu->fxA08, -1);
    tween_set_speed(&menu->fxA08, mp_player_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&menu->fxA08, 0);

    ((Init_003AD7D8)tween_init)(&menu->fx8F8, pool);
    tween_set_key_count(&menu->fx8F8, 3);
    *(u32 *)&fcf = 0xF0C070;
    tween_set_key((QuickSelectInitView *)&menu->fx8F8, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x332299DE;
    tween_set_key((QuickSelectInitView *)&menu->fx8F8, 1, 0.3f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x332299DE;
    tween_set_key((QuickSelectInitView *)&menu->fx8F8, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    tween_set_tangents((TweenTangentPairMp *)&menu->fx8F8, 1, 0.0f, 3.0f);
    hud_anim_set_property(&menu->fx8F8, (s32)widget_get_color_mp(&menu->border));
    tween_set_mode(&menu->fx8F8, 0);
    tween_set_interpolator(&menu->fx8F8, (s32)&menu->unk_B1C);
    tween_play((u8 *)&menu->fx8F8, -1);
    tween_set_speed(&menu->fx8F8, mp_player_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&menu->fx8F8, 0);

    ((Init_003AD7D8)tween_init)(&menu->fx980, pool);
    tween_set_key_count(&menu->fx980, 3);
    tween_set_key((QuickSelectInitView *)&menu->fx980, 0, 0.0f, 1.2f, 1.2f, 0.0f, 0.0f);
    tween_set_key((QuickSelectInitView *)&menu->fx980, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_key((QuickSelectInitView *)&menu->fx980, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_anim_set_property(&menu->fx980, widget_get_size_mp(&menu->border));
    tween_set_mode(&menu->fx980, 0);
    tween_set_interpolator(&menu->fx980, (s32)&menu->unk_B18);
    tween_play((u8 *)&menu->fx980, -1);
    tween_set_speed(&menu->fx980, mp_player_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&menu->fx980, 0);

    ((Init_003AD7D8)tween_init)(&menu->fxA90, pool);
    tween_set_key_count(&menu->fxA90, 3);
    tween_set_key((QuickSelectInitView *)&menu->fxA90, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tween_set_key((QuickSelectInitView *)&menu->fxA90, 1, 0.01f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_key((QuickSelectInitView *)&menu->fxA90, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_anim_set_property(&menu->fxA90, (s32)menu->visibility);
    tween_set_mode(&menu->fxA90, 0);
    tween_set_interpolator(&menu->fxA90, (s32)&menu->unk_B18);
    tween_play((u8 *)&menu->fxA90, -1);
    tween_set_speed(&menu->fxA90, mp_player_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&menu->fxA90, 0);

    menu->unk_B28 = 0;
    menu->unk_B2C = -1;
    menu->unk_B30 = 0;
    menu->unk_B34 = -1;
    menu->unk_B38 = 0;
    menu->unk_B3C = -1;
}
/* localdecomp:end func_L39_006044E0 */
