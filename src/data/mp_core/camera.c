#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 mp_draw_environment_packet[] = {
#include "data_inc/D_001A40D0.inc"
};

u32 mp_writable_depth_buffer[] = {
#include "data_inc/D_001A42A0.inc"
};

u32 mp_masked_depth_buffer[] = {
#include "data_inc/D_001A4310.inc"
};

s32 mp_visibility_view_index[] = {
#include "data_inc/D_241118.inc"
};

u8 mp_mirror_input[] = {
#include "data_inc/D_002412F7.inc"
};

s32 mp_settings_bindings[] = {
#include "data_inc/D_00242388.inc"
};

u32 mp_camera_class_table[] = {
#include "data_inc/D_0027B000.inc"
};
