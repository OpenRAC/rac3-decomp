#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u32 ssl2_cipher_table[] = {
#include "data_inc/D_L39_00464928.inc"
};

u8 ssl2_common_methods[] = {
#include "data_inc/D_L39_00464A68.inc"
};

s32 ssl2_sort_ciphers_once[] = {
#include "data_inc/D_L39_00464AC4.inc"
};

s32 ssl3_client_first_call[] = {
#include "data_inc/D_L39_00465104.inc"
};
