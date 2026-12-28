#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u32 voice_vu_full_chain[] = {
#include "data_inc/D_001A33E0.inc"
};

u32 voice_vu_code_chain[] = {
#include "data_inc/D_001A3410.inc"
};

u32 voice_second_vu_full_chain[] = {
#include "data_inc/D_001A3430.inc"
};

u32 voice_second_vu_code_chain[] = {
#include "data_inc/D_001A3460.inc"
};

f32 voice_fft_twiddles_256[] = {
#include "data_inc/D_001BCE90.inc"
};

f32 voice_fft_twiddles_short[] = {
#include "data_inc/D_001BD288.inc"
};

f32 voice_vu_real_coefficients[] = {
#include "data_inc/D_001BD380.inc"
};

u8 voice_vu_default_coefficients[] = {
#include "data_inc/D_001BD780.inc"
};

u8 voice_scratch_table[] = {
#include "data_inc/D_001BDFA0.inc"
};

u8 voice_aux_table[] = {
#include "data_inc/D_001BE4B0.inc"
};

f32 voice_gain_levels[] = {
#include "data_inc/D_001BE560.inc"
};

u8 voice_period_table[] = {
#include "data_inc/D_001BE660.inc"
};

f32 voice_energy_polynomials[] = {
#include "data_inc/D_001BE788.inc"
};

f32 voice_strong_mean[] = {
#include "data_inc/D_001BE818.inc"
};

u32 voice_weak_mean[] = {
#include "data_inc/D_001BE848.inc"
};

u32 voice_harmonic_window[] = {
#include "data_inc/D_001BFD18.inc"
};

f32 voice_pitch_window[] = {
#include "data_inc/D_001C0498.inc"
};

s8 voice_setup_failure_text[] = {
#include "data_inc/D_001C06E0.inc"
};

f32 voice_decode_strong_mean[] = {
#include "data_inc/D_001C0730.inc"
};

u32 voice_decode_weak_mean[] = {
#include "data_inc/D_001C0760.inc"
};

f32 voice_decode_gains[] = {
#include "data_inc/D_001C1C30.inc"
};

s32 voice_decode_widths[] = {
#include "data_inc/D_001C1D30.inc"
};

u16 voice_handle_count[] = {
#include "data_inc/D_00240788.inc"
};

s32 voice_vu_mode[] = {
#include "data_inc/D_0024078C.inc"
};

s32 voice_vu_chain_ready[] = {
#include "data_inc/D_00240790.inc"
};

s32 voice_second_vu_chain_ready[] = {
#include "data_inc/D_00240794.inc"
};

s32 voice_program_cached[] = {
#include "data_inc/D_00240798.inc"
};

u32 voice_reflection_table[] = {
#include "data_inc/D_0024079C.inc"
};

u32 voice_sine_table[] = {
#include "data_inc/D_002407A0.inc"
};

u32 voice_cosine_table[] = {
#include "data_inc/D_002407A4.inc"
};

u32 voice_aux_table_dest[] = {
#include "data_inc/D_002407A8.inc"
};

s32 voice_scratch_table_bytes[] = {
#include "data_inc/D_002407AC.inc"
};

s32 voice_aux_table_bytes[] = {
#include "data_inc/D_002407B0.inc"
};

f32 voice_angle_scale[] = {
#include "data_inc/D_002407B4.inc"
};

s8 voice_failure_text[] = {
#include "data_inc/D_2407B8.inc"
};

f32 voice_strength_levels[] = {
#include "data_inc/D_00240810.inc"
};

f32 voice_strength_levels_tail[] = {
#include "data_inc/D_00240814.inc"
};

f32 voice_energy_band_edges[] = {
#include "data_inc/D_00240830.inc"
};

f32 voice_energy_band_scales[] = {
#include "data_inc/D_00240850.inc"
};

f32 voice_pitch_preferred_ratio[] = {
#include "data_inc/D_00240868.inc"
};

f32 voice_pitch_last_ratio[] = {
#include "data_inc/D_0024086C.inc"
};

f32 voice_pitch_endpoint_ratio[] = {
#include "data_inc/D_00240870.inc"
};

u32 voice_strong_predictors[] = {
#include "data_inc/D_00240878.inc"
};

u32 voice_weak_predictors[] = {
#include "data_inc/D_00240890.inc"
};

u32 voice_strong_first_book[] = {
#include "data_inc/D_002408A8.inc"
};

u32 voice_weak_first_book[] = {
#include "data_inc/D_002408C8.inc"
};

u32 voice_second_pair_book[] = {
#include "data_inc/D_002408E8.inc"
};

u32 voice_third_pair_book[] = {
#include "data_inc/D_00240908.inc"
};

u32 voice_fourth_pair_book[] = {
#include "data_inc/D_00240928.inc"
};

u32 voice_simple_books[] = {
#include "data_inc/D_00240958.inc"
};

u32 voice_pair_error_limit[] = {
#include "data_inc/D_00240960.inc"
};

u32 voice_nearest_error_limit[] = {
#include "data_inc/D_00240964.inc"
};

u32 voice_pair_search_limit[] = {
#include "data_inc/D_00240968.inc"
};

u32 voice_lag_score_floor[] = {
#include "data_inc/D_00240970.inc"
};

s16 voice_code_widths[] = {
#include "data_inc/D_00240978.inc"
};

s8 voice_setup_error_text[] = {
#include "data_inc/D_002409A8.inc"
};

u32 voice_decode_strong_predictors[] = {
#include "data_inc/D_002409D8.inc"
};

u32 voice_decode_weak_predictors[] = {
#include "data_inc/D_002409F0.inc"
};

u32 voice_decode_strong_book[] = {
#include "data_inc/D_00240A08.inc"
};

u32 voice_decode_weak_book[] = {
#include "data_inc/D_00240A28.inc"
};

u32 voice_decode_second_book[] = {
#include "data_inc/D_00240A48.inc"
};

u32 voice_decode_third_book[] = {
#include "data_inc/D_00240A68.inc"
};

u32 voice_decode_fourth_book[] = {
#include "data_inc/D_00240A88.inc"
};

u32 voice_decode_simple_books[] = {
#include "data_inc/D_00240AB8.inc"
};

f32 voice_noise_gain_offsets[] = {
#include "data_inc/D_00240AC8.inc"
};

f32 voice_noise_gain_bands[] = {
#include "data_inc/D_00240AE0.inc"
};

f32 voice_phase_seeds[] = {
#include "data_inc/D_00240B00.inc"
};

f32 voice_decode_strengths[] = {
#include "data_inc/D_00240B30.inc"
};

u32 voice_codec_name[] = {
#include "data_inc/D_00240B50.inc"
};

s32 voice_decoder_active[] = {
#include "data_inc/D_002417A8.inc"
};

s32 voice_second_active[] = {
#include "data_inc/D_002417AC.inc"
};

s32 voice_third_active[] = {
#include "data_inc/D_002417B0.inc"
};

s8 voice_codec_assert_source[] = {
#include "data_inc/D_002417B8.inc"
};

s8 voice_input_samples_assert[] = {
#include "data_inc/D_002417D8.inc"
};

s8 voice_input_packet_assert[] = {
#include "data_inc/D_002417F8.inc"
};

s8 voice_output_samples_assert[] = {
#include "data_inc/D_00241820.inc"
};

s8 voice_first_packet_assert[] = {
#include "data_inc/D_00241848.inc"
};

s8 voice_second_packet_assert[] = {
#include "data_inc/D_00241870.inc"
};

s8 voice_third_packet_assert[] = {
#include "data_inc/D_00241898.inc"
};

s8 voice_encode_error_text[] = {
#include "data_inc/D_00241960.inc"
};

s8 voice_activity_error_text[] = {
#include "data_inc/D_00241980.inc"
};

s8 voice_mix_error_text[] = {
#include "data_inc/D_002419A8.inc"
};
