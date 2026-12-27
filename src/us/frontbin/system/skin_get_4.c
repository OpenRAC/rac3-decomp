#include "common.h"
#include "names/us/frontbin.h"
#include "structs/collision_types.h"
#include "structs/system_types.h"

/*
 * NTSC-U version of `front_end_combo_cooldown_start` in src/frontbin/system/skin_get.c:
 * (frontbin): 8 -> 10.
 */

extern s32 boot_demo_combo_cooldown_us;
/* localdecomp:start func_U_0037E060 */

/* Clears the demo's button combination cooldown. */
void boot_demo_combo_cooldown_reset_us(void) { boot_demo_combo_cooldown_us = 10; }
/* localdecomp:end func_U_0037E060 */
