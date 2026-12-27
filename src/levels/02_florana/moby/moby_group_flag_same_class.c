#include "common.h"
#include "names/levels/level_02.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "names/variants/levels/02_florana/moby/moby_group_flag_same_class.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_003A5138 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 moby_group_total;

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
} MobyGroupFlagSameClassVars;


/* Walks the moby's group (byte +0x21, 0xFF for none) and, for each member of the same class,
   sets the word at pvars +0x2D8 to 1. */
void moby_group_flag_same_class(struct Moby *moby) {
    u16 *member;
    struct Moby *other;
    if (moby->group == 0xFF) {
        return;
    }
    member = moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) {
            break;
        }
        if (other->oclass == moby->oclass) {
            ((MobyGroupFlagSameClassVars *)other->pvar)->unk_2D8 = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L02_003A5138 */
