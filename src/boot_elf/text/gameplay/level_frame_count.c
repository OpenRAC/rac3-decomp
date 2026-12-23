#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/gameplay/level_frame_count.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void front_reset_frame_draw_counts(void);
extern void level_frame_count_update(void);
extern s32 camera_track_apply(void);
/* --- end of declarations from other files --- */

/* declarations of 3E15B0.c's earlier functions (tools/port_from_us.py) */
extern void packet_wait_flags(s32);
extern void front_video_reset_gs_mode(void);
extern s32 video_wide_buffer[];
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
extern void screen_effects_init(void);
extern s32 overlay_dialog_state[];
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
extern S_3DBEC8 overlay_dialog_003E17D0;
extern OverlayBoxLayout overlay_loading_box_layout;
extern OverlayBoxLayout overlay_fade_box_layout;
extern char D_001D94F0[];
extern char D_001D94F8[];
extern char overlay_card_message_format[];
extern char overlay_countdown_format[];
extern s32 frame_counter_total;
extern u16 screen_height;
extern s32 game_mode_pending;
extern s32 save_card_step;
extern u8 save_card_is_load;
extern u8 front_end_active;
extern u8 D_001D5BDD;
extern f32 gui_y_scale;
extern s32 gui_aspect_mode;
extern char *progress_box_confirm_text;
extern char *progress_box_cancel_text;
extern char *progress_box_message;
extern u8 progress_box_icon_spacers;
extern s32 overlay_prompt_color_from;
extern s32 overlay_prompt_color_to;
extern u8 default_text_font[];
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void text_get_alternate(s32);
extern s32 func_11BB58(void *, void *, s32);
extern s32 libc_strlen(void *);
extern void gui_draw_framed_message(OverlayBoxLayout *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite(s32, s32, s32, s32, s32, s32);
extern unsigned long hud_texture_tex0(s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern s32 func_0011A264(void *, s32, s32);
extern void font_select(s32);
extern void front_end_idle_reset(void);
extern s32 libc_sprintf();
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 font_draw_centered(s32, s32, s32, void *, s32);
extern long fx_tex0(s32);
extern void text_box_draw_shadowed(OverlayBoxLayout *, s32, void *, s32, long, void *);
extern void font_set_window_forward(OverlayBoxLayout *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void dma_close_draw_section(void);
extern f32 overlay_camera_roll_rate;
extern f32 overlay_camera_matrix[];
extern void quaternion_from_axis_sine();
extern void front_mat3_from_quat();
extern void matrix_multiply();
typedef struct { u8 pad[0x40]; s32 f40; u8 pad2[0x14]; s32 f58; } S_302D80;
extern S_302D80 overlay_dialog;
extern s32 overlay_dialog_state[];
extern s32 quick_select_close_delay;
extern s16 overlay_dialog_result[];
typedef struct { u8 pad[0xAA]; s16 xAA; } M_3DE8F0;
typedef struct { f32 f0; s16 h4; } VehicleHealthRecord;
typedef struct {
    u8 pad0[0x19E0];
    M_3DE8F0 *x19E0;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 x25C4;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 x25E4;
    u8 pad25E5[0x2850 - 0x25E5];
    s32 x2850;
} W_3DE8F0;
typedef struct { u8 pad[0x20]; u8 x20; } F_3DE8F0;
extern s32 hud_health_pulse_frames;
extern f32 hud_health_pulse_phase;
extern W_3DE8F0 hero_short[];
extern F_3DE8F0 item_owned[];
extern s32 hero_max_health[];
extern s32 hud_health_max_text[2];
extern char hud_health_max_format[];
extern s32 moby_damage_record(M_3DE8F0 *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 fast_cos(f32);
extern void *hud_digit_sprite_key(s32);
extern void cap_f32_in_place(f32 *, f32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_get_bounds(s32, f32 *, f32 *, f32 *, f32 *);
extern s32 libc_sprintf(void *, char *, s32);
typedef struct { u8 pad[0x28B4]; s32 a; s32 b; } HeroXpThresholds;
extern HeroXpThresholds hero;
extern s32 hero_xp[];
extern s32 func_00381C40();
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern u8 hero_has_nanopak[];
extern u8 story_flags[];
extern s32 gui_element_set_size_by_id(s32, f32, f32);
typedef struct { s32 x0, x4, x8, xC; } S_3DF038;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[8]; GuiElementVtable *vt; u8 padC[0x3E]; s16 x4A; } GuiSpriteElement;
extern u8 hud_health_active;
extern u8 hud_health_layout_current;
extern u8 hud_health_layout_changed;
extern s32 gui_sprite_type_id;
extern s32 hud_health_max_text[2];
extern S_3DF038 gui_manager[];
extern s32 func_003E7768_003E4940(s32);
extern void fill_words(void *, s32, s32);
extern s32 gui_container_create(s32);
extern s32 gui_create_model(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_create_text(s32);
extern s32 text_get(s32);
extern s32 func_00392DF8(void);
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
extern s32 gui_element_set_text_by_id(s32, void *);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern void gui_screen_set_state(s32, s32);
extern void hud_health_draw(void);
extern S_3DF038 *gui_manager_init_003E4940(S_3DF038 *);
extern s32 gui_manager_current_page_003E4940(S_3DF038 *);
extern s32 gui_page_find_element(s32, s32);
extern u8 hud_health_active;
extern u8 hud_health_disabled;
extern s32 hud_health_pulse_frames;
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 hud_health_screen_get(s32);
extern void hud_health_update();
extern u8 hud_health_layout_current;
extern u8 hud_health_layout_changed;
extern s32 func_00392DF8(void);
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 hud_health_pulse_frames;
extern u8 hud_health_disabled;
extern void hud_health_refresh_layout(s32);
extern void hud_health_draw(void);
extern void hud_health_xp_bar(void);
extern void hud_health_item_meter_update(void);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern u8 hud_health_active;
extern s32 gui_slot_release_current_page();
typedef struct { u8 b[16]; } HudWeaponScreens;
extern void hud_health_create(s32);
extern void hud_health_close(void);
extern void hud_health_update(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 hud_health_screen_first_built;
extern s32 hud_health_screen_second_built;
extern s32 hud_health_screen_third_built;
extern s32 hud_health_screen_fourth_built;
extern s32 hud_health_screen_first[2];
extern s32 hud_health_screen_second[2];
extern s32 hud_health_screen_third[2];
extern s32 hud_health_screen_fourth[2];
extern HudWeaponScreens hud_health_screen_table[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern s32 gui_page_has_element();
extern void gui_page_add_element(void **, s32, s32);
extern void *model_widget_construct();
extern s32 operator_new_placement();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern s32 gui_page_has_element();
extern void gui_page_add_element(void **, s32, s32);
extern void *image_widget_construct();
extern s32 operator_new_placement();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
typedef struct { u8 pad[8]; s32 (*f8)(); s32 (*fC)(); } VT_3DFE10;
typedef struct { VT_3DFE10 *vt; } O_3DFE10;
typedef struct { u8 pad[8]; VT_3DFE10 *vt; } D_3E5718;
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get(void);
extern s32 gui_page_has_element();
extern s32 gui_manager_pool();
extern s32 operator_new_placement(s32, s32);
extern void *gui_text_construct_front();
extern void gui_page_add_element(void **, s32, s32);
extern u8 hud_bolts_available_boot;
extern s32 hud_bolts_stay_timer_boot;
extern s32 gui_element_set_flags_by_id(s32, s32, s32);

/* localdecomp:start func_003E58D8 */
extern void *hero_pad_003E58D8;
extern u8 hero_body_kind[];
extern s32 game_mode_pending;
extern s32 game_mode;
extern s32 moby_draw_callback_count;
extern s32 moby_effect_callback_count;
extern s32 draw_callback_early_count;
extern s32 draw_callback_middle_count;
extern s32 draw_callbacks_late_count;
extern s32 flat_decal_count;
extern s16 clank_ring_bot_count;
extern s16 clank_ring_command_counts;
extern s16 clank_ring_choice_6_available;
extern s16 clank_ring_choice_5_available;
extern s16 clank_ring_choice_7_available;

/* Zeroes six words at `moby_draw_callback_count`-`flat_decal_count`; then, when the hero is Clank, bit 0x10 of the pad's
   word at +0x1A0 is clear and neither `game_mode_pending` nor `game_mode` is 4, also zeroes the five
   halfwords at `clank_ring_bot_count`-`clank_ring_choice_7_available`. */
void front_reset_frame_draw_counts(void) {
    moby_draw_callback_count = 0;
    draw_callback_early_count = 0;
    draw_callback_middle_count = 0;
    moby_effect_callback_count = 0;
    draw_callbacks_late_count = 0;
    flat_decal_count = 0;
    if ((hero_body_kind[0] == 1) && !((*(s32 *)((u8 *)hero_pad_003E58D8 + 0x1A0)) & 0x10) && (game_mode != 4) && (game_mode_pending != 4)) {
        clank_ring_bot_count = 0;
        clank_ring_command_counts = 0;
        clank_ring_choice_6_available = 0;
        clank_ring_choice_5_available = 0;
        clank_ring_choice_7_available = 0;
    }
}
/* localdecomp:end func_003E58D8 */

/* US draft of `level_frame_count_update` (rac3-uya-decomp func_003E5828, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003E5970 */
__asm__(".extern D_001D95C8_003E5970, 4");
__asm__(".extern D_001D4C38_gp_003E0068, 4");
__asm__(".extern D_001D545C_003E5970, 4");
extern u8 *hero_pad_003E5970;
extern s32 D_001D95C8_003E5970;
extern s32 play_time_ticks_gp_003E0068;
extern s32 play_time_ticks_003E5970;
extern s32 level_current;
extern s32 level_frame_counter;
extern s32 D_001D5BC4_003E5970;
extern s32 D_001DA580_003E5970;
extern s32 D_001D9110_003E5970;
extern s32 bolt_rate_frames[];
/* Per-frame counters: counts how long the sticks and buttons have been idle, advances the frame
   count, adds a frame to this level's bolt-rate total while the rate is on and the player was
   active in the last 750 frames, and resets D_001D9110 when a frame was skipped. */
void level_frame_count_update(void) {
    u8 *pad = hero_pad_003E5970;
    s32 *level_frames;
    if (*(s32 *)(pad + 0x1A0) != 0) {
        D_001D95C8_003E5970 = 0;
    } else if (*(f32 *)(pad + 0x108) != 0.0f) {
        D_001D95C8_003E5970 = 0;
    } else if (*(f32 *)(pad + 0x10C) != 0.0f) {
        D_001D95C8_003E5970 = 0;
    } else if (*(f32 *)(pad + 0x100) != 0.0f) {
        D_001D95C8_003E5970 = 0;
    } else if (*(f32 *)(pad + 0x104) != 0.0f) {
        D_001D95C8_003E5970 = 0;
    } else {
        D_001D95C8_003E5970 = D_001D95C8_003E5970 + 1;
    }
    level_frame_counter += 1;
    play_time_ticks_gp_003E0068 = play_time_ticks_003E5970 + 1;
    if (D_001D5BC4_003E5970 != 0 && D_001D95C8_003E5970 < 0x2EE) {
        level_frames = &bolt_rate_frames[level_current];
        *level_frames += 1;
    }
    if (D_001DA580_003E5970 != play_time_ticks_003E5970 - 1) {
        D_001D9110_003E5970 = -1;
    }
}
/* localdecomp:end func_003E5970 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/boot_elf/remnants", func_003E5A80);

/* localdecomp:start func_003E5A98 */
#include "vu0.h"
typedef unsigned int Q_003E5A98 __attribute__((mode(TI)));
typedef struct { f32 v[3]; u8 tag, pad[3]; f32 r[4]; } CameraKeyEntry;
typedef struct { u8 p[0x38]; s32 index; u8 p3C[0x28]; CameraKeyEntry *entries; } CameraKeyList;
typedef struct { u8 p[0xB0]; f32 fB0; } P_003E5A98;
extern CameraKeyList moby_display_holder;
extern P_003E5A98 render_view_state;
extern f32 camera_views[];
extern f32 D_002224A0[];
extern u8 cutscene_joint_scale_enabled;
extern f32 cutscene_camera_fov_scale;
extern f32 cutscene_camera_pull_back;
extern void view_projection_setup();
extern void func_0012FF40(void *);
extern void func_00130088(void *, void *, f32);
extern void func_00130130(void *, void *, f32);
extern void func_0012FFE0(void *, void *, f32);
extern void vec_set_length(s32, s32, f32);
extern void camera_shake_apply(s32, void *, s32);
extern void camera_publish_view(s32);

/* Places the camera from the current entry of the list at `moby_display_holder`: copies its position, takes
   its field of view (scaled while `cutscene_joint_scale_enabled` is set) and builds the view axes from its three
   angles; with that flag set the camera is also pushed back by `cutscene_camera_pull_back`. Returns the entry's
   tag byte. */
s32 camera_track_apply(void) {
    f32 rotation[16] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    CameraKeyEntry *entry = &moby_display_holder.entries[moby_display_holder.index];
    f32 *angles_fov = entry->r;
    s32 tag = entry->tag;
    render_view_state.fB0 = angles_fov[3];
    if (cutscene_joint_scale_enabled) render_view_state.fB0 *= cutscene_camera_fov_scale;
    view_projection_setup();
    *(Q_003E5A98 *)camera_views = *(Q_003E5A98 *)entry;
    func_0012FF40(rotation);
    func_00130088(rotation, rotation, angles_fov[0]);
    func_00130130(rotation, rotation, angles_fov[1]);
    func_0012FFE0(rotation, rotation, angles_fov[2]);
    camera_views[0x380 / 4] = -rotation[8];
    camera_views[0x390 / 4] = -rotation[0];
    camera_views[0x3A0 / 4] = rotation[4];
    camera_views[0x384 / 4] = -rotation[9];
    camera_views[0x394 / 4] = -rotation[1];
    camera_views[0x3A4 / 4] = rotation[5];
    camera_views[0x388 / 4] = -rotation[10];
    camera_views[0x398 / 4] = -rotation[2];
    camera_views[0x3A8 / 4] = rotation[6];
    if (cutscene_joint_scale_enabled && cutscene_camera_pull_back != 0.0f) {
        *(Q_003E5A98 *)offset = *(Q_003E5A98 *)&camera_views[0x380 / 4];
        vec_set_length((s32)offset, (s32)offset, cutscene_camera_pull_back);
        vec_sub_ab(camera_views, camera_views, offset);
    }
    camera_shake_apply(0, D_002224A0, 0);
    camera_shake_apply(0, D_002224A0 + 4, 1);
    camera_shake_apply(0, D_002224A0 + 8, 2);
    camera_publish_view(0);
    return tag;
}
/* localdecomp:end func_003E5A98 */
