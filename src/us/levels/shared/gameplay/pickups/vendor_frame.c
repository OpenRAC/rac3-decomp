#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
#include "structs/pad.h"


/* declared by functions of L01_004BA278.c, which this file was cut from */


/* localdecomp:start func_L01_004BA3E0 */
extern VendorFrameScreen D_L01_002446C0_004BDF78;
extern struct Pad *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern struct Pad *D_001D52FC_sda;
__asm__(".extern D_001D52FC_sda, 4");
extern f32 vendor_transition_progress_us;
extern f32 vendor_strip_label_offset_x;
extern s32 D_L01_001DABE0_004BA3E0;
extern s32 vendor_saved_challenge_index_us;
extern s32 vendor_close_argument_us;
extern s32 challenge_current_index_us;
extern s32 D_L01_001E1008_004BA3E0;
extern s32 vendor_right_hold_frames_us;
extern s32 vendor_prev_pressed_buttons_us;
__asm__(".extern D_L01_001DAC90, 4");
__asm__(".extern D_L01_001DAD9C, 4");
__asm__(".extern D_L01_001DABE0_004BA3E0, 4");
__asm__(".extern D_L01_001DABE8, 4");
__asm__(".extern D_L01_001DAC18, 4");
__asm__(".extern D_L01_001D7BE0, 4");
__asm__(".extern D_L01_001E1010, 4");
extern s32 vendor_fade_frame_us;
__asm__(".extern D_L01_001E0FFC, 16");
extern u8 display_is_50hz_us[];
typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 pad4[16];
} GadgetTocEntry;
typedef struct {
    /* 0x0000 */ u8 pad0[0x4590 + DISC_TOC_SHIFT];
    /* 0x4590 */ GadgetTocEntry items[64];
} GadgetTocView;
extern GadgetTocView D_00160C40_004BDF78;
extern s16 D_0016C6A4[];


/* Scales a raw analog stick value down by 100. */
static __inline__ f32 stick_004BDF78(f32 v) {
    return v / 100.0f;
}

/* Per-frame update of the vendor menu: runs the opening, active and closing states, counts how
   long Left and Right are held, fades and turns the preview models (the analog stick turns the
   ship), and runs input, purchase and line updates. */
void vendor_frame_us(void) {
    extern void vendor_weapon_panel_animate(s32);
    extern void vendor_armor_screen_fade(s32);
    extern void vendor_ship_screen_fade(s32);
    extern void vendor_skin_screen_fade(s32);
    extern void vendor_screen_close(void);
    extern void disc_read_update_us(s32);
    extern void gadget_prefetch_us(s32);
    extern void gadget_select(s32);
    extern void front_reset_frame_draw_counts_us(void);
    extern void moby_update_all_us(void);
    extern void sound_emitters_update(void);
    extern void hero_tick_us(void);
    extern void fe_func_003CD350(void);
    extern void game_mode_pop_us(s32, s32);
    extern void hud_widgets_update_us(s32);
    extern void camera_scripted_set_position(s32, void *);
    extern void camera_scripted_set_angles(s32, void *);
    extern void lights_update_us(void);
    extern void level_frame_count_update_us(void);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern f32 scale_by_frame_time_inverse(f32);
    extern f32 angle_add_us(f32, f32);
    extern void fe_func_003C7C38(void *);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern void vendor_preview(void);
    extern void vendor_input_update(void);
    extern void vendor_confirm(void);
    extern void vendor_lines_update_us(void);
    extern void gui_update_hooks_us(void);
    extern void gui_sources_update(void);
    extern void hud_weapon_fill_us(s32);
    extern void fe_func_003A4288(void);
    extern double fabs(double);
    vu0_v4 t;
    struct Moby *o;
    s32 i;
    s32 v;
    s32 c;
    s32 w;
    f32 sx;
    f32 sy;
    f32 s;

    if (vendor_transition_progress_us < 1.0f) vendor_transition_progress_us = 1.0f;
    switch (D_L01_002446C0_004BDF78.type) {
    case 0:
        vendor_transition_progress_us += 0.1f;
        if (1.0f <= vendor_transition_progress_us) {
            D_L01_002446C0_004BDF78.type = 1;
            vendor_transition_progress_us = 1.0f;
            D_L01_002446C0_004BDF78.timer = 0;
        }
        break;
    case 2:
        if (D_L01_002446C0_004BDF78.mode == 0) vendor_weapon_panel_animate(1);
        else if (D_L01_002446C0_004BDF78.mode == 3) vendor_armor_screen_fade(1);
        else if (D_L01_002446C0_004BDF78.mode == 2) vendor_ship_screen_fade(1);
        else if (D_L01_002446C0_004BDF78.mode == 5) vendor_skin_screen_fade(1);
        vendor_transition_progress_us += 0.1f;
        vendor_fade_frame_us++;
        if (vendor_fade_frame_us >= 12) {
            vendor_screen_close();
            vendor_transition_progress_us = 1.0f;
            if (D_L01_002446C0_004BDF78.pending != 0) {
                c = D_L01_002446C0_004BDF78.choice;
                D_L01_002446C0_004BDF78.pending = 0;
                if (c >= 0) {
                    v = D_00160C40_004BDF78.items[c].id;
                    disc_read_update_us(1);
                    gadget_prefetch_us(v);
                    disc_read_update_us(1);
                    gadget_select(v);
                } else {
                    D_0016C6A4[0] = -1;
                }
            }
            D_L01_002446C0_004BDF78.timer = 0;
            w = D_L01_002446C0_004BDF78.unk_60;
            if (w == 0) {
                front_reset_frame_draw_counts_us();
                moby_update_all_us();
                sound_emitters_update();
                hero_tick_us();
                fe_func_003CD350();
            }
            if (vendor_close_argument_us > 0) game_mode_pop_us(vendor_close_argument_us, 0);
            else game_mode_pop_us(0, 0);
            hud_widgets_update_us(1);
            w = D_L01_002446C0_004BDF78.unk_60;
            if (w == 0) {
                camera_scripted_set_position(0, D_L01_002446C0_004BDF78.position);
                camera_scripted_set_angles(0, D_L01_002446C0_004BDF78.angles);
            }
            lights_update_us();
            level_frame_count_update_us();
            if (D_L01_002446C0_004BDF78.mode == 5) challenge_current_index_us = vendor_saved_challenge_index_us;
        }
        break;
    case 1:
        if (hero_pad_us->menu_held & 0x8000) D_L01_001E1008_004BA3E0++;
        else D_L01_001E1008_004BA3E0 = 0;
        if (hero_pad_us->menu_held & 0x2000) vendor_right_hold_frames_us++;
        else vendor_right_hold_frames_us = 0;
        if (D_L01_002446C0_004BDF78.fade == 0) {
            D_L01_002446C0_004BDF78.alpha += 3;
            if (D_L01_002446C0_004BDF78.alpha >= 0x80) {
                D_L01_002446C0_004BDF78.alpha = 0x80;
                D_L01_002446C0_004BDF78.fade = 2;
            }
        } else if (D_L01_002446C0_004BDF78.fade == 1) {
            D_L01_002446C0_004BDF78.spin *= 0.9f;
            D_L01_002446C0_004BDF78.alpha -= 16;
            if (D_L01_002446C0_004BDF78.alpha <= 0) {
                D_L01_001DABE0_004BA3E0--;
                if (D_L01_001DABE0_004BA3E0 <= 0) {
                    D_L01_002446C0_004BDF78.fade = 3;
                    D_L01_001DABE0_004BA3E0 = 5;
                }
                D_L01_002446C0_004BDF78.alpha = 0;
                D_L01_002446C0_004BDF78.spin = 0.0f;
            }
        }
        if (D_L01_002446C0_004BDF78.shown && D_L01_002446C0_004BDF78.mode != 0) {
            for (i = 0; i < D_L01_002446C0_004BDF78.nobjs; i++) {
                o = &D_L01_002446C0_004BDF78.objs[i];
                vec_rotate_by_matrix_us(&o->position, D_L01_002446C0_004BDF78.matrix, D_L01_002446C0_004BDF78.anchor + 0xC0);
                __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1" : : "m"(o->position), "m"(((VendorFrameScreenAnchor *)D_L01_002446C0_004BDF78.anchor)->unk_10) : "vf1", "vf2");
                __asm__("vadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(o->position) : : "vf1");
                s = ((VendorPreviewMobyInfo *)*(u8 **)&o->pclass)->unk_24 * D_L01_002446C0_004BDF78.spin;
                if (display_is_50hz_us[0xAD]) s = s * vendor_strip_label_offset_x;
                o->scale = s;
                if (o->oclass == 0x10E3) o->opacity = D_L01_002446C0_004BDF78.alpha / 2;
                else o->opacity = D_L01_002446C0_004BDF78.alpha;
                if (D_L01_002446C0_004BDF78.mode != 2) {
                    o->rotation.z = angle_add_us(o->rotation.z, scale_by_frame_time_inverse(0.01f));
                } else {
                    sy = stick_004BDF78(D_001D52FC_sda->analog_unblocked[0]);
                    sx = stick_004BDF78(D_001D52FC_sda->analog_unblocked[1]);
                    if (D_L01_002446C0_004BDF78.idle <= 0 || D_L01_002446C0_004BDF78.active != 0) {
                        D_L01_002446C0_004BDF78.rotx = angle_add_us(D_L01_002446C0_004BDF78.rotx,
                            (D_L01_002446C0_004BDF78.goalx - D_L01_002446C0_004BDF78.rotx) / 150.0f);
                        D_L01_002446C0_004BDF78.roty = angle_add_us(D_L01_002446C0_004BDF78.roty,
                            (D_L01_002446C0_004BDF78.goaly - D_L01_002446C0_004BDF78.roty) / 150.0f);
                        D_L01_002446C0_004BDF78.rotz = angle_add_us(D_L01_002446C0_004BDF78.rotz,
                            (D_L01_002446C0_004BDF78.goalz - D_L01_002446C0_004BDF78.rotz) / 150.0f);
                    } else {
                        D_L01_002446C0_004BDF78.rotz = angle_add_us(D_L01_002446C0_004BDF78.rotz, sy);
                        D_L01_002446C0_004BDF78.roty = angle_add_us(D_L01_002446C0_004BDF78.roty, sx);
                    }
                    o->rotation.x = D_L01_002446C0_004BDF78.rotx;
                    o->rotation.y = D_L01_002446C0_004BDF78.roty;
                    o->rotation.z = D_L01_002446C0_004BDF78.rotz;
                    if (fabs(sy) > 0.0001f || fabs(sx) > 0.0001f) D_L01_002446C0_004BDF78.idle = 180;
                }
                fe_func_003C7C38(o);
                if (D_L01_002446C0_004BDF78.mode != 2 && D_L01_002446C0_004BDF78.mode != 5
                    && D_L01_002446C0_004BDF78.mode != 3) {
                    fe_func_0038CE20(&t, o, 0.0009765625f);
                    o->position.x = o->position.x + (o->position.x - t.x);
                    o->position.y = o->position.y + (o->position.y - t.y);
                    fe_func_003C7C38(o);
                }
            }
            if (D_L01_002446C0_004BDF78.idle > 0) D_L01_002446C0_004BDF78.idle--;
        }
        if (!D_L01_002446C0_004BDF78.locked && D_L01_002446C0_004BDF78.fade == 3
            && D_L01_002446C0_004BDF78.active == 0 && D_L01_002446C0_004BDF78.scroll == 0) {
            vendor_preview();
        }
        D_L01_002446C0_004BDF78.timer++;
        vendor_input_update();
        vendor_confirm();
        vendor_lines_update_us();
        vendor_prev_pressed_buttons_us = hero_pad_us->menu_pressed;
        hud_widgets_update_us(1);
        gui_update_hooks_us();
        gui_sources_update();
        hud_weapon_fill_us(0);
        break;
    }
    fe_func_003A4288();
}
/* localdecomp:end func_L01_004BA3E0 */
