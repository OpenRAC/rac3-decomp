#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L39_00601DE0 */
typedef struct { u8 p0[0x18]; f32 f18; s32 f1C; s32 f20; f32 f24; s8 b28; u8 p29[3]; s32 f2C; u8 p30[0x50]; s32 f80; s32 f84; } S_3A7E80_006044E0;
typedef struct { u8 pad[0x30]; f32 m[4][4]; f32 v[4]; } S_3A7F90_006044E0;
typedef struct { f32 a[3]; f32 b[3]; } TweenTangentPairMp;
typedef struct { s32 pad0[0xE]; u8 pad38[2]; u8 flag3A; u8 pad3B; } Widget3dInitBlockMp;
typedef struct { s32 pad0[0xC]; } SpriteInitBlockMp;
typedef struct { s32 pad0[0x10]; } TextWidgetInitBlockMp;
typedef struct { s32 pad0[0x22]; } TweenInitBlockMp;
typedef struct {
    Widget3dInitBlockMp w000;
    Widget3dInitBlockMp w03C;
    Widget3dInitBlockMp w078;
    u8 bufB4[0x18];
    u8 padCC[4];
    TextWidgetInitBlockMp w0D0;
    SpriteInitBlockMp w110;
    Widget3dInitBlockMp w140;
    Widget3dInitBlockMp w17C;
    u8 buf1B8[0x18];
    TextWidgetInitBlockMp w1D0;
    SpriteInitBlockMp w210;
    u8 pad240[4];
    Widget3dInitBlockMp w244;
    Widget3dInitBlockMp w280;
    Widget3dInitBlockMp items[8];
    Widget3dInitBlockMp w49C;
    Widget3dInitBlockMp w4D8;
    Widget3dInitBlockMp w514;
    Widget3dInitBlockMp w550;
    Widget3dInitBlockMp w58C;
    SpriteInitBlockMp w5C8;
    SpriteInitBlockMp w5F8;
    Widget3dInitBlockMp w628;
    SpriteInitBlockMp rings[8];
    f32 *f7E4;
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


extern void func_0011D534(void *, s32, s32);
extern void func_00120048();
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 widget_get_size_mp(void *);
extern s32 *widget_get_color_mp();
extern void func_003A5928(void *, f32, f32, f32, f32);
extern void func_003A5978(void *, s32);
extern void func_003A59E8(void *, s32);
extern void func_003A5A50(void *, f32, f32, f32, f32);
extern void func_003A5CA8();
extern void func_003A5E80(u8 *, u8 *, s32);
extern void func_003A61D0();
extern void func_003A63E0(u8 *, s32, s32);
extern void func_003A6450();
extern void func_003A64D8(void *, s32);
extern void level_text_widget_set_text(void *, s32);
extern void *pool_l39_alloc();
extern s32 placement_new(s32, s32);

extern void func_003A7E80(S_3A7E80_006044E0 *);
extern void hud_anim_set_property(void *, s32);
extern void func_003A7F78(void *, s32);
extern u8 func_003A7F80(void *, u8);
extern void func_003A7F90(S_3A7F90_006044E0 *, s32, f32, f32, f32, f32, f32);
extern void func_003A7FC8(TweenTangentPairMp *, s32, f32, f32);
extern void func_003A7FE0(void *, s32);
extern void func_003A7FE8(u8 *, s32);
extern void func_003A8028(void *, s32);
extern void func_003A8030(void *, f32);

typedef void (*Init_003AD7D8)(void *, s32);

void quick_select_init_mp(QuickSelectMenuBuildMp *p, u8 *base, s32 c) {
    char buf[16];
    s32 j;
    f32 *v;
    f32 x, y, a;
    s32 col;
    f32 fcf;

    p->fB40 = 0;
    p->fB44 = 0;
    func_003A5CA8(&p->w000, quick_select_mp_back_ammo_name_us, c);
    func_003A5E80((u8 *)&p->w000, base + 0x7090, 0);
    func_003A5928(&p->w000, 10.0f, 10.0f, 0.0f, 0.0f);
    p->w000.flag3A = 1;
    func_003A5CA8(&p->w03C, quick_select_mp_outline_ammo_name_us, c);
    func_003A5928(&p->w03C, 10.0f, 10.0f, 0.0f, 0.0f);
    func_003A5E80((u8 *)&p->w03C, base + 0x7090, 0);
    p->w03C.flag3A = 1;
    func_003A5CA8(&p->w078, quick_select_mp_weapon_xp_name_us, c);
    func_003A5928(&p->w078, 10.0f, 18.5f, 0.0f, 0.0f);
    func_003A5E80((u8 *)&p->w078, base + 0x7090, 0);
    p->w078.flag3A = 1;

    func_0011D534(p->bufB4, 0, 0x18);
    func_003A6450(&p->w0D0, quick_select_mp_ammo_text_name_us, c);
    func_003A5A50(&p->w0D0, 0.9f, 0.0f, 0.0f, 0.0f);
    level_text_widget_set_text(&p->w0D0, (s32)p->bufB4);
    func_003A5928(&p->w0D0, 64.0f, 15.0f, 0.0f, 0.0f);
    func_003A64D8(&p->w0D0, 0);
    func_003A61D0(&p->w110, quick_select_mp_ammo_icon_name_us, c);
    func_003A5A50(&p->w110, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003A5928(&p->w110, 20.0f, 15.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&p->w110) = 0x60F0F0B0;

    func_003A5CA8(&p->w140, quick_select_mp_back_bolt_name_us, c);
    func_003A5928(&p->w140, 498.0f, 10.0f, 0.0f, 0.0f);
    func_003A5E80((u8 *)&p->w140, base + 0x7090, 0);
    func_003A5CA8(&p->w17C, quick_select_mp_outline_bolt_name_us, c);
    func_003A5928(&p->w17C, 498.0f, 10.0f, 0.0f, 0.0f);
    func_003A5E80((u8 *)&p->w17C, base + 0x7090, 0);

    func_0011D534(p->buf1B8, 0, 0x18);
    func_003A6450(&p->w1D0, quick_select_mp_bolt_text_name_us, c);
    func_003A5A50(&p->w1D0, 0.9f, 0.0f, 0.0f, 0.0f);
    level_text_widget_set_text(&p->w1D0, (s32)p->buf1B8);
    func_003A5928(&p->w1D0, 440.0f, 15.0f, 0.0f, 0.0f);
    func_003A64D8(&p->w1D0, 2);
    func_003A61D0(&p->w210, quick_select_mp_bolt_icon_name_us, c);
    func_003A5A50(&p->w210, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003A5928(&p->w210, 457.0f, 15.0f, 0.0f, 0.0f);
    func_003A63E0((u8 *)&p->w210, 0x7567, 0);

    if (c != 0) {
        v = (f32 *)placement_new(0x10, (s32)pool_l39_alloc(c));
        p->f7E4 = v;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        v[0] = 0.0f;
    }

    col = 0x1465B7;
    func_003A5CA8(&p->w244, quick_select_mp_back_name_us, c);
    func_003A5E80((u8 *)&p->w244, base + 0x7090, 0x29);
    func_003A5A50(&p->w244, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003A5928(&p->w244, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&p->w244) = col;
    func_003A59E8(&p->w244, (s32)p->f7E4);
    p->w244.flag3A = 1;

    col = 0x2299DE;
    func_003A5CA8(&p->w280, quick_select_mp_border_name_us, c);
    func_003A5E80((u8 *)&p->w280, base + 0x7090, 0x25);
    func_003A5A50(&p->w280, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003A5928(&p->w280, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&p->w280) = col;
    func_003A59E8(&p->w280, (s32)p->f7E4);
    p->w280.flag3A = 1;

    col = 0xFFFEED;
    func_003A5CA8(&p->w628, quick_select_mp_selection_name_us, c);
    func_003A5E80((u8 *)&p->w628, base + 0x7090, 0x2A);
    func_003A5928(&p->w628, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&p->w628) = col;
    func_003A5958(&p->w628, 0);
    p->w628.flag3A = 1;

    col = 0x8000FFFF;
    func_003A5CA8(&p->w49C, D_L39_00245720_00601DE0, c);
    func_003A5E80((u8 *)&p->w49C, base + 0x7090, 0x27);
    func_003A5928(&p->w49C, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&p->w49C) = col;
    func_003A59E8(&p->w49C, (s32)p->f7E4);
    p->w49C.flag3A = 1;

    col = 0x80FFFF00;
    func_003A5CA8(&p->w4D8, quick_select_mp_icon_back_name_us, c);
    func_003A5E80((u8 *)&p->w4D8, base + 0x7090, 0x28);
    func_003A5928(&p->w4D8, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&p->w4D8) = col;
    func_003A59E8(&p->w4D8, (s32)p->f7E4);
    p->w4D8.flag3A = 1;

    col = 0x800000FF;
    func_003A5CA8(&p->w514, quick_select_mp_trim_name_us, c);
    func_003A5E80((u8 *)&p->w514, base + 0x7090, 0x26);
    func_003A5928(&p->w514, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&p->w514) = col;
    func_003A59E8(&p->w514, (s32)p->f7E4);
    p->w514.flag3A = 1;

    col = 0x800000FF;
    func_003A5CA8(&p->w550, quick_select_mp_swap_background_name_us, c);
    func_003A5E80((u8 *)&p->w550, base + 0x7090, 0x8B);
    func_003A5928(&p->w550, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&p->w550) = col;
    func_003A59E8(&p->w550, (s32)p->f7E4);
    p->w550.flag3A = 1;
    v = (f32 *)widget_get_size_mp(&p->w550);
    *v = -*v;

    col = 0x800000FF;
    func_003A5CA8(&p->w58C, quick_select_mp_swap_trim_name_us, c);
    func_003A5E80((u8 *)&p->w58C, base + 0x7090, 0x8A);
    func_003A5928(&p->w58C, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)widget_get_color_mp(&p->w58C) = col;
    func_003A59E8(&p->w58C, (s32)p->f7E4);
    p->w58C.flag3A = 1;
    v = (f32 *)widget_get_size_mp(&p->w58C);
    *v = -*v;

    func_003A61D0(&p->w5C8, quick_select_mp_swap_button_name_us, c);
    func_003A5A50(&p->w5C8, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003A5928(&p->w5C8, 24.0f, 278.0f, 0.0f, 0.0f);
    func_003A63E0((u8 *)&p->w5C8, 0xED51, 0);
    func_003A5958(&p->w5C8, 0);
    *(s32 *)widget_get_color_mp(&p->w5C8) = 0xF0F0B0;

    func_003A61D0(&p->w5F8, quick_select_mp_swap_button_shadow_name_us, c);
    func_003A5A50(&p->w5F8, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003A5928(&p->w5F8, 23.0f, 277.0f, 0.0f, 0.0f);
    func_003A63E0((u8 *)&p->w5F8, 0xED56, 0);
    func_003A5958(&p->w5F8, 0);
    *(s32 *)widget_get_color_mp(&p->w5F8) = 0xF0F0B0;

    {
    s32 i;
    for (i = 0; i < 8; i++) {
        col = 0x1465B7;
        func_00120048(buf, quick_select_mp_slot_model_format_name_us, i);
        func_003A5CA8(&p->items[i], buf, c);
        func_003A5E80((u8 *)&p->items[i], base + 0x7090, i + 3);
        func_003A5A50(&p->items[i], 1.0f, 1.0f, 0.0f, 0.0f);
        func_003A5928(&p->items[i], 125.0f, 208.0f, 0.0f, 0.0f);
        func_003A59E8(&p->items[i], (s32)p->f7E4);
        p->items[i].flag3A = 1;
        *(s32 *)widget_get_color_mp(&p->items[i]) = col;

        col = 0xF0F0B0;
        func_00120048(buf, quick_select_mp_slot_icon_format_name_us, i);
        func_003A61D0(&p->rings[i], buf, c);
        func_003A5958(&p->rings[i], 0);
        a = func_00389380((f32)i * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(quick_select_mp_icon_initial_offset_x_us + quick_select_mp_icon_initial_center_x_us + (s32)(quick_select_mp_icon_initial_radius_us * func_00388960(a) * D_L39_002457C0_00601DE0));
        y = (f32)(quick_select_mp_icon_initial_offset_y_us + quick_select_mp_icon_initial_center_y_us + (s32)(quick_select_mp_icon_initial_radius_us * func_00388978(a) * quick_select_mp_icon_initial_scale_y_us));
        func_003A5928(&p->rings[i], x, y, 0.0f, 0.0f);
        func_003A5A50(&p->rings[i], 32.0f, 32.0f, 0.0f, 0.0f);
        *(s32 *)widget_get_color_mp(&p->rings[i]) = col;
    }
    }

    {
        s32 *q = (s32 *)widget_get_color_mp(&p->w5C8);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }
    {
        s32 *q = (s32 *)widget_get_color_mp(&p->w5F8);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }

    for (j = 0; j < 8; j++) {
        a = func_00389380((f32)j * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(quick_select_mp_icon_offset_x_us + quick_select_mp_icon_center_x_us + (s32)(D_L39_002457D8_00601DE0 * func_00388960(a) * quick_select_mp_icon_scale_x_us));
        y = (f32)(quick_select_mp_icon_offset_y_us + quick_select_mp_icon_center_y_us + (s32)(D_L39_002457D8_00601DE0 * func_00388978(a) * quick_select_mp_icon_scale_y_us));
        func_003A5928(&p->rings[j], x, y, 0.0f, 0.0f);
        func_003A5A50(&p->rings[j], 32.0f, 32.0f, 0.0f, 0.0f);
        {
            s32 *q = (s32 *)widget_get_color_mp(&p->rings[j]);
            *q = (*q & 0xFF000000) | (quick_select_mp_icon_color_us & 0xFFFFFF);
        }
    }

    for (j = 1; j < 8; j++) {
        func_003A5978(&p->items[j], widget_get_size_mp(&p->items[0]));
        func_003A5978(&p->rings[j], widget_get_size_mp(&p->rings[0]));
    }
    func_003A5978(&p->w244, widget_get_size_mp(&p->items[0]));

    ((Init_003AD7D8)func_003A7E80)(&p->fx7E8, c);
    func_003A7FE0(&p->fx7E8, 3);
    *(u32 *)&fcf = 0x442D00;
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx7E8, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x331465B7;
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx7E8, 1, 0.3f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x331465B7;
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx7E8, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    func_003A7FC8((TweenTangentPairMp *)&p->fx7E8, 1, 0.0f, 2.0f);
    hud_anim_set_property(&p->fx7E8, (s32)widget_get_color_mp(&p->items[0]));
    func_003A8028(&p->fx7E8, 0);
    func_003A7F78(&p->fx7E8, (s32)&p->fB1C);
    func_003A7FE8((u8 *)&p->fx7E8, -1);
    func_003A8030(&p->fx7E8, mp_player_settings_us[0] ? 1.0f : 0.8333333f);
    func_003A7F80(&p->fx7E8, 0);

    ((Init_003AD7D8)func_003A7E80)(&p->fx870, c);
    func_003A7FE0(&p->fx870, 3);
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx870, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx870, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx870, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_anim_set_property(&p->fx870, widget_get_size_mp(&p->items[0]));
    func_003A8028(&p->fx870, 0);
    func_003A7F78(&p->fx870, (s32)&p->fB18);
    func_003A7FE8((u8 *)&p->fx870, -1);
    func_003A8030(&p->fx870, mp_player_settings_us[0] ? 1.0f : 0.8333333f);
    func_003A7F80(&p->fx870, 0);

    ((Init_003AD7D8)func_003A7E80)(&p->fxA08, c);
    func_003A7FE0(&p->fxA08, 3);
    *(u32 *)&fcf = 0xF0F0B0;
    func_003A7F90((S_3A7F90_006044E0 *)&p->fxA08, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0xF0F0B0;
    func_003A7F90((S_3A7F90_006044E0 *)&p->fxA08, 1, 0.5f, fcf, 0.0f, 0.0f, 0.0f);
    func_003A7FC8((TweenTangentPairMp *)&p->fxA08, 0, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x80FFFFFF;
    func_003A7F90((S_3A7F90_006044E0 *)&p->fxA08, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    func_003A7FC8((TweenTangentPairMp *)&p->fxA08, 1, 0.0f, 0.0f);
    hud_anim_set_property(&p->fxA08, (s32)widget_get_color_mp(&p->rings[0]));
    func_003A8028(&p->fxA08, 0);
    func_003A7F78(&p->fxA08, (s32)&p->fB1C);
    func_003A7FE8((u8 *)&p->fxA08, -1);
    func_003A8030(&p->fxA08, mp_player_settings_us[0] ? 1.0f : 0.8333333f);
    func_003A7F80(&p->fxA08, 0);

    ((Init_003AD7D8)func_003A7E80)(&p->fx8F8, c);
    func_003A7FE0(&p->fx8F8, 3);
    *(u32 *)&fcf = 0xF0C070;
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx8F8, 0, 0.0f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x332299DE;
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx8F8, 1, 0.3f, fcf, 0.0f, 0.0f, 0.0f);
    *(u32 *)&fcf = 0x332299DE;
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx8F8, 2, 1.0f, fcf, 0.0f, 0.0f, 0.0f);
    func_003A7FC8((TweenTangentPairMp *)&p->fx8F8, 1, 0.0f, 3.0f);
    hud_anim_set_property(&p->fx8F8, (s32)widget_get_color_mp(&p->w280));
    func_003A8028(&p->fx8F8, 0);
    func_003A7F78(&p->fx8F8, (s32)&p->fB1C);
    func_003A7FE8((u8 *)&p->fx8F8, -1);
    func_003A8030(&p->fx8F8, mp_player_settings_us[0] ? 1.0f : 0.8333333f);
    func_003A7F80(&p->fx8F8, 0);

    ((Init_003AD7D8)func_003A7E80)(&p->fx980, c);
    func_003A7FE0(&p->fx980, 3);
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx980, 0, 0.0f, 1.2f, 1.2f, 0.0f, 0.0f);
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx980, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003A7F90((S_3A7F90_006044E0 *)&p->fx980, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_anim_set_property(&p->fx980, widget_get_size_mp(&p->w280));
    func_003A8028(&p->fx980, 0);
    func_003A7F78(&p->fx980, (s32)&p->fB18);
    func_003A7FE8((u8 *)&p->fx980, -1);
    func_003A8030(&p->fx980, mp_player_settings_us[0] ? 1.0f : 0.8333333f);
    func_003A7F80(&p->fx980, 0);

    ((Init_003AD7D8)func_003A7E80)(&p->fxA90, c);
    func_003A7FE0(&p->fxA90, 3);
    func_003A7F90((S_3A7F90_006044E0 *)&p->fxA90, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    func_003A7F90((S_3A7F90_006044E0 *)&p->fxA90, 1, 0.01f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003A7F90((S_3A7F90_006044E0 *)&p->fxA90, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_anim_set_property(&p->fxA90, (s32)p->f7E4);
    func_003A8028(&p->fxA90, 0);
    func_003A7F78(&p->fxA90, (s32)&p->fB18);
    func_003A7FE8((u8 *)&p->fxA90, -1);
    func_003A8030(&p->fxA90, mp_player_settings_us[0] ? 1.0f : 0.8333333f);
    func_003A7F80(&p->fxA90, 0);

    p->fB28 = 0;
    p->fB2C = -1;
    p->fB30 = 0;
    p->fB34 = -1;
    p->fB38 = 0;
    p->fB3C = -1;
}
/* localdecomp:end func_L39_00601DE0 */
