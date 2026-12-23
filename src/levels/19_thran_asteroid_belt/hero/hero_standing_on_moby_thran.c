#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_004438B0 */
extern u8 hero[];

/* from rac2-decomp's func_L00_00324120, renamed, constants adapted */
s32 hero_standing_on_moby_thran(s32 a0) {
    u8 *b = hero;
    if (*(s32 *)(b + 0x25cc) == 3 || *(s32 *)(b + 0x25c4) == 0x1B) {
        if (*(s32 *)(b + 0x538) != a0)
            goto Lzero;
        return 1;
    }
    if (*(short *)(b + 0x36e) != 0)
        goto Lzero;
    if (*(s32 *)(b + 0x35c) == a0) {
        return 1;
    }
Lzero:
    return 0;
}
/* localdecomp:end func_L19_004438B0 */
