#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/render/draw_rotated_quad.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void gs_upload_image(s32, s32, s32, s32, s32, s32);
extern void quick_select_request_reset_front(void);
extern void func_00398060(void);
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
typedef struct { s16 x; s16 y; } FontPageSize;
typedef struct {
    u8 n0; u8 n1; u8 p2[0x2E];
    u8 k30[0x10];
    u8 k40[0x10];
    FontPageSize pt[0x10];
    s32 o90[0x10];
    s32 oD0[0x10];
} FontHeader;
extern FontHeader *font_headers_0038E2B0[2];
extern s32 frame_counter_total_0038E2B0;
extern s32 font_upload_stamp;
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_upload_dirty;
extern s32 font_current_index;
extern s32 font_palette_handles_0038E2B0[][16];
extern s32 font_page_handles_0038E2B0[][16];
extern s32 upload_palette(s32 a, s32 b);
extern s32 upload_texture(s32, s32, s32, s32);
extern u8 first_font_texture_header[];
extern u8 first_font_glyph_table[];
extern u8 second_font_texture_header[];
extern u8 second_font_glyph_table[];
extern void font_register(s32, void *, void *);
extern s32 frame_counter_total[];
extern s32 frame_counter_total[];
extern s32 font_upload_stamp;
extern s32 font_headers[];
extern s32 font_glyph_tables[];
extern s32 font_kerning_tables[];
extern s32 font_current_header;
extern s32 font_current_glyphs_0038E530;
extern s32 font_current_kerning;
extern u8 font_page_handles[];
extern u8 font_palette_handles[];
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_current_index;
extern s32 *font_current_glyphs[];
typedef struct { u32 w0; u32 w4; } E_3899B8;
extern E_3899B8 *font_current_glyphs_0038E5C8;
extern u8 font_colour_codes_enabled;
typedef struct { u32 w0; u32 w4; } E_389B98;
extern s32 font_current_kerning;
extern s32 *font_current_glyphs[];
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
typedef struct { u32 w0; u32 w4; } FontGlyph;
typedef struct { s16 ch; s8 adj; u8 end; } FontKerningPair;
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 h12; s16 h14, h16; } TextListBox;
typedef struct { u32 w0, w1; } G_38BB50;
extern s32 game_mode;
extern u8 font_preserve_colours;
extern s32 font_text_colors[2];
extern s32 text_box_selected_color[];
extern s32 screen_width[];
extern s32 screen_height[];
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
extern s32 font_string_width_00390768(u8 *, s32, f32);
extern void font_draw_string_00390768(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
extern s32 font_string_width();
extern s32 font_get_line_metrics(void);
extern void font_set_color_codes();
extern void font_set_color_codes();
extern s32 font_string_width();
extern s32 font_string_width();
extern s32 font_string_width();
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern s32 font_string_width();
extern s32 font_current_index;
extern void font_select(s32);
extern void font_draw_string_00391240(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
extern s32 font_string_width_00391240(s32, s32, f32);
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern s32 font_current_index;
extern void font_select(s32);
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern s32 font_current_index;
extern void font_select(s32);
extern void text_box_draw_list();
extern f32 font_fit_scale(s32, s32, s32, f32);
extern void font_draw_string_00391620(s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, unsigned long, f32);
extern void font_textures_upload();
extern f32 font_fit_scale();
extern s32 display_is_50hz[];
extern s32 video_wide_buffer;
extern void reset_vif1_gif(void);
extern void sceGsResetGraph(s32, s32, s32, s32);
extern s32 gfx_display_dx[];
extern s32 gfx_display_dy[];
extern s32 gfx_display_magh[];
extern s32 gfx_display_magv[];
extern s32 gfx_display_dw[];
extern s32 gfx_display_dh[];
extern s32 gfx_draw_buffers[];
extern s32 gfx_display_dx_003917E8;
extern s32 gfx_display_dy_003917E8;
extern void display_register_update(void);
typedef struct {
    u8 p0[0x150];
    s16 h150, h152, h154, h156, h158, h15A;
} E_38CC68;
extern unsigned long gfx_frame_blit_packet[];
extern E_38CC68 *gfx_draw_buffers_00391880;
extern u8 option_widescreen[];
extern s32 video_wide_buffer;
typedef int Q_38CE40 __attribute__((mode(TI)));
typedef struct { unsigned long v : 9; unsigned long r : 55; } GsFrameBaseBits;
typedef struct {
    unsigned long dx : 12;
    unsigned long dy : 11;
    unsigned long magh : 4;
    unsigned long magv : 2;
    unsigned long p0 : 3;
    unsigned long dw : 12;
    unsigned long dh : 11;
    unsigned long p1 : 9;
} GsDisplayBits;
typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long p0 : 16;
    unsigned long id : 14;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs0 : 4;
    unsigned long regs : 60;
} GsGiftagBits;
typedef struct {
    u8 p0[0x10];
    GsFrameBaseBits q10;
    GsDisplayBits q18;
    u8 p20[0x10];
    GsGiftagBits t30;
    GsFrameBaseBits q40;
    unsigned long q48;
    unsigned long q50;
    u8 p58[0x68];
    GsGiftagBits tC0;
    GsFrameBaseBits qD0;
    unsigned long qD8;
    unsigned long qE0;
    u8 pE8[0x68];
    s16 h150, h152, h154, h156, h158, h15A, h15C, h15E;
    s16 h160, h162, h164, h166, h168, h16A, h16C, h16E;
    s32 w170;
} GfxDrawBuffers;
extern GfxDrawBuffers screen_state_00391A58[];
extern GfxDrawBuffers *gfx_draw_buffers_00391A58;
extern s32 gs_buffer_addresses[];
extern s32 video_wide_buffer;
extern u8 boot_recognised_argument_count;
extern s32 gfx_display_dx_00391A58;
extern s32 gfx_display_dy_00391A58;
extern s32 gfx_display_magh_00391A58;
extern s32 gfx_display_magv_00391A58;
extern s32 gfx_display_dw_00391A58;
extern s32 gfx_display_dh_00391A58;
extern s32 D_001D4D20_00391A58;
extern s32 D_001D4D24_00391A58;
extern s32 D_001D4D28_00391A58;
extern s32 D_001D4D2C_00391A58;
extern s32 D_001D4D30_00391A58;
extern s32 D_001D4D34_00391A58;
extern unsigned long gfx_display_copy_packet_00391A58[];
extern unsigned long gfx_frame_texture_copy_packet_00391A58[];
extern unsigned long gfx_clear_packet_ref_00391A58[];
extern unsigned long gfx_clear_packet_copy_ref_00391A58[];
extern unsigned long screen_cover_packet[];
extern unsigned long fade_frame_packet[];
extern unsigned long screen_copy_256_packet[];
extern unsigned long screen_copy_64_packet[];
extern unsigned long D_001420B0_00391A58[];
extern void sceGsDefDispEnv(void *, s32, s16, s16, s16, s16);
extern int sceGsSetDefDrawEnv(s32, s32, s32, s32, s32, s32);
extern void display_register_update(void);
extern void gfx_build_frame_blit(s32, s32);
extern void copy_memory_aligned();
extern void flush_cache_syscall(s32);
extern unsigned long gfx_screen_fill_colour[];
extern void sce_gs_put_disp_env(s32);
extern s32 gfx_draw_buffers[];
extern u32 *packet_write_ptr;
extern s32 gfx_draw_buffers_00392698;
extern s32 sceGsPutDrawEnv(s32);
extern u32 *packet_write_ptr;
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
extern u32 *packet_write_ptr;
extern s32 gfx_draw_buffers_003927B0;
typedef struct { unsigned long lo : 9; unsigned long hi : 55; } BF_38DC08;
typedef struct { u8 p0[0x160]; s16 h160; s16 h162; s16 h164; s16 h166; u8 p168[4]; u16 h16C; s16 h16E; } S_38DC08;
extern S_38DC08 screen_state_00392820[];
extern s32 packet_write_ptr_00392820;
extern long gfx_render_target_tex0;
extern void zero_qwords();
extern int sceGsSetDefDrawEnv(s32, s32, s32, s32, s32, s32);
extern u32 *packet_write_ptr;
extern u8 gfx_frame_texture_copy_packet[];
extern u32 *packet_write_ptr;
extern u8 gfx_display_copy_preamble[];
extern u8 gfx_display_copy_alt_preamble[];
extern u8 gfx_display_copy_packet[];
extern u8 gfx_display_copy_trailer[];
extern u32 *packet_write_ptr_00392C48;
extern void packet_set_gs_register(s32, unsigned long);
extern s32 hud_gui;
typedef struct { s32 a, b; } E_38E;
typedef struct { u8 pad[8]; E_38E e[10]; s32 f58, f5C, f60, f64, f68; u8 f6C; } S_38E;
extern void *popup_queue_reset();
extern s32 objectives_refresh_all();
typedef struct { u8 p0[8]; struct { s32 id; s32 x; } e[10]; s32 head; s32 tail; } S_E380;
extern u8 popup_seen_bits[];
extern void popup_queue_mark_seen(s32 *);
extern void popup_queue_empty(s32 *);
typedef struct {
    u8 pad0[0x60];
    s32 active;
    u8 flag64;
    u8 pad65[3];
    s32 mode68;
    u8 flag6C;
} Object_0038E440;
extern s32 game_mode;
extern s32 popup_queue_pop(Object_0038E440 *, s32 *, s32 *);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void popup_queue_empty(s32 *);
extern s32 objectives_refresh_all();
typedef struct { u8 pad[0x18]; s16 h18; u8 pad2[0x17C - 0x1A]; s32 x17C; } S_38E5B8;
extern S_38E5B8 memory_card_state[];
extern s32 boot_front_end_done;
extern s32 level_pending;
extern s32 level_current;
extern s32 level_change_source_level;
extern s32 save_screen_flags;
extern void level_remap(s32 *);
extern void func_003932D0(void);
extern s32 autosave_request(s32, s32);
extern u8 D_001D551C;
extern u8 front_end_active;
extern s32 temp_buffer_override;
extern s32 temp_buffer_base;
extern s32 packet_buffer_size;
extern s32 temp_buffer_override;
typedef struct LookupEntry_38E730 {
    u16 key;
    u8 reserved[6];
} LookupEntry_38E730;
extern LookupEntry_38E730 *hud_anim_defs_00393348[];
typedef struct { u8 p0[0x14]; s32 a[8]; s32 b[16]; s32 c[1]; } HudBankTable;
typedef struct { u32 w; u32 x; } E_0038E798;
extern HudBankTable *hud_header_003933B0[];
extern E_0038E798 *hud_image_pages_003933B0[];
extern E_0038E798 *hud_palette_pages_003933B0[];
extern u32 hud_vram_end;
typedef struct { u8 p0[0x14]; s32 a[8]; s32 b[16]; s32 c[1]; } S_38E930;
typedef struct { u32 w0; u16 h4; u8 b6; u8 b7; } HudImagePage;
extern S_38E930 * volatile hud_header_00393548;
extern HudImagePage *hud_image_pages_00393548;
extern volatile s32 D_001A1F08_00393548[];
extern void hud_link_bank();
extern s32 hud_mem_pool_base[];
extern s32 hud_heap_cursor;
extern s32 hud_heap_end;
typedef struct { s32 f0; s32 f4; u8 p8[0x18]; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; u8 p3C[0x28]; s32 f64; s32 f68; u8 p6C[4]; s32 f70; u8 p74[8]; s32 f7C; u8 p80[0x10]; } S_EB;
extern S_EB hud_widget_slots_00393728[];
extern s32 game_mode_00393728;
extern s32 D_001D9E88_00393728;
extern void hud_widget_start();
typedef struct HudWidgetStart {
    s32 pad0;
    s32 v4, v8, vC;
    void (*f10)(struct HudWidgetStart *);
    s32 v14, v18, pad1C;
    s32 a20, a24, a28, a2C;
    void (*a30)(struct HudWidgetStart *);
    s32 a34, a38;
    s32 pad3C[11];
    s32 x68;
} HudWidgetStart;
extern void hud_widget_set_anim();
typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } S_38ED78;
extern S_38ED78 hud_widget_slots[];
extern s32 front_hud_widget_set();
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } E_38ED00;
typedef struct { s32 x0; u8 pad[0x3C]; s16 x40; u8 x42; u8 x43; s32 x44; } HudWidgetAnim;
extern E_38ED00 *hud_anim_defs[];
s32 hud_anim_find(s32);
typedef struct { u8 pad[0x58]; s32 w; s32 h; union { s32 flags; u8 c; } u; } S_38EDE8;
typedef struct { u8 p0[0x58]; s32 f58; s32 f5C; u32 f60; u8 p64[0x18]; s32 f7C; } HudWidgetSlide;
extern f32 hud_slide_curve_held[];
extern f32 hud_slide_curve_released[];
typedef struct { u8 p0[8]; s32 f8; s32 *fC; u8 p1[0x48]; s32 f58; s32 f5C; s32 f60; u8 p2[0x10]; s32 f74; s32 f78; } S;
extern void hud_counter_init(void *);
typedef struct { u8 pad[0x38]; u16 h38; u8 pad2[0xF0 - 0x3A]; } S_38F310;
typedef struct { s32 w0; u8 pad[0x14]; s32 w18; } D_393F38;
extern s32 ring_slot_count_00393F38;
extern s32 *ring_slot_tables_00393F38;
extern s32 quick_select_slot_pages;
extern s32 quick_select_page;
extern s32 quick_select_rings[2];
extern s32 front_quick_select_items_second[2];
extern u8 item_weapon_rows[];
extern S_38F310 weapon_table_00393F38[];
extern D_393F38 quick_select_slots[];
typedef struct { u8 pad[0x48]; s16 h48; s16 h4A; u8 p2[0x58-0x4C]; s32 w58; s32 w5C; u8 p3[0x70-0x60]; s32 w70; s32 w74; s32 w78; } S_38F3A0;
extern void quick_select_fill_slots(s32);
extern s32 ring_slot_count[];
extern s32 ring_slot_tables[];
extern s32 clank_ring_slot_pages;
extern s32 quick_select_page;
typedef struct { u8 p0[0x64]; s32 f64; u8 p68[4]; s32 f6C; u8 b70[4]; s32 f74; s32 f78; s32 f7C; } QuickSelectRing;
typedef struct { u8 p0[0x148]; f32 f148; f32 f14C; u8 p150[0x70]; s32 f1C0; s32 f1C4; s32 f1C8; s32 f1CC; } P_390730;
typedef struct { u8 p0[8]; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; } QuickSelectSlot;
typedef struct { u8 p0[0x286C]; s32 f286C; } G_390730;
extern P_390730 *hero_pad;
extern s16 clank_ring_bot_count;
extern s16 clank_ring_choice_6_available;
extern s16 clank_ring_choice_5_available;
extern s16 clank_ring_choice_7_available;
extern s32 ring_slot_count_00395370;
extern s32 ring_slot_tables_00395370;
extern s32 frame_counter_total_00395370;
extern volatile s32 clank_ring_start_slot_left;
extern volatile s32 clank_ring_start_slot_right;
extern volatile s32 clank_ring_start_slot_up;
extern volatile s32 clank_ring_start_slot_down;
extern s32 ring_closed_frame;
extern s32 ring_closed_timer;
extern s32 ring_closed_selection;
extern u8 quick_select_pause[];
extern G_390730 hero_00395370;
extern void quick_select_pause_start_countdown_front(void);
extern f32 fast_atan2(f32, f32);
extern s32 level_sound_play(s32, s32, s32);
extern void quick_select_pause_close(void);
extern s32 remove_hud_item(s32);
typedef struct { u8 p0[8]; s32 w8; u8 pC[0x44]; s32 w50; s32 w54; s32 w58; s32 w5C; u8 p60[0xC]; s32 w6C; u8 p70[4]; s32 w74; } HudBarWidget;
extern s32 hud_get_texture();
extern void hud_draw_sprite();
extern void hud_draw_sprite_region();
extern void hud_apply_slide();
extern s16 D_001A666A[];
extern void hud_counter_init(void *);
typedef struct { s16 f0; u8 b2; u8 p3[9]; s32 fC; } HudIconAnim;
typedef struct { u16 h0; u16 h2; u16 h4; u8 b6; u8 b7; } HudAnimDef;
extern u8 *hud_anim_defs_003967B0;
extern s32 level_frame_counter;
extern s32 rand_below(s32, s32);
typedef struct HudWidgetTick {
    s32 f0;
    s32 f4;
    u8 p8[0xC];
    void (*f14)(struct HudWidgetTick *);
    u8 p18[0x50];
    s32 f68;
    s32 f6C;
    u8 p70[0xC];
    s32 f7C;
    u8 p80[0x10];
} HudWidgetTick;
extern HudWidgetTick hud_widget_slots_00396948[];
extern s32 hud_widgets_force_shown;
extern void hud_gauge_show();
extern void hud_widget_start();
typedef struct {
    u8 pad[0x84];
    u16 f84;
    u8 pad2[0xF0 - 0x86];
} S_391E30;
extern u8 hero[];
extern u8 item_weapon_rows[];
extern S_391E30 weapon_table[];
typedef struct {
    u8 f0;
    u8 p1[0x37];
    u16 f38;
    u8 p3A[0x50];
    u16 f8A;
    u8 p8C[0xF0 - 0x8C];
} WeaponTableRow;
extern u8 D_001D5EA4;
extern s32 D_001D5E98;
extern s32 hud_gauge_item;
extern s32 hud_gauge_widget_id;
extern u8 hero[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern WeaponTableRow weapon_table_00396AB8[];
extern s32 hud_ammo_item(void);
extern void set_animation_parameter_copy(s32 id, s32 v);
extern void hud_counter_init_small();
extern void hud_ammo_widget_update();
extern s32 hud_widget_draw_nothing_front(void);
extern void hud_counter_init_timed();
extern s32 hud_bar_draw();
typedef struct { u8 p0[0x18]; void (*f18)(void *); u8 p1c[0x74]; } HudWidgetDraw;
extern HudWidgetDraw hud_widget_slots_00396C18[];
extern s32 front_gui_hidden;
extern s32 letterbox_active;
extern s32 hud_draw_depth;
extern s32 hud_fade_level_timer;
extern s32 hud_fade_level;
extern s32 D_001D9E00;
extern s32 game_mode;
typedef struct { s16 a; s16 b; } HudTexPair;
typedef struct { s32 w; s32 pad; } W_392108;
extern u8 hud_icon_lookup_failed;
extern HudTexPair *hud_frame_refs[];
extern W_392108 *hud_image_pages[];
extern W_392108 *hud_palette_pages[];
typedef struct { s32 w; u8 pad[2]; u8 b6; u8 b7; } W_392400;
extern HudTexPair *hud_frame_refs_00397040;
extern W_392400 *hud_image_pages_00397040;
extern u32 *packet_write_ptr;
extern unsigned long hud_texture_tex0_00397040();
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern s32 hud_draw_depth;
typedef int u128_3925F0 __attribute__((mode(TI)));
extern u8 hud_sprite_giftag[];
extern HudTexPair *hud_frame_refs_00397230;
extern W_392108 *hud_image_pages_00397230;
extern s32 packet_write_ptr_00397230;
extern s32 hud_draw_depth;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern unsigned long hud_texture_tex0(s32);
extern u32 *packet_write_ptr;
extern unsigned long hud_texture_tex0_003974B8();
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern s32 hud_draw_depth;
typedef struct { u32 w0; u16 h4; u8 b6; u8 b7; } E_392A40;
extern HudTexPair *hud_frame_refs_00397680;
extern E_392A40 *hud_image_pages_00397680;
typedef int Q_392A40 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } V4_392A40;
extern u32 *packet_write_ptr;
extern unsigned long hud_texture_tex0_00397680();
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern Q_392A40 hud_sprite_giftag_00397680[];
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* localdecomp:start func_00397A18 */
typedef int Q_392DD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } QuadVec4;
extern u32 *packet_write_ptr;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern s32 hud_draw_depth;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
/* Draws the texture described by the TEX0 value tex, texels 0 to (tw, th), as a half-transparent
   quad centered on (x, y) and rotated by ang radians. h is the half-size along the direction of
   ang and w the half-size across it. */
void draw_rotated_quad(f32 x, f32 y, f32 w, f32 h, f32 angle, s32 tex_width, s32 tex_height, unsigned long tex0) {
    QuadVec4 half_along, half_across, center, corner0, corner1, corner2, corner3;
    unsigned long *packet;
    center.x = x;
    center.y = y;
    half_along.x = h * fast_sin(angle);
    half_along.y = h * fast_cos(angle);
    half_across.x = -w * fast_cos(angle);
    half_across.y = w * fast_sin(angle);
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner1));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner2));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner3));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    packet_write_ptr[0] = 0x10000007;
    packet_write_ptr[1] = 0;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000007;
    packet = (unsigned long *)(packet_write_ptr + 4);
    packet_write_ptr = (u32 *)packet;
    packet[0] = 0xB400000000008001UL;
    packet[1] = 0x53535353106UL;
    packet[2] = tex0;
    packet[3] = 0x154;
    packet[4] = 0x807F7F7F;
    packet[5] = tex_width << 4;
    packet[6] = (unsigned long)(((s32)corner0.x + screen_offset_x - 8) | ((long)((s32)corner0.y + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[7] = (tex_height << 20) + (tex_width << 4);
    packet[8] = (unsigned long)(((s32)corner1.x + screen_offset_x - 8) | ((long)((s32)corner1.y + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[9] = 0;
    packet[10] = (unsigned long)(((s32)corner2.x + screen_offset_x - 8) | ((long)((s32)corner2.y + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[11] = tex_height << 20;
    packet[12] = (unsigned long)(((s32)corner3.x + screen_offset_x - 8) | ((long)((s32)corner3.y + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[13] = 0;
    packet_write_ptr += 0x1C;
}
/* localdecomp:end func_00397A18 */

/* localdecomp:start func_00397D60 */
extern u32 *packet_write_ptr_00397D60;
extern int sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern int sceGsExecLoadImage(void *, s32);
/* Uploads a 1<<log2_width by 1<<log2_height image from pixels to GS memory at block vram_block.
   It appends the transfer to the DMA chain, or performs it at once when immediate is nonzero. */
void gs_upload_image(s32 pixels, s32 vram_block, s32 psm, s32 log2_width, s32 log2_height, s32 immediate) {
    u32 local_packet[24];
    u32 *packet;
    s32 buffer_width, qword_count;
    buffer_width = (1 << log2_width) >> 6;
    qword_count = 1 << (log2_width + log2_height - 4);
    if (buffer_width <= 0) buffer_width = 1;
    if (immediate == 0) {
        packet_write_ptr_00397D60[0] = 0x10000006;
        packet_write_ptr_00397D60[1] = 0;
        packet_write_ptr_00397D60[2] = 0;
        packet_write_ptr_00397D60[3] = 0x50000006;
        packet = packet_write_ptr_00397D60 + 4;
        packet_write_ptr_00397D60 = (u32 *)((u8 *)packet_write_ptr_00397D60 + 0x70);
    } else {
        packet = local_packet;
    }
    sceGsSetDefLoadImage(packet, vram_block, buffer_width, psm, 0, 0, 1 << log2_width, 1 << log2_height);
    if (immediate == 0) {
        packet_write_ptr_00397D60[0] = qword_count | 0x30000000;
        packet_write_ptr_00397D60[1] = pixels;
        packet_write_ptr_00397D60[2] = 0;
        packet_write_ptr_00397D60[3] = qword_count | 0x50000000;
        packet_write_ptr_00397D60 += 4;
    } else {
        flush_cache_syscall(0);
        sceGsExecLoadImage(packet, pixels);
    }
}
/* localdecomp:end func_00397D60 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00397ED0);

/* localdecomp:start func_00397EF0 */
typedef struct {
    u8 pad0[8]; s32 max_value; s32 *value_ptr; u8 pad10[0x5C]; s32 fade_level; u8 b[2]; u8 pad72[2]; s32 shown_value; u8 pad78[4]; s32 hold_timer;
} HudAmmoCounter;
/* Update handler of the ammo counter widget: copies the value, clamped to 0..max, into the shown
   field. While the hold timer is at least 4 it advances two opening steps (each up to 8),
   otherwise it winds them back and then lets the widget hide. */
void hud_ammo_widget_update(HudAmmoCounter *widget) {
    u8 *open_steps = widget->b;
    s32 value = *widget->value_ptr;
    s32 max_value = widget->max_value;
    widget->shown_value = value;
    if (max_value < value) {
        widget->shown_value = max_value;
    } else if (value < 0) {
        widget->shown_value = 0;
    }
    if (widget->hold_timer >= 4) {
        widget->hold_timer = 4;
        if (open_steps[0] < 8) {
            open_steps[0]++;
        } else if (open_steps[1] < 8) {
            open_steps[1]++;
        }
    } else {
        widget->fade_level = 1;
        if (open_steps[1] != 0) {
            open_steps[1]--;
        } else if (open_steps[0] != 0) {
            open_steps[0]--;
        } else {
            widget->fade_level = -6;
        }
    }
}
/* localdecomp:end func_00397EF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00397FA0);

/* localdecomp:start func_00397FB0 */
extern u8 screen_dim_requested;
/* Asks for the screen to be dimmed this frame. */
void screen_dim_request(void) { screen_dim_requested = 1; }
/* localdecomp:end func_00397FB0 */

/* localdecomp:start func_00397FC0 */
__asm__(".extern D_001D5EDC, 1");
__asm__(".extern D_001D5ED8, 4");
extern u8 screen_dim_requested;
extern s32 screen_dim_level;
extern void fill_screen_rgba();
/* Moves the screen dimming one step up if it was requested since the last call, else one step
   down (0 to 10), and draws a black full-screen layer with alpha up to 48 when the level is
   above zero. */
void screen_dim_update(void) {
    s32 alpha;
    f32 level;
    if (screen_dim_requested) {
        screen_dim_requested = 0;
        screen_dim_level = screen_dim_level + 1;
        if (screen_dim_level > 10) screen_dim_level = 10;
    } else {
        screen_dim_level = screen_dim_level - 1;
        if (screen_dim_level < 0) screen_dim_level = 0;
    }
    level = (f32)screen_dim_level;
    level = level / 10.0f;
    level = level * 48.0f;
    alpha = (s32)level;
    if (alpha) fill_screen_rgba(0, 0, 0, alpha);
}
/* localdecomp:end func_00397FC0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00398058);

/* localdecomp:start func_00398060 */
extern u8 D_001D5EDD;
/* Clears the byte flag D_001D5EDD. */
void func_00398060(void) {
    D_001D5EDD = 0;
}
/* localdecomp:end func_00398060 */

/* localdecomp:start func_00398068 */
extern s32 D_001D5EE0;
/* Resets the state D_001D5EE0 to 0 (idle). */
void quick_select_request_reset_front(void) {
    D_001D5EE0 = 0;
}
/* localdecomp:end func_00398068 */
