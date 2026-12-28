#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u32 i5bootn_data_start[] = {
#include "data_inc/i5bootn_data_start.inc"
};

u8 i5bootn_rodata_start[] = {
#include "data_inc/i5bootn_rodata_start.inc"
};

u32 i5bootn_divdi3_clz_table[] = {
#include "data_inc/D_00805C58.inc"
};

u32 i5bootn_moddi3_clz_table[] = {
#include "data_inc/D_00805D58.inc"
};

u32 i5bootn_udivdi3_clz_table[] = {
#include "data_inc/D_00805E58.inc"
};

u32 i5bootn_umoddi3_clz_table[] = {
#include "data_inc/D_00805F58.inc"
};
