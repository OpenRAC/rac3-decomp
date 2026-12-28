#include "common.h"
#include "version.h"
#include "names/us/mp_core.h"
#include "structs/mp_loading_types.h"

/* NTSC-U version of func_00298250 (src/mp_core/loading/match_screen.c): the record at `mp_match_loading_screen_us` has a 0x20-byte string at +0x240 (PAL 0x21), so the strings after it are one byte lower */

extern s32 mp_screen_height_us;
__asm__(".extern D_U_00240484, 16");
extern InitMatchLoadingScreenMpMatchLoadingScreen mp_match_loading_screen_us;
extern f32 mp_loading_row_spacing_us;
extern f32 mp_loading_rules_left_us;
extern s32 mp_screen_width_us;
__asm__(".extern D_U_00240480, 16");
__asm__(".extern D_U_00240484, 16");
__asm__(".extern D_U_00243C60, 4");
__asm__(".extern D_U_00243C64, 4");
/* localdecomp:start func_U_00298230 */
#ifdef VERSION_ASIA
typedef struct {
    u8 pad0[12];
    s32 label_index;
    u8 pad10[0x30];
    char labels[17][64];
    u8 unk_480;
    char long_labels[15][64];
} MenuText;

extern MenuText D_L39_00352DE0;

#define LATE_LABEL(n) long_labels[(n) - 17]

extern f32 mp_preview_row_top_us;
__asm__(".extern mp_preview_row_top_us, 4");
extern f32 mp_preview_value_offset_x_us;
__asm__(".extern mp_preview_value_offset_x_us, 4");
extern f32 mp_preview_row_spacing_us;
__asm__(".extern mp_preview_row_spacing_us, 4");
extern f32 mp_preview_left_x_us;
__asm__(".extern mp_preview_left_x_us, 4");
extern f32 mp_preview_text_scale_us;
__asm__(".extern mp_preview_text_scale_us, 4");
extern s32 D_L39_00240480;
extern s32 D_L39_00240484;
void mp_draw_loading_rules_us(void) {
    extern void font_print_scaled_no_shadow(unsigned long, char *, s32, f32, f32, f32);
    extern void font_print_right_mp(s32, s32, unsigned long, s32, s32);
    s32 x = (s32)(mp_preview_left_x_us * (f32)D_L39_00240480);
    s32 w = (s32)((mp_preview_left_x_us + mp_preview_value_offset_x_us) * (f32)D_L39_00240480);
    f32 top = mp_preview_row_top_us;
    f32 h = (f32)D_L39_00240484;
    s32 y;
    s32 i;
    i = 0;
    if (D_L39_00352DE0.pad0[0] == 0) {
        y = (s32)((top + mp_preview_row_spacing_us * (f32)i) * h);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.LATE_LABEL(21), -1, (f32)x, (f32)y, mp_preview_text_scale_us);
        font_print_right_mp(w, y, 0x8066CCFFUL, (s32)D_L39_00352DE0.labels[D_L39_00352DE0.label_index], -1);
    }
    i = 1;
    if (D_L39_00352DE0.pad0[1] == 0) {
        y = (s32)((mp_preview_row_top_us + mp_preview_row_spacing_us * (f32)i) * (f32)D_L39_00240484);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.LATE_LABEL(22), -1, (f32)x, (f32)y, mp_preview_text_scale_us);
        font_print_right_mp(w, y, 0x8066CCFFUL, (s32)D_L39_00352DE0.labels[10], -1);
    }
    i = 2;
    if (D_L39_00352DE0.pad0[2] == 0) {
        y = (s32)((mp_preview_row_top_us + mp_preview_row_spacing_us * (f32)i) * (f32)D_L39_00240484);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.LATE_LABEL(23), -1, (f32)x, (f32)y, mp_preview_text_scale_us);
        font_print_right_mp(w, y, 0x8066CCFFUL, (s32)D_L39_00352DE0.labels[12], -1);
    }
    i = 3;
    if (D_L39_00352DE0.pad0[3] == 0) {
        y = (s32)((mp_preview_row_top_us + mp_preview_row_spacing_us * (f32)i) * (f32)D_L39_00240484);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.LATE_LABEL(24), -1, (f32)x, (f32)y, mp_preview_text_scale_us);
        font_print_right_mp(w, y, 0x8066CCFFUL, (s32)D_L39_00352DE0.labels[11], -1);
    }
    i = 4;
    if (D_L39_00352DE0.pad0[4] == 0) {
        y = (s32)((mp_preview_row_top_us + mp_preview_row_spacing_us * (f32)i) * (f32)D_L39_00240484);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.labels[13], -1, (f32)x, (f32)y, mp_preview_text_scale_us);
    }
    i = 5;
    if (D_L39_00352DE0.pad0[5] == 0) {
        y = (s32)((mp_preview_row_top_us + mp_preview_row_spacing_us * (f32)i) * (f32)D_L39_00240484);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.labels[14], -1, (f32)x, (f32)y, mp_preview_text_scale_us);
    }
    i = 6;
    if (D_L39_00352DE0.pad0[6] == 0) {
        y = (s32)((mp_preview_row_top_us + mp_preview_row_spacing_us * (f32)i) * (f32)D_L39_00240484);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.labels[15], -1, (f32)x, (f32)y, mp_preview_text_scale_us);
    }
    i = 7;
    if (D_L39_00352DE0.pad0[7] == 0) {
        y = (s32)((mp_preview_row_top_us + mp_preview_row_spacing_us * (f32)i) * (f32)D_L39_00240484);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.labels[16], -1, (f32)x, (f32)y, mp_preview_text_scale_us);
    }
    i = 8;
    if (D_L39_00352DE0.pad0[8] == 0) {
        y = (s32)((mp_preview_row_top_us + mp_preview_row_spacing_us * (f32)i) * (f32)D_L39_00240484);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.LATE_LABEL(17), -1, (f32)x, (f32)y, mp_preview_text_scale_us);
    }
    i = 9;
    if (D_L39_00352DE0.pad0[9] == 0) {
        y = (s32)((mp_preview_row_top_us + mp_preview_row_spacing_us * (f32)i) * (f32)D_L39_00240484);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.LATE_LABEL(18), -1, (f32)x, (f32)y, mp_preview_text_scale_us);
    }
    i = 10;
    if (D_L39_00352DE0.pad0[10] == 0) {
        y = (s32)((mp_preview_row_top_us + mp_preview_row_spacing_us * (f32)i) * (f32)D_L39_00240484);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352DE0.LATE_LABEL(19), -1, (f32)x, (f32)y, mp_preview_text_scale_us);
    }
}
#else
__asm__(".extern D_U_00240480, 16");
__asm__(".extern D_U_00240484, 16");
__asm__(".extern D_U_00243C60, 4");
__asm__(".extern D_U_00243C64, 4");
extern f32 mp_loading_rules_top_us;
__asm__(".extern D_U_00243C54, 4");
extern f32 mp_loading_rules_width_us;
__asm__(".extern D_U_00243C58, 4");
__asm__(".extern D_U_00243C60, 4");
__asm__(".extern D_U_00243C64, 4");
extern f32 mp_loading_rule_scale_us;
__asm__(".extern D_U_00243C88, 4");
/* Draw the visible rows of the match preview. Right-align the map, mode and limits opposite their
   labels. The remaining rows use full lines of text. */
void mp_draw_loading_rules_us(void) {
    extern void func_U_00283180(unsigned long, char *, s32, f32, f32, f32);
    extern void func_U_002830C8(s32, s32, unsigned long, s32, s32);
    s32 x = (s32)(mp_loading_rules_left_us * (f32)mp_screen_width_us);
    s32 w = (s32)((mp_loading_rules_left_us + mp_loading_rules_width_us) * (f32)mp_screen_width_us);
    f32 top = mp_loading_rules_top_us;
    f32 h = (f32)mp_screen_height_us;
    s32 y;
    s32 i;
    i = 0;
    if (mp_match_loading_screen_us.pad0[0] == 0) {
        y = (s32)((top + mp_loading_row_spacing_us * (f32)i) * h);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_2E0, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
        func_U_002830C8(w, y, 0x8066CCFFUL, (s32)(mp_match_loading_screen_us.unk_40 + (mp_match_loading_screen_us.map_index << 5)), -1);
    }
    i = 1;
    if (mp_match_loading_screen_us.pad0[1] == 0) {
        y = (s32)((mp_loading_rules_top_us + mp_loading_row_spacing_us * (f32)i) * (f32)mp_screen_height_us);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_300, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
        func_U_002830C8(w, y, 0x8066CCFFUL, (s32)mp_match_loading_screen_us.unk_180, -1);
    }
    i = 2;
    if (mp_match_loading_screen_us.pad0[2] == 0) {
        y = (s32)((mp_loading_rules_top_us + mp_loading_row_spacing_us * (f32)i) * (f32)mp_screen_height_us);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_320, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
        func_U_002830C8(w, y, 0x8066CCFFUL, (s32)mp_match_loading_screen_us.unk_1C0, -1);
    }
    i = 3;
    if (mp_match_loading_screen_us.pad0[3] == 0) {
        y = (s32)((mp_loading_rules_top_us + mp_loading_row_spacing_us * (f32)i) * (f32)mp_screen_height_us);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_340, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
        func_U_002830C8(w, y, 0x8066CCFFUL, (s32)mp_match_loading_screen_us.unk_1A0, -1);
    }
    i = 4;
    if (mp_match_loading_screen_us.pad0[4] == 0) {
        y = (s32)((mp_loading_rules_top_us + mp_loading_row_spacing_us * (f32)i) * (f32)mp_screen_height_us);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_1E0, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
    }
    i = 5;
    if (mp_match_loading_screen_us.pad0[5] == 0) {
        y = (s32)((mp_loading_rules_top_us + mp_loading_row_spacing_us * (f32)i) * (f32)mp_screen_height_us);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_200, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
    }
    i = 6;
    if (mp_match_loading_screen_us.pad0[6] == 0) {
        y = (s32)((mp_loading_rules_top_us + mp_loading_row_spacing_us * (f32)i) * (f32)mp_screen_height_us);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_220, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
    }
    i = 7;
    if (mp_match_loading_screen_us.pad0[7] == 0) {
        y = (s32)((mp_loading_rules_top_us + mp_loading_row_spacing_us * (f32)i) * (f32)mp_screen_height_us);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_240, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
    }
    i = 8;
    if (mp_match_loading_screen_us.pad0[8] == 0) {
        y = (s32)((mp_loading_rules_top_us + mp_loading_row_spacing_us * (f32)i) * (f32)mp_screen_height_us);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_260, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
    }
    i = 9;
    if (mp_match_loading_screen_us.pad0[9] == 0) {
        y = (s32)((mp_loading_rules_top_us + mp_loading_row_spacing_us * (f32)i) * (f32)mp_screen_height_us);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_280, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
    }
    i = 10;
    if (mp_match_loading_screen_us.pad0[10] == 0) {
        y = (s32)((mp_loading_rules_top_us + mp_loading_row_spacing_us * (f32)i) * (f32)mp_screen_height_us);
        func_U_00283180(0x8066CCFFUL, mp_match_loading_screen_us.unk_2A0, -1, (f32)x, (f32)y, mp_loading_rule_scale_us);
    }
}
#endif
/* localdecomp:end func_U_00298230 */
