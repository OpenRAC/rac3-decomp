#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u32 mpeg_stream_descriptors[] = {
#include "data_inc/D_001A1A00.inc"
};

u32 ipu_default_color_table[] = {
#include "data_inc/D_001A1B00.inc"
};

s8 mp_mpeg_motion_type_message[] = {
#include "data_inc/D_001B64C0.inc"
};

s8 mp_mpeg_intra_prediction_message[] = {
#include "data_inc/D_001B64E8.inc"
};

s8 mp_mpeg_picture_failure_message[] = {
#include "data_inc/D_001B6500.inc"
};

s8 mp_mpeg_block_limit_message[] = {
#include "data_inc/D_001B6520.inc"
};

s8 mpeg_intra_skip_error[] = {
#include "data_inc/D_001B6540.inc"
};

s8 mp_mpeg_block_type_message[] = {
#include "data_inc/D_001B6570.inc"
};

s8 mp_mpeg_increment_message[] = {
#include "data_inc/D_001B6590.inc"
};

s8 mpeg_bad_slice_code_format[] = {
#include "data_inc/D_001B65C8.inc"
};

s8 mpeg_bad_increment_message[] = {
#include "data_inc/D_001B65F0.inc"
};

s8 mpeg_chroma_format_error[] = {
#include "data_inc/D_001B6630.inc"
};

s8 mpeg_profile_level_error[] = {
#include "data_inc/D_001B6658.inc"
};

s8 mpeg_chroma_intra_error[] = {
#include "data_inc/D_001B6678.inc"
};

s8 mpeg_chroma_non_intra_error[] = {
#include "data_inc/D_001B66A0.inc"
};

u8 D_001B66D0[] = {
#include "data_inc/D_001B66D0.inc"
};

u8 D_001B6700[] = {
#include "data_inc/D_001B6700.inc"
};

u8 D_001B6718[] = {
#include "data_inc/D_001B6718.inc"
};

u8 D_001B6750[] = {
#include "data_inc/D_001B6750.inc"
};

u8 mpeg_extension_handlers[] = {
#include "data_inc/D_001B6788.inc"
};

s8 mpeg_buffer_mode_error[] = {
#include "data_inc/D_001B67C0.inc"
};

s8 mpeg_tag_alignment_format[] = {
#include "data_inc/D_001B67D8.inc"
};

s8 mpeg_idct_alignment_format[] = {
#include "data_inc/D_001B6800.inc"
};

s8 mpeg_small_workspace_error[] = {
#include "data_inc/D_001B6828.inc"
};

s8 mpeg_output_alignment_format[] = {
#include "data_inc/D_001B6850.inc"
};

s8 mpeg_abort_before_decode_message[] = {
#include "data_inc/D_001B6890.inc"
};

s8 mpeg_abort_after_decode_message[] = {
#include "data_inc/D_001B68D0.inc"
};

s8 mpeg_frame_parity_error[] = {
#include "data_inc/D_001B6908.inc"
};

s8 mpeg_picture_structure_error[] = {
#include "data_inc/D_001B6928.inc"
};

s8 mpeg_arena_exhausted_message[] = {
#include "data_inc/D_001B6948.inc"
};

s8 mpeg_output_size_format[] = {
#include "data_inc/D_001B6968.inc"
};

s8 mpeg_unpaired_field_message[] = {
#include "data_inc/D_001B6998.inc"
};

s8 mpeg_conversion_error[] = {
#include "data_inc/D_001B69B8.inc"
};

u32 mpeg_optional_header_bits[] = {
#include "data_inc/D_001B69D0.inc"
};

s8 mpeg_pack_extension_error[] = {
#include "data_inc/D_001B69E0.inc"
};

s8 mpeg_ipu_error_message[] = {
#include "data_inc/D_001B6A10.inc"
};

u8 mpeg_default_error_format[] = {
#include "data_inc/D_001B6A30.inc"
};
