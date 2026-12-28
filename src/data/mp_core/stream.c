#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 mp_previous_stream_slot[] = {
#include "data_inc/D_002410C1.inc"
};

u8 mp_hidden_word_spare_slot_us[] = {
#include "data_inc/D_U_00241241.inc"
};

f32 mp_primary_stream_gain[] = {
#include "data_inc/D_002424C8.inc"
};

f32 mp_secondary_stream_gain[] = {
#include "data_inc/D_002424CC.inc"
};

s32 mp_first_music_pair[] = {
#include "data_inc/D_00242500.inc"
};

s32 mp_music_pair_count[] = {
#include "data_inc/D_00242504.inc"
};

f32 mp_stream_volume_primary_us[] = {
#include "data_inc/D_U_00242648.inc"
};

f32 mp_stream_volume_secondary_us[] = {
#include "data_inc/D_U_0024264C.inc"
};

s32 mp_stopping_streams[] = {
#include "data_inc/D_002424D0.inc"
};

s32 mp_object_stream_definition[] = {
#include "data_inc/D_002424D8.inc"
};

s32 mp_music_first_track_us[] = {
#include "data_inc/D_U_00242680.inc"
};

s32 mp_music_track_count_us[] = {
#include "data_inc/D_U_00242684.inc"
};
