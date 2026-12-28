#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u32 peer_codec_start_tick[] = {
#include "data_inc/D_001A30C4.inc"
};

u32 peer_raw_handle_counter[] = {
#include "data_inc/D_001A30C8.inc"
};

u32 peer_random_state[] = {
#include "data_inc/D_001A30CC.inc"
};

u32 peer_clock_base[] = {
#include "data_inc/D_001A30D4.inc"
};
