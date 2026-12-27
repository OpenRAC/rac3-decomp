#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00432F38 */
extern u32 D_001D4CEC_sda;
extern u32 save_screen_flags_veldin;
__asm__(".extern D_L01_001D4CEC, 16");
/* Writes `save_screen_flags_veldin` with bit 0x2000 added to `save_screen_flags`. */
void save_screen_flags_set_2000(void) {
    D_001D4CEC_sda = save_screen_flags_veldin | 0x2000;
}
/* localdecomp:end func_L01_00432F38 */

/* localdecomp:start func_L01_00432F50 */
extern u8 D_L01_001DFF20;

/* Returns the byte at D_L01_001DFF20. */
u8 func_L01_00432F50(void) {
    return D_L01_001DFF20;
}
/* localdecomp:end func_L01_00432F50 */
