#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

f32 collectible_icon_x[] = {
#include "data_inc/D_L28_001DC538.inc"
};

f32 collectible_icon_y_from_bottom[] = {
#include "data_inc/D_L28_001DC540.inc"
};

u32 collectible_icon_grow_rate[] = {
#include "data_inc/D_L28_001DC544.inc"
};

s32 collectible_count_text_offset_x[] = {
#include "data_inc/D_L28_001DC554.inc"
};

s32 collectible_count_text_offset_y[] = {
#include "data_inc/D_L28_001DC558.inc"
};

s32 collectible_model_x[] = {
#include "data_inc/D_L28_001DC564.inc"
};

s32 collectible_model_y[] = {
#include "data_inc/D_L28_001DC568.inc"
};

f32 collectible_model_anim_time[] = {
#include "data_inc/D_L28_001DC56C.inc"
};

u32 collectible_icon_colors[] = {
#include "data_inc/D_L28_001DC570.inc"
};

s8 collectible_count_format[] = {
#include "data_inc/D_L28_001DC580.inc"
};

f32 amoeboid_small_walk_speed[] = {
#include "data_inc/D_L28_001DDDC0.inc"
};

f32 amoeboid_small_walk_accel[] = {
#include "data_inc/D_L28_001DDDC4.inc"
};

f32 amoeboid_small_lunge_range[] = {
#include "data_inc/D_L28_001DDDC8.inc"
};

f32 amoeboid_small_lunge_min_facing[] = {
#include "data_inc/D_L28_001DDDCC.inc"
};

f32 amoeboid_small_lunge_speed[] = {
#include "data_inc/D_L28_001DDDD0.inc"
};

f32 amoeboid_small_lunge_accel[] = {
#include "data_inc/D_L28_001DDDD4.inc"
};

s32 amoeboid_small_lunge_substeps[] = {
#include "data_inc/D_L28_001DDDD8.inc"
};

f32 amoeboid_small_knockback_anim_speed[] = {
#include "data_inc/D_L28_001DDDDC.inc"
};

f32 amoeboid_small_knockback_speed[] = {
#include "data_inc/D_L28_001DDDE0.inc"
};

f32 amoeboid_small_knockback_accel[] = {
#include "data_inc/D_L28_001DDDE4.inc"
};

f32 amoeboid_small_knockback_probe_radius[] = {
#include "data_inc/D_L28_001DDDE8.inc"
};

f32 amoeboid_small_knockback_probe_height[] = {
#include "data_inc/D_L28_001DDDEC.inc"
};

u8 D_L28_001DDDF0[] = {
#include "data_inc/D_L28_001DDDF0.inc"
};

s32 amoeboid_small_wander_time_limit[] = {
#include "data_inc/D_L28_001DDDF4.inc"
};

s32 amoeboid_small_alert_pause_time[] = {
#include "data_inc/D_L28_001DDDF8.inc"
};

s32 amoeboid_small_lunge_give_up_odds[] = {
#include "data_inc/D_L28_001DDDFC.inc"
};

s32 amoeboid_small_spray_count[] = {
#include "data_inc/D_L28_001DDE00.inc"
};

f32 amoeboid_small_spray_height[] = {
#include "data_inc/D_L28_001DDE04.inc"
};

f32 amoeboid_small_spray_position_jitter[] = {
#include "data_inc/D_L28_001DDE08.inc"
};

f32 amoeboid_small_spray_velocity_jitter[] = {
#include "data_inc/D_L28_001DDE0C.inc"
};

f32 amoeboid_small_spray_speed_min[] = {
#include "data_inc/D_L28_001DDE10.inc"
};

f32 amoeboid_small_spray_speed_max[] = {
#include "data_inc/D_L28_001DDE14.inc"
};

f32 amoeboid_small_spray_rise_min[] = {
#include "data_inc/D_L28_001DDE18.inc"
};

f32 amoeboid_small_spray_rise_max[] = {
#include "data_inc/D_L28_001DDE1C.inc"
};

f32 amoeboid_small_spray_gravity[] = {
#include "data_inc/D_L28_001DDE20.inc"
};

f32 amoeboid_small_spray_start_size[] = {
#include "data_inc/D_L28_001DDE24.inc"
};

f32 amoeboid_small_spray_end_size[] = {
#include "data_inc/D_L28_001DDE28.inc"
};

s32 amoeboid_small_spray_start_color_a[] = {
#include "data_inc/D_L28_001DDE2C.inc"
};

s32 amoeboid_small_spray_end_color_a[] = {
#include "data_inc/D_L28_001DDE30.inc"
};

s32 amoeboid_small_spray_start_color_b[] = {
#include "data_inc/D_L28_001DDE34.inc"
};

s32 amoeboid_small_spray_end_color_b[] = {
#include "data_inc/D_L28_001DDE38.inc"
};

s32 amoeboid_small_spray_fade_in_time[] = {
#include "data_inc/D_L28_001DDE3C.inc"
};

s32 amoeboid_small_spray_blend_time[] = {
#include "data_inc/D_L28_001DDE40.inc"
};

s32 amoeboid_small_spray_fade_out_min[] = {
#include "data_inc/D_L28_001DDE44.inc"
};

s32 amoeboid_small_spray_fade_out_max[] = {
#include "data_inc/D_L28_001DDE48.inc"
};

s32 amoeboid_small_burst_puff_count[] = {
#include "data_inc/D_L28_001DDE4C.inc"
};

s32 amoeboid_small_burst_puff_particles[] = {
#include "data_inc/D_L28_001DDE50.inc"
};

f32 amoeboid_small_burst_puff_spread[] = {
#include "data_inc/D_L28_001DDE54.inc"
};

f32 amoeboid_small_burst_position_jitter[] = {
#include "data_inc/D_L28_001DDE58.inc"
};

f32 amoeboid_small_burst_velocity_jitter[] = {
#include "data_inc/D_L28_001DDE5C.inc"
};

f32 amoeboid_small_burst_speed_min[] = {
#include "data_inc/D_L28_001DDE60.inc"
};

f32 amoeboid_small_burst_speed_max[] = {
#include "data_inc/D_L28_001DDE64.inc"
};

f32 amoeboid_small_burst_rise_min[] = {
#include "data_inc/D_L28_001DDE68.inc"
};

f32 amoeboid_small_burst_rise_max[] = {
#include "data_inc/D_L28_001DDE6C.inc"
};

f32 amoeboid_small_burst_gravity[] = {
#include "data_inc/D_L28_001DDE70.inc"
};

f32 amoeboid_small_burst_start_size[] = {
#include "data_inc/D_L28_001DDE74.inc"
};

f32 amoeboid_small_burst_end_size[] = {
#include "data_inc/D_L28_001DDE78.inc"
};

s32 amoeboid_small_burst_start_color_a[] = {
#include "data_inc/D_L28_001DDE7C.inc"
};

s32 amoeboid_small_burst_end_color_a[] = {
#include "data_inc/D_L28_001DDE80.inc"
};

s32 amoeboid_small_burst_start_color_b[] = {
#include "data_inc/D_L28_001DDE84.inc"
};

s32 amoeboid_small_burst_end_color_b[] = {
#include "data_inc/D_L28_001DDE88.inc"
};

s32 amoeboid_small_burst_fade_in_time[] = {
#include "data_inc/D_L28_001DDE8C.inc"
};

s32 amoeboid_small_burst_blend_time[] = {
#include "data_inc/D_L28_001DDE90.inc"
};

s32 amoeboid_small_burst_fade_out_time[] = {
#include "data_inc/D_L28_001DDE94.inc"
};

s32 amoeboid_small_splash_count[] = {
#include "data_inc/D_L28_001DDE98.inc"
};

f32 amoeboid_small_splash_height[] = {
#include "data_inc/D_L28_001DDE9C.inc"
};

s32 amoeboid_small_splash_start_color[] = {
#include "data_inc/D_L28_001DDEA0.inc"
};

s32 amoeboid_small_splash_end_color[] = {
#include "data_inc/D_L28_001DDEA4.inc"
};

f32 amoeboid_small_splash_speed_min[] = {
#include "data_inc/D_L28_001DDEA8.inc"
};

f32 amoeboid_small_splash_speed_max[] = {
#include "data_inc/D_L28_001DDEAC.inc"
};

f32 amoeboid_small_splash_size_min[] = {
#include "data_inc/D_L28_001DDEB0.inc"
};

f32 amoeboid_small_splash_size_max[] = {
#include "data_inc/D_L28_001DDEB4.inc"
};

f32 amoeboid_small_splash_position_jitter[] = {
#include "data_inc/D_L28_001DDEB8.inc"
};

f32 amoeboid_small_splash_velocity_jitter[] = {
#include "data_inc/D_L28_001DDEBC.inc"
};

f32 amoeboid_medium_walk_speed[] = {
#include "data_inc/D_L28_001DDF00.inc"
};

f32 amoeboid_medium_walk_accel[] = {
#include "data_inc/D_L28_001DDF04.inc"
};

f32 amoeboid_medium_lunge_range[] = {
#include "data_inc/D_L28_001DDF08.inc"
};

f32 amoeboid_medium_lunge_min_facing[] = {
#include "data_inc/D_L28_001DDF0C.inc"
};

f32 amoeboid_medium_lunge_speed[] = {
#include "data_inc/D_L28_001DDF10.inc"
};

f32 amoeboid_medium_lunge_accel[] = {
#include "data_inc/D_L28_001DDF14.inc"
};

s32 amoeboid_medium_lunge_substeps[] = {
#include "data_inc/D_L28_001DDF18.inc"
};

f32 amoeboid_medium_knockback_anim_speed[] = {
#include "data_inc/D_L28_001DDF1C.inc"
};

f32 amoeboid_medium_knockback_speed[] = {
#include "data_inc/D_L28_001DDF20.inc"
};

f32 amoeboid_medium_knockback_accel[] = {
#include "data_inc/D_L28_001DDF24.inc"
};

f32 amoeboid_medium_knockback_probe_radius[] = {
#include "data_inc/D_L28_001DDF28.inc"
};

f32 amoeboid_medium_knockback_probe_height[] = {
#include "data_inc/D_L28_001DDF2C.inc"
};

u8 D_L28_001DDF30[] = {
#include "data_inc/D_L28_001DDF30.inc"
};

s32 amoeboid_medium_wander_time_limit[] = {
#include "data_inc/D_L28_001DDF34.inc"
};

s32 amoeboid_medium_alert_pause_time[] = {
#include "data_inc/D_L28_001DDF38.inc"
};

s32 amoeboid_medium_lunge_give_up_odds[] = {
#include "data_inc/D_L28_001DDF3C.inc"
};

s32 amoeboid_medium_spray_count[] = {
#include "data_inc/D_L28_001DDF40.inc"
};

f32 amoeboid_medium_spray_height[] = {
#include "data_inc/D_L28_001DDF44.inc"
};

f32 amoeboid_medium_spray_position_jitter[] = {
#include "data_inc/D_L28_001DDF48.inc"
};

f32 amoeboid_medium_spray_velocity_jitter[] = {
#include "data_inc/D_L28_001DDF4C.inc"
};

f32 amoeboid_medium_spray_speed_min[] = {
#include "data_inc/D_L28_001DDF50.inc"
};

f32 amoeboid_medium_spray_speed_max[] = {
#include "data_inc/D_L28_001DDF54.inc"
};

f32 amoeboid_medium_spray_rise_min[] = {
#include "data_inc/D_L28_001DDF58.inc"
};

f32 amoeboid_medium_spray_rise_max[] = {
#include "data_inc/D_L28_001DDF5C.inc"
};

f32 amoeboid_medium_spray_gravity[] = {
#include "data_inc/D_L28_001DDF60.inc"
};

f32 amoeboid_medium_spray_start_size[] = {
#include "data_inc/D_L28_001DDF64.inc"
};

f32 amoeboid_medium_spray_end_size[] = {
#include "data_inc/D_L28_001DDF68.inc"
};

s32 amoeboid_medium_spray_start_color_a[] = {
#include "data_inc/D_L28_001DDF6C.inc"
};

s32 amoeboid_medium_spray_end_color_a[] = {
#include "data_inc/D_L28_001DDF70.inc"
};

s32 amoeboid_medium_spray_start_color_b[] = {
#include "data_inc/D_L28_001DDF74.inc"
};

s32 amoeboid_medium_spray_end_color_b[] = {
#include "data_inc/D_L28_001DDF78.inc"
};

s32 amoeboid_medium_spray_fade_in_time[] = {
#include "data_inc/D_L28_001DDF7C.inc"
};

s32 amoeboid_medium_spray_blend_time[] = {
#include "data_inc/D_L28_001DDF80.inc"
};

s32 amoeboid_medium_spray_fade_out_min[] = {
#include "data_inc/D_L28_001DDF84.inc"
};

s32 amoeboid_medium_spray_fade_out_max[] = {
#include "data_inc/D_L28_001DDF88.inc"
};

s32 amoeboid_medium_burst_puff_count[] = {
#include "data_inc/D_L28_001DDF8C.inc"
};

s32 amoeboid_medium_burst_puff_particles[] = {
#include "data_inc/D_L28_001DDF90.inc"
};

f32 amoeboid_medium_burst_puff_spread[] = {
#include "data_inc/D_L28_001DDF94.inc"
};

f32 amoeboid_medium_burst_position_jitter[] = {
#include "data_inc/D_L28_001DDF98.inc"
};

f32 amoeboid_medium_burst_velocity_jitter[] = {
#include "data_inc/D_L28_001DDF9C.inc"
};

f32 amoeboid_medium_burst_speed_min[] = {
#include "data_inc/D_L28_001DDFA0.inc"
};

f32 amoeboid_medium_burst_speed_max[] = {
#include "data_inc/D_L28_001DDFA4.inc"
};

f32 amoeboid_medium_burst_rise_min[] = {
#include "data_inc/D_L28_001DDFA8.inc"
};

f32 amoeboid_medium_burst_rise_max[] = {
#include "data_inc/D_L28_001DDFAC.inc"
};

f32 amoeboid_medium_burst_gravity[] = {
#include "data_inc/D_L28_001DDFB0.inc"
};

f32 amoeboid_medium_burst_start_size[] = {
#include "data_inc/D_L28_001DDFB4.inc"
};

f32 amoeboid_medium_burst_end_size[] = {
#include "data_inc/D_L28_001DDFB8.inc"
};

s32 amoeboid_medium_burst_start_color_a[] = {
#include "data_inc/D_L28_001DDFBC.inc"
};

s32 amoeboid_medium_burst_end_color_a[] = {
#include "data_inc/D_L28_001DDFC0.inc"
};

s32 amoeboid_medium_burst_start_color_b[] = {
#include "data_inc/D_L28_001DDFC4.inc"
};

s32 amoeboid_medium_burst_end_color_b[] = {
#include "data_inc/D_L28_001DDFC8.inc"
};

s32 amoeboid_medium_burst_fade_in_time[] = {
#include "data_inc/D_L28_001DDFCC.inc"
};

s32 amoeboid_medium_burst_blend_time[] = {
#include "data_inc/D_L28_001DDFD0.inc"
};

s32 amoeboid_medium_burst_fade_out_time[] = {
#include "data_inc/D_L28_001DDFD4.inc"
};

s32 amoeboid_medium_splash_count[] = {
#include "data_inc/D_L28_001DDFD8.inc"
};

f32 amoeboid_medium_splash_height[] = {
#include "data_inc/D_L28_001DDFDC.inc"
};

s32 amoeboid_medium_splash_start_color[] = {
#include "data_inc/D_L28_001DDFE0.inc"
};

s32 amoeboid_medium_splash_end_color[] = {
#include "data_inc/D_L28_001DDFE4.inc"
};

f32 amoeboid_medium_splash_speed_min[] = {
#include "data_inc/D_L28_001DDFE8.inc"
};

f32 amoeboid_medium_splash_speed_max[] = {
#include "data_inc/D_L28_001DDFEC.inc"
};

f32 amoeboid_medium_splash_size_min[] = {
#include "data_inc/D_L28_001DDFF0.inc"
};

f32 amoeboid_medium_splash_size_max[] = {
#include "data_inc/D_L28_001DDFF4.inc"
};

f32 amoeboid_medium_splash_position_jitter[] = {
#include "data_inc/D_L28_001DDFF8.inc"
};

f32 amoeboid_medium_splash_velocity_jitter[] = {
#include "data_inc/D_L28_001DDFFC.inc"
};

f32 amoeboid_large_walk_speed[] = {
#include "data_inc/D_L28_001DE040.inc"
};

f32 amoeboid_large_walk_accel[] = {
#include "data_inc/D_L28_001DE044.inc"
};

f32 amoeboid_large_lunge_range[] = {
#include "data_inc/D_L28_001DE048.inc"
};

f32 amoeboid_large_lunge_min_facing[] = {
#include "data_inc/D_L28_001DE04C.inc"
};

f32 amoeboid_large_lunge_speed[] = {
#include "data_inc/D_L28_001DE050.inc"
};

f32 amoeboid_large_lunge_accel[] = {
#include "data_inc/D_L28_001DE054.inc"
};

s32 amoeboid_large_lunge_substeps[] = {
#include "data_inc/D_L28_001DE058.inc"
};

u8 D_L28_001DE070[] = {
#include "data_inc/D_L28_001DE070.inc"
};

s32 amoeboid_large_wander_time_limit[] = {
#include "data_inc/D_L28_001DE074.inc"
};

s32 amoeboid_large_alert_pause_time[] = {
#include "data_inc/D_L28_001DE078.inc"
};

s32 amoeboid_large_lunge_give_up_odds[] = {
#include "data_inc/D_L28_001DE07C.inc"
};

f32 amoeboid_large_spray_position_jitter[] = {
#include "data_inc/D_L28_001DE088.inc"
};

f32 amoeboid_large_spray_velocity_jitter[] = {
#include "data_inc/D_L28_001DE08C.inc"
};

f32 amoeboid_large_spray_speed_min[] = {
#include "data_inc/D_L28_001DE090.inc"
};

f32 amoeboid_large_spray_speed_max[] = {
#include "data_inc/D_L28_001DE094.inc"
};

f32 amoeboid_large_spray_rise_min[] = {
#include "data_inc/D_L28_001DE098.inc"
};

f32 amoeboid_large_spray_rise_max[] = {
#include "data_inc/D_L28_001DE09C.inc"
};

f32 amoeboid_large_spray_gravity[] = {
#include "data_inc/D_L28_001DE0A0.inc"
};

f32 amoeboid_large_spray_start_size[] = {
#include "data_inc/D_L28_001DE0A4.inc"
};

f32 amoeboid_large_spray_end_size[] = {
#include "data_inc/D_L28_001DE0A8.inc"
};

s32 amoeboid_large_spray_start_color_a[] = {
#include "data_inc/D_L28_001DE0AC.inc"
};

s32 amoeboid_large_spray_start_color_b[] = {
#include "data_inc/D_L28_001DE0B4.inc"
};

s32 amoeboid_large_spray_end_color_b[] = {
#include "data_inc/D_L28_001DE0B8.inc"
};

s32 amoeboid_large_spray_fade_in_time[] = {
#include "data_inc/D_L28_001DE0BC.inc"
};

s32 amoeboid_large_spray_blend_time[] = {
#include "data_inc/D_L28_001DE0C0.inc"
};

s32 amoeboid_large_spray_fade_out_min[] = {
#include "data_inc/D_L28_001DE0C4.inc"
};

s32 amoeboid_large_spray_fade_out_max[] = {
#include "data_inc/D_L28_001DE0C8.inc"
};

s32 amoeboid_large_burst_puff_count[] = {
#include "data_inc/D_L28_001DE0CC.inc"
};

s32 amoeboid_large_burst_puff_particles[] = {
#include "data_inc/D_L28_001DE0D0.inc"
};

f32 amoeboid_large_burst_puff_spread[] = {
#include "data_inc/D_L28_001DE0D4.inc"
};

f32 amoeboid_large_burst_position_jitter[] = {
#include "data_inc/D_L28_001DE0D8.inc"
};

f32 amoeboid_large_burst_velocity_jitter[] = {
#include "data_inc/D_L28_001DE0DC.inc"
};

f32 amoeboid_large_burst_speed_min[] = {
#include "data_inc/D_L28_001DE0E0.inc"
};

f32 amoeboid_large_burst_speed_max[] = {
#include "data_inc/D_L28_001DE0E4.inc"
};

f32 amoeboid_large_burst_rise_min[] = {
#include "data_inc/D_L28_001DE0E8.inc"
};

f32 amoeboid_large_burst_rise_max[] = {
#include "data_inc/D_L28_001DE0EC.inc"
};

f32 amoeboid_large_burst_gravity[] = {
#include "data_inc/D_L28_001DE0F0.inc"
};

f32 amoeboid_large_burst_start_size[] = {
#include "data_inc/D_L28_001DE0F4.inc"
};

f32 amoeboid_large_burst_end_size[] = {
#include "data_inc/D_L28_001DE0F8.inc"
};

s32 amoeboid_large_burst_start_color_a[] = {
#include "data_inc/D_L28_001DE0FC.inc"
};

s32 amoeboid_large_burst_end_color_a[] = {
#include "data_inc/D_L28_001DE100.inc"
};

s32 amoeboid_large_burst_start_color_b[] = {
#include "data_inc/D_L28_001DE104.inc"
};

s32 amoeboid_large_burst_end_color_b[] = {
#include "data_inc/D_L28_001DE108.inc"
};

s32 amoeboid_large_burst_fade_in_time[] = {
#include "data_inc/D_L28_001DE10C.inc"
};

s32 amoeboid_large_burst_blend_time[] = {
#include "data_inc/D_L28_001DE110.inc"
};

s32 amoeboid_large_burst_fade_out_time[] = {
#include "data_inc/D_L28_001DE114.inc"
};

s32 amoeboid_large_splash_count[] = {
#include "data_inc/D_L28_001DE118.inc"
};

f32 amoeboid_large_splash_height[] = {
#include "data_inc/D_L28_001DE11C.inc"
};

s32 amoeboid_large_splash_start_color[] = {
#include "data_inc/D_L28_001DE120.inc"
};

s32 amoeboid_large_splash_end_color[] = {
#include "data_inc/D_L28_001DE124.inc"
};

f32 amoeboid_large_splash_speed_min[] = {
#include "data_inc/D_L28_001DE128.inc"
};

f32 amoeboid_large_splash_speed_max[] = {
#include "data_inc/D_L28_001DE12C.inc"
};

f32 amoeboid_large_splash_size_min[] = {
#include "data_inc/D_L28_001DE130.inc"
};

f32 amoeboid_large_splash_size_max[] = {
#include "data_inc/D_L28_001DE134.inc"
};

f32 amoeboid_large_splash_position_jitter[] = {
#include "data_inc/D_L28_001DE138.inc"
};

f32 amoeboid_large_splash_velocity_jitter[] = {
#include "data_inc/D_L28_001DE13C.inc"
};

f32 D_001DC578_sda[] = {
#include "data_inc/D_001DC578_sda.inc"
};

f32 D_001DC580_sda[] = {
#include "data_inc/D_001DC580_sda.inc"
};

u32 D_001DC584_sda[] = {
#include "data_inc/D_001DC584_sda.inc"
};

s32 D_001DC594_sda[] = {
#include "data_inc/D_001DC594_sda.inc"
};

u32 collectible_counter_moby[] = {
#include "data_inc/D_L28_001DC560.inc"
};

s32 D_001DC5A4_sda[] = {
#include "data_inc/D_001DC5A4_sda.inc"
};

f32 D_001DC5AC_sda[] = {
#include "data_inc/D_001DC5AC_sda.inc"
};

u32 collectible_icon_colors_us[] = {
#include "data_inc/D_L28_001DC5B0.inc"
};

s8 collectible_count_format_us[] = {
#include "data_inc/D_L28_001DC5C0.inc"
};

s32 sewer_crystals_remaining[] = {
#include "data_inc/D_L28_001DCF18.inc"
};

f32 D_L28_001DDE00_00399E28[] = {
#include "data_inc/D_L28_001DDE00_00399E28.inc"
};

f32 D_L28_001DDE04_00399E28[] = {
#include "data_inc/D_L28_001DDE04_00399E28.inc"
};

f32 D_L28_001DDE08_00399E28[] = {
#include "data_inc/D_L28_001DDE08_00399E28.inc"
};

f32 D_L28_001DDE0C_00399E28[] = {
#include "data_inc/D_L28_001DDE0C_00399E28.inc"
};

f32 D_L28_001DDE10_00399E28[] = {
#include "data_inc/D_L28_001DDE10_00399E28.inc"
};

f32 D_L28_001DDE14_00399E28[] = {
#include "data_inc/D_L28_001DDE14_00399E28.inc"
};

s32 D_L28_001DDE18_00399E28[] = {
#include "data_inc/D_L28_001DDE18_00399E28.inc"
};

f32 D_L28_001DDE1C_00399E28[] = {
#include "data_inc/D_L28_001DDE1C_00399E28.inc"
};

f32 D_L28_001DDE20_00399E28[] = {
#include "data_inc/D_L28_001DDE20_00399E28.inc"
};

f32 D_L28_001DDE24_00399E28[] = {
#include "data_inc/D_L28_001DDE24_00399E28.inc"
};

f32 D_L28_001DDE28_00399E28[] = {
#include "data_inc/D_L28_001DDE28_00399E28.inc"
};

f32 D_L28_001DDE2C_00399E28[] = {
#include "data_inc/D_L28_001DDE2C_00399E28.inc"
};

u8 D_L28_001DDE30_0039B2D8[] = {
#include "data_inc/D_L28_001DDE30_0039B2D8.inc"
};

s32 D_L28_001DDE34_00399E28[] = {
#include "data_inc/D_L28_001DDE34_00399E28.inc"
};

s32 D_L28_001DDE38_00399E28[] = {
#include "data_inc/D_L28_001DDE38_00399E28.inc"
};

s32 D_L28_001DDE3C_00399E28[] = {
#include "data_inc/D_L28_001DDE3C_00399E28.inc"
};

s32 D_L28_001DDE40_00399E28[] = {
#include "data_inc/D_L28_001DDE40_00399E28.inc"
};

f32 D_L28_001DDE44_00399E28[] = {
#include "data_inc/D_L28_001DDE44_00399E28.inc"
};

f32 D_L28_001DDE48_00399E28[] = {
#include "data_inc/D_L28_001DDE48_00399E28.inc"
};

f32 D_L28_001DDE4C_00399E28[] = {
#include "data_inc/D_L28_001DDE4C_00399E28.inc"
};

f32 D_L28_001DDE50_00399E28[] = {
#include "data_inc/D_L28_001DDE50_00399E28.inc"
};

f32 D_L28_001DDE54_00399E28[] = {
#include "data_inc/D_L28_001DDE54_00399E28.inc"
};

f32 D_L28_001DDE58_00399E28[] = {
#include "data_inc/D_L28_001DDE58_00399E28.inc"
};

f32 D_L28_001DDE5C_00399E28[] = {
#include "data_inc/D_L28_001DDE5C_00399E28.inc"
};

f32 D_L28_001DDE60_00399E28[] = {
#include "data_inc/D_L28_001DDE60_00399E28.inc"
};

f32 D_L28_001DDE64_00399E28[] = {
#include "data_inc/D_L28_001DDE64_00399E28.inc"
};

f32 D_L28_001DDE68_00399E28[] = {
#include "data_inc/D_L28_001DDE68_00399E28.inc"
};

s32 D_L28_001DDE6C_00399E28[] = {
#include "data_inc/D_L28_001DDE6C_00399E28.inc"
};

s32 D_L28_001DDE70_00399E28[] = {
#include "data_inc/D_L28_001DDE70_00399E28.inc"
};

s32 D_L28_001DDE74_00399E28[] = {
#include "data_inc/D_L28_001DDE74_00399E28.inc"
};

s32 D_L28_001DDE78_00399E28[] = {
#include "data_inc/D_L28_001DDE78_00399E28.inc"
};

s32 D_L28_001DDE7C_00399E28[] = {
#include "data_inc/D_L28_001DDE7C_00399E28.inc"
};

s32 D_L28_001DDE80_00399E28[] = {
#include "data_inc/D_L28_001DDE80_00399E28.inc"
};

s32 D_L28_001DDE84_00399E28[] = {
#include "data_inc/D_L28_001DDE84_00399E28.inc"
};

s32 D_L28_001DDE88_00399E28[] = {
#include "data_inc/D_L28_001DDE88_00399E28.inc"
};

s32 D_L28_001DDE8C_00399E28[] = {
#include "data_inc/D_L28_001DDE8C_00399E28.inc"
};

s32 D_L28_001DDE90_00399E28[] = {
#include "data_inc/D_L28_001DDE90_00399E28.inc"
};

f32 D_L28_001DDE94_00399E28[] = {
#include "data_inc/D_L28_001DDE94_00399E28.inc"
};

f32 D_L28_001DDE98_00399E28[] = {
#include "data_inc/D_L28_001DDE98_00399E28.inc"
};

f32 D_L28_001DDE9C_00399E28[] = {
#include "data_inc/D_L28_001DDE9C_00399E28.inc"
};

f32 D_L28_001DDEA0_00399E28[] = {
#include "data_inc/D_L28_001DDEA0_00399E28.inc"
};

f32 D_L28_001DDEA4_00399E28[] = {
#include "data_inc/D_L28_001DDEA4_00399E28.inc"
};

f32 D_L28_001DDEA8_00399E28[] = {
#include "data_inc/D_L28_001DDEA8_00399E28.inc"
};

f32 D_L28_001DDEAC_00399E28[] = {
#include "data_inc/D_L28_001DDEAC_00399E28.inc"
};

f32 D_L28_001DDEB0_00399E28[] = {
#include "data_inc/D_L28_001DDEB0_00399E28.inc"
};

f32 D_L28_001DDEB4_00399E28[] = {
#include "data_inc/D_L28_001DDEB4_00399E28.inc"
};

f32 D_L28_001DDEB8_00399E28[] = {
#include "data_inc/D_L28_001DDEB8_00399E28.inc"
};

s32 D_L28_001DDEBC_00399E28[] = {
#include "data_inc/D_L28_001DDEBC_00399E28.inc"
};

s32 amoeboid_small_burst_end_color_a_us[] = {
#include "data_inc/D_L28_001DDEC0.inc"
};

s32 amoeboid_small_burst_start_color_b_us[] = {
#include "data_inc/D_L28_001DDEC4.inc"
};

s32 amoeboid_small_burst_end_color_b_us[] = {
#include "data_inc/D_L28_001DDEC8.inc"
};

s32 D_L28_001DDECC[] = {
#include "data_inc/D_L28_001DDECC.inc"
};

s32 D_L28_001DDED0[] = {
#include "data_inc/D_L28_001DDED0.inc"
};

s32 amoeboid_small_burst_fade_out_time_us[] = {
#include "data_inc/D_L28_001DDED4.inc"
};

s32 amoeboid_small_splash_count_us[] = {
#include "data_inc/D_L28_001DDED8.inc"
};

f32 amoeboid_small_splash_height_us[] = {
#include "data_inc/D_L28_001DDEDC.inc"
};

s32 D_L28_001DDEE0[] = {
#include "data_inc/D_L28_001DDEE0.inc"
};

s32 D_L28_001DDEE4[] = {
#include "data_inc/D_L28_001DDEE4.inc"
};

f32 amoeboid_small_splash_speed_min_us[] = {
#include "data_inc/D_L28_001DDEE8.inc"
};

f32 amoeboid_small_splash_speed_max_us[] = {
#include "data_inc/D_L28_001DDEEC.inc"
};

f32 amoeboid_small_splash_size_min_us[] = {
#include "data_inc/D_L28_001DDEF0.inc"
};

f32 amoeboid_small_splash_size_max_us[] = {
#include "data_inc/D_L28_001DDEF4.inc"
};

f32 amoeboid_small_splash_position_jitter_us[] = {
#include "data_inc/D_L28_001DDEF8.inc"
};

f32 amoeboid_small_splash_velocity_jitter_us[] = {
#include "data_inc/D_L28_001DDEFC.inc"
};

f32 D_L28_001DDF40_0039B7D0[] = {
#include "data_inc/D_L28_001DDF40_0039B7D0.inc"
};

f32 D_L28_001DDF44_0039B7D0[] = {
#include "data_inc/D_L28_001DDF44_0039B7D0.inc"
};

f32 D_L28_001DDF48_0039B7D0[] = {
#include "data_inc/D_L28_001DDF48_0039B7D0.inc"
};

f32 D_L28_001DDF4C_0039B7D0[] = {
#include "data_inc/D_L28_001DDF4C_0039B7D0.inc"
};

f32 D_L28_001DDF50_0039B7D0[] = {
#include "data_inc/D_L28_001DDF50_0039B7D0.inc"
};

f32 D_L28_001DDF54_0039B7D0[] = {
#include "data_inc/D_L28_001DDF54_0039B7D0.inc"
};

s32 D_L28_001DDF58_0039B7D0[] = {
#include "data_inc/D_L28_001DDF58_0039B7D0.inc"
};

f32 D_L28_001DDF5C_0039B7D0[] = {
#include "data_inc/D_L28_001DDF5C_0039B7D0.inc"
};

f32 D_L28_001DDF60_0039B7D0[] = {
#include "data_inc/D_L28_001DDF60_0039B7D0.inc"
};

f32 D_L28_001DDF64_0039B7D0[] = {
#include "data_inc/D_L28_001DDF64_0039B7D0.inc"
};

f32 D_L28_001DDF68_0039B7D0[] = {
#include "data_inc/D_L28_001DDF68_0039B7D0.inc"
};

f32 D_L28_001DDF6C_0039B7D0[] = {
#include "data_inc/D_L28_001DDF6C_0039B7D0.inc"
};

u8 D_L28_001DDF70_0039CD08[] = {
#include "data_inc/D_L28_001DDF70_0039CD08.inc"
};

s32 D_L28_001DDF74_0039B7D0[] = {
#include "data_inc/D_L28_001DDF74_0039B7D0.inc"
};

s32 D_L28_001DDF78_0039B7D0[] = {
#include "data_inc/D_L28_001DDF78_0039B7D0.inc"
};

s32 D_L28_001DDF7C_0039B7D0[] = {
#include "data_inc/D_L28_001DDF7C_0039B7D0.inc"
};

s32 D_L28_001DDF80_0039B7D0[] = {
#include "data_inc/D_L28_001DDF80_0039B7D0.inc"
};

f32 D_L28_001DDF84_0039B7D0[] = {
#include "data_inc/D_L28_001DDF84_0039B7D0.inc"
};

f32 D_L28_001DDF88_0039B7D0[] = {
#include "data_inc/D_L28_001DDF88_0039B7D0.inc"
};

f32 D_L28_001DDF8C_0039B7D0[] = {
#include "data_inc/D_L28_001DDF8C_0039B7D0.inc"
};

f32 D_L28_001DDF90_0039B7D0[] = {
#include "data_inc/D_L28_001DDF90_0039B7D0.inc"
};

f32 D_L28_001DDF94_0039B7D0[] = {
#include "data_inc/D_L28_001DDF94_0039B7D0.inc"
};

f32 D_L28_001DDF98_0039B7D0[] = {
#include "data_inc/D_L28_001DDF98_0039B7D0.inc"
};

f32 D_L28_001DDF9C_0039B7D0[] = {
#include "data_inc/D_L28_001DDF9C_0039B7D0.inc"
};

f32 D_L28_001DDFA0_0039B7D0[] = {
#include "data_inc/D_L28_001DDFA0_0039B7D0.inc"
};

f32 D_L28_001DDFA4_0039B7D0[] = {
#include "data_inc/D_L28_001DDFA4_0039B7D0.inc"
};

f32 D_L28_001DDFA8_0039B7D0[] = {
#include "data_inc/D_L28_001DDFA8_0039B7D0.inc"
};

s32 D_L28_001DDFAC_0039B7D0[] = {
#include "data_inc/D_L28_001DDFAC_0039B7D0.inc"
};

s32 D_L28_001DDFB0_0039B7D0[] = {
#include "data_inc/D_L28_001DDFB0_0039B7D0.inc"
};

s32 D_L28_001DDFB4_0039B7D0[] = {
#include "data_inc/D_L28_001DDFB4_0039B7D0.inc"
};

s32 D_L28_001DDFB8_0039B7D0[] = {
#include "data_inc/D_L28_001DDFB8_0039B7D0.inc"
};

s32 D_L28_001DDFBC_0039B7D0[] = {
#include "data_inc/D_L28_001DDFBC_0039B7D0.inc"
};

s32 D_L28_001DDFC0_0039B7D0[] = {
#include "data_inc/D_L28_001DDFC0_0039B7D0.inc"
};

s32 D_L28_001DDFC4_0039B7D0[] = {
#include "data_inc/D_L28_001DDFC4_0039B7D0.inc"
};

s32 D_L28_001DDFC8_0039B7D0[] = {
#include "data_inc/D_L28_001DDFC8_0039B7D0.inc"
};

s32 D_L28_001DDFCC_0039B7D0[] = {
#include "data_inc/D_L28_001DDFCC_0039B7D0.inc"
};

s32 D_L28_001DDFD0_0039B7D0[] = {
#include "data_inc/D_L28_001DDFD0_0039B7D0.inc"
};

f32 D_L28_001DDFD4_0039B7D0[] = {
#include "data_inc/D_L28_001DDFD4_0039B7D0.inc"
};

f32 D_L28_001DDFD8_0039B7D0[] = {
#include "data_inc/D_L28_001DDFD8_0039B7D0.inc"
};

f32 D_L28_001DDFDC_0039B7D0[] = {
#include "data_inc/D_L28_001DDFDC_0039B7D0.inc"
};

f32 D_L28_001DDFE0_0039B7D0[] = {
#include "data_inc/D_L28_001DDFE0_0039B7D0.inc"
};

f32 D_L28_001DDFE4_0039B7D0[] = {
#include "data_inc/D_L28_001DDFE4_0039B7D0.inc"
};

f32 D_L28_001DDFE8_0039B7D0[] = {
#include "data_inc/D_L28_001DDFE8_0039B7D0.inc"
};

f32 D_L28_001DDFEC_0039B7D0[] = {
#include "data_inc/D_L28_001DDFEC_0039B7D0.inc"
};

f32 D_L28_001DDFF0_0039B7D0[] = {
#include "data_inc/D_L28_001DDFF0_0039B7D0.inc"
};

f32 D_L28_001DDFF4_0039B7D0[] = {
#include "data_inc/D_L28_001DDFF4_0039B7D0.inc"
};

f32 D_L28_001DDFF8_0039B7D0[] = {
#include "data_inc/D_L28_001DDFF8_0039B7D0.inc"
};

s32 D_L28_001DDFFC_0039B7D0[] = {
#include "data_inc/D_L28_001DDFFC_0039B7D0.inc"
};

s32 amoeboid_medium_burst_end_color_a_us[] = {
#include "data_inc/D_L28_001DE000.inc"
};

s32 amoeboid_medium_burst_start_color_b_us[] = {
#include "data_inc/D_L28_001DE004.inc"
};

s32 amoeboid_medium_burst_end_color_b_us[] = {
#include "data_inc/D_L28_001DE008.inc"
};

s32 amoeboid_medium_burst_fade_in_time_us[] = {
#include "data_inc/D_L28_001DE00C.inc"
};

s32 amoeboid_medium_burst_blend_time_us[] = {
#include "data_inc/D_L28_001DE010.inc"
};

s32 amoeboid_medium_burst_fade_out_time_us[] = {
#include "data_inc/D_L28_001DE014.inc"
};

s32 amoeboid_medium_splash_count_us[] = {
#include "data_inc/D_L28_001DE018.inc"
};

f32 amoeboid_medium_splash_height_us[] = {
#include "data_inc/D_L28_001DE01C.inc"
};

s32 amoeboid_medium_splash_start_color_us[] = {
#include "data_inc/D_L28_001DE020.inc"
};

s32 amoeboid_medium_splash_end_color_us[] = {
#include "data_inc/D_L28_001DE024.inc"
};

f32 amoeboid_medium_splash_speed_min_us[] = {
#include "data_inc/D_L28_001DE028.inc"
};

f32 amoeboid_medium_splash_speed_max_us[] = {
#include "data_inc/D_L28_001DE02C.inc"
};

f32 amoeboid_medium_splash_size_min_us[] = {
#include "data_inc/D_L28_001DE030.inc"
};

f32 amoeboid_medium_splash_size_max_us[] = {
#include "data_inc/D_L28_001DE034.inc"
};

f32 amoeboid_medium_splash_position_jitter_us[] = {
#include "data_inc/D_L28_001DE038.inc"
};

f32 amoeboid_medium_splash_velocity_jitter_us[] = {
#include "data_inc/D_L28_001DE03C.inc"
};

s32 amoeboid_large_spray_count[] = {
#include "data_inc/D_L28_001DE080.inc"
};

f32 amoeboid_large_spray_height[] = {
#include "data_inc/D_L28_001DE084.inc"
};

f32 D_L28_001DE088_0039D400[] = {
#include "data_inc/D_L28_001DE088_0039D400.inc"
};

f32 D_L28_001DE08C_0039D400[] = {
#include "data_inc/D_L28_001DE08C_0039D400.inc"
};

f32 D_L28_001DE090_0039D400[] = {
#include "data_inc/D_L28_001DE090_0039D400.inc"
};

f32 D_L28_001DE094_0039D400[] = {
#include "data_inc/D_L28_001DE094_0039D400.inc"
};

s32 D_L28_001DE098_0039D400[] = {
#include "data_inc/D_L28_001DE098_0039D400.inc"
};

s32 amoeboid_large_spray_end_color_a[] = {
#include "data_inc/D_L28_001DE0B0.inc"
};

s32 D_L28_001DE0B4_0039D400[] = {
#include "data_inc/D_L28_001DE0B4_0039D400.inc"
};

s32 D_L28_001DE0B8_0039D400[] = {
#include "data_inc/D_L28_001DE0B8_0039D400.inc"
};

s32 D_L28_001DE0BC_0039D400[] = {
#include "data_inc/D_L28_001DE0BC_0039D400.inc"
};

s32 D_L28_001DE0C0_0039D400[] = {
#include "data_inc/D_L28_001DE0C0_0039D400.inc"
};

f32 D_L28_001DE0C4_0039D400[] = {
#include "data_inc/D_L28_001DE0C4_0039D400.inc"
};

f32 D_L28_001DE0C8_0039D400[] = {
#include "data_inc/D_L28_001DE0C8_0039D400.inc"
};

f32 D_L28_001DE0CC_0039D400[] = {
#include "data_inc/D_L28_001DE0CC_0039D400.inc"
};

f32 D_L28_001DE0D0_0039D400[] = {
#include "data_inc/D_L28_001DE0D0_0039D400.inc"
};

f32 D_L28_001DE0D4_0039D400[] = {
#include "data_inc/D_L28_001DE0D4_0039D400.inc"
};

f32 D_L28_001DE0D8_0039D400[] = {
#include "data_inc/D_L28_001DE0D8_0039D400.inc"
};

f32 D_L28_001DE0DC_0039D400[] = {
#include "data_inc/D_L28_001DE0DC_0039D400.inc"
};

f32 D_L28_001DE0E0_0039D400[] = {
#include "data_inc/D_L28_001DE0E0_0039D400.inc"
};

f32 D_L28_001DE0E4_0039D400[] = {
#include "data_inc/D_L28_001DE0E4_0039D400.inc"
};

f32 D_L28_001DE0E8_0039D400[] = {
#include "data_inc/D_L28_001DE0E8_0039D400.inc"
};

s32 D_L28_001DE0EC_0039D400[] = {
#include "data_inc/D_L28_001DE0EC_0039D400.inc"
};

s32 D_L28_001DE0F0_0039D400[] = {
#include "data_inc/D_L28_001DE0F0_0039D400.inc"
};

s32 D_L28_001DE0F4_0039D400[] = {
#include "data_inc/D_L28_001DE0F4_0039D400.inc"
};

s32 D_L28_001DE0F8_0039D400[] = {
#include "data_inc/D_L28_001DE0F8_0039D400.inc"
};

s32 D_L28_001DE0FC_0039D400[] = {
#include "data_inc/D_L28_001DE0FC_0039D400.inc"
};

s32 D_L28_001DE100_0039D400[] = {
#include "data_inc/D_L28_001DE100_0039D400.inc"
};

s32 D_L28_001DE104_0039D400[] = {
#include "data_inc/D_L28_001DE104_0039D400.inc"
};

s32 D_L28_001DE108_0039D400[] = {
#include "data_inc/D_L28_001DE108_0039D400.inc"
};

s32 D_L28_001DE10C_0039D400[] = {
#include "data_inc/D_L28_001DE10C_0039D400.inc"
};

s32 D_L28_001DE110_0039D400[] = {
#include "data_inc/D_L28_001DE110_0039D400.inc"
};

f32 D_L28_001DE114_0039D400[] = {
#include "data_inc/D_L28_001DE114_0039D400.inc"
};

f32 D_L28_001DE118_0039D400[] = {
#include "data_inc/D_L28_001DE118_0039D400.inc"
};

f32 D_L28_001DE11C_0039D400[] = {
#include "data_inc/D_L28_001DE11C_0039D400.inc"
};

f32 D_L28_001DE120_0039D400[] = {
#include "data_inc/D_L28_001DE120_0039D400.inc"
};

f32 D_L28_001DE124_0039D400[] = {
#include "data_inc/D_L28_001DE124_0039D400.inc"
};

f32 D_L28_001DE128_0039D400[] = {
#include "data_inc/D_L28_001DE128_0039D400.inc"
};

f32 D_L28_001DE12C_0039D400[] = {
#include "data_inc/D_L28_001DE12C_0039D400.inc"
};

f32 D_L28_001DE130_0039D400[] = {
#include "data_inc/D_L28_001DE130_0039D400.inc"
};

f32 D_L28_001DE134_0039D400[] = {
#include "data_inc/D_L28_001DE134_0039D400.inc"
};

f32 D_L28_001DE138_0039D400[] = {
#include "data_inc/D_L28_001DE138_0039D400.inc"
};

s32 D_L28_001DE13C_0039D400[] = {
#include "data_inc/D_L28_001DE13C_0039D400.inc"
};

s32 amoeboid_large_burst_end_color_a_us[] = {
#include "data_inc/D_L28_001DE140.inc"
};

s32 amoeboid_large_burst_start_color_b_us[] = {
#include "data_inc/D_L28_001DE144.inc"
};

s32 amoeboid_large_burst_end_color_b_us[] = {
#include "data_inc/D_L28_001DE148.inc"
};

s32 amoeboid_large_burst_fade_in_time_us[] = {
#include "data_inc/D_L28_001DE14C.inc"
};

s32 amoeboid_large_burst_blend_time_us[] = {
#include "data_inc/D_L28_001DE150.inc"
};

s32 amoeboid_large_burst_fade_out_time_us[] = {
#include "data_inc/D_L28_001DE154.inc"
};

s32 amoeboid_large_splash_count_us[] = {
#include "data_inc/D_L28_001DE158.inc"
};

f32 amoeboid_large_splash_height_us[] = {
#include "data_inc/D_L28_001DE15C.inc"
};

s32 amoeboid_large_splash_start_color_us[] = {
#include "data_inc/D_L28_001DE160.inc"
};

s32 amoeboid_large_splash_end_color_us[] = {
#include "data_inc/D_L28_001DE164.inc"
};

f32 amoeboid_large_splash_speed_min_us[] = {
#include "data_inc/D_L28_001DE168.inc"
};

f32 amoeboid_large_splash_speed_max_us[] = {
#include "data_inc/D_L28_001DE16C.inc"
};

f32 amoeboid_large_splash_size_min_us[] = {
#include "data_inc/D_L28_001DE170.inc"
};

f32 amoeboid_large_splash_size_max_us[] = {
#include "data_inc/D_L28_001DE174.inc"
};

f32 amoeboid_large_splash_position_jitter_us[] = {
#include "data_inc/D_L28_001DE178.inc"
};

f32 amoeboid_large_splash_velocity_jitter_us[] = {
#include "data_inc/D_L28_001DE17C.inc"
};
