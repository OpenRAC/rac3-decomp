#include "common.h"
#include "names/boot_elf.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/particles_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void front_scene_moby_setup_mode_bits();
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
u8 scene_update(void);

/* localdecomp:start func_003BF498 */
extern s32 D_001D4B60[];
extern u8 skin_get(void);
/* Sets up one moby of a newly started scene: sets mode bit 2, and also bit 1 on class 0x50A when
   the armor is number 4 or `skin_get` returns a positive value. */
void front_scene_moby_setup_mode_bits(struct Moby *moby) {
    if (moby->oclass == 0x50A) {
        if (D_001D4B60[0] == 4 || ((s32 (*)(void))skin_get)() > 0) {
            moby->mode_flags |= 1;
        }
    }
    moby->mode_flags |= 2;
}
/* localdecomp:end func_003BF498 */
