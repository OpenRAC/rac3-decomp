#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 ber_constructed_marker[] = {
#include "data_inc/D_L39_0046F408.inc"
};

s32 days_in_month_by_number[] = {
#include "data_inc/D_L39_0046F414.inc"
};

s32 days_in_month_from_january[] = {
#include "data_inc/D_L39_0046F418.inc"
};

u8 ber_zero_byte[] = {
#include "data_inc/D_L39_0046F448.inc"
};

u8 ber_end_of_contents_bytes[] = {
#include "data_inc/D_L39_0046F450.inc"
};

u8 ber_boolean_true_byte[] = {
#include "data_inc/D_L39_00479A60.inc"
};

u8 ber_boolean_false_byte[] = {
#include "data_inc/D_L39_00479A68.inc"
};

u8 ber_integer_zero_byte[] = {
#include "data_inc/D_L39_00479A98.inc"
};
