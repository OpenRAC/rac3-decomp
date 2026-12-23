#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005D9908 (src/levels/shared/L39_005D9908.c) */
/* localdecomp:start func_L39_005D7398 */
__asm__(".extern D_L39_002412A0, 16");
__asm__(".extern D_001D7F10_sda, 8");
__asm__(".extern D_001D7F40_sda, 1");
__asm__(".extern D_001D7F68_sda, 4");
__asm__(".extern D_001D7FA0_sda, 4");
__asm__(".extern D_001DA5F0_sda_005D7398, 4");
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_005D9908;
typedef struct { u8 pad[0x4A]; s16 f4A; } W_005D9908;
typedef struct { s32 a[6]; } MpHudAmmoString;

extern MpHudAmmoString mp_hud_ammo_strings_us[];
extern S_005D9908 mp_gui_manager_us;
extern s32 *mp_local_player_count_us;
typedef struct { u8 a, b, c; } T_005D9908;
extern T_005D9908 D_L39_002437D1;
extern u8 D_001D7F10_sda[8];
extern u8 D_001D7F40_sda;
extern f32 D_001D7F68_sda;
extern f32 D_001D7FA0_sda;
extern s32 D_001DA5F0_sda_005D7398;

extern s32 gui_context_index(void);
extern void func_L01_004CE450_005D7398(s32);
extern void func_00388440(void *, s32, s32);
extern void func_003AFAA8(s32);
extern void func_003DFB40(s32);
extern void func_003DFE10(s32);
extern void func_003DFCA8(s32);
extern s32 func_0038E1E0(void);
extern s32 mp_gui_element_call_s32x2(s32, s32, s32);
extern void gui_element_set_colour(s32, s32);
extern void gui_model_set_frame(s32, f32);
extern s32 func_003E34A0(s32, s32, s32);
extern s32 func_003E3580(s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 func_003E30C8(s32, s32);
extern void gui_l01_container_create(s32);
extern s32 func_003E2DE0(s32, s32);
extern void *func_003E16B8();
extern s32 func_003E1898(void *);
extern s32 func_003E0E28();
extern void func_L01_00512C88_005D7398(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern void func_003E3BD0(s32, s32, f32, f32, f32, f32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void func_003E1AA0(s32, s32);
extern void mp_hud_weapon_layout_two(void);
extern void mp_hud_weapon_layout(void);
extern void mp_hud_text_line_set(s32, s32, s32, s32);

/* Builds a UI page: clears its slot data with FastMemSet, creates widgets 0x20000 to 0x20006 with
 * set colours and linked pairs, and fills a state record. */
void mp_player_hud_start_us(s32 arg0) {
    s32 idx;
    s32 i;
    f32 a, b, c, d, e;
    S_005D9908 *q;
    s32 *base;
    void *p;
    void *w;

    idx = gui_context_index();
    D_001D7F10_sda[idx] = 1;
    func_L01_004CE450_005D7398(1);
    func_00388440(&mp_hud_ammo_strings_us[idx], 0, 0x18);
    func_003AFAA8(0x20000);
    func_003AFAA8(0x20001);
    func_003AFAA8(0x20002);
    func_003DFB40(0x20003);
    mp_gui_element_call_s32x2(0x20003, func_0038E1E0(), 0x20);
    gui_element_set_colour(0x20003, 0x331465B7);
    gui_model_set_frame(0x20003, D_001D7F68_sda);
    func_003DFB40(0x20004);
    mp_gui_element_call_s32x2(0x20004, func_0038E1E0(), 0x1F);
    gui_element_set_colour(0x20004, 0x332299DE);
    gui_model_set_frame(0x20004, D_001D7F68_sda);
    func_003E34A0(0x20002, 0x20003, 0x20004);

    func_003DFCA8(0x20006);
    gui_element_set_colour(0x20006, 0x706EC8FF);
    q = &mp_gui_manager_us;
    if (q->f4 != 0) { base = (s32 *)q; } else { base = (s32 *)func_003E16B8(); }
    p = (void *)func_003E0E28(func_003E1898(base), 0x20006);
    w = (p != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)p + 8)) + 0x10))(p, D_001DA5F0_sda_005D7398) != 0) ? p : 0;
    ((W_005D9908 *)w)->f4A = 0;
    func_003DFCA8(0x20007);
    gui_element_set_colour(0x20007, 0x506EC8FF);
    q = &mp_gui_manager_us;
    if (q->f4 != 0) { base = (s32 *)q; } else { base = (s32 *)func_003E16B8(); }
    p = (void *)func_003E0E28(func_003E1898(base), 0x20007);
    w = (p != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)p + 8)) + 0x10))(p, D_001DA5F0_sda_005D7398) != 0) ? p : 0;
    ((W_005D9908 *)w)->f4A = 0;
    func_003DFCA8(0x20008);
    gui_element_set_colour(0x20008, 0x306EC8FF);
    q = &mp_gui_manager_us;
    if (q->f4 != 0) { base = (s32 *)q; } else { base = (s32 *)func_003E16B8(); }
    p = (void *)func_003E0E28(func_003E1898(base), 0x20008);
    w = (p != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)p + 8)) + 0x10))(p, D_001DA5F0_sda_005D7398) != 0) ? p : 0;
    ((W_005D9908 *)w)->f4A = 0;

    a = 0.88f;
    func_003DFE10(0x20005);
    b = 0.1f;
    gui_element_set_colour(0x20005, 0x7075D5FF);
    c = -1.2f;
    func_L01_00512C88_005D7398(0x20005, 2, 1);
    d = 1.2f;
    gui_element_set_text(0x20005, (s32)&mp_hud_ammo_strings_us[idx]);
    e = 1.2307693f;
    gui_element_set_flags(0x20005, 0x40, 1);
    func_003DFE10(0x2000A);
    gui_element_set_colour(0x2000A, 0x8066CCFF);
    gui_element_set_text(0x2000A, 0);
    gui_element_set_flags(0x2000A, 0x40, 1);
    func_003E3580(0x20002, 0x20006, 0x20007, 0x20008, 0x20005, 0x2000A);
    func_003DFB40(0x20009);
    gui_element_set_colour(0x20009, 0x706EC8FF);
    mp_gui_element_call_s32x2(0x20009, func_0038E1E0(), 0x6F);
    func_003DFCA8(0x2000B);
    gui_element_set_colour(0x2000B, 0x332299DE);
    func_L01_00512C88_005D7398(0x2000B, 1, 3);
    gui_element_set_visible(0x2000B, 0);
    func_003E34A0(0x20002, 0x20009, 0x2000B);
    func_003DFB40(0x20011);
    mp_gui_element_call_s32x2(0x20011, func_0038E1E0(), 0x4F);
    gui_element_set_colour(0x20011, 0x331465B7);
    func_003DFB40(0x20010);
    mp_gui_element_call_s32x2(0x20010, func_0038E1E0(), 0x4E);
    gui_element_set_colour(0x20010, 0x332299DE);
    func_003E3BD0(0x20012, 0x332299DE, 0.074f, 0.224f, 0.05f, 0.005f, 0);
    gui_container_add_three(0x20002, 0x20011, 0x20010, 0x20012);
    func_003E30C8(0x20001, 0x20002);
    func_003AFAA8(0x20013);
    func_003DFB40(0x20014);
    gui_element_set_flags(0x20014, 1, 0);
    mp_gui_element_call_s32x2(0x20014, func_0038E1E0(), 0x2F);
    gui_element_set_colour(0x20014, 0x332299DE);
    gui_element_set_position(0x20014, b, a);
    gui_element_set_size(0x20014, c, d);
    func_003DFB40(0x20015);
    gui_element_set_flags(0x20015, 1, 0);
    mp_gui_element_call_s32x2(0x20015, func_0038E1E0(), 0x30);
    gui_element_set_colour(0x20015, 0x331465B7);
    gui_element_set_position(0x20015, b, a);
    gui_element_set_size(0x20015, c, d);
    func_003E34A0(0x20013, 0x20015, 0x20014);
    func_003E3BD0(0x20016, 0x706EC8FF, b, 0.876f, b, 0.12f, 0);
    gui_element_set_flags(0x20016, 1, 0);
    func_003E3BD0(0x20017, 0x8000FF00, b, 0.866f, 0.03f, 0.03f, 0);
    gui_element_set_flags(0x20017, 1, 0);
    gui_element_set_sprite(0x20017, 0xED35);
    func_003E3BD0(0x20018, 0x8000FF00, 0.075f, 0.085f, 0.025f, 0.025f, 0);
    gui_element_set_flags(0x20018, 1, 0);
    gui_element_set_sprite(0x20018, 0xED35);
    gui_container_add_three(0x20013, 0x20016, 0x20017, 0x20018);
    func_003E30C8(0x20001, 0x20013);
    func_003E30C8(0x20000, 0x20001);
    gui_l01_container_create(0x2000C);
    func_003DFB40(0x2000E);
    mp_gui_element_call_s32x2(0x2000E, func_0038E1E0(), 0x10);
    gui_element_set_colour(0x2000E, 0x331465B7);
    func_003DFB40(0x2000D);
    mp_gui_element_call_s32x2(0x2000D, func_0038E1E0(), 0x11);
    gui_element_set_colour(0x2000D, 0x332299DE);
    func_003DFCA8(0x2000F);
    gui_element_set_colour(0x2000F, 0x8066CCFF);
    func_L01_00512C88_005D7398(0x2000F, 3, 2);
    gui_element_set_size(0x2000F, 0.0f, 0.0f);
    gui_container_add_three(0x2000C, 0x2000E, 0x2000D, 0x2000F);
    gui_element_set_visible(0x2000C, 0);
    func_003E30C8(0x20000, 0x2000C);
    gui_l01_container_create(0x20019);
    gui_l01_container_create(0x2001A);
    if (*mp_local_player_count_us == 2) {
        e = 1.3461539f;
    }
    for (i = 0; i < 17; i++) {
        f32 g = D_001D7FA0_sda;
        func_003E3BD0(0x2001B + i, 0x706EC8FF, 0.5f - (4.0f - (f32)i * 0.5f) * g, 0.5f, g, g * e, 0);
        func_003E30C8(0x20019 + (i & 1), 0x2001B + i);
    }
    gui_element_set_visible(0x20019, 0);
    gui_element_set_visible(0x2001A, 0);
    func_003E34A0(0x20000, 0x20019, 0x2001A);
    func_003E2DE0(6, 0x20000);
    if (*mp_local_player_count_us == 2) {
        mp_hud_weapon_layout_two();
    } else {
        mp_hud_weapon_layout();
    }
    D_001D7F40_sda = 0;
    D_L39_002437D1.a = 0;
    D_L39_002437D1.b = 0;
    D_L39_002437D1.c = 0;
    mp_hud_text_line_set(0, 0, 0, -1);
    mp_hud_text_line_set(0, 0, 1, -1);
    mp_hud_text_line_set(0, 0, 2, -1);
    func_003E1AA0(arg0, 1);
    func_L01_004CE450_005D7398(0);
}
/* localdecomp:end func_L39_005D7398 */
