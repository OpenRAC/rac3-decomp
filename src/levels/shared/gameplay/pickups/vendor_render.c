#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_004C0888 */
#include "vu0.h"
extern u8 vendor_screen[0x780];
extern void queue_clear_packet(s32);
extern void draw_frame(s32);
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void screen_save_to_memory(s32);
extern void view_matrices_update(void);
extern void zero_qwords(void *, s32);
extern void vendor_preview(void);
extern void view_projection_setup(void);
extern void gs_memory_restore(s32, s32, s32);
extern void begin_dma_section(s32);
extern void queue_frame_setup(void);
extern void moby_draw_setup(void);
extern void moby_clear_scratch_table(void);
extern void moby_save_scratch_table(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void quick_select_ring_shown_set(u8);
extern void gui_run_callbacks_before_draw(void);
extern void front_gui_draw_context(s32);
extern void gui_run_callbacks_after_draw(void);
extern void vendor_weapons_confirm_update(void);
extern void vendor_draw_weapon_strip(void);
extern void vendor_special_step_empty(void);
extern void packet_set_scissor(s32, s32, s32, s32);
extern void hero_place_attached_mobys(s32, u8 *, u8 *, u8 *);
extern void moby_draw_list(u8 *, s32);
extern void moby_restore_scratch_table(void);
extern void moby_draw_finish(void);
extern void vendor_message_draw(void);
extern s32 color_pulse_blend(s32, s32, s32, s32, s32, s32);
extern unsigned long moby_pack_render_fields(u8 *, u32, u32, u32, u32);
extern void dma_close_draw_section(void);
extern void vendor_weapons_panel_draw(void);
extern void vendor_armor_panel_draw(void);
extern void vendor_armor_step_empty(void);
extern void vendor_armor_confirm_draw(void);
extern void vendor_armor_list_draw(void);
extern void vendor_upgrade_step_empty(void);
extern void vendor_upgrade_confirm_draw(void);
extern void vendor_upgrade_list_draw(void);
extern void vendor_upgrade_panel_draw(void);
extern void vendor_skin_panel_draw(void);
extern void vendor_skin_step_empty(void);
extern void vendor_skin_confirm_draw(void);
extern void vendor_skin_list_draw(void);
extern void patch_moby_gifs(void);
extern u8 fog_flash_view_settings[];
extern s32 draw_layer_mask;
extern s32 frame_flip_count;
extern s32 dma_packet_buffer_size_veldin;
extern u8 camera_position[];
extern u8 vendor_saved_camera_axes[8];
extern s32 gs_frame_buffer_address[];
extern s32 screen_width;
extern s32 screen_height;
extern f32 vendor_transition_progress;
__asm__(".extern D_L01_001DAC50, 4");
extern f32 vendor_y_scale;
extern s32 vendor_is_fading;

typedef struct {
    u8 unk_00[8];
    s32 stage;
    s32 unk_0C;
    s32 mem_address;
    u8 *unk_14;
    u8 *unk_18;
    u8 pad1C[4];
    u8 *unk_20;
    u8 *unk_24;
    u8 *unk_28;
    u8 *mobys;
    u8 pad30[4];
    s32 count;
    u8 pad38[4];
    u8 *unk_3C;
    u8 pad40[16];
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    s32 pad5C;
    s32 unk_60;
    u8 pad64[36];
    u8 unk_88;
    u8 pad89[3];
    s32 unk_8C;
    s32 unk_90;
    u8 pad94[76];
    u8 unk_E0[16];
    u8 padF0[0x744 - 0xF0];
    s32 unk_744;
} VendorRenderScreen;

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u16 unk_34;
} VendorRenderScreenUnk28;


/* Draws one frame of the vendor screen. The first request saves the game picture to the vendor's
   background buffer and sets up its work buffers and camera; each later frame restores that
   picture and draws the current screen (vendor +0x50) with its item models on top. */
void vendor_render(void) {
    s32 tab[4];
    VendorRenderScreen *vendor;
    VendorRenderScreen *screen_vendor;
    VendorRenderScreen *run_vendor;
    VendorRenderScreen *draw_vendor;
    vu0_q *camera;
    struct VendorRenderRecord *q;
    vu0_q *camera_axes;
    struct FogFlashViewSetting *g;
    struct FogFlashViewSetting *g2;
    vu0_q *saved_camera;
    s32 glow_color;
    s32 stage;
    queue_clear_packet(0);
    vendor = (VendorRenderScreen *)vendor_screen;
    stage = vendor->stage;
    g = fog_flash_view_settings;
    g->old_tan = 0.62f;
    switch (stage) {
    case 0:
        if (vendor->unk_0C != 0) {
            ((VendorRenderScreenUnk28 *)vendor->unk_28)->unk_34 |= 1;
        }
        draw_layer_mask = 0x100FF;
        if (vendor->unk_0C != 0) {
            draw_layer_mask = 0x7F;
        }
        draw_frame(0);
        ((VendorRenderScreenUnk28 *)vendor->unk_28)->unk_34 &= 0xFFFE;
        if (vendor->unk_0C == 0) {
            return;
        }
        vendor->stage = 1;
        vendor->unk_0C = 0;
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_flip_count = frame_flip_count + 1;
        packet_buffer_kick();
        packet_buffer_swap();
        dma_packet_buffer_size_veldin = 0x60000;
        screen_save_to_memory(vendor->mem_address);
        if (vendor->unk_60 != 0) {
            saved_camera = (vu0_q *)vendor_saved_camera_axes;
            camera = (vu0_q *)(camera_position + 0x10);
            camera_axes = camera + 1;
            q = (u8 *)camera - 0x150;
            *(vu0_q *)(vendor->unk_E0) = camera[0];
            saved_camera[0] = camera[1];
            saved_camera[1] = camera_axes[1];
            saved_camera[2] = camera_axes[2];
            qzero(&camera[1]);
            qzero(&camera[2]);
            qzero(&camera[3]);
            q->unk_160 = 1.0f;
            q->unk_174 = 1.0f;
            q->unk_188 = 1.0f;
            q->unk_18C = 1.0f;
            view_matrices_update();
        }
        vendor->unk_20 = vendor->unk_14;
        vendor->unk_24 = vendor->unk_14 + 0x800;
        vendor->mobys = vendor->unk_14 + 0x1000;
        vendor->unk_3C = vendor->unk_14 + 0x2400;
        zero_qwords(vendor->unk_3C, 0x400);
        vendor->unk_90 = 0;
        vendor->unk_8C = 0;
        vendor->unk_18 = vendor->unk_3C + 0x400;
        vendor_preview();
    case 1:
    run_vendor = (VendorRenderScreen *)vendor_screen;
    g2 = fog_flash_view_settings;
    g2->unk_238 = 255.0f;
    g2->unk_23C = 254.0f;
    view_projection_setup();
    gs_memory_restore(run_vendor->mem_address, gs_frame_buffer_address[0], screen_height << 11);
    begin_dma_section(0);
    view_matrices_update();
    queue_frame_setup();
    if (vendor_transition_progress >= 1.0f && run_vendor->unk_88 != 0) {
        moby_draw_setup();
        moby_clear_scratch_table();
        moby_save_scratch_table();
    }
    packet_set_gs_register(0x42, 0x8000000044UL);
    screen_vendor = (VendorRenderScreen *)vendor_screen;
    if (screen_vendor->unk_50 == 0) {
        tab[0] = 0x13; tab[1] = 0x14; tab[2] = 0x15; tab[3] = 0x16;
    } else if (screen_vendor->unk_50 == 3 || screen_vendor->unk_50 == 5) {
        tab[0] = 0x17; tab[1] = 0x18; tab[2] = 0x19; tab[3] = 0x1A;
    } else if (screen_vendor->unk_50 == 2) {
        tab[0] = 0x1B; tab[1] = 0x1C; tab[2] = 0x1D; tab[3] = 0x1E;
    }
    quick_select_ring_shown_set(0);
    gui_run_callbacks_before_draw();
    front_gui_draw_context(0);
    gui_run_callbacks_after_draw();
    if (vendor_transition_progress >= 1.0f) {
        draw_vendor = (VendorRenderScreen *)vendor_screen;
        if (draw_vendor->unk_50 == 0) {
            vendor_weapons_panel_draw();
            vendor_weapons_confirm_update();
            if (vendor_is_fading == 0) {
                vendor_draw_weapon_strip();
            }
            if (draw_vendor->unk_744 != 0) {
                vendor_special_step_empty();
            }
            if (draw_vendor->unk_88 != 0) {
                packet_set_scissor(0x9E, 0x168, 0x73, 0xCE);
            }
        } else if (draw_vendor->unk_50 == 3) {
            vendor_armor_panel_draw();
            vendor_armor_step_empty();
            vendor_armor_confirm_draw();
            if (vendor_is_fading == 0) {
                vendor_armor_list_draw();
            }
            if (draw_vendor->unk_88 != 0) {
                packet_set_scissor(0, screen_width - 1, 0, screen_height - 1);
                hero_place_attached_mobys((s32)draw_vendor->mobys, draw_vendor->mobys + 0x100, draw_vendor->mobys + 0x200, draw_vendor->mobys + 0x300);
                moby_draw_list(draw_vendor->mobys, draw_vendor->count);
                moby_restore_scratch_table();
                moby_draw_finish();
            }
        } else if (draw_vendor->unk_50 == 2) {
            vendor_upgrade_step_empty();
            vendor_upgrade_confirm_draw();
            if (vendor_is_fading == 0) {
                vendor_upgrade_list_draw();
            }
            vendor_message_draw();
            if (draw_vendor->unk_88 != 0) {
                packet_set_scissor(0x38, 0x1C3, (s32)(vendor_y_scale * 68.0f + 0.5f), (s32)(vendor_y_scale * 245.0f + 0.5f));
                glow_color = color_pulse_blend(0xFFFFFF, 0x606060, 0x1E, 1, 0, 0);
                if (draw_vendor->unk_54 != -1) {
                    moby_pack_render_fields(draw_vendor->mobys + (draw_vendor->unk_54 << 8), glow_color, 0xE, 0xE, 0);
                }
                if (draw_vendor->unk_58 != -1) {
                    moby_pack_render_fields(draw_vendor->mobys + (draw_vendor->unk_58 << 8), glow_color, 0xE, 0xE, 0);
                }
                moby_draw_list(draw_vendor->mobys, draw_vendor->count);
                moby_restore_scratch_table();
                moby_draw_finish();
                packet_set_scissor(0, screen_width - 1, 0, screen_height - 1);
                vendor_upgrade_panel_draw();
            }
        } else if (draw_vendor->unk_50 == 5) {
            vendor_skin_panel_draw();
            vendor_skin_step_empty();
            vendor_skin_confirm_draw();
            if (vendor_is_fading == 0) {
                vendor_skin_list_draw();
            }
            if (draw_vendor->unk_88 != 0) {
                packet_set_scissor(0, screen_width - 1, 0, screen_height - 1);
                hero_place_attached_mobys((s32)draw_vendor->mobys, draw_vendor->mobys + 0x100, draw_vendor->mobys + 0x200, draw_vendor->mobys + 0x300);
                moby_draw_list(draw_vendor->mobys, draw_vendor->count);
                moby_restore_scratch_table();
                moby_draw_finish();
            }
        }
        packet_set_scissor(0, screen_width - 1, 0, screen_height - 1);
    }
    dma_close_draw_section();
    packet_wait_flags(0x10);
    patch_moby_gifs();
    }
}
/* localdecomp:end func_L01_004C0888 */
