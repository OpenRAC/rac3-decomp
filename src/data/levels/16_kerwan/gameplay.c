#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

f32 path_vehicle_min_speed[] = {
#include "data_inc/D_L16_001DD184.inc"
};

f32 path_vehicle_max_speed[] = {
#include "data_inc/D_L16_001DD188.inc"
};

f32 path_vehicle_acceleration[] = {
#include "data_inc/D_L16_001DD18C.inc"
};

f32 path_vehicle_probe_distance[] = {
#include "data_inc/D_L16_001DD190.inc"
};

f32 path_vehicle_turn_gap_per_offset[] = {
#include "data_inc/D_L16_001DD194.inc"
};

f32 path_vehicle_turn_gap[] = {
#include "data_inc/D_L16_001DD198.inc"
};

f32 path_vehicle_gap_bias[] = {
#include "data_inc/D_L16_001DD19C.inc"
};

f32 path_vehicle_scale[] = {
#include "data_inc/D_L16_001DD1A0.inc"
};

s32 path_cached_index[] = {
#include "data_inc/D_L16_001DD1A4.inc"
};

f32 kerwan_breakable_beam_axis_x[] = {
#include "data_inc/D_L16_001DF298.inc"
};

f32 kerwan_breakable_beam_axis_y[] = {
#include "data_inc/D_L16_001DF29C.inc"
};

f32 kerwan_breakable_beam_axis_z[] = {
#include "data_inc/D_L16_001DF2A0.inc"
};

f32 kerwan_breakable_beam_offset_x[] = {
#include "data_inc/D_L16_001DF2A4.inc"
};

f32 kerwan_breakable_beam_offset_y[] = {
#include "data_inc/D_L16_001DF2A8.inc"
};

f32 kerwan_breakable_beam_offset_z[] = {
#include "data_inc/D_L16_001DF2AC.inc"
};

s32 kerwan_breakable_debris_count[] = {
#include "data_inc/D_L16_001DF2B0.inc"
};

s32 kerwan_energy_ball_fade_delay[] = {
#include "data_inc/D_L16_001DF4D8.inc"
};

s32 energy_ball_shockwave_damage_flags[] = {
#include "data_inc/D_L16_001DF4DC.inc"
};

f32 energy_ball_shockwave_width[] = {
#include "data_inc/D_L16_001DF4E0.inc"
};

f32 energy_ball_floor_height_offset[] = {
#include "data_inc/D_L16_001DF4E4.inc"
};

f32 energy_ball_shockwave_radius_scale[] = {
#include "data_inc/D_L16_001DF4E8.inc"
};

u32 energy_ball_shockwave_grow_step[] = {
#include "data_inc/D_L16_001DF4EC.inc"
};

f32 energy_ball_arc_reach_scale[] = {
#include "data_inc/D_L16_001DF4F4.inc"
};

s32 energy_ball_arc_core_colour[] = {
#include "data_inc/D_L16_001DF4F8.inc"
};

s32 energy_ball_arc_halo_colour[] = {
#include "data_inc/D_L16_001DF4FC.inc"
};

s32 energy_ball_small_arc_core_colour[] = {
#include "data_inc/D_L16_001DF500.inc"
};

s32 energy_ball_small_arc_halo_colour[] = {
#include "data_inc/D_L16_001DF504.inc"
};

s32 energy_ball_surface_strike_odds[] = {
#include "data_inc/D_L16_001DF508.inc"
};

f32 energy_ball_arc_length_min[] = {
#include "data_inc/D_L16_001DF510.inc"
};

f32 energy_ball_arc_length_max[] = {
#include "data_inc/D_L16_001DF514.inc"
};

f32 energy_ball_missed_strike_length_bonus[] = {
#include "data_inc/D_L16_001DF518.inc"
};

u32 energy_ball_arc_life_min[] = {
#include "data_inc/D_L16_001DF51C.inc"
};

f32 energy_ball_arc_life_max[] = {
#include "data_inc/D_L16_001DF520.inc"
};

s32 energy_ball_spark_count[] = {
#include "data_inc/D_L16_001DF524.inc"
};

f32 energy_ball_spark_speed_min[] = {
#include "data_inc/D_L16_001DF528.inc"
};

u32 energy_ball_spark_speed_max[] = {
#include "data_inc/D_L16_001DF52C.inc"
};

f32 energy_ball_spark_rise_min[] = {
#include "data_inc/D_L16_001DF530.inc"
};

f32 energy_ball_spark_rise_max[] = {
#include "data_inc/D_L16_001DF534.inc"
};

f32 energy_ball_arc_reach_scale_us[] = {
#include "data_inc/D_U_001DF534.inc"
};

f32 D_L16_001DF538[] = {
#include "data_inc/D_L16_001DF538.inc"
};

s32 energy_ball_arc_core_colour_us[] = {
#include "data_inc/D_U_001DF538.inc"
};

s32 energy_ball_core_glow_texture[] = {
#include "data_inc/D_L16_001DF53C.inc"
};

s32 energy_ball_arc_halo_colour_us[] = {
#include "data_inc/D_U_001DF53C.inc"
};

s32 energy_ball_core_glow_colour[] = {
#include "data_inc/D_L16_001DF540.inc"
};

s32 energy_ball_small_arc_core_colour_us[] = {
#include "data_inc/D_U_001DF540.inc"
};

f32 energy_ball_core_glow_jitter_min[] = {
#include "data_inc/D_L16_001DF544.inc"
};

s32 energy_ball_small_arc_halo_colour_us[] = {
#include "data_inc/D_U_001DF544.inc"
};

f32 energy_ball_core_glow_jitter_max[] = {
#include "data_inc/D_L16_001DF548.inc"
};

s32 energy_ball_surface_strike_odds_us[] = {
#include "data_inc/D_U_001DF548.inc"
};

s32 energy_ball_tip_glow_texture[] = {
#include "data_inc/D_L16_001DF54C.inc"
};

f32 energy_ball_tip_glow_size[] = {
#include "data_inc/D_L16_001DF550.inc"
};

f32 energy_ball_arc_length_min_us[] = {
#include "data_inc/D_U_001DF550.inc"
};

f32 D_L16_001DF554[] = {
#include "data_inc/D_L16_001DF554.inc"
};

f32 energy_ball_arc_length_max_us[] = {
#include "data_inc/D_U_001DF554.inc"
};

s32 kerwan_energy_ball_next_arc_set[] = {
#include "data_inc/D_L16_001DF558.inc"
};

f32 energy_ball_missed_strike_length_bonus_us[] = {
#include "data_inc/D_U_001DF558.inc"
};

f32 energy_ball_arc_life_min_us[] = {
#include "data_inc/D_U_001DF55C.inc"
};

s32 energy_ball_surface_arc_params[] = {
#include "data_inc/D_L16_001DF560.inc"
};

f32 energy_ball_arc_life_max_us[] = {
#include "data_inc/D_U_001DF560.inc"
};

s32 energy_ball_spark_count_us[] = {
#include "data_inc/D_U_001DF564.inc"
};

f32 energy_ball_spark_speed_min_us[] = {
#include "data_inc/D_U_001DF568.inc"
};

f32 energy_ball_spark_speed_max_us[] = {
#include "data_inc/D_U_001DF56C.inc"
};

f32 energy_ball_spark_rise_min_us[] = {
#include "data_inc/D_U_001DF570.inc"
};

f32 energy_ball_spark_rise_max_us[] = {
#include "data_inc/D_U_001DF574.inc"
};

f32 D_U_001DF578[] = {
#include "data_inc/D_U_001DF578.inc"
};

s32 energy_ball_free_arc_params[] = {
#include "data_inc/D_L16_001DF5A0.inc"
};

s32 energy_ball_trail_count[] = {
#include "data_inc/D_L16_001DF5E0.inc"
};

f32 energy_ball_trail_spread_scale[] = {
#include "data_inc/D_L16_001DF5E4.inc"
};

f32 energy_ball_trail_particle_size[] = {
#include "data_inc/D_L16_001DF5E8.inc"
};

s32 D_L16_001DF5EC[] = {
#include "data_inc/D_L16_001DF5EC.inc"
};

s32 energy_ball_trail_colour[] = {
#include "data_inc/D_L16_001DF5F0.inc"
};

s32 energy_ball_shockwave_colour[] = {
#include "data_inc/D_L16_001DF5F4.inc"
};

s32 energy_ball_shockwave_texture[] = {
#include "data_inc/D_L16_001DF5F8.inc"
};

s32 D_L16_001DF620_003E4E20[] = {
#include "data_inc/D_L16_001DF620_003E4E20.inc"
};

f32 D_L16_001DF624_003E4E20[] = {
#include "data_inc/D_L16_001DF624_003E4E20.inc"
};

f32 D_L16_001DF628_003E4E20[] = {
#include "data_inc/D_L16_001DF628_003E4E20.inc"
};

s32 D_L16_001DF62C_003E4E20[] = {
#include "data_inc/D_L16_001DF62C_003E4E20.inc"
};

s32 D_L16_001DF630_003E4E20[] = {
#include "data_inc/D_L16_001DF630_003E4E20.inc"
};
