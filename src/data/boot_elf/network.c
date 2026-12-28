#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 draw_env_packet[] = {
#include "data_inc/D_00142120.inc"
};

s32 screen_effect_ready_flags[] = {
#include "data_inc/D_001D55EC.inc"
};

s32 depth_blur_downsample_packet_size[] = {
#include "data_inc/D_001D55F8.inc"
};

s32 depth_blur_composite_packet_size[] = {
#include "data_inc/D_001D55FC.inc"
};

s32 screen_effect_width[] = {
#include "data_inc/D_001D5600.inc"
};

s32 screen_effect_height[] = {
#include "data_inc/D_001D5604.inc"
};

s32 depth_blur_buffer[] = {
#include "data_inc/D_001D5628.inc"
};

s32 depth_blur_source_buffer[] = {
#include "data_inc/D_001D5630.inc"
};

s32 depth_blur_temp_buffer[] = {
#include "data_inc/D_001D5634.inc"
};

f32 D_001D8434_003ACD00[] = {
#include "data_inc/D_001D8434_003ACD00.inc"
};

u32 D_001D8438_003ACD00[] = {
#include "data_inc/D_001D8438_003ACD00.inc"
};

u8 D_001D7960_003DA0A8[] = {
#include "data_inc/D_001D7960_003DA0A8.inc"
};

f32 message_box_width_fraction_override_us[] = {
#include "data_inc/D_U_001D8434.inc"
};

f32 message_box_height_fraction_override_us[] = {
#include "data_inc/D_U_001D8438.inc"
};

u32 D_001D8FD0_003C1660[] = {
#include "data_inc/D_001D8FD0_003C1660.inc"
};

u8 D_001D9010_003C1660[] = {
#include "data_inc/D_001D9010_003C1660.inc"
};

u32 packet_buffer_size_by_level[] = {
#include "data_inc/D_00334CB0.inc"
};
