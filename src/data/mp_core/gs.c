#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 mp_gs_parameters[] = {
#include "data_inc/D_001A17D0.inc"
};

u32 mp_gs_read_restore_packet[] = {
#include "data_inc/D_001A17E0.inc"
};

u8 mp_gs_version_path[] = {
#include "data_inc/D_001B5D10.inc"
};

s8 mp_gs_display_mode_error[] = {
#include "data_inc/D_001B5D20.inc"
};

s8 mp_gs_draw_timeout[] = {
#include "data_inc/D_001B5D58.inc"
};

s8 mp_gs_image_too_large[] = {
#include "data_inc/D_001B5D90.inc"
};

s8 mp_gs_upload_timeout[] = {
#include "data_inc/D_001B5EB0.inc"
};

s8 mp_gs_vif_timeout[] = {
#include "data_inc/D_001B5EF0.inc"
};

s8 mp_gs_finish_timeout[] = {
#include "data_inc/D_001B5F28.inc"
};

s8 mp_gs_read_dma_timeout[] = {
#include "data_inc/D_001B5F58.inc"
};

s8 mp_gs_read_fifo_timeout[] = {
#include "data_inc/D_001B5F98.inc"
};
