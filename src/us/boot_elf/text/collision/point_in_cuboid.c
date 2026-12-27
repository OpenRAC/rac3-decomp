#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/collision_types.h"
#include "structs/system_types.h"

/*
 * NTSC-U version of `front_end_combo_cooldown_start` in src/boot_elf/text/text/text_variant_id.c:
 * (boot_elf): 8 -> 10.
 */

extern s32 boot_demo_combo_cooldown_us;
/* localdecomp:start func_U_003824B8 */

/* Starts the demo's button combination cooldown (10 frames). */
void boot_demo_combo_cooldown_start_us(void) { boot_demo_combo_cooldown_us = 10; }
/* localdecomp:end func_U_003824B8 */
