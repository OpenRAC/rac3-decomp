#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u32 mpeg_stream_type_descriptors[] = {
#include "data_inc/D_00141700.inc"
};

u32 ipu_init_vq_clut[] = {
#include "data_inc/D_00141800.inc"
};

u8 rom_version_string[] = {
#include "data_inc/D_00141838.inc"
};

s8 mpeg_slice_start_code_message[] = {
#include "data_inc/D_00151DF8.inc"
};

s8 mpeg_slice_error_message[] = {
#include "data_inc/D_00151E20.inc"
};

u8 mpeg_sequence_scalable_message[] = {
#include "data_inc/D_00151F00.inc"
};

u8 mpeg_unknown_extension_message[] = {
#include "data_inc/D_00151F30.inc"
};

u8 mpeg_spatial_scalable_message[] = {
#include "data_inc/D_00151F48.inc"
};

u8 mpeg_temporal_scalable_message[] = {
#include "data_inc/D_00151F80.inc"
};

u8 mpeg_extension_handlers_boot[] = {
#include "data_inc/D_00151FB8.inc"
};

s8 mpeg_unknown_buffer_type_message[] = {
#include "data_inc/D_00151FF0.inc"
};

s8 mpeg_bstag_alignment_message[] = {
#include "data_inc/D_00152008.inc"
};

s8 mpeg_idct_alignment_message[] = {
#include "data_inc/D_00152030.inc"
};

s8 mpeg_work_area_too_small_message[] = {
#include "data_inc/D_00152058.inc"
};

s8 mpeg_image_alignment_message[] = {
#include "data_inc/D_00152080.inc"
};

s8 mpeg_reinit_libipu_message[] = {
#include "data_inc/D_001520C0.inc"
};

s8 mpeg_get_picture_aborted_message[] = {
#include "data_inc/D_00152100.inc"
};

s8 mpeg_odd_field_pictures_message[] = {
#include "data_inc/D_00152138.inc"
};

s8 mpeg_unknown_picture_structure_message[] = {
#include "data_inc/D_00152158.inc"
};

s8 mpeg_small_picture_buffer_message[] = {
#include "data_inc/D_00152198.inc"
};

s8 mpeg_missing_second_field_message[] = {
#include "data_inc/D_001521C8.inc"
};

u32 mpeg_pes_trick_mode_bits[] = {
#include "data_inc/D_00152200.inc"
};

s8 mpeg_pack_header_field_message[] = {
#include "data_inc/D_00152210.inc"
};

s8 mpeg_bdec_error_message[] = {
#include "data_inc/D_00152240.inc"
};

u8 mpeg_error_print_format[] = {
#include "data_inc/D_00152260.inc"
};

s8 D_00152270_0013A7D0[] = {
#include "data_inc/D_00152270_0013A7D0.inc"
};
