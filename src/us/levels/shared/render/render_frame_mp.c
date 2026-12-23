#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00588CE0 (src/levels/shared/L39_00588CE0.c) */
/* localdecomp:start func_L39_00587B70 */
typedef struct { u8 pad[4]; s16 h4; } SkyHeader;
typedef struct { u8 pad[0x450]; s32 f450; u8 pad2[0xC]; } ViewCameraFill;
extern SkyHeader *sky_data_mp_us;
__asm__(".extern D_L39_0024CA20, 16");
extern s32 render_part_mask_mp_us;
__asm__(".extern D_L39_0024BAC4, 16");
extern s32 D_L39_0024BC58;
__asm__(".extern D_L39_0024BC58, 16");
extern s32 glow_pending_mp_us;
__asm__(".extern D_L39_00245D30, 16");
extern s32 vram_reserved_top_size_mp_us;
__asm__(".extern D_L39_00245D34, 16");
extern s32 D_L39_0024BB10;
__asm__(".extern D_L39_0024BB10, 16");
extern s32 D_L39_0024BB14;
__asm__(".extern D_L39_0024BB14, 16");
extern u8 screen_overlay_mp_us;
__asm__(".extern D_L39_002426A0, 4");
extern s32 D_L39_002412A8;
__asm__(".extern D_L39_002412A8, 16");
extern s32 D_L39_0024BB08;
__asm__(".extern D_L39_0024BB08, 16");
extern s32 D_L39_0024BB0C;
__asm__(".extern D_L39_0024BB0C, 16");
extern s32 D_L39_0024BB38;
__asm__(".extern D_L39_0024BB38, 16");
extern s32 depth_blur_pending_mp_us;
__asm__(".extern D_L39_00245D4C, 16");
extern s32 depth_blur_previous_mp_us;
__asm__(".extern D_L39_00245D50, 16");
typedef struct { void *f0; void *f4; void *f8; u8 padC[0xC]; s32 f18; } S2_00588CE0;
extern S2_00588CE0 hud_texture_pairs_mp_us __attribute__((section(".sdata")));
extern s32 D_L39_00241298_00587B70;
__asm__(".extern D_L39_00241298_00587B70, 16");
extern ViewCameraFill mp_game_cameras_us[];
extern u8 screen_fill_red_mp_us;
__asm__(".extern D_L39_00245040, 16");
extern u8 screen_fill_green_mp_us;
__asm__(".extern D_L39_00245041, 16");
extern u8 screen_fill_blue_mp_us;
__asm__(".extern D_L39_00245042, 16");
extern u8 screen_fill_alpha_mp_us;
__asm__(".extern D_L39_00245043, 16");
extern f32 screen_fade_mp_us;
__asm__(".extern D_L39_0024BAD0, 16");
extern f32 D_L39_0024BAD8_00587B70[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024BAD8_00587B70, 16");
extern s32 mp_last_local_player_index_us;
__asm__(".extern D_L39_00242A94, 4");
extern u8 D_L39_00242624;
__asm__(".extern D_L39_00242624, 4");
extern s32 D_L39_00242688;
__asm__(".extern D_L39_00242688, 4");
extern u8 mp_scene_vif0_chain_us[];
extern s32 mp_player_settings_us[];
extern f32 render_time_fraction_mp_us;
__asm__(".extern D_L39_0024BC4C, 16");
extern int D_L39_002BA140[];
extern char D_L39_002B86A0[];
extern u64 D_L39_0025D960[];
extern u64 D_L39_0049A920[];
extern s32 local_hero_vehicle_view_mode_us;
__asm__(".extern D_L39_0024BC90, 16");

extern void func_0038DB18(s32);
extern void func_00381F18(void);
extern void func_003BD8A0(void);
extern void func_00382F40(void);
extern void func_L39_00586D40(void);
extern void sky_draw_mp(void);
extern void func_L39_005F1EF8(void);
extern void func_003A4720(s32);
extern void gfx_frame_vif0_chains_run_mp(void);
extern void gs_alpha_blend_state_add(void);
extern void texture_paging_begin_mp(s32);
extern void draw_callbacks3_run(void);
extern void func_00384C98(void);
extern void func_L01_004C2220(void);
extern void func_L39_005EB8B8(void);
extern void screen_overlay_draw_mp(u8 *);
extern void draw_callbacks4_run(void);
extern void cutscene_screen_draw_mp(void);
extern void func_003BE340(void);
extern void draw_callbacks2_run(void);
extern void func_003A3EF0(s32, unsigned long);
extern void func_00380D48(void);
extern void func_00385980(void);
extern void func_001264E0(s32);
extern void func_003C7E68(void);
extern void draw_callbacks_run(void);
extern void func_003D3050(s32);
extern void func_003D30D0(void);
extern void func_003D3CF0(s32);
extern void func_00385908(void);
extern void reticle_markers_draw_mp(s32);
extern void gfx_frame_texture_copy_send(void);
extern s32 func_0039BEA8(s32);
extern void letterbox_bars_draw_mp(void);
extern void map_reveal_set_disabled(s32);
extern void gui_object_draw_mp(void);
extern void func_00391FD8(void);
extern void mp_screen_fade_update(void);
extern void gui_run_callbacks_before_draw(void);
extern void func_003ADBB0(s32);
extern void gui_run_callbacks_after_draw(void);
extern void help_box_draw_mp(void);
extern void subtitles_draw_mp(void);
extern void screen_fill_rgba_mp_us(s32, s32, s32, s32);
extern void func_00386488(void);
extern void func_003A3A40(void *);
extern void func_003A3DA0(s32);
extern void func_003CAC10(void *);
extern void func_003C9AE0(void);
extern void func_003D8218(void);
extern void func_003D46E0(void);
extern void func_003DB5C0(void *);
extern void func_003D98D0(void);
extern void func_003BDC90(void);
extern void func_003821E8(s32);

/* true when bit 0 of a flags byte is clear */
static __inline__ s32 flagOff_00588CE0(u8 flags) { return !(flags & 1); }
void render_frame_mp(s32 a0) {
    s32 t;
    f32 d;

    if (sky_data_mp_us == 0 || sky_data_mp_us->h4 != 0 || flagOff_00588CE0(render_part_mask_mp_us)) {
        func_0038DB18(0);
    }
    func_00381F18();
    func_003BD8A0();
    func_00382F40();
    func_L39_00586D40();
    D_L39_0024BC58 = -1;
    glow_pending_mp_us = 0;
    vram_reserved_top_size_mp_us = 0;
    if (sky_data_mp_us != 0 && (render_part_mask_mp_us & 1)) {
        sky_draw_mp();
    }
    if ((render_part_mask_mp_us & 2)) {
        func_L39_005F1EF8();
    }
    func_003A4720(0x2010000);
    if ((render_part_mask_mp_us & 4)) {
        gfx_frame_vif0_chains_run_mp();
    }
    func_003A4720(0x2020000);
    if ((render_part_mask_mp_us & 0x20) && D_L39_0024BB10) {
        gs_alpha_blend_state_add();
        texture_paging_begin_mp(1);
        draw_callbacks3_run();
        func_00384C98();
        func_L01_004C2220();
    }
    if ((render_part_mask_mp_us & 8)) {
        func_L39_005EB8B8();
    }
    func_003A4720(0x2040000);
    if (screen_overlay_mp_us) {
        screen_overlay_draw_mp(&screen_overlay_mp_us);
    }
    if ((render_part_mask_mp_us & 0x20) && D_L39_0024BB14) {
        gs_alpha_blend_state_add();
        texture_paging_begin_mp(1);
        draw_callbacks4_run();
        func_00384C98();
        func_L01_004C2220();
    }
    if ((render_part_mask_mp_us & 0x10)) {
        if (D_L39_002412A8 == 2) {
            cutscene_screen_draw_mp();
        } else {
            func_003BE340();
        }
    }
    func_003A4720(0x2080000);
    texture_paging_begin_mp(0);
    if ((render_part_mask_mp_us & 0x20)) {
        gs_alpha_blend_state_add();
        if (D_L39_0024BB08) {
            draw_callbacks2_run();
        }
        func_003A3EF0(0x42, 0x8000000048UL);
        func_00380D48();
        gs_alpha_blend_state_add();
        func_00385980();
        func_003A3EF0(8, 5);
        gs_alpha_blend_state_add();
        func_003A3EF0(0x47, 0x53001);
        func_001264E0(0);
        func_003C7E68();
        D_L39_0024BC58 = 9;
        func_003A3EF0(0x47, 0x5360B);
        if (D_L39_0024BB0C) {
            gs_alpha_blend_state_add();
            draw_callbacks_run();
        }
        func_00384C98();
        if (glow_pending_mp_us) {
            func_003D3050(0);
            if (glow_pending_mp_us) {
                func_003D30D0();
            }
        }
        if (depth_blur_pending_mp_us) {
            func_003D3CF0(0);
        }
        depth_blur_previous_mp_us = depth_blur_pending_mp_us;
        depth_blur_pending_mp_us = 0;
        texture_paging_begin_mp(0);
        if (D_L39_0024BB38) {
            gs_alpha_blend_state_add();
            func_00385908();
        }
        func_003A3EF0(0x42, 0x8000000044UL);
        reticle_markers_draw_mp(a0);
        func_00384C98();
    }
    gfx_frame_texture_copy_send();
    texture_paging_begin_mp(0);
    gs_alpha_blend_state_add();
    if ((render_part_mask_mp_us & 0x180) && func_0039BEA8(3) == 0) {
        func_003A3EF0(0x47, 0x33001);
        letterbox_bars_draw_mp();
        if ((render_part_mask_mp_us & 0x80)) {
            map_reveal_set_disabled(0);
            gui_object_draw_mp();
            t = hud_texture_pairs_mp_us.f18;
            func_00391FD8();
            hud_texture_pairs_mp_us.f18 = t;
            mp_screen_fade_update();
            gui_run_callbacks_before_draw();
            func_003ADBB0(D_L39_00241298_00587B70);
            gui_run_callbacks_after_draw();
            help_box_draw_mp();
        }
    }
    if (D_L39_002412A8 == 2) {
        subtitles_draw_mp();
    }
    func_00384C98();
    if ((render_part_mask_mp_us & 0x40)) {
        func_003A3EF0(0x42, 0x8000000044UL);
        if ((mp_game_cameras_us + a0)->f450) {
            screen_fill_rgba_mp_us(screen_fill_red_mp_us, screen_fill_green_mp_us, screen_fill_blue_mp_us, screen_fill_alpha_mp_us);
        }
        if (screen_fade_mp_us > 0.0f && mp_last_local_player_index_us == 0) {
            if (screen_fade_mp_us > 1.0f) {
                screen_fade_mp_us = 1.0f;
            }
            screen_fill_rgba_mp_us(0, 0, 0, screen_fade_mp_us * 128.0f);
        }
        if (D_L39_0024BAD8_00587B70[0] > 0.0f && mp_last_local_player_index_us == 0) {
            if (D_L39_0024BAD8_00587B70[0] > 1.0f) {
                D_L39_0024BAD8_00587B70[0] = 1.0f;
            }
            screen_fill_rgba_mp_us(0xFF, 0xFF, 0xFF, D_L39_0024BAD8_00587B70[a0] * 128.0f);
        }
        if (D_L39_00242624 && D_L39_00242688) {
            func_00386488();
        }
    }
    func_003A3A40(mp_scene_vif0_chain_us);
    func_001264E0(0);
    d = (f32)*(volatile u32 *)0x10000800;
    render_time_fraction_mp_us = d / (mp_player_settings_us[0] ? 11520.0f : 9600.0f);
    func_003A3DA0(2);
    if ((render_part_mask_mp_us & 2)) {
        func_003CAC10(D_L39_002BA140);
        func_003C9AE0();
    }
    func_003A3DA0(4);
    if ((render_part_mask_mp_us & 4)) {
        D_L39_0049A920[0] = D_L39_0025D960[0];
        D_L39_0049A920[1] = D_L39_0025D960[-1];
        D_L39_0049A920[2] = D_L39_0025D960[2];
        func_003D8218();
        func_003D46E0();
    }
    func_003A3DA0(8);
    if ((render_part_mask_mp_us & 8)) {
        func_003DB5C0(D_L39_002B86A0);
        func_003D98D0();
    }
    func_003A3DA0(0x10);
    if ((render_part_mask_mp_us & 0x10)) {
        func_003BDC90();
    }
    func_003821E8(a0);
    local_hero_vehicle_view_mode_us = 0;
}
/* localdecomp:end func_L39_00587B70 */
