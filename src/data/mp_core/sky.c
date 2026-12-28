#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 mp_overlay_sky_packet[] = {
#include "data_inc/D_001A4290.inc"
};

u8 mp_normal_sky_packet[] = {
#include "data_inc/D_001A4300.inc"
};

u8 mp_alternate_sky_packet[] = {
#include "data_inc/D_001A4370.inc"
};

s32 mp_glow_requests[] = {
#include "data_inc/D_00242660.inc"
};
