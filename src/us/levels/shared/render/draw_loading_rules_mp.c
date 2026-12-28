#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00677510 */
typedef struct {
    u8 pad0[12];
    s32 label_index;
    u8 pad10[0x30];
#ifdef VERSION_ASIA
    char labels[17][64];
    u8 unk_480;
    char long_labels[15][64];
#else
    char labels[32][32];
#endif
} MenuText;

extern MenuText D_L39_00352DE0;

/* In Asia a byte stands between the labels 16 and 17. */
#ifdef VERSION_ASIA
#define LATE_LABEL(n) long_labels[(n) - 17]
#else
#define LATE_LABEL(n) labels[n]
#endif

extern f32 mp_preview_row_top_us;
__asm__(".extern D_L39_0024682C, 4");
extern f32 mp_preview_value_offset_x_us;
__asm__(".extern D_L39_00246830, 4");
extern f32 mp_preview_row_spacing_us;
__asm__(".extern D_L39_00246838, 4");
extern f32 mp_preview_left_x_us;
__asm__(".extern D_L39_0024683C, 4");
extern f32 mp_preview_text_scale_us;
__asm__(".extern D_L39_00246860, 4");
extern s32 D_L39_00240480;
extern s32 D_L39_00240484;
/* Draws the rows of the match preview that are not hidden. The first four have a label and a
   right-hand value; the rest are single lines. */
void draw_loading_rules_mp_us(void) {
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
/* localdecomp:end func_L39_00677510 */
