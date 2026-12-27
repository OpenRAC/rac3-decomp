#include "common.h"
#include "names/levels/level_28.h"
#include "structs/moby.h"

/* localdecomp:start func_L28_004104C0 */
__asm__(".extern D_L28_001DECA0, 16");
__asm__(".extern D_L28_001DEC9C, 16");
extern u8 *moby_table_end_aquatos_sewers;
extern u8 *moby_table_base_aquatos_sewers;

/* from rac2-decomp's func_L08_003289D0 */
s32 moby_count_of_class(s32 a0) {
    struct Moby *p = moby_table_base_aquatos_sewers;
    s32 n = 0;
    for (; p < moby_table_end_aquatos_sewers; p++) {
        if (p != 0 && p->oclass == a0) {
            if (p->state != 0xFE) {
                if (p->state != 0xFD)
                    n++;
            }
        }
    }
    return n;
}
/* localdecomp:end func_L28_004104C0 */
