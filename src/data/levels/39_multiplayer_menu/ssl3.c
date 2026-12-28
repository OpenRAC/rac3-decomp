#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u32 ssl3_cipher_table[] = {
#include "data_inc/D_L39_00464AD0.inc"
};

s32 ssl3_sort_ciphers_once[] = {
#include "data_inc/D_L39_004650FC.inc"
};

u8 ssl3_mac_pad_one[] = {
#include "data_inc/D_L39_0046D3C0.inc"
};

u8 ssl3_mac_pad_two[] = {
#include "data_inc/D_L39_0046D3F0.inc"
};

u32 ssl3_master_secret_prefixes[] = {
#include "data_inc/D_L39_0046D420.inc"
};

u8 ssl3_common_methods[] = {
#include "data_inc/D_L39_004650A0.inc"
};

u8 ssl_fatal_alert_format[] = {
#include "data_inc/D_L39_00475C40.inc"
};

u8 ssl_fatal_alert_prefix[] = {
#include "data_inc/D_L39_00475C48.inc"
};
