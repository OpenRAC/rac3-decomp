#include "common.h"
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
/* localdecomp:end func_U_00298230 */
