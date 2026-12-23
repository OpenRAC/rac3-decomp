#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_input_update.h"

typedef struct {
    s32 id;
    u8 pad4[12];
    u8 b16;
    u8 b17;
    u8 pad18[2];
} VendorPriceSlot;
typedef struct {
    u8 pad0[128];
    s32 cur;
    u8 pad84[188];
    VendorPriceSlot slots[79];
    u8 pad76C[16];
    s32 unk77C;
} VendorScreenState;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPricedRow;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPriceRow;
typedef struct {
    u8 active;
    u8 pad[0xEF];
} Ent4B6DF8;
typedef struct {
    s32 id;
    s32 val;
    s32 idx;
    s32 pad;
} Item_004B7420;
typedef struct {
    u8 pad0[320];
    Item_004B7420 items[96];
    s32 count;
} List_004B7420;
typedef struct {
    s32 v[5];
} Tbl_004B7420;
typedef struct { u8 p0[72]; s32 f72; } VendorSaveFlags;
typedef struct {
    s32 type;
    u8 b4;
    u8 p5[11];
    u8 b16;
    u8 p17[2];
    u8 b19;
} VendorFlagRow;
typedef struct {
    u8 p0[320];
    VendorFlagRow e[76];
    u8 p1[1856 - 320 - 76 * 20];
    s32 count;
    u8 p2[44];
    s32 f1904;
    u8 p3[4];
    s32 f1912;
} VendorFlagScreen;
typedef struct {
    char pad[1916];
    s32 v;
} VendorDiscountScreen;
typedef struct {
    s32 id;
    s32 f4;
    s32 kind;
    s32 color;
    u8 pad[32];
} Ent4BD808;

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern VendorScreenState vendor_screen[];
extern void libc_sprintf(s32, u8 *, s32);

/* localdecomp:start func_L01_004BDF08 */
extern s32 vendor_mode[];
extern void vendor_list_buttons(void);
extern void vendor_skin_buttons(void);

/* Runs the button handling for the vendor's current mode. */
void vendor_input_update(void) {
    s32 mode = vendor_mode[0];
    switch (mode) {
    case 0:
    case 2:
        vendor_list_buttons();
        break;
    case 3:
        vendor_list_buttons();
        break;
    case 5:
        vendor_skin_buttons();
        break;
    }
}
/* localdecomp:end func_L01_004BDF08 */

/* localdecomp:start func_L01_004BDF78 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004BDF78;
typedef struct {
    u8 pad0[0x10];
    V4_004BDF78 pos;
    u8 pad20[3];
    u8 alpha;
    u8 *info;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0xAA - 0x30];
    s16 kind;
    u8 padAC[0xF0 - 0xAC];
    f32 rx;
    f32 ry;
    f32 rz;
    u8 padFC[4];
} VendorPreviewMoby;
typedef struct {
    s32 type;
    s32 timer;
    s32 pending;
    u8 pad0C[0x28 - 0x0C];
    u8 *anchor;
    VendorPreviewMoby *objs;
    u8 pad30[4];
    s32 nobjs;
    u8 pad38[0x50 - 0x38];
    s32 mode;
    u8 pad54[0x60 - 0x54];
    s32 f60;
    u8 pad64[0x6C - 0x64];
    s32 scroll;
    u8 pad70[0x84 - 0x70];
    s32 active;
    u8 shown;
    u8 locked;
    u8 pad8A[2];
    s32 fade;
    s32 alpha;
    f32 spin;
    s32 f98;
    s32 choice;
    s32 idle;
    f32 goalx;
    f32 goaly;
    f32 goalz;
    f32 rotx;
    f32 roty;
    f32 rotz;
    u8 padBC[4];
    u8 matrix[0x10];
    u8 xD0[0x10];
    u8 xE0[0x10];
} VendorFrameScreen;
typedef struct {
    u8 pad0[0x140];
    f32 stickx;
    f32 sticky;
    u8 pad148[0x1C0 - 0x148];
    s32 held;
    s32 pressed;
} VendorFramePad;
extern VendorFrameScreen vendor_screen_004BDF78;
extern VendorFramePad *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern VendorFramePad *hero_pad_l01_sda;
__asm__(".extern D_001D52FC_sda, 4");
extern f32 vendor_transition_progress;
extern f32 D_L01_001DAD5C;
extern s32 vendor_preview_delay_frames;
extern s32 vendor_saved_challenge_index;
extern s32 vendor_close_argument;
extern s32 challenge_current_index;
extern s32 vendor_left_hold_frames;
extern s32 vendor_right_hold_frames;
extern s32 vendor_prev_pressed_buttons;
__asm__(".extern D_L01_001DAC50, 4");
__asm__(".extern D_L01_001DAD5C, 4");
__asm__(".extern D_L01_001DABA0, 4");
__asm__(".extern D_L01_001DABA8, 4");
__asm__(".extern D_L01_001DABD8, 4");
__asm__(".extern D_L01_001D7BE0, 4");
__asm__(".extern D_L01_001E0F90, 4");
extern s32 vendor_fade_frame;
__asm__(".extern D_L01_001E0F7C, 16");
extern u8 display_is_50hz[];
typedef struct { s32 id; u8 pad4[16]; } GadgetTocEntry;
typedef struct { u8 pad0[0x4590]; GadgetTocEntry items[64]; } GadgetTocView;
extern GadgetTocView disc_toc;
extern s16 D_0016C6A4[];

/* Scales a raw analog stick value down by 100. */
static __inline__ f32 stick_004BDF78(f32 raw) {
    return raw / 100.0f;
}

/* Per-frame update of the vendor menu: runs the opening, active and closing states, counts how
   long Left and Right are held, fades and turns the preview models (the analog stick turns the
   ship), and runs input, purchase and line updates. */
void vendor_frame(void) {
    extern void vendor_weapon_panel_animate(s32);
    extern void vendor_armor_screen_fade(s32);
    extern void vendor_ship_screen_fade(s32);
    extern void vendor_skin_screen_fade(s32);
    extern void vendor_screen_close(void);
    extern void disc_read_update(s32);
    extern void gadget_prefetch(s32);
    extern void gadget_select(s32);
    extern void front_reset_frame_draw_counts(void);
    extern void moby_update_all(void);
    extern void sound_emitters_update(void);
    extern void hero_tick(void);
    extern void particle_update_all(void);
    extern void game_mode_pop(s32, s32);
    extern void hud_widgets_update(s32);
    extern void camera_scripted_set_position(s32, void *);
    extern void camera_scripted_set_angles(s32, void *);
    extern void lights_update(void);
    extern void level_frame_count_update(void);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 scale_by_frame_time_inverse(f32);
    extern f32 angle_add(f32, f32);
    extern void moby_update_bounds(void *);
    extern void vec_scale(void *, void *, f32);
    extern void vendor_preview(void);
    extern void vendor_input_update(void);
    extern void vendor_confirm(void);
    extern void func_L01_004C1EA0(void);
    extern void gui_update_hooks(void);
    extern void gui_sources_update(void);
    extern void hud_weapon_fill(s32);
    extern void front_sound_update(void);
    extern double fabs(double);
    V4_004BDF78 scaled_pos;
    VendorPreviewMoby *preview_moby;
    s32 i;
    s32 gadget_class;
    s32 choice;
    s32 w;
    f32 stick_tilt;
    f32 stick_turn;
    f32 scale;

    if (vendor_transition_progress < 1.0f) vendor_transition_progress = 1.0f;
    switch (vendor_screen_004BDF78.type) {
    case 0:
        vendor_transition_progress += 0.1f;
        if (1.0f <= vendor_transition_progress) {
            vendor_screen_004BDF78.type = 1;
            vendor_transition_progress = 1.0f;
            vendor_screen_004BDF78.timer = 0;
        }
        break;
    case 2:
        if (vendor_screen_004BDF78.mode == 0) vendor_weapon_panel_animate(1);
        else if (vendor_screen_004BDF78.mode == 3) vendor_armor_screen_fade(1);
        else if (vendor_screen_004BDF78.mode == 2) vendor_ship_screen_fade(1);
        else if (vendor_screen_004BDF78.mode == 5) vendor_skin_screen_fade(1);
        vendor_transition_progress += 0.1f;
        vendor_fade_frame++;
        if (vendor_fade_frame >= 12) {
            vendor_screen_close();
            vendor_transition_progress = 1.0f;
            if (vendor_screen_004BDF78.pending != 0) {
                choice = vendor_screen_004BDF78.choice;
                vendor_screen_004BDF78.pending = 0;
                if (choice >= 0) {
                    gadget_class = disc_toc.items[choice].id;
                    disc_read_update(1);
                    gadget_prefetch(gadget_class);
                    disc_read_update(1);
                    gadget_select(gadget_class);
                } else {
                    D_0016C6A4[0] = -1;
                }
            }
            vendor_screen_004BDF78.timer = 0;
            w = vendor_screen_004BDF78.f60;
            if (w == 0) {
                front_reset_frame_draw_counts();
                moby_update_all();
                sound_emitters_update();
                hero_tick();
                particle_update_all();
            }
            if (vendor_close_argument > 0) game_mode_pop(vendor_close_argument, 0);
            else game_mode_pop(0, 0);
            hud_widgets_update(1);
            w = vendor_screen_004BDF78.f60;
            if (w == 0) {
                camera_scripted_set_position(0, vendor_screen_004BDF78.xD0);
                camera_scripted_set_angles(0, vendor_screen_004BDF78.xE0);
            }
            lights_update();
            level_frame_count_update();
            if (vendor_screen_004BDF78.mode == 5) challenge_current_index = vendor_saved_challenge_index;
        }
        break;
    case 1:
        if (hero_pad->held & 0x8000) vendor_left_hold_frames++;
        else vendor_left_hold_frames = 0;
        if (hero_pad->held & 0x2000) vendor_right_hold_frames++;
        else vendor_right_hold_frames = 0;
        if (vendor_screen_004BDF78.fade == 0) {
            vendor_screen_004BDF78.alpha += 3;
            if (vendor_screen_004BDF78.alpha >= 0x80) {
                vendor_screen_004BDF78.alpha = 0x80;
                vendor_screen_004BDF78.fade = 2;
            }
        } else if (vendor_screen_004BDF78.fade == 1) {
            vendor_screen_004BDF78.spin *= 0.9f;
            vendor_screen_004BDF78.alpha -= 16;
            if (vendor_screen_004BDF78.alpha <= 0) {
                vendor_preview_delay_frames--;
                if (vendor_preview_delay_frames <= 0) {
                    vendor_screen_004BDF78.fade = 3;
                    vendor_preview_delay_frames = 4;
                }
                vendor_screen_004BDF78.alpha = 0;
                vendor_screen_004BDF78.spin = 0.0f;
            }
        }
        if (vendor_screen_004BDF78.shown && vendor_screen_004BDF78.mode != 0) {
            for (i = 0; i < vendor_screen_004BDF78.nobjs; i++) {
                preview_moby = &vendor_screen_004BDF78.objs[i];
                vec_rotate_by_matrix(&preview_moby->pos, vendor_screen_004BDF78.matrix, vendor_screen_004BDF78.anchor + 0xC0);
                __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1" : : "m"(preview_moby->pos), "m"(*(V4_004BDF78 *)(vendor_screen_004BDF78.anchor + 0x10)) : "vf1", "vf2");
                __asm__("vadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(preview_moby->pos) : : "vf1");
                scale = *(f32 *)(preview_moby->info + 0x24) * vendor_screen_004BDF78.spin;
                if (display_is_50hz[0xAD]) scale = scale * D_L01_001DAD5C;
                preview_moby->scale = scale;
                if (preview_moby->kind == 0x10E3) preview_moby->alpha = vendor_screen_004BDF78.alpha / 2;
                else preview_moby->alpha = vendor_screen_004BDF78.alpha;
                if (vendor_screen_004BDF78.mode != 2) {
                    preview_moby->rz = angle_add(preview_moby->rz, scale_by_frame_time_inverse(0.01f));
                } else {
                    stick_turn = stick_004BDF78(hero_pad_l01_sda->stickx);
                    stick_tilt = stick_004BDF78(hero_pad_l01_sda->sticky);
                    if (vendor_screen_004BDF78.idle <= 0 || vendor_screen_004BDF78.active != 0) {
                        vendor_screen_004BDF78.rotx = angle_add(vendor_screen_004BDF78.rotx,
                            (vendor_screen_004BDF78.goalx - vendor_screen_004BDF78.rotx) / 150.0f);
                        vendor_screen_004BDF78.roty = angle_add(vendor_screen_004BDF78.roty,
                            (vendor_screen_004BDF78.goaly - vendor_screen_004BDF78.roty) / 150.0f);
                        vendor_screen_004BDF78.rotz = angle_add(vendor_screen_004BDF78.rotz,
                            (vendor_screen_004BDF78.goalz - vendor_screen_004BDF78.rotz) / 150.0f);
                    } else {
                        vendor_screen_004BDF78.rotz = angle_add(vendor_screen_004BDF78.rotz, stick_turn);
                        vendor_screen_004BDF78.roty = angle_add(vendor_screen_004BDF78.roty, stick_tilt);
                    }
                    preview_moby->rx = vendor_screen_004BDF78.rotx;
                    preview_moby->ry = vendor_screen_004BDF78.roty;
                    preview_moby->rz = vendor_screen_004BDF78.rotz;
                    if (fabs(stick_turn) > 0.0001f || fabs(stick_tilt) > 0.0001f) vendor_screen_004BDF78.idle = 180;
                }
                moby_update_bounds(preview_moby);
                if (vendor_screen_004BDF78.mode != 2 && vendor_screen_004BDF78.mode != 5
                    && vendor_screen_004BDF78.mode != 3) {
                    vec_scale(&scaled_pos, preview_moby, 0.0009765625f);
                    preview_moby->pos.x = preview_moby->pos.x + (preview_moby->pos.x - scaled_pos.x);
                    preview_moby->pos.y = preview_moby->pos.y + (preview_moby->pos.y - scaled_pos.y);
                    moby_update_bounds(preview_moby);
                }
            }
            if (vendor_screen_004BDF78.idle > 0) vendor_screen_004BDF78.idle--;
        }
        if (!vendor_screen_004BDF78.locked && vendor_screen_004BDF78.fade == 3
            && vendor_screen_004BDF78.active == 0 && vendor_screen_004BDF78.scroll == 0) {
            vendor_preview();
        }
        vendor_screen_004BDF78.timer++;
        vendor_input_update();
        vendor_confirm();
        func_L01_004C1EA0();
        vendor_prev_pressed_buttons = hero_pad->pressed;
        hud_widgets_update(1);
        gui_update_hooks();
        gui_sources_update();
        hud_weapon_fill(0);
        break;
    }
    front_sound_update();
}
/* localdecomp:end func_L01_004BDF78 */

/* localdecomp:start func_L01_004BE6B8 */
typedef struct {
    u8 u;
    u8 v;
    s8 yoff;
    s8 width;
} VendorGlyph;
typedef struct {
    u8 pad0[0x50];
    s32 mode;
} VendorTextScreen;
extern VendorScreenState vendor_screen[];
extern VendorGlyph vendor_font_glyphs[];
extern long fx_tex0(s32);
extern s32 gs_textured_rect_add(f32, f32, f32, f32, s32, s32, s32, s32, u32 *, long);

/* Draws text with the vendor's glyph table, fading each glyph by its distance from the screen
   center line. Characters below 32 are wider button icons drawn in gray; n limits the number of
   characters (-1 for no limit). */
void vendor_draw_text(unsigned long rgb, u8 *text, s32 max_chars, f32 x, f32 y, f32 scale) {
    u32 colors[4];
    u32 gray[4];
    long tex;
    f32 glyph_size;
    s32 i;
    s32 alpha_left;
    s32 alpha_right;
    u32 color_left;
    u32 color_right;
    s32 is_icon;
    f32 y_offset;
    VendorGlyph *glyphs;

    tex = fx_tex0(2);
    glyphs = vendor_font_glyphs;
    glyph_size = scale * 16.0f;
    rgb &= 0xFFFFFF;
    for (i = 0; i != max_chars && text[i] != 0; i++) {
        if (glyphs[text[i]].width != 0) {
            y_offset = glyphs[text[i]].yoff * scale;
            if (((VendorTextScreen *)vendor_screen)->mode == 2) {
                alpha_left = 128 - (s32)__builtin_fabs(215.0f - x);
                alpha_right = 128 - (s32)__builtin_fabs(215.0f - (x + glyph_size));
            } else {
                alpha_left = 128 - (s32)(__builtin_fabs(256.0f - x) * 0.75);
                alpha_right = 128 - (s32)(__builtin_fabs(256.0f - (x + glyph_size)) * 0.75);
            }
            is_icon = text[i] < 32;
            if (alpha_left < 0) {
                alpha_left = 0;
            }
            if (alpha_right < 0) {
                alpha_right = 0;
            }
            alpha_left <<= 24;
            color_left = alpha_left | (s32)rgb;
            alpha_right <<= 24;
            color_right = alpha_right | (s32)rgb;
            colors[0] = color_left;
            colors[1] = color_right;
            colors[2] = color_left;
            colors[3] = color_right;
            if (is_icon) {
                s32 g;
                u32 c;
                c = (u8)color_left + (u8)(color_left >> 8) + (u8)(color_left >> 16);
                g = (s32)c / 3;
                c = g + ((color_left & 0xFF000000) + (g << 16) + (g << 8));
                gray[0] = c;
                gray[1] = c;
                gray[2] = c;
                gray[3] = c;
                gs_textured_rect_add(x, y + y_offset, scale * 24.0f, scale * 16.0f, glyphs[text[i]].u, glyphs[text[i]].v, 24, 16, gray, tex);
            } else if (text[i] > 32) {
                gs_textured_rect_add(x, y + y_offset, glyph_size, glyph_size, glyphs[text[i]].u, glyphs[text[i]].v, 16, 16, colors, tex);
            }
            x += glyphs[text[i]].width * scale;
        }
    }
}
/* localdecomp:end func_L01_004BE6B8 */
