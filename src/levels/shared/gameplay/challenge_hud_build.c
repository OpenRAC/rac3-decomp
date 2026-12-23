#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} MissionResultMoby;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} EnemySpawnerCounts;
typedef struct {
    u8 pad0[0x68];
    EnemySpawnerCounts *p68;
} EnemySpawnerMoby;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } PoolMobyClass;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } PoolMobySourceVars;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; PoolMobyClass *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; PoolMobySourceVars *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} PoolMoby;
typedef struct { f32 f0; s16 h4; } PoolMobyHealth;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } PoolMobyTint;
typedef struct { u8 p0[8]; void *w8; } PoolMobyOwnerLink;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern void challenge_round_release_carriers(u8 *a0);
extern u8 *challenge_next_round(u8 *a0);
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);
extern s32 challenge_round_enemy_total(u8 *);

/* localdecomp:start func_L01_003B4840 */
__asm__(".extern D_L01_001DE64C, 4");
__asm__(".extern D_L01_001DE650, 4");
__asm__(".extern D_L01_001DE654, 4");
__asm__(".extern D_L01_001DE658, 4");
__asm__(".extern D_L01_001DE65C, 4");
__asm__(".extern D_L01_001DE660, 4");
__asm__(".extern D_L01_001DE664, 4");
__asm__(".extern D_L01_001DE668, 4");
__asm__(".extern D_L01_001DE66C, 4");
__asm__(".extern D_L01_001DE670, 4");
__asm__(".extern D_L01_001DE674, 4");
__asm__(".extern D_L01_001DE678, 4");
__asm__(".extern D_L01_001DE67C, 4");
__asm__(".extern D_L01_001DE680, 4");
__asm__(".extern D_L01_001DE684, 4");
__asm__(".extern D_L01_001DE688, 4");
__asm__(".extern D_L01_001DE68C, 4");
__asm__(".extern D_L01_001DE690, 4");
__asm__(".extern D_L01_001DE694, 4");
extern f32 challenge_hud_panel_x;
extern f32 challenge_hud_panel_y;
extern f32 challenge_hud_panel_width;
extern f32 challenge_hud_panel_height;
extern f32 challenge_hud_panel_frame;
extern f32 challenge_hud_time_label_x;
extern f32 challenge_hud_label_y;
extern f32 challenge_hud_label_width;
extern f32 challenge_hud_label_height;
extern f32 challenge_hud_time_x;
extern f32 challenge_hud_value_y;
extern f32 challenge_hud_value_width;
extern f32 challenge_hud_value_height;
extern f32 challenge_hud_count_panel_frame;
extern f32 challenge_hud_count_bar_x;
extern f32 challenge_hud_count_bar_width;
extern f32 challenge_hud_count_bar_height;
extern f32 challenge_hud_count_x;
extern f32 challenge_hud_count_label_x;
typedef struct { u8 pad0[8]; void **f8; u8 padC[0x14]; f32 f20; f32 f24; } ChallengeHudElement;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } ChallengeHudGuiManager;
extern ChallengeHudGuiManager gui_manager_l01;
extern u8 challenge_hud_empty_text[];
extern s32 gui_text_type_id_l01;
extern void func_L01_00516468_003B4840(s32);
extern void gui_container_create(s32);
extern void gui_create_model(s32);
extern void gui_create_text(s32);
extern void gui_create_sprite(s32);
extern s32 func_00392A18(void);
extern void func_L01_00517448(s32, s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_model_set_frame(s32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_text(s32, void *);
extern void func_L01_00516B90(s32, s32, s32);
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void gui_element_set_flags_front(void *, s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 challenge_has_extra_hud(void *a, u8 *b);

/* Builds the on-screen widgets of a timed round: the bars, labels and clock text, plus a second
   set on level 26. Does nothing if the round has no time limit. */
void challenge_hud_build(u8 *moby, u8 *vars) {
    ChallengeHudElement *widget;
    void *gui;

    if (*(s32 *)(vars + 0x24) == 0) {
        return;
    }
    func_L01_00516468_003B4840(1);
    gui_container_create(0x140000);
    gui_create_model(0x140001);
    gui_create_model(0x140002);
    gui_create_sprite(0x140003);
    gui_create_text(0x140004);
    if (challenge_has_extra_hud(moby, vars)) {
        gui_create_sprite(0x140005);
        gui_create_sprite(0x140006);
        gui_create_text(0x140007);
    }
    func_L01_00517448(0x140001, func_00392A18(), 0x6A);
    func_L01_00517448(0x140002, func_00392A18(), 0x6B);
    gui_element_set_position(0x140001, challenge_hud_panel_x, challenge_hud_panel_y);
    gui_element_set_position(0x140002, challenge_hud_panel_x, challenge_hud_panel_y);
    if (challenge_has_extra_hud(moby, vars)) {
        gui_model_set_frame(0x140001, challenge_hud_count_panel_frame);
        gui_model_set_frame(0x140002, challenge_hud_count_panel_frame);
    } else {
        gui_model_set_frame(0x140001, challenge_hud_panel_frame);
        gui_model_set_frame(0x140002, challenge_hud_panel_frame);
    }
    gui_element_set_colour(0x140001, 0x332299DE);
    gui_element_set_colour(0x140002, 0x331465B7);
    gui_element_set_size(0x140001, challenge_hud_panel_width, challenge_hud_panel_height);
    gui_element_set_size(0x140002, challenge_hud_panel_width, challenge_hud_panel_height);
    gui_element_set_position(0x140003, challenge_hud_time_label_x, challenge_hud_label_y);
    gui_element_set_colour(0x140003, 0x706EC8FF);
    gui_element_set_size(0x140003, challenge_hud_label_width, challenge_hud_label_height);
    gui_element_set_sprite(0x140003, 0xEC5A);
    gui_element_set_position(0x140004, challenge_hud_time_x, challenge_hud_value_y);
    gui_element_set_colour(0x140004, 0x8066CCFF);
    gui_element_set_size(0x140004, challenge_hud_value_width, challenge_hud_value_height);
    gui_element_set_text(0x140004, challenge_hud_empty_text);
    func_L01_00516B90(0x140004, 2, 3);
    if (gui_manager_l01.f4 != 0) { gui = &gui_manager_l01; } else { gui = gui_manager_init(); }
    widget = (ChallengeHudElement *)gui_page_find_element(gui_manager_current_page(gui), 0x140004);
    if ((widget == 0) || (((s32 (*)(void *, s32))widget->f8[4])(widget, gui_text_type_id_l01) == 0)) { widget = 0; }
    gui_element_set_flags_front(widget, 0x40, 1);
    widget->f20 = 0.005f;
    widget->f24 = 0.005f;
    gui_container_add(0x140000, 0x140002);
    gui_container_add(0x140000, 0x140001);
    gui_container_add(0x140000, 0x140003);
    gui_container_add(0x140000, 0x140004);
    if (challenge_has_extra_hud(moby, vars)) {
        gui_element_set_position(0x140005, challenge_hud_count_bar_x, challenge_hud_value_y);
        gui_element_set_size(0x140005, challenge_hud_count_bar_width, challenge_hud_count_bar_height);
        gui_element_set_colour(0x140005, 0x332299DE);
        func_L01_00516B90(0x140005, 3, 3);
        gui_element_set_position(0x140006, challenge_hud_count_label_x, challenge_hud_label_y);
        gui_element_set_colour(0x140006, 0x706EC8FF);
        gui_element_set_size(0x140006, challenge_hud_label_width, challenge_hud_label_height);
        gui_element_set_sprite(0x140006, 0xED55);
        gui_element_set_position(0x140007, challenge_hud_count_x, challenge_hud_value_y);
        gui_element_set_colour(0x140007, 0x8066CCFF);
        gui_element_set_size(0x140007, challenge_hud_value_width, challenge_hud_value_height);
        gui_element_set_text(0x140007, challenge_hud_empty_text);
        func_L01_00516B90(0x140007, 3, 3);
        if (gui_manager_l01.f4 != 0) { gui = &gui_manager_l01; } else { gui = gui_manager_init(); }
        widget = (ChallengeHudElement *)gui_page_find_element(gui_manager_current_page(gui), 0x140007);
        if ((widget == 0) || (((s32 (*)(void *, s32))widget->f8[4])(widget, gui_text_type_id_l01) == 0)) { widget = 0; }
        gui_element_set_flags_front(widget, 0x40, 1);
        widget->f20 = 0.005f;
        widget->f24 = 0.005f;
        gui_container_add(0x140000, 0x140005);
        gui_container_add(0x140000, 0x140006);
        gui_container_add(0x140000, 0x140007);
    }
    gui_slot_assign(0, 0x140000);
    func_L01_00516468_003B4840(0);
}
/* localdecomp:end func_L01_003B4840 */
