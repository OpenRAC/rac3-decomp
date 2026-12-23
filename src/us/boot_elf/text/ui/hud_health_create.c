#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of func_003E4940 (boot_elf): 0.13 -> 0.1335; 0.009 -> 0.008; 0.05 -> 0.049333 */

typedef struct {
    s16 f0;
    u16 f2;
    s16 f4, f6, f8, fA, fC, fE;
    s16 f10;
    u16 f12;
    s16 f14, f16, f18, f1A;
} OverlayBoxLayout;
typedef struct {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
    u8 pad48[0x58 - 0x48];
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[0x7C - 0x64];
    s16 f7C, f7E;
    s32 f80;
    u8 pad84[0x98 - 0x84];
} S_3DBEC8;
extern s32 func_11BB58(void *, void *, s32);
extern s32 func_11B868(void *);
extern void func_11B2E8();
typedef struct { u8 pad[0x40]; s32 f40; u8 pad2[0x14]; s32 f58; } OverlayDialog;
typedef struct { u8 pad[0xAA]; s16 xAA; } HudHealthMoby;
typedef struct { f32 f0; s16 h4; } VehicleHealthRecord;
typedef struct {
    u8 pad0[0x19E0];
    HudHealthMoby *x19E0;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 x25C4;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 x25E4;
    u8 pad25E5[0x2850 - 0x25E5];
    s32 x2850;
} HudHealthHero;
typedef struct { u8 pad[0x20]; u8 x20; } HudHealthItemFlags;
extern HudHealthHero D_1A4BE0[];
extern HudHealthItemFlags D_142CA0[];
extern s32 hud_health_max_text_us[2];
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern void func_11B2E8(void *, char *, s32);
typedef struct { u8 pad[0x28B4]; s32 a; s32 b; } HeroXpThresholds;
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
/* localdecomp:start func_U_003E47F8 */
__asm__(".extern D_U_001D9594, 1");
__asm__(".extern D_U_001D959D, 1");
__asm__(".extern D_U_001D959C, 1");
__asm__(".extern D_U_001D97A0, 4");
typedef struct { s32 x0, x4, x8, xC; } GuiManager;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[8]; GuiElementVtable *vt; u8 padC[0x3E]; s16 x4A; } GuiSpriteElement;

extern u8 hud_health_active_us;
extern u8 hud_health_layout_current_us;
extern u8 hud_health_layout_changed_us;
extern s32 gui_sprite_type_id_us;
extern s32 hud_health_max_text_us[2];
extern GuiManager gui_manager_us[];

extern void func_U_003E7608_003E4940(s32);
extern void fill_words(void *, s32, s32);
extern void gui_container_create(s32);
extern s32 gui_create_model(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_create_text(s32);
extern s32 text_get(s32);
extern s32 func_U_00392D38(void);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_sprite_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_shadow_offset_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 func_U_003E7EE8_003E4940(s32, void *);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern void func_U_003E7260_003E4940(s32, s32);
extern void hud_health_draw_boot_us(void);
extern GuiManager *func_U_003E6E78_003E4940(GuiManager *);
extern s32 func_U_003E7058_003E4940(GuiManager *);
extern GuiSpriteElement *gui_page_find_element(s32, s32);

void hud_health_create_boot_us(s32 arg0) {
    GuiManager *p;
    GuiManager *q;
    GuiSpriteElement *t;
    GuiSpriteElement *v;

    hud_health_active_us = 1;
    func_U_003E7608_003E4940(1);
    fill_words(hud_health_max_text_us, 0, 8);
    gui_container_create(0x90000);
    gui_create_model(0x90001);
    gui_create_model(0x90002);
    gui_create_sprite(0x90003);
    gui_create_sprite(0x90004);
    gui_create_sprite(0x90005);
    gui_create_text(0x90006);
    gui_create_sprite(0x90007);
    gui_text_create(0x9000C, text_get(0x182D), 0x8066CCFF, 0.4285f, 0.1315f, 0.6f, 0.6f);
    gui_element_set_shadow_enabled(0x9000C, 1);
    gui_sprite_create(0x90008, 0x706EC8FF, 0, 0.598917f, 0.074f, 0.043083f, 0.050416f);
    gui_element_set_alignment(0x90008, 1, 3);
    gui_sprite_set_corner_colours(0x90008, 0x601465B7, 0x6066CCFF, 0x601465B7, 0x6066CCFF);
    gui_model_set_model(0x90002, func_U_00392D38(), 0x8C);
    gui_model_set_model(0x90001, func_U_00392D38(), 0x8D);
    gui_element_set_position_by_id(0x90003, 0.487997f, 0.074f);
    gui_element_set_position_by_id(0x90004, 0.440497f, 0.074f);
    gui_element_set_position_by_id(0x90005, 0.39347f, 0.074f);
    gui_element_set_position_by_id(0x90006, 0.627999f, 0.069f);
    gui_element_set_shadow_offset_by_id(0x90006, 0.003f, 0.003f);
    gui_element_set_font(0x90006, 1);
    gui_element_set_position_by_id(0x90007, 0.464136f, 0.133499995f);
    gui_element_set_size_by_id(0x90003, 0.035f, 0.035f);
    gui_element_set_size_by_id(0x90004, 0.035f, 0.035f);
    gui_element_set_size_by_id(0x90005, 0.035f, 0.035f);
    gui_element_set_size_by_id(0x90006, 1.0f, 1.0f);
    gui_element_set_size_by_id(0x90007, 0.0f, 0.00800000038f);
    gui_element_set_colour_by_id(0x90001, 0x331465B7);
    gui_element_set_colour_by_id(0x90002, 0x332299DE);
    gui_element_set_colour_by_id(0x90003, 0x8066CCFF);
    gui_element_set_colour_by_id(0x90004, 0x8066CCFF);
    gui_element_set_colour_by_id(0x90005, 0x8066CCFF);
    gui_element_set_colour_by_id(0x90006, 0x8066CCFF);
    gui_element_set_colour_by_id(0x90007, 0x706EC8FF);
    func_U_003E7EE8_003E4940(0x90006, hud_health_max_text_us);
    gui_element_set_alignment(0x90006, 1, 1);
    gui_element_set_alignment(0x90007, 1, 3);
    gui_element_set_flags_by_id(0x90006, 0x40, 1);
    gui_element_set_flags_by_id(0x90003, 0x40, 1);
    gui_element_set_flags_by_id(0x90004, 0x40, 1);
    gui_element_set_flags_by_id(0x90005, 0x40, 1);
    gui_element_set_alignment(0x90003, 1, 3);
    gui_element_set_alignment(0x90004, 1, 3);
    gui_element_set_alignment(0x90005, 1, 3);

    gui_sprite_set_sprite_by_id(0x90003, 0xED1C);
    p = gui_manager_us;
    if (p->x4) q = p; else q = func_U_003E6E78_003E4940(p);
    t = gui_page_find_element(func_U_003E7058_003E4940(q), 0x90003);
    v = (t != 0 && t->vt->isA(t, gui_sprite_type_id_us) != 0) ? t : 0;
    v->x4A = 0;

    gui_sprite_set_sprite_by_id(0x90004, 0xED1D);
    p = gui_manager_us;
    if (p->x4) q = p; else q = func_U_003E6E78_003E4940(p);
    t = gui_page_find_element(func_U_003E7058_003E4940(q), 0x90004);
    v = (t != 0 && t->vt->isA(t, gui_sprite_type_id_us) != 0) ? t : 0;
    v->x4A = 0;

    gui_sprite_set_sprite_by_id(0x90005, 0xED1E);
    p = gui_manager_us;
    if (p->x4) q = p; else q = func_U_003E6E78_003E4940(p);
    t = gui_page_find_element(func_U_003E7058_003E4940(q), 0x90005);
    v = (t != 0 && t->vt->isA(t, gui_sprite_type_id_us) != 0) ? t : 0;
    v->x4A = 0;

    gui_sprite_create(0x9000A, 0x59000000, 0, 0.61558104f, 0.0739995f, 0.230333f, 0.0493329987f);
    gui_element_set_alignment(0x9000A, 2, 3);
    gui_sprite_create(0x9000B, 0x59000000, 0, 0.385248f, 0.0739995f, 0.230333f, 0.0493329987f);
    gui_element_set_alignment(0x9000B, 1, 3);
    gui_sprite_set_corner_colours(0x9000B, 0x601465B7, 0x6066CCFF, 0x601465B7, 0x6066CCFF);
    gui_container_add(0x90000, 0x90001);
    gui_container_add(0x90000, 0x90002);
    gui_container_add(0x90000, 0x9000A);
    gui_container_add(0x90000, 0x9000B);
    gui_container_add(0x90000, 0x90006);
    gui_container_add(0x90000, 0x90007);
    gui_container_add(0x90000, 0x90008);
    gui_container_add(0x90000, 0x90003);
    gui_container_add(0x90000, 0x90004);
    gui_container_add(0x90000, 0x90005);
    gui_container_add(0x90000, 0x9000C);
    gui_slot_assign(7, 0x90000);
    func_U_003E7260_003E4940(arg0, 1);
    hud_health_draw_boot_us();
    func_U_003E7608_003E4940(0);
    hud_health_layout_current_us = 0;
    hud_health_layout_changed_us = 1;
}
/* localdecomp:end func_U_003E47F8 */
