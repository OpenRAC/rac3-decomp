#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 gs_gparam[] = {
#include "data_inc/D_001414D0.inc"
};

u32 gs_path3_unmask_packet[] = {
#include "data_inc/D_001414E0.inc"
};

s8 sce_gs_disp_env_mode_error[] = {
#include "data_inc/D_00151550.inc"
};

s8 gs_put_draw_env_timeout_message[] = {
#include "data_inc/D_00151588.inc"
};

s8 gs_load_image_too_big_message[] = {
#include "data_inc/D_001515C0.inc"
};

s8 gs_load_image_timeout_message[] = {
#include "data_inc/D_001516E0.inc"
};

s8 gs_store_image_dma_timeout_message[] = {
#include "data_inc/D_00151720.inc"
};

s8 gs_store_image_gs_timeout_message[] = {
#include "data_inc/D_00151758.inc"
};

s8 gs_store_image_fifo_dma_timeout_message[] = {
#include "data_inc/D_00151788.inc"
};

s8 gs_store_image_vif1_data_message[] = {
#include "data_inc/D_001517C8.inc"
};
