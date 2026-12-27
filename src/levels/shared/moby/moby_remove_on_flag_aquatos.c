#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003BAB88 */
__asm__(".extern D_001D545C, 16");
extern s32 level_current;
extern s32 D_00142C34[];
extern void moby_remove(void *);

/* Removes the moby on level 8 once bit 0x200000 of the word at D_00142C34 is set. */
void moby_remove_on_flag_aquatos(struct Moby *moby) {
    if (level_current == 8 && (D_00142C34[0] & 0x200000) != 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L08_003BAB88 */
