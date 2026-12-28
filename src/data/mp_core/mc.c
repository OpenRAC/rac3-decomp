#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s32 mp_card_pending_command[] = {
#include "data_inc/D_001A1838.inc"
};

s32 mp_card_lock[] = {
#include "data_inc/D_001A183C.inc"
};

s32 mp_card_completion[] = {
#include "data_inc/D_001A1840.inc"
};

s8 mp_card_lock_option[] = {
#include "data_inc/D_001B6130.inc"
};

s8 mp_card_completion_option[] = {
#include "data_inc/D_001B6140.inc"
};

s8 mp_card_bind_message[] = {
#include "data_inc/D_001B6158.inc"
};

s8 mp_card_first_version_message[] = {
#include "data_inc/D_001B6170.inc"
};

s8 mp_card_second_version_message[] = {
#include "data_inc/D_001B6198.inc"
};
