#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/weapons/weapon_panel_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void widget_set_visible(void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 3AD328.c's earlier functions */
typedef struct { u8 p0[0x18]; f32 f18; s32 f1C; s32 f20; f32 f24; s8 b28; u8 p29[3]; s32 f2C; u8 p30[0x50]; s32 f80; s32 f84; } GuiTween;
typedef struct { u8 pad[0x30]; f32 m[4][4]; f32 v[4]; } GuiTweenKeys;
typedef struct { f32 a[3]; f32 b[3]; } GuiTweenTangents;
extern void tween_init(GuiTween *o);
extern void tween_set_target(void *p, s32 value);
extern void tween_set_interpolator(void *p, s32 value);
extern u8 tween_set_running(void *p, u8 value);
extern void tween_set_key(GuiTweenKeys *p, s32 i, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void tween_set_tangents(GuiTweenTangents *s, s32 i, f32 x, f32 y);
extern void tween_set_key_count(void *p, s32 value);
extern void tween_play(u8 *p, s32 a);
extern void tween_set_mode(void *p, s32 value);
extern void tween_set_speed(void *p, f32 value);

/* localdecomp:start func_003AD7D8 */
typedef struct { s32 pad0[0xE]; u8 pad38[2]; u8 flag3A; u8 pad3B; } Widget3dInitBlockMp;
typedef struct { s32 pad0[0xC]; } SpriteInitBlockMp;
typedef struct { s32 pad0[0x10]; } TextWidgetInitBlockMp;
typedef struct { s32 pad0[0x22]; } TweenInitBlockMp;
typedef struct {
    Widget3dInitBlockMp ammo_back;
    Widget3dInitBlockMp ammo_outline;
    Widget3dInitBlockMp weapon_xp;
    u8 bufB4[0x18];
    u8 padCC[4];
    TextWidgetInitBlockMp ammo_text;
    SpriteInitBlockMp ammo_icon;
    Widget3dInitBlockMp bolt_back;
    Widget3dInitBlockMp bolt_outline;
    u8 buf1B8[0x18];
    TextWidgetInitBlockMp bolt_text;
    SpriteInitBlockMp bolt_icon;
    u8 pad240[4];
    Widget3dInitBlockMp wheel_back;
    Widget3dInitBlockMp wheel_border;
    Widget3dInitBlockMp slices[8];
    Widget3dInitBlockMp w49C;
    Widget3dInitBlockMp w4D8;
    Widget3dInitBlockMp w514;
    Widget3dInitBlockMp w550;
    Widget3dInitBlockMp w58C;
    SpriteInitBlockMp w5C8;
    SpriteInitBlockMp w5F8;
    Widget3dInitBlockMp wheel_highlight;
    SpriteInitBlockMp icons[8];
    f32 *wheel_visibility;
    TweenInitBlockMp fx7E8;
    TweenInitBlockMp fx870;
    TweenInitBlockMp fx8F8;
    TweenInitBlockMp fx980;
    TweenInitBlockMp fxA08;
    TweenInitBlockMp fxA90;
    void *fB18;
    void *fB1C;
    u8 padB20[8];
    s32 fB28;
    s32 fB2C;
    s32 fB30;
    s32 fB34;
    s32 fB38;
    s32 fB3C;
    u8 fB40;
    u8 padB41[3];
    s32 fB44;
} QuickSelectMenuBuildMp;

extern u8 weapon_panel_ammo_back_name[];
extern u8 weapon_panel_ammo_outline_name[];
extern u8 weapon_panel_weapon_xp_name[];
extern u8 weapon_panel_ammo_text_name[];
extern u8 weapon_panel_ammo_icon_name[];
extern u8 weapon_panel_bolt_back_name[];
extern u8 weapon_panel_bolt_outline_name[];
extern u8 weapon_panel_bolt_text_name[];
extern u8 weapon_panel_bolt_icon_name[];
extern u8 weapon_panel_wheel_back_name[];
extern u8 weapon_panel_wheel_border_name[];
extern u8 weapon_panel_wheel_highlight_name[];
extern u8 weapon_panel_icon_fields_name[];
extern u8 weapon_panel_icon_back_name[];
extern u8 weapon_panel_trim_name[];
extern u8 weapon_panel_swap_back_name[];
extern u8 weapon_panel_swap_trim_name[];
extern u8 weapon_panel_swap_button_name[];
extern u8 weapon_panel_swap_button2_name[];
extern u8 weapon_panel_slice_name_format[];
extern u8 weapon_panel_icon_name_format[];
extern s32 D_001D867C;
extern s32 D_001D8680;
extern f32 weapon_wheel_layout_radius;
extern f32 weapon_wheel_layout_x_scale;
extern f32 weapon_wheel_layout_y_scale;
extern s32 D_001D8690;
extern s32 D_001D8694;
extern s32 D_001D8698;
extern s32 D_001D869C;
extern f32 weapon_wheel_icon_radius;
extern f32 weapon_wheel_icon_x_scale;
extern f32 weapon_wheel_icon_y_scale;
extern s32 D_001D86AC;
extern s32 D_001D86B0;
extern s32 weapon_wheel_icon_rgb;
extern s32 game_settings[];
__asm__(".extern D_001D867C, 4");
__asm__(".extern D_001D8680, 4");
__asm__(".extern D_001D8684, 4");
__asm__(".extern D_001D8688, 4");
__asm__(".extern D_001D868C, 4");
__asm__(".extern D_001D8690, 4");
__asm__(".extern D_001D8694, 4");
__asm__(".extern D_001D8698, 4");
__asm__(".extern D_001D869C, 4");
__asm__(".extern D_001D86A0, 4");
__asm__(".extern D_001D86A4, 4");
__asm__(".extern D_001D86A8, 4");
__asm__(".extern D_001D86AC, 4");
__asm__(".extern D_001D86B0, 4");
__asm__(".extern D_001D86B4, 4");


extern void func_0011A264(void *, s32, s32);
extern s32 libc_sprintf();
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 widget_get_size(void *);
extern s32 widget_get_color();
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
extern void text_widget_set_text(void *, s32);
extern void *widget_pool_alloc();
extern s32 operator_new_placement(s32, s32);

extern void tween_init(GuiTween *);
extern void tween_set_target(void *, s32);
extern void tween_set_interpolator(void *, s32);
extern u8 tween_set_running(void *, u8);
extern void tween_set_key(GuiTweenKeys *, s32, f32, f32, f32, f32, f32);
extern void tween_set_tangents(GuiTweenTangents *, s32, f32, f32);
extern void tween_set_key_count(void *, s32);
extern void tween_play(u8 *, s32);
extern void tween_set_mode(void *, s32);
extern void tween_set_speed(void *, f32);

typedef void (*Init_003AD7D8)(void *, s32);

/* Initializes one weapon HUD panel from pool `pool`: the ammo, weapon XP and bolt readouts, the
   quick-select wheel with its 8 slices and icons, the weapon swap prompt, and the tweens that
   animate them. The models come from the archive inside `gui`. */
void weapon_panel_init(QuickSelectMenuBuildMp *panel, u8 *gui, s32 pool) {
    char widget_name[16];
    s32 j;
    f32 *block;
    f32 x, y, angle;
    s32 color;
    f32 key_color;

    panel->fB40 = 0;
    panel->fB44 = 0;
    widget3d_init(&panel->ammo_back, weapon_panel_ammo_back_name, pool);
    widget3d_set_model((u8 *)&panel->ammo_back, gui + 0x7090, 0);
    widget_set_position(&panel->ammo_back, 10.0f, 10.0f, 0.0f, 0.0f);
    panel->ammo_back.flag3A = 1;
    widget3d_init(&panel->ammo_outline, weapon_panel_ammo_outline_name, pool);
    widget_set_position(&panel->ammo_outline, 10.0f, 10.0f, 0.0f, 0.0f);
    widget3d_set_model((u8 *)&panel->ammo_outline, gui + 0x7090, 0);
    panel->ammo_outline.flag3A = 1;
    widget3d_init(&panel->weapon_xp, weapon_panel_weapon_xp_name, pool);
    widget_set_position(&panel->weapon_xp, 10.0f, 18.5f, 0.0f, 0.0f);
    widget3d_set_model((u8 *)&panel->weapon_xp, gui + 0x7090, 0);
    panel->weapon_xp.flag3A = 1;

    func_0011A264(panel->bufB4, 0, 0x18);
    text_widget_init(&panel->ammo_text, weapon_panel_ammo_text_name, pool);
    widget_set_size(&panel->ammo_text, 0.9f, 0.0f, 0.0f, 0.0f);
    text_widget_set_text(&panel->ammo_text, (s32)panel->bufB4);
    widget_set_position(&panel->ammo_text, 64.0f, 15.0f, 0.0f, 0.0f);
    text_widget_set_alignment(&panel->ammo_text, 0);
    sprite_widget_init(&panel->ammo_icon, weapon_panel_ammo_icon_name, pool);
    widget_set_size(&panel->ammo_icon, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(&panel->ammo_icon, 20.0f, 15.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color(&panel->ammo_icon) = 0x60F0F0B0;

    widget3d_init(&panel->bolt_back, weapon_panel_bolt_back_name, pool);
    widget_set_position(&panel->bolt_back, 498.0f, 10.0f, 0.0f, 0.0f);
    widget3d_set_model((u8 *)&panel->bolt_back, gui + 0x7090, 0);
    widget3d_init(&panel->bolt_outline, weapon_panel_bolt_outline_name, pool);
    widget_set_position(&panel->bolt_outline, 498.0f, 10.0f, 0.0f, 0.0f);
    widget3d_set_model((u8 *)&panel->bolt_outline, gui + 0x7090, 0);

    func_0011A264(panel->buf1B8, 0, 0x18);
    text_widget_init(&panel->bolt_text, weapon_panel_bolt_text_name, pool);
    widget_set_size(&panel->bolt_text, 0.9f, 0.0f, 0.0f, 0.0f);
    text_widget_set_text(&panel->bolt_text, (s32)panel->buf1B8);
    widget_set_position(&panel->bolt_text, 440.0f, 15.0f, 0.0f, 0.0f);
    text_widget_set_alignment(&panel->bolt_text, 2);
    sprite_widget_init(&panel->bolt_icon, weapon_panel_bolt_icon_name, pool);
    widget_set_size(&panel->bolt_icon, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(&panel->bolt_icon, 457.0f, 15.0f, 0.0f, 0.0f);
    sprite_widget_set_sprite((u8 *)&panel->bolt_icon, 0x7567, 0);

    if (pool != 0) {
        block = (f32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
        panel->wheel_visibility = block;
        block[1] = 0.0f;
        block[2] = 0.0f;
        block[3] = 0.0f;
        block[0] = 0.0f;
    }

    color = 0x1465B7;
    widget3d_init(&panel->wheel_back, weapon_panel_wheel_back_name, pool);
    widget3d_set_model((u8 *)&panel->wheel_back, gui + 0x7090, 0x29);
    widget_set_size(&panel->wheel_back, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(&panel->wheel_back, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color(&panel->wheel_back) = color;
    widget_share_visibility(&panel->wheel_back, (s32)panel->wheel_visibility);
    panel->wheel_back.flag3A = 1;

    color = 0x2299DE;
    widget3d_init(&panel->wheel_border, weapon_panel_wheel_border_name, pool);
    widget3d_set_model((u8 *)&panel->wheel_border, gui + 0x7090, 0x25);
    widget_set_size(&panel->wheel_border, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(&panel->wheel_border, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color(&panel->wheel_border) = color;
    widget_share_visibility(&panel->wheel_border, (s32)panel->wheel_visibility);
    panel->wheel_border.flag3A = 1;

    color = 0xFFFEED;
    widget3d_init(&panel->wheel_highlight, weapon_panel_wheel_highlight_name, pool);
    widget3d_set_model((u8 *)&panel->wheel_highlight, gui + 0x7090, 0x2A);
    widget_set_position(&panel->wheel_highlight, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color(&panel->wheel_highlight) = color;
    widget_set_visible(&panel->wheel_highlight, 0);
    panel->wheel_highlight.flag3A = 1;

    color = 0x8000FFFF;
    widget3d_init(&panel->w49C, weapon_panel_icon_fields_name, pool);
    widget3d_set_model((u8 *)&panel->w49C, gui + 0x7090, 0x27);
    widget_set_position(&panel->w49C, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color(&panel->w49C) = color;
    widget_share_visibility(&panel->w49C, (s32)panel->wheel_visibility);
    panel->w49C.flag3A = 1;

    color = 0x80FFFF00;
    widget3d_init(&panel->w4D8, weapon_panel_icon_back_name, pool);
    widget3d_set_model((u8 *)&panel->w4D8, gui + 0x7090, 0x28);
    widget_set_position(&panel->w4D8, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color(&panel->w4D8) = color;
    widget_share_visibility(&panel->w4D8, (s32)panel->wheel_visibility);
    panel->w4D8.flag3A = 1;

    color = 0x800000FF;
    widget3d_init(&panel->w514, weapon_panel_trim_name, pool);
    widget3d_set_model((u8 *)&panel->w514, gui + 0x7090, 0x26);
    widget_set_position(&panel->w514, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color(&panel->w514) = color;
    widget_share_visibility(&panel->w514, (s32)panel->wheel_visibility);
    panel->w514.flag3A = 1;

    color = 0x800000FF;
    widget3d_init(&panel->w550, weapon_panel_swap_back_name, pool);
    widget3d_set_model((u8 *)&panel->w550, gui + 0x7090, 0x8B);
    widget_set_position(&panel->w550, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color(&panel->w550) = color;
    widget_share_visibility(&panel->w550, (s32)panel->wheel_visibility);
    panel->w550.flag3A = 1;
    block = (f32 *)widget_get_size(&panel->w550);
    *block = -*block;

    color = 0x800000FF;
    widget3d_init(&panel->w58C, weapon_panel_swap_trim_name, pool);
    widget3d_set_model((u8 *)&panel->w58C, gui + 0x7090, 0x8A);
    widget_set_position(&panel->w58C, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color(&panel->w58C) = color;
    widget_share_visibility(&panel->w58C, (s32)panel->wheel_visibility);
    panel->w58C.flag3A = 1;
    block = (f32 *)widget_get_size(&panel->w58C);
    *block = -*block;

    sprite_widget_init(&panel->w5C8, weapon_panel_swap_button_name, pool);
    widget_set_size(&panel->w5C8, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(&panel->w5C8, 24.0f, 278.0f, 0.0f, 0.0f);
    sprite_widget_set_sprite((u8 *)&panel->w5C8, 0xED51, 0);
    widget_set_visible(&panel->w5C8, 0);
    *(s32 *)widget_get_color(&panel->w5C8) = 0xF0F0B0;

    sprite_widget_init(&panel->w5F8, weapon_panel_swap_button2_name, pool);
    widget_set_size(&panel->w5F8, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(&panel->w5F8, 23.0f, 277.0f, 0.0f, 0.0f);
    sprite_widget_set_sprite((u8 *)&panel->w5F8, 0xED56, 0);
    widget_set_visible(&panel->w5F8, 0);
    *(s32 *)widget_get_color(&panel->w5F8) = 0xF0F0B0;

    {
    s32 i;
    for (i = 0; i < 8; i++) {
        color = 0x1465B7;
        libc_sprintf(widget_name, weapon_panel_slice_name_format, i);
        widget3d_init(&panel->slices[i], widget_name, pool);
        widget3d_set_model((u8 *)&panel->slices[i], gui + 0x7090, i + 3);
        widget_set_size(&panel->slices[i], 1.0f, 1.0f, 0.0f, 0.0f);
        widget_set_position(&panel->slices[i], 125.0f, 208.0f, 0.0f, 0.0f);
        widget_share_visibility(&panel->slices[i], (s32)panel->wheel_visibility);
        panel->slices[i].flag3A = 1;
        *(s32 *)widget_get_color(&panel->slices[i]) = color;

        color = 0xF0F0B0;
        libc_sprintf(widget_name, weapon_panel_icon_name_format, i);
        sprite_widget_init(&panel->icons[i], widget_name, pool);
        widget_set_visible(&panel->icons[i], 0);
        angle = angle_add((f32)i * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(D_001D8690 + D_001D867C + (s32)(weapon_wheel_layout_radius * fast_cos(angle) * weapon_wheel_layout_x_scale));
        y = (f32)(D_001D8694 + D_001D8680 + (s32)(weapon_wheel_layout_radius * fast_sin(angle) * weapon_wheel_layout_y_scale));
        widget_set_position(&panel->icons[i], x, y, 0.0f, 0.0f);
        widget_set_size(&panel->icons[i], 32.0f, 32.0f, 0.0f, 0.0f);
        *(s32 *)widget_get_color(&panel->icons[i]) = color;
    }
    }

    {
        s32 *q = (s32 *)widget_get_color(&panel->w5C8);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }
    {
        s32 *q = (s32 *)widget_get_color(&panel->w5F8);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }

    for (j = 0; j < 8; j++) {
        angle = angle_add((f32)j * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(D_001D86AC + D_001D8698 + (s32)(weapon_wheel_icon_radius * fast_cos(angle) * weapon_wheel_icon_x_scale));
        y = (f32)(D_001D86B0 + D_001D869C + (s32)(weapon_wheel_icon_radius * fast_sin(angle) * weapon_wheel_icon_y_scale));
        widget_set_position(&panel->icons[j], x, y, 0.0f, 0.0f);
        widget_set_size(&panel->icons[j], 32.0f, 32.0f, 0.0f, 0.0f);
        {
            s32 *q = (s32 *)widget_get_color(&panel->icons[j]);
            *q = (*q & 0xFF000000) | (weapon_wheel_icon_rgb & 0xFFFFFF);
        }
    }

    for (j = 1; j < 8; j++) {
        widget_share_size_front(&panel->slices[j], widget_get_size(&panel->slices[0]));
        widget_share_size_front(&panel->icons[j], widget_get_size(&panel->icons[0]));
    }
    widget_share_size_front(&panel->wheel_back, widget_get_size(&panel->slices[0]));

    ((Init_003AD7D8)tween_init)(&panel->fx7E8, pool);
    tween_set_key_count(&panel->fx7E8, 3);
    *(u32 *)&key_color = 0x442D00;
    tween_set_key((GuiTweenKeys *)&panel->fx7E8, 0, 0.0f, key_color, 0.0f, 0.0f, 0.0f);
    *(u32 *)&key_color = 0x331465B7;
    tween_set_key((GuiTweenKeys *)&panel->fx7E8, 1, 0.3f, key_color, 0.0f, 0.0f, 0.0f);
    *(u32 *)&key_color = 0x331465B7;
    tween_set_key((GuiTweenKeys *)&panel->fx7E8, 2, 1.0f, key_color, 0.0f, 0.0f, 0.0f);
    tween_set_tangents((GuiTweenTangents *)&panel->fx7E8, 1, 0.0f, 2.0f);
    tween_set_target(&panel->fx7E8, (s32)widget_get_color(&panel->slices[0]));
    tween_set_mode(&panel->fx7E8, 0);
    tween_set_interpolator(&panel->fx7E8, (s32)&panel->fB1C);
    tween_play((u8 *)&panel->fx7E8, -1);
    tween_set_speed(&panel->fx7E8, game_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&panel->fx7E8, 0);

    ((Init_003AD7D8)tween_init)(&panel->fx870, pool);
    tween_set_key_count(&panel->fx870, 3);
    tween_set_key((GuiTweenKeys *)&panel->fx870, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tween_set_key((GuiTweenKeys *)&panel->fx870, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_key((GuiTweenKeys *)&panel->fx870, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_target(&panel->fx870, widget_get_size(&panel->slices[0]));
    tween_set_mode(&panel->fx870, 0);
    tween_set_interpolator(&panel->fx870, (s32)&panel->fB18);
    tween_play((u8 *)&panel->fx870, -1);
    tween_set_speed(&panel->fx870, game_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&panel->fx870, 0);

    ((Init_003AD7D8)tween_init)(&panel->fxA08, pool);
    tween_set_key_count(&panel->fxA08, 3);
    *(u32 *)&key_color = 0xF0F0B0;
    tween_set_key((GuiTweenKeys *)&panel->fxA08, 0, 0.0f, key_color, 0.0f, 0.0f, 0.0f);
    *(u32 *)&key_color = 0xF0F0B0;
    tween_set_key((GuiTweenKeys *)&panel->fxA08, 1, 0.5f, key_color, 0.0f, 0.0f, 0.0f);
    tween_set_tangents((GuiTweenTangents *)&panel->fxA08, 0, 0.0f, 0.0f);
    *(u32 *)&key_color = 0x80FFFFFF;
    tween_set_key((GuiTweenKeys *)&panel->fxA08, 2, 1.0f, key_color, 0.0f, 0.0f, 0.0f);
    tween_set_tangents((GuiTweenTangents *)&panel->fxA08, 1, 0.0f, 0.0f);
    tween_set_target(&panel->fxA08, (s32)widget_get_color(&panel->icons[0]));
    tween_set_mode(&panel->fxA08, 0);
    tween_set_interpolator(&panel->fxA08, (s32)&panel->fB1C);
    tween_play((u8 *)&panel->fxA08, -1);
    tween_set_speed(&panel->fxA08, game_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&panel->fxA08, 0);

    ((Init_003AD7D8)tween_init)(&panel->fx8F8, pool);
    tween_set_key_count(&panel->fx8F8, 3);
    *(u32 *)&key_color = 0xF0C070;
    tween_set_key((GuiTweenKeys *)&panel->fx8F8, 0, 0.0f, key_color, 0.0f, 0.0f, 0.0f);
    *(u32 *)&key_color = 0x332299DE;
    tween_set_key((GuiTweenKeys *)&panel->fx8F8, 1, 0.3f, key_color, 0.0f, 0.0f, 0.0f);
    *(u32 *)&key_color = 0x332299DE;
    tween_set_key((GuiTweenKeys *)&panel->fx8F8, 2, 1.0f, key_color, 0.0f, 0.0f, 0.0f);
    tween_set_tangents((GuiTweenTangents *)&panel->fx8F8, 1, 0.0f, 3.0f);
    tween_set_target(&panel->fx8F8, (s32)widget_get_color(&panel->wheel_border));
    tween_set_mode(&panel->fx8F8, 0);
    tween_set_interpolator(&panel->fx8F8, (s32)&panel->fB1C);
    tween_play((u8 *)&panel->fx8F8, -1);
    tween_set_speed(&panel->fx8F8, game_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&panel->fx8F8, 0);

    ((Init_003AD7D8)tween_init)(&panel->fx980, pool);
    tween_set_key_count(&panel->fx980, 3);
    tween_set_key((GuiTweenKeys *)&panel->fx980, 0, 0.0f, 1.2f, 1.2f, 0.0f, 0.0f);
    tween_set_key((GuiTweenKeys *)&panel->fx980, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_key((GuiTweenKeys *)&panel->fx980, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_target(&panel->fx980, widget_get_size(&panel->wheel_border));
    tween_set_mode(&panel->fx980, 0);
    tween_set_interpolator(&panel->fx980, (s32)&panel->fB18);
    tween_play((u8 *)&panel->fx980, -1);
    tween_set_speed(&panel->fx980, game_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&panel->fx980, 0);

    ((Init_003AD7D8)tween_init)(&panel->fxA90, pool);
    tween_set_key_count(&panel->fxA90, 3);
    tween_set_key((GuiTweenKeys *)&panel->fxA90, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tween_set_key((GuiTweenKeys *)&panel->fxA90, 1, 0.01f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_key((GuiTweenKeys *)&panel->fxA90, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    tween_set_target(&panel->fxA90, (s32)panel->wheel_visibility);
    tween_set_mode(&panel->fxA90, 0);
    tween_set_interpolator(&panel->fxA90, (s32)&panel->fB18);
    tween_play((u8 *)&panel->fxA90, -1);
    tween_set_speed(&panel->fxA90, game_settings[0] ? 1.0f : 0.8333333f);
    tween_set_running(&panel->fxA90, 0);

    panel->fB28 = 0;
    panel->fB2C = -1;
    panel->fB30 = 0;
    panel->fB34 = -1;
    panel->fB38 = 0;
    panel->fB3C = -1;
}
/* localdecomp:end func_003AD7D8 */
