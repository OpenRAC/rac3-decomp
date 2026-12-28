#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 screen_cover_packet[] = {
#include "data_inc/D_00141850.inc"
};

u8 fade_frame_packet[] = {
#include "data_inc/D_00141990.inc"
};

u8 screen_copy_256_packet[] = {
#include "data_inc/D_141AD0.inc"
};

u8 screen_copy_64_packet[] = {
#include "data_inc/D_141DC0.inc"
};

u8 D_1420B0[] = {
#include "data_inc/D_1420B0.inc"
};

u8 sky_gouraud_packet[] = {
#include "data_inc/D_1422E0.inc"
};

u8 sky_textured_packet[] = {
#include "data_inc/D_00142350.inc"
};

u8 sky_textured_flagged_packet[] = {
#include "data_inc/D_001423C0.inc"
};

s32 level_1_requested[] = {
#include "data_inc/D_001425AC.inc"
};

u8 cutscene_joint_scale_enabled[] = {
#include "data_inc/D_001D5471.inc"
};

s32 flat_decal_corners[] = {
#include "data_inc/D_001D5900.inc"
};

u8 rect_giftag_prim[] = {
#include "data_inc/D_001D76A0.inc"
};

u8 rect_giftag_vertices[] = {
#include "data_inc/D_001D76B0.inc"
};

u32 overlay_camera_roll_rate_us[] = {
#include "data_inc/D_U_001D950C.inc"
};
