#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s32 mp_dma_channels[] = {
#include "data_inc/D_001A1800.inc"
};

s8 mp_dma_stall_message[] = {
#include "data_inc/D_001B60C0.inc"
};

s32 mp_dma_reset_mask[] = {
#include "data_inc/D_001B60D8.inc"
};

u8 mp_dma_stall_sources[] = {
#include "data_inc/D_001B6100.inc"
};

u8 mp_dma_stall_destinations[] = {
#include "data_inc/D_001B6110.inc"
};

u8 mp_dma_fifo_drains[] = {
#include "data_inc/D_001B6120.inc"
};
