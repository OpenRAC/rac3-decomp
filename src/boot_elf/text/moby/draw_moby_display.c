#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/draw_moby_display.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 388618.c's earlier functions */
extern void view_projection_setup();
void copy_qwords(void *, void *, s32);
extern void (*camera_view_callbacks[2])(s32);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(s32 a, s32 b, f32 x);
typedef int u128_t __attribute__((mode(TI)));
extern s32 game_mode;
extern s32 timer_tick(void *);
extern u128_t camera_eye_position[];
extern void copy_qwords();
extern s32 split_screen_mode;
extern s32 current_view_index;
extern u8 banded_overlay_enabled, D_001D58C0, queued_screen_fill;
extern void packet_set_gs_register(s32, unsigned long);
extern void restore_draw_environment(void);

typedef int Q_383BB0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_383BB0;
typedef struct { V_383BB0 pos[4]; s32 rgba[4]; f32 uv[4][2]; long a, tex, c, d; } P_383BB0;
typedef struct { u8 p0[0x24]; f32 f24, f28; u8 p2C[8]; f32 f34, f38; s32 f3C; } O_383BB0;
extern f32 D_001D59B0_00388610, D_001D59B4_00388610, D_001D59BC_00388610;
extern s32 D_001D59B8_00388610;
extern f32 moby_display_corner_u_00388610, D_001D594C_00388610, D_001D5950_00388610, D_001D5954_00388610;
extern f32 moby_display_corner_v_00388610, D_001D595C_00388610, D_001D5960_00388610, D_001D5964_00388610;
extern V_383BB0 camera_views_00388610;
extern s32 timer_tick(void *);
extern void math_lerp_vec4(V_383BB0 *, V_383BB0, V_383BB0, f32);
extern void vec3_cross(V_383BB0 *, V_383BB0, V_383BB0);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern f32 lerp(f32, f32, f32);
extern void fx_quad_draw();
extern s32 rand_int(s32, s32);
/* localdecomp:start func_00388A90 */
typedef struct { u8 p0[0x34]; u16 flags; u8 p36[0x100 - 0x36]; } DisplayedMoby;
typedef struct {
    u128_t pos;
    f32 rot[4];
    u128_t *verts;
    f32 uv_scale_x, uv_scale_y;
    s32 panel_count;
    s32 has_glint;
    u8 p34[0xC];
    DisplayedMoby *mobys[4];
} MobyDisplayObject;
typedef struct { u8 p0[0x50]; MobyDisplayObject *obj; } MobyDisplayHolder;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00388A90;
typedef struct { u8 p0[0xB0]; f32 fov_x; } G_00388A90;
typedef struct { u128_t pos[4]; s32 color[4]; f32 uv[4][2]; long clamp, tex, tex1, alpha; } DisplayPanelPacket;
extern MobyDisplayHolder moby_display_holder;
extern G_00388A90 render_view_state;
extern u128_t camera_eye_position[];
extern u128_t D_002FF580[];
extern u128_t D_001D5970 __attribute__((section(".sdata")));
extern u128_t D_001D5980 __attribute__((section(".sdata")));
extern u128_t D_001D5990 __attribute__((section(".sdata")));
extern u128_t D_001D59A0 __attribute__((section(".sdata")));
extern f32 moby_display_corner_u[4] __attribute__((section(".sdata")));
extern f32 moby_display_corner_v[4] __attribute__((section(".sdata")));
__asm__(".extern D_001D5970, 4");
__asm__(".extern D_001D5980, 4");
__asm__(".extern D_001D5990, 4");
__asm__(".extern D_001D59A0, 4");
__asm__(".extern D_001D5948, 4");
__asm__(".extern D_001D5958, 4");
extern s32 moby_display_panel_color;
__asm__(".extern D_001D59C0, 4");
extern s32 moby_table_start;
extern long gfx_render_target_tex0;
extern void func_00381BA8(void);
extern void func_00381BB0(void);
extern void moby_draw_setup();
extern void moby_clear_scratch_table();
extern void moby_save_scratch_table(void);
extern void moby_restore_scratch_table(void);
extern void moby_draw_finish();
extern void moby_draw_all(void);
extern unsigned long moby_pack_render_fields(u8 *, unsigned long, unsigned long, unsigned long, unsigned long);
extern void moby_draw_list(s32, s32);
extern void begin_texture_render(s32, s32, f32);
extern void func_0012FF40(f32 *);
extern void func_00130088(f32 *, f32 *, f32);
extern void func_00130130(f32 *, f32 *, f32);
extern void func_0012FFE0(f32 *, f32 *, f32);
extern void draw_screen_glint(MobyDisplayObject *, u128_t *, long);
extern void view_matrices_update(void);
extern void packet_add_texflush_tex0();

/* Copies one quadword from s to d. */
static __inline__ void qcopy_00388A90(u128_t *dst, u128_t *src) {
    *dst = *src;
}

/* Draws the mobys, and when `moby_display_holder` holds a display object, renders that object's up to four
   mobys from its own viewpoint into an offscreen texture and draws the texture on its panels.
   The mobys are flagged while the rest of the scene is drawn, probably to hide them there, and
   the camera is restored afterwards. */
void draw_moby_display(void) {
    DisplayedMoby moby_copies[4];
    f32 saved_camera_matrix[16];
    V_00388A90 saved_camera_pos;
    f32 camera_matrix[16];
    DisplayPanelPacket packet;
    MobyDisplayObject *display;
    DisplayedMoby *moby;
    DisplayedMoby *copy;
    s32 i, moby_count, first_vertex, panel, corner;
    f32 saved_fov;

    func_00381BA8();
    display = moby_display_holder.obj;
    if (display != 0) {
        moby_draw_setup();
        moby_count = 0;
        moby_clear_scratch_table();
        moby_save_scratch_table();
        for (i = 0; i < 4; i++) {
            moby = display->mobys[i];
            if (moby != 0) {
                ((void (*)(void *, s32, s32, s32, s32))moby_pack_render_fields)(moby, 0x404040, 0xE, 0, 0);
                moby_count++;
                moby->flags |= 1;
            } else {
                break;
            }
        }
        moby_draw_list(moby_table_start, -1);
        for (i = 0; i < 4; i++) {
            moby = display->mobys[i];
            if (moby != 0) {
                moby->flags &= ~1;
            } else {
                break;
            }
        }
        copy_qwords(saved_camera_matrix, &camera_eye_position[2], 0x40);
        saved_camera_pos = *(V_00388A90 *)&camera_eye_position[0];
        saved_fov = render_view_state.fov_x;
        begin_texture_render(8, 8, 1.0f);
        func_0012FF40(camera_matrix);
        func_00130088(camera_matrix, camera_matrix, display->rot[0]);
        func_00130130(camera_matrix, camera_matrix, display->rot[1]);
        func_0012FFE0(camera_matrix, camera_matrix, display->rot[2]);
        copy_qwords(&camera_eye_position[2], camera_matrix, 0x40);
        camera_eye_position[0] = display->pos;
        view_matrices_update();
        D_002FF580[0] = D_001D5970;
        D_002FF580[2] = D_001D5980;
        D_002FF580[1] = D_001D5990;
        D_002FF580[3] = D_001D59A0;
        if (moby_count == 1) {
            moby_draw_list((s32)display->mobys[0], 1);
        } else {
            copy = moby_copies;
            for (i = 0; i < 4; i++) {
                moby = display->mobys[i];
                if (moby != 0) {
                    copy_qwords(copy, moby, 0x100);
                    copy++;
                }
            }
            moby_draw_list((s32)moby_copies, moby_count);
        }
        restore_draw_environment();
        render_view_state.fov_x = saved_fov;
        view_projection_setup();
        copy_qwords(&camera_eye_position[2], saved_camera_matrix, 0x40);
        *(V_00388A90 *)&camera_eye_position[0] = saved_camera_pos;
        view_matrices_update();
        packet_set_gs_register(0x42, 0x8000000044);
        packet_set_gs_register(8, 5);
        packet_add_texflush_tex0();
        moby_restore_scratch_table();
        moby_draw_finish();
        first_vertex = 0;
        for (panel = 0; panel < moby_display_holder.obj->panel_count; panel++) {
            packet.tex = gfx_render_target_tex0;
            packet.tex1 = 0xFF9000000260;
            packet.clamp = 5;
            packet.alpha = 0x8000000044;
            packet.color[3] = moby_display_panel_color;
            packet.color[2] = moby_display_panel_color;
            packet.color[1] = moby_display_panel_color;
            packet.color[0] = moby_display_panel_color;
            for (corner = 0; corner < 4; corner++) {
                packet.uv[corner][0] = display->uv_scale_x * moby_display_corner_u[corner] + 0.5f;
                packet.uv[corner][1] = display->uv_scale_y * moby_display_corner_v[corner] + 0.5f;
                qcopy_00388A90(&packet.pos[corner], &display->verts[first_vertex + corner]);
            }
            fx_quad_draw(&packet, 0, 0);
            if (display->has_glint != 0) {
                draw_screen_glint(display, &display->verts[first_vertex], gfx_render_target_tex0);
            }
            first_vertex += 4;
        }
    } else {
        moby_draw_all();
    }
    func_00381BB0();
}
/* localdecomp:end func_00388A90 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00388ED0);

typedef int u128_00384420 __attribute__((mode(TI)));
typedef struct { u8 pad[0x450]; s32 x450; u8 pad454[0xC]; } P_00384420;
typedef struct { u8 pad0[4]; s16 x4; } C_00384420;
typedef struct { u128_00384420 q[4]; } Q_00384420;
extern C_00384420 *sky_data;
extern s32 draw_layer_flags;
extern s32 vu1_loaded_program;
extern s32 frame_blur_request_flags;
extern s32 vram_top_reserved;
extern s32 draw_callback_early_count;
extern s32 draw_callback_middle_count;
extern u8 queued_screen_fill;
extern s32 game_mode;
extern s32 moby_draw_callback_count;
extern s32 moby_effect_callback_count;
extern s32 depth_blur_requested;
extern s32 depth_blur_requested_last;
extern s32 draw_callbacks_late_count;
extern volatile s32 front_gui_hidden;
extern s32 current_view_index;
extern P_00384420 camera_views_00388ED8[];
extern u8 screen_tint_red;
extern u8 screen_tint_green;
extern u8 screen_tint_blue;
extern u8 screen_tint_alpha;
extern f32 screen_fade_black;
extern f32 screen_fade_white[2];
extern s32 split_screen_mode;
extern u8 banded_overlay_enabled;
extern s32 banded_overlay_record;
extern u8 D_100AE0[];
extern s32 display_is_50hz[];
extern f32 frame_timer_load;
extern s32 visibility_fallback_mode;
extern u8 tfrag_visible_list[];
extern u8 shrub_visible_list[];
extern Q_00384420 D_00225AA0;
extern Q_00384420 D_00334EC0;
extern void queue_clear_packet(s32);
extern void view_matrices_update(void);
extern void anim_pose_slots_update(void);
extern void occlusion_update(void);
extern void queue_frame_setup(void);
extern void sky_draw_pass(void);
extern void tfrag_draw(void);
extern void packet_add_irq_tag(s32);
extern void tie_display_list_build(void);
extern void packet_add_test_alpha_tex1(void);
extern void begin_dma_section(s32);
extern void front_early_draw_callbacks_run(void);
extern void dma_close_draw_section(void);
extern void packet_add_test_alpha(void);
extern void front_shrubs_draw(void);
extern void fill_screen(u8 *);
extern void front_pre_moby_draw_callbacks_run(void);
extern void draw_moby_display(void);
extern void moby_draw_all(void);
extern void front_draw_callbacks_run(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void lens_flare_draw(void);
extern void front_flat_decals_draw(void);
extern void flush_cache_syscall(s32);
extern void particle_draw_all(void);
extern void front_draw_callbacks2_run(void);
extern void glow_draw_blur(s32);
extern void glow_draw_composite(void);
extern void depth_blur_draw(s32);
extern void front_frame_draw_callbacks_run(void);
extern void reticle_markers_draw(s32);
extern void gfx_queue_fs_aa_resolve(void);
extern s32 screen_is_pending(s32);
extern void update_letterbox(void);
extern void widget3d_set_aspect_correction(s32);
extern void gui_draw_hooks(void);
extern void hud_widgets_draw(void);
extern void gui_run_deferred_calls(void);
extern void front_gui_draw_context(s32);
extern void gui_run_deferred_calls_2(void);
extern void func_00381C70(void);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void draw_banded_overlay(void);
extern void vif0_send_chain(void *);
extern void packet_wait_flags(s32);
extern void tfrag_lights_apply(void *);
extern void patch_tfrag_gifs(void);
extern void tie_proc(void);
extern void patch_tie_gifs(void);
extern void moby_lights_apply(void *);
extern void shrub_patch_packet_textures(void);
extern void patch_moby_gifs(void);
extern void fog_apply(s32);
/* localdecomp:start func_00388ED8 */
__asm__(".extern D_001D58D0, 1");
__asm__(".extern D_001D5884, 1");
extern void draw_subtitles(void);

/* Builds and runs one frame's drawing for the given view: each scene layer enabled in
   `draw_layer_flags`, the registered draw callbacks, the overlays and the full-screen tint and fades. It
   records the frame time in `frame_timer_load`, then waits on each group of the chain and does that
   group's follow-up work. */
void draw_frame(s32 view) {
    s32 saved_d9ec0;
    s32 pending;
    f32 d, timer_count;
    u128_00384420 *src, *dst;

    if (sky_data == 0 || sky_data->x4 != 0 || ((*(u8 *)&draw_layer_flags ^ 1) & 1)) {
        queue_clear_packet(0);
    }
    view_matrices_update();
    anim_pose_slots_update();
    occlusion_update();
    queue_frame_setup();
    vu1_loaded_program = -1;
    frame_blur_request_flags = 0;
    vram_top_reserved = 0;
    if (sky_data != 0 && (draw_layer_flags & 1)) {
        sky_draw_pass();
    }
    if (draw_layer_flags & 2) {
        tfrag_draw();
    }
    packet_add_irq_tag(0x2010000);
    if (draw_layer_flags & 4) {
        tie_display_list_build();
    }
    packet_add_irq_tag(0x2020000);
    if ((draw_layer_flags & 0x20) && draw_callback_early_count != 0) {
        packet_add_test_alpha_tex1();
        begin_dma_section(1);
        front_early_draw_callbacks_run();
        dma_close_draw_section();
        packet_add_test_alpha();
    }
    if (draw_layer_flags & 8) {
        front_shrubs_draw();
    }
    packet_add_irq_tag(0x2040000);
    if (queued_screen_fill) {
        fill_screen(&queued_screen_fill);
    }
    if ((draw_layer_flags & 0x20) && draw_callback_middle_count != 0) {
        packet_add_test_alpha_tex1();
        begin_dma_section(1);
        front_pre_moby_draw_callbacks_run();
        dma_close_draw_section();
        packet_add_test_alpha();
    }
    if (draw_layer_flags & 0x10) {
        if (game_mode == 2) {
            draw_moby_display();
        } else {
            moby_draw_all();
        }
    }
    packet_add_irq_tag(0x2080000);
    begin_dma_section(0);
    if (draw_layer_flags & 0x20) {
        packet_add_test_alpha_tex1();
        if (moby_draw_callback_count != 0) {
            front_draw_callbacks_run();
        }
        packet_set_gs_register(0x42, 0x8000000048);
        lens_flare_draw();
        packet_add_test_alpha_tex1();
        front_flat_decals_draw();
        packet_set_gs_register(8, 5);
        packet_add_test_alpha_tex1();
        packet_set_gs_register(0x47, 0x53001);
        flush_cache_syscall(0);
        particle_draw_all();
        vu1_loaded_program = 9;
        packet_set_gs_register(0x47, 0x5360B);
        if (moby_effect_callback_count != 0) {
            packet_add_test_alpha_tex1();
            front_draw_callbacks2_run();
        }
        dma_close_draw_section();
        if (frame_blur_request_flags != 0) {
            glow_draw_blur(0);
            if (frame_blur_request_flags != 0) {
                glow_draw_composite();
            }
        }
        if (depth_blur_requested != 0) {
            depth_blur_draw(0);
        }
        pending = depth_blur_requested;
        depth_blur_requested = 0;
        depth_blur_requested_last = pending;
        begin_dma_section(0);
        if (draw_callbacks_late_count != 0) {
            packet_add_test_alpha_tex1();
            front_frame_draw_callbacks_run();
        }
        packet_set_gs_register(0x42, 0x8000000044);
        reticle_markers_draw(view);
        dma_close_draw_section();
    }
    gfx_queue_fs_aa_resolve();
    begin_dma_section(0);
    packet_add_test_alpha_tex1();
    if ((draw_layer_flags & 0x180) && screen_is_pending(3) == 0) {
        packet_set_gs_register(0x47, 0x33001);
        update_letterbox();
        if (draw_layer_flags & 0x80) {
            widget3d_set_aspect_correction(0);
            gui_draw_hooks();
            saved_d9ec0 = front_gui_hidden;
            hud_widgets_draw();
            front_gui_hidden = saved_d9ec0;
            gui_run_deferred_calls();
            front_gui_draw_context(current_view_index);
            gui_run_deferred_calls_2();
            func_00381C70();
        }
    }
    if (game_mode == 2) {
        draw_subtitles();
    }
    dma_close_draw_section();
    if (draw_layer_flags & 0x40) {
        packet_set_gs_register(0x42, 0x8000000044);
        if (((P_00384420 *)((u8 *)camera_views_00388ED8 + view * sizeof(P_00384420)))->x450 != 0) {
            fill_screen_rgba(screen_tint_red, screen_tint_green, screen_tint_blue, screen_tint_alpha);
        }
        if (screen_fade_black > 0.0f && split_screen_mode == 0) {
            if (screen_fade_black > 1.0f) {
                screen_fade_black = 1.0f;
            }
            fill_screen_rgba(0, 0, 0, screen_fade_black * 128.0f);
        }
        if (screen_fade_white[0] > 0.0f && split_screen_mode == 0) {
            if (screen_fade_white[0] > 1.0f) {
                screen_fade_white[0] = 1.0f;
            }
            fill_screen_rgba(0xFF, 0xFF, 0xFF, screen_fade_white[view] * 128.0f);
        }
        if (banded_overlay_enabled && banded_overlay_record != 0) {
            draw_banded_overlay();
        }
    }
    vif0_send_chain(D_100AE0);
    flush_cache_syscall(0);
    timer_count = *(volatile u32 *)0x10000800;
    frame_timer_load = timer_count / (display_is_50hz[0] != 0 ? 11520.0f : 9600.0f);
    packet_wait_flags(2);
    if (draw_layer_flags & 2) {
        tfrag_lights_apply(tfrag_visible_list);
        patch_tfrag_gifs();
    }
    packet_wait_flags(4);
    if (draw_layer_flags & 4) {
        src = (u128_00384420 *)&D_00225AA0;
        dst = (u128_00384420 *)&D_00334EC0;
        dst[0] = src[0];
        dst[1] = src[-1];
        dst[2] = src[2];
        tie_proc();
        patch_tie_gifs();
    }
    packet_wait_flags(8);
    if (draw_layer_flags & 8) {
        moby_lights_apply(shrub_visible_list);
        shrub_patch_packet_textures();
    }
    packet_wait_flags(0x10);
    if (draw_layer_flags & 0x10) {
        patch_moby_gifs();
    }
    fog_apply(view);
    visibility_fallback_mode = 0;
}
/* localdecomp:end func_00388ED8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00389600);
