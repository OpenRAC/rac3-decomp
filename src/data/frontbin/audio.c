#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s16 ship_body_classes[] = {
#include "data_inc/D_001D5BB0.inc"
};

s16 ship_single_part_class[] = {
#include "data_inc/D_001D5BB6.inc"
};

s16 ship_first_pair_class[] = {
#include "data_inc/D_001D5BB8.inc"
};

s16 ship_second_pair_class[] = {
#include "data_inc/D_001D5BBA.inc"
};

s16 ship_third_pair_class[] = {
#include "data_inc/D_001D5BBC.inc"
};

u32 stream_voice_sound_def[] = {
#include "data_inc/D_001D6DC0.inc"
};

s32 stream_voice_requests_blocked[] = {
#include "data_inc/D_001D6DE8_003A2B68.inc"
};

s32 sound_stop_timeout[] = {
#include "data_inc/D_001D6E1C.inc"
};

u32 transition_sound_bank_count[] = {
#include "data_inc/D_001D8CE0.inc"
};

s32 transition_message_block_table[] = {
#include "data_inc/D_0037FFE8.inc"
};
