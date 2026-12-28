#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s32 mc_pending_command[] = {
#include "data_inc/D_00141538.inc"
};

s32 mc_command_semaphore[] = {
#include "data_inc/D_0014153C.inc"
};

s32 mc_completion_semaphore[] = {
#include "data_inc/D_00141540.inc"
};

s8 mc_command_semaphore_name[] = {
#include "data_inc/D_00151960.inc"
};

s8 mc_completion_semaphore_name[] = {
#include "data_inc/D_00151970.inc"
};

s8 mc_bind_error_message[] = {
#include "data_inc/D_00151988.inc"
};

s8 mc_old_mcserv_message[] = {
#include "data_inc/D_001519A0.inc"
};

s8 mc_old_mcman_message[] = {
#include "data_inc/D_001519C8.inc"
};

s8 mpeg_intra_skipped_mb_message[] = {
#include "data_inc/D_00151D18.inc"
};

s8 mpeg_skip_picture_message[] = {
#include "data_inc/D_00151D30.inc"
};

s8 mpeg_too_many_macroblocks_message[] = {
#include "data_inc/D_00151D50.inc"
};

s8 mpeg_invalid_mb_type_message[] = {
#include "data_inc/D_00151DA0.inc"
};

s8 mpeg_invalid_mb_increment_message[] = {
#include "data_inc/D_00151DC0.inc"
};
