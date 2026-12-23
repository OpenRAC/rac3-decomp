#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00433098 */
__asm__(".extern D_001D4CEC_sda, 4");
__asm__(".extern D_L01_001D4CEC, 16");
extern s32 D_001D4CEC_sda;
extern s32 save_screen_flags_veldin;
/* Writes `save_screen_flags_veldin` with bit 0x20 added to `save_screen_flags`. */
void save_screen_set_flag_20(void) {
    D_001D4CEC_sda = save_screen_flags_veldin | 0x20;
}
/* localdecomp:end func_L01_00433098 */
