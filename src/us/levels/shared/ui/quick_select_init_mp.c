#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/weapons_types.h"
/* localdecomp:start func_L39_00601DE0 */

extern u8 quick_select_mp_back_ammo_name_us[];
extern u8 quick_select_mp_outline_ammo_name_us[];
extern u8 quick_select_mp_weapon_xp_name_us[];
extern u8 quick_select_mp_ammo_text_name_us[];
extern u8 quick_select_mp_ammo_icon_name_us[];
extern u8 quick_select_mp_back_bolt_name_us[];
extern u8 quick_select_mp_outline_bolt_name_us[];
extern u8 quick_select_mp_bolt_text_name_us[];
extern u8 quick_select_mp_bolt_icon_name_us[];
extern u8 quick_select_mp_back_name_us[];
extern u8 quick_select_mp_border_name_us[];
extern u8 quick_select_mp_selection_name_us[];
extern u8 D_L39_00245720_00601DE0[];
extern u8 quick_select_mp_icon_back_name_us[];
extern u8 quick_select_mp_trim_name_us[];
extern u8 quick_select_mp_swap_background_name_us[];
extern u8 quick_select_mp_swap_trim_name_us[];
extern u8 quick_select_mp_swap_button_name_us[];
extern u8 quick_select_mp_swap_button_shadow_name_us[];
extern u8 quick_select_mp_slot_model_format_name_us[];
extern u8 quick_select_mp_slot_icon_format_name_us[];
extern s32 quick_select_mp_icon_initial_center_x_us;
extern s32 quick_select_mp_icon_initial_center_y_us;
extern f32 quick_select_mp_icon_initial_radius_us;
extern f32 D_L39_002457C0_00601DE0;
extern f32 quick_select_mp_icon_initial_scale_y_us;
extern s32 quick_select_mp_icon_initial_offset_x_us;
extern s32 quick_select_mp_icon_initial_offset_y_us;
extern s32 quick_select_mp_icon_center_x_us;
extern s32 quick_select_mp_icon_center_y_us;
extern f32 D_L39_002457D8_00601DE0;
extern f32 quick_select_mp_icon_scale_x_us;
extern f32 quick_select_mp_icon_scale_y_us;
extern s32 quick_select_mp_icon_offset_x_us;
extern s32 quick_select_mp_icon_offset_y_us;
extern s32 quick_select_mp_icon_color_us;
extern s32 mp_player_settings_us[];
__asm__(".extern D_L39_002457B4, 4");
__asm__(".extern D_L39_002457B8, 4");
__asm__(".extern D_L39_002457BC, 4");
__asm__(".extern D_L39_002457C0_00601DE0, 4");
__asm__(".extern D_L39_002457C4, 4");
__asm__(".extern D_L39_002457C8, 4");
__asm__(".extern D_L39_002457CC, 4");
__asm__(".extern D_L39_002457D0, 4");
__asm__(".extern D_L39_002457D4, 4");
__asm__(".extern D_L39_002457D8_00601DE0, 4");
__asm__(".extern D_L39_002457DC, 4");
__asm__(".extern D_L39_002457E0, 4");
__asm__(".extern D_L39_002457E4, 4");
__asm__(".extern D_L39_002457E8, 4");
__asm__(".extern D_L39_002457EC, 4");


extern void mp_memset_us(void *, s32, s32);
extern void mp_sprintf_us();
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 widget_get_size_mp(void *);
extern s32 *widget_get_color_mp_us();
extern void widget_set_position_us(void *, f32, f32, f32, f32);
extern void widget_share_size_us(void *, s32);
extern void widget_share_visibility_us(void *, s32);
extern void widget_set_size_us(void *, f32, f32, f32, f32);
extern void widget3d_init_us();
extern void widget3d_set_model_us(u8 *, u8 *, s32);
extern void sprite_widget_init_us();
extern void sprite_widget_set_sprite_us(u8 *, s32, s32);
extern void text_widget_init_us();
extern void text_widget_set_alignment_us(void *, s32);
extern void level_text_widget_set_text(void *, s32);
extern void *pool_l39_alloc();
extern s32 placement_new(s32, s32);

extern void tween_init_us(GuiTween *);
extern void hud_anim_set_property(void *, s32);
extern void tween_set_interpolator_us(void *, s32);
extern u8 tween_set_running_us(void *, u8);
extern void tween_set_key_us(QuickSelectInitView *, s32, f32, f32, f32, f32, f32);
extern void tween_set_tangents_us(TweenTangentPairMp *, s32, f32, f32);
extern void tween_set_key_count_us(void *, s32);
extern void tween_play_us(u8 *, s32);
extern void tween_set_mode_us(void *, s32);
extern void tween_set_speed_us(void *, f32);

typedef void (*Init_003AD7D8)(void *, s32);

/* Builds one player's radial selection menu: its models, text, sprites, eight slots placed around
   a circle and the tweens that animate them. */
void quick_select_init_mp_us(QuickSelectMenuBuildMp *p, u8 *base, s32 c) {
    char buf[16];
    s32 j;
    f32 *v;
    f32 x, y, a;
    s32 col;
    f32 fcf;

    p->unk_B40 = 0;
    p->unk_B44 = 0;
    widget3d_init_us(&p->back_ammo, quick_select_mp_back_ammo_name_us, c);
    widget3d_set_model_us((u8 *)&p->back_ammo, base + 0x7090, 0);
    widget_set_position_us(&p->back_ammo, 10.0f, 10.0f, 0.0f, 0.0f);
    p->back_ammo.flag3A = 1;
    widget3d_init_us(&p->outline_ammo, quick_select_mp_outline_ammo_name_us, c);
    widget_set_position_us(&p->outline_ammo, 10.0f, 10.0f, 0.0f, 0.0f);
    widget3d_set_model_us((u8 *)&p->outline_ammo, base + 0x7090, 0);
    p->outline_ammo.flag3A = 1;
    widget3d_init_us(&p->weapon_xp, quick_select_mp_weapon_xp_name_us, c);
    widget_set_position_us(&p->weapon_xp, 10.0f, 18.5f, 0.0f, 0.0f);
    widget3d_set_model_us((u8 *)&p->weapon_xp, base + 0x7090, 0);
    p->weapon_xp.flag3A = 1;

    mp_memset_us(p->bufB4, 0, 0x18);
    text_widget_init_us(&p->ammo_text, quick_select_mp_ammo_text_name_us, c);
    widget_set_size_us(&p->ammo_text, 0.9f, 0.0f, 0.0f, 0.0f);
    level_text_widget_set_text(&p->ammo_text, (s32)p->bufB4);
    widget_set_position_us(&p->ammo_text, 64.0f, 15.0f, 0.0f, 0.0f);
    text_widget_set_alignment_us(&p->ammo_text, 0);
    sprite_widget_init_us(&p->ammo_icon, quick_select_mp_ammo_icon_name_us, c);
    widget_set_size_us(&p->ammo_icon, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position_us(&p->ammo_icon, 20.0f, 15.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp_us(&p->ammo_icon) = 0x60F0F0B0;

    widget3d_init_us(&p->back_bolt, quick_select_mp_back_bolt_name_us, c);
    widget_set_position_us(&p->back_bolt, 498.0f, 10.0f, 0.0f, 0.0f);
    widget3d_set_model_us((u8 *)&p->back_bolt, base + 0x7090, 0);
    widget3d_init_us(&p->outline_bolt, quick_select_mp_outline_bolt_name_us, c);
    widget_set_position_us(&p->outline_bolt, 498.0f, 10.0f, 0.0f, 0.0f);
    widget3d_set_model_us((u8 *)&p->outline_bolt, base + 0x7090, 0);

    mp_memset_us(p->buf1B8, 0, 0x18);
    text_widget_init_us(&p->bolt_text, quick_select_mp_bolt_text_name_us, c);
    widget_set_size_us(&p->bolt_text, 0.9f, 0.0f, 0.0f, 0.0f);
    level_text_widget_set_text(&p->bolt_text, (s32)p->buf1B8);
    widget_set_position_us(&p->bolt_text, 440.0f, 15.0f, 0.0f, 0.0f);
    text_widget_set_alignment_us(&p->bolt_text, 2);
    sprite_widget_init_us(&p->bolt_icon, quick_select_mp_bolt_icon_name_us, c);
    widget_set_size_us(&p->bolt_icon, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position_us(&p->bolt_icon, 457.0f, 15.0f, 0.0f, 0.0f);
    sprite_widget_set_sprite_us((u8 *)&p->bolt_icon, 0x7567, 0);

    if (c != 0) {
        v = (f32 *)placement_new(0x10, (s32)pool_l39_alloc(c));
        p->visibility = v;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        v[0] = 0.0f;
    }

    col = 0x1465B7;
    widget3d_init_us(&p->back, quick_select_mp_back_name_us, c);
    widget3d_set_model_us((u8 *)&p->back, base + 0x7090, 0x29);
    widget_set_size_us(&p->back, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position_us(&p->back, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp_us(&p->back) = col;
    widget_share_visibility_us(&p->back, (s32)p->visibility);
    p->back.flag3A = 1;

    col = 0x2299DE;
    widget3d_init_us(&p->border, quick_select_mp_border_name_us, c);
    widget3d_set_model_us((u8 *)&p->border, base + 0x7090, 0x25);
    widget_set_size_us(&p->border, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position_us(&p->border, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp_us(&p->border) = col;
    widget_share_visibility_us(&p->border, (s32)p->visibility);
    p->border.flag3A = 1;

    col = 0xFFFEED;
    widget3d_init_us(&p->selection, quick_select_mp_selection_name_us, c);
    widget3d_set_model_us((u8 *)&p->selection, base + 0x7090, 0x2A);
    widget_set_position_us(&p->selection, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp_us(&p->selection) = col;
    widget_set_visible_us(&p->selection, 0);
    p->selection.flag3A = 1;

    col = 0x8000FFFF;
    widget3d_init_us(&p->icon_fields, D_L39_00245720_00601DE0, c);
    widget3d_set_model_us((u8 *)&p->icon_fields, base + 0x7090, 0x27);
    widget_set_position_us(&p->icon_fields, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp_us(&p->icon_fields) = col;
    widget_share_visibility_us(&p->icon_fields, (s32)p->visibility);
    p->icon_fields.flag3A = 1;

    col = 0x80FFFF00;
    widget3d_init_us(&p->icon_back, quick_select_mp_icon_back_name_us, c);
    widget3d_set_model_us((u8 *)&p->icon_back, base + 0x7090, 0x28);
    widget_set_position_us(&p->icon_back, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp_us(&p->icon_back) = col;
    widget_share_visibility_us(&p->icon_back, (s32)p->visibility);
    p->icon_back.flag3A = 1;

    col = 0x800000FF;
    widget3d_init_us(&p->trim, quick_select_mp_trim_name_us, c);
    widget3d_set_model_us((u8 *)&p->trim, base + 0x7090, 0x26);
    widget_set_position_us(&p->trim, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp_us(&p->trim) = col;
    widget_share_visibility_us(&p->trim, (s32)p->visibility);
    p->trim.flag3A = 1;

    col = 0x800000FF;
    widget3d_init_us(&p->swap_background, quick_select_mp_swap_background_name_us, c);
    widget3d_set_model_us((u8 *)&p->swap_background, base + 0x7090, 0x8B);
    widget_set_position_us(&p->swap_background, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp_us(&p->swap_background) = col;
    widget_share_visibility_us(&p->swap_background, (s32)p->visibility);
    p->swap_background.flag3A = 1;
    v = (f32 *)widget_get_size_mp(&p->swap_background);
    *v = -*v;

    col = 0x800000FF;
    widget3d_init_us(&p->swap_trim, quick_select_mp_swap_trim_name_us, c);
    widget3d_set_model_us((u8 *)&p->swap_trim, base + 0x7090, 0x8A);
    widget_set_position_us(&p->swap_trim, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp_us(&p->swap_trim) = col;
    widget_share_visibility_us(&p->swap_trim, (s32)p->visibility);
    p->swap_trim.flag3A = 1;
    v = (f32 *)widget_get_size_mp(&p->swap_trim);
    *v = -*v;

    sprite_widget_init_us(&p->swap_button, quick_select_mp_swap_button_name_us, c);
    widget_set_size_us(&p->swap_button, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position_us(&p->swap_button, 24.0f, 278.0f, 0.0f, 0.0f);
    sprite_widget_set_sprite_us((u8 *)&p->swap_button, 0xED51, 0);
    widget_set_visible_us(&p->swap_button, 0);
    *(s32 *)widget_get_color_mp_us(&p->swap_button) = 0xF0F0B0;

    sprite_widget_init_us(&p->swap_button_shadow, quick_select_mp_swap_button_shadow_name_us, c);
    widget_set_size_us(&p->swap_button_shadow, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position_us(&p->swap_button_shadow, 23.0f, 277.0f, 0.0f, 0.0f);
    sprite_widget_set_sprite_us((u8 *)&p->swap_button_shadow, 0xED56, 0);
    widget_set_visible_us(&p->swap_button_shadow, 0);
    *(s32 *)widget_get_color_mp_us(&p->swap_button_shadow) = 0xF0F0B0;

    {
    s32 i;
    for (i = 0; i < 8; i++) {
        col = 0x1465B7;
        mp_sprintf_us(buf, quick_select_mp_slot_model_format_name_us, i);
        widget3d_init_us(&p->items[i], buf, c);
        widget3d_set_model_us((u8 *)&p->items[i], base + 0x7090, i + 3);
        widget_set_size_us(&p->items[i], 1.0f, 1.0f, 0.0f, 0.0f);
        widget_set_position_us(&p->items[i], 125.0f, 208.0f, 0.0f, 0.0f);
        widget_share_visibility_us(&p->items[i], (s32)p->visibility);
        p->items[i].flag3A = 1;
        *(s32 *)widget_get_color_mp_us(&p->items[i]) = col;

        col = 0xF0F0B0;
        mp_sprintf_us(buf, quick_select_mp_slot_icon_format_name_us, i);
        sprite_widget_init_us(&p->rings[i], buf, c);
        widget_set_visible_us(&p->rings[i], 0);
        a = angle_add_us((f32)i * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(quick_select_mp_icon_initial_offset_x_us + quick_select_mp_icon_initial_center_x_us + (s32)(quick_select_mp_icon_initial_radius_us * fast_cos_us(a) * D_L39_002457C0_00601DE0));
        y = (f32)(quick_select_mp_icon_initial_offset_y_us + quick_select_mp_icon_initial_center_y_us + (s32)(quick_select_mp_icon_initial_radius_us * fast_sin_us(a) * quick_select_mp_icon_initial_scale_y_us));
        widget_set_position_us(&p->rings[i], x, y, 0.0f, 0.0f);
        widget_set_size_us(&p->rings[i], 32.0f, 32.0f, 0.0f, 0.0f);
        *(s32 *)widget_get_color_mp_us(&p->rings[i]) = col;
    }
    }

    {
        s32 *q = (s32 *)widget_get_color_mp_us(&p->swap_button);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }
    {
        s32 *q = (s32 *)widget_get_color_mp_us(&p->swap_button_shadow);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }

    for (j = 0; j < 8; j++) {
        a = angle_add_us((f32)j * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(quick_select_mp_icon_offset_x_us + quick_select_mp_icon_center_x_us + (s32)(D_L39_002457D8_00601DE0 * fast_cos_us(a) * quick_select_mp_icon_scale_x_us));
        y = (f32)(quick_select_mp_icon_offset_y_us + quick_select_mp_icon_center_y_us + (s32)(D_L39_002457D8_00601DE0 * fast_sin_us(a) * quick_select_mp_icon_scale_y_us));
        widget_set_position_us(&p->rings[j], x, y, 0.0f, 0.0f);
        widget_set_size_us(&p->rings[j], 32.0f, 32.0f, 0.0f, 0.0f);
        {
            s32 *q = (s32 *)widget_get_color_mp_us(&p->rings[j]);
            *q = (*q & 0xFF000000) | (quick_select_mp_icon_color_us & 0xFFFFFF);
        }
    }

    for (j = 1; j < 8; j++) {
        widget_share_size_us(&p->items[j], widget_get_size_mp(&p->items[0]));
        widget_share_size_us(&p->rings[j], widget_get_size_mp(&p->rings[0]));
    }
    widget_share_size_us(&p->back, widget_get_size_mp(&p->items[0]));

    ((Init_003AD7D8)tween_init_us)(&p->fx7E8, c);
    tween_set_key_count_us(&p->fx7E8, 3);
    *(u32 *)&fcf = 0x442D00;
    tween_set_key_us((QuickSelectInitView *)&p->fx7E8, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x331465B7;
    tween_set_key_us((QuickSelectInitView *)&p->fx7E8, 1, 0.3f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x331465B7;
    tween_set_key_us((QuickSelectInitView *)&p->fx7E8, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    tween_set_tangents_us((TweenTangentPairMp *)&p->fx7E8, 1, 0.0f, 2.0f);
    hud_anim_set_property(&p->fx7E8, (s32)widget_get_color_mp_us(&p->items[0]));
    tween_set_mode_us(&p->fx7E8, 0);
    tween_set_interpolator_us(&p->fx7E8, (s32)&p->unk_B1C);
    tween_play_us((u8 *)&p->fx7E8, -1);
    tween_set_speed_us(&p->fx7E8, mp_player_settings_us[0] ? 1.0f : (50.0f / 60.0f));
    tween_set_running_us(&p->fx7E8, 0);

    ((Init_003AD7D8)tween_init_us)(&p->fx870, c);
    tween_set_key_count_us(&p->fx870, 3);
    tween_set_key_us((QuickSelectInitView *)&p->fx870, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tween_set_key_us((QuickSelectInitView *)&p->fx870, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_key_us((QuickSelectInitView *)&p->fx870, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_anim_set_property(&p->fx870, widget_get_size_mp(&p->items[0]));
    tween_set_mode_us(&p->fx870, 0);
    tween_set_interpolator_us(&p->fx870, (s32)&p->unk_B18);
    tween_play_us((u8 *)&p->fx870, -1);
    tween_set_speed_us(&p->fx870, mp_player_settings_us[0] ? 1.0f : (50.0f / 60.0f));
    tween_set_running_us(&p->fx870, 0);

    ((Init_003AD7D8)tween_init_us)(&p->fxA08, c);
    tween_set_key_count_us(&p->fxA08, 3);
    *(u32 *)&fcf = 0xF0F0B0;
    tween_set_key_us((QuickSelectInitView *)&p->fxA08, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0xF0F0B0;
    tween_set_key_us((QuickSelectInitView *)&p->fxA08, 1, 0.5f, fcf, 0.0f, 0.0f, 0.0f);
    tween_set_tangents_us((TweenTangentPairMp *)&p->fxA08, 0, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x80FFFFFF;
    tween_set_key_us((QuickSelectInitView *)&p->fxA08, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    tween_set_tangents_us((TweenTangentPairMp *)&p->fxA08, 1, 0.0f, 0.0f);
    hud_anim_set_property(&p->fxA08, (s32)widget_get_color_mp_us(&p->rings[0]));
    tween_set_mode_us(&p->fxA08, 0);
    tween_set_interpolator_us(&p->fxA08, (s32)&p->unk_B1C);
    tween_play_us((u8 *)&p->fxA08, -1);
    tween_set_speed_us(&p->fxA08, mp_player_settings_us[0] ? 1.0f : (50.0f / 60.0f));
    tween_set_running_us(&p->fxA08, 0);

    ((Init_003AD7D8)tween_init_us)(&p->fx8F8, c);
    tween_set_key_count_us(&p->fx8F8, 3);
    *(u32 *)&fcf = 0xF0C070;
    tween_set_key_us((QuickSelectInitView *)&p->fx8F8, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x332299DE;
    tween_set_key_us((QuickSelectInitView *)&p->fx8F8, 1, 0.3f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x332299DE;
    tween_set_key_us((QuickSelectInitView *)&p->fx8F8, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    tween_set_tangents_us((TweenTangentPairMp *)&p->fx8F8, 1, 0.0f, 3.0f);
    hud_anim_set_property(&p->fx8F8, (s32)widget_get_color_mp_us(&p->border));
    tween_set_mode_us(&p->fx8F8, 0);
    tween_set_interpolator_us(&p->fx8F8, (s32)&p->unk_B1C);
    tween_play_us((u8 *)&p->fx8F8, -1);
    tween_set_speed_us(&p->fx8F8, mp_player_settings_us[0] ? 1.0f : (50.0f / 60.0f));
    tween_set_running_us(&p->fx8F8, 0);

    ((Init_003AD7D8)tween_init_us)(&p->fx980, c);
    tween_set_key_count_us(&p->fx980, 3);
    tween_set_key_us((QuickSelectInitView *)&p->fx980, 0, 0.0f, 1.2f, 1.2f, 0.0f, 0.0f);
    tween_set_key_us((QuickSelectInitView *)&p->fx980, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_key_us((QuickSelectInitView *)&p->fx980, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_anim_set_property(&p->fx980, widget_get_size_mp(&p->border));
    tween_set_mode_us(&p->fx980, 0);
    tween_set_interpolator_us(&p->fx980, (s32)&p->unk_B18);
    tween_play_us((u8 *)&p->fx980, -1);
    tween_set_speed_us(&p->fx980, mp_player_settings_us[0] ? 1.0f : (50.0f / 60.0f));
    tween_set_running_us(&p->fx980, 0);

    ((Init_003AD7D8)tween_init_us)(&p->fxA90, c);
    tween_set_key_count_us(&p->fxA90, 3);
    tween_set_key_us((QuickSelectInitView *)&p->fxA90, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tween_set_key_us((QuickSelectInitView *)&p->fxA90, 1, 0.01f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_key_us((QuickSelectInitView *)&p->fxA90, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_anim_set_property(&p->fxA90, (s32)p->visibility);
    tween_set_mode_us(&p->fxA90, 0);
    tween_set_interpolator_us(&p->fxA90, (s32)&p->unk_B18);
    tween_play_us((u8 *)&p->fxA90, -1);
    tween_set_speed_us(&p->fxA90, mp_player_settings_us[0] ? 1.0f : (50.0f / 60.0f));
    tween_set_running_us(&p->fxA90, 0);

    p->unk_B28 = 0;
    p->unk_B2C = -1;
    p->unk_B30 = 0;
    p->unk_B34 = -1;
    p->unk_B38 = 0;
    p->unk_B3C = -1;
}
/* localdecomp:end func_L39_00601DE0 */
