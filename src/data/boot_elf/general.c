#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 first_font_glyph_table[] = {
#include "data_inc/D_00143E40.inc"
};

u8 first_font_texture_header[] = {
#include "data_inc/D_00144440.inc"
};

u8 second_font_glyph_table[] = {
#include "data_inc/D_0014A240.inc"
};

u8 second_font_texture_header[] = {
#include "data_inc/D_0014A840.inc"
};

u32 font_current_header[] = {
#include "data_inc/D_001D55C0.inc"
};

s32 font_current_kerning[] = {
#include "data_inc/D_001D55C8.inc"
};
