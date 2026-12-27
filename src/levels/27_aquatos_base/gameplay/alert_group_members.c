#include "common.h"
#include "names/levels/data_27.h"
#include "names/levels/level_27.h"
#include "structs/moby.h"

/* localdecomp:start func_L27_0039EF90 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L27_001DED1C, 16");
extern s32 moby_group_count_aquatos;

typedef struct {
    /* 0x000 */ u8 pad_00[0x45C];
    /* 0x45C */ s32 unk_45C;
} AlertGroupMembersVars;


/* Sets the flag at pvars+0x45C of every moby of the same class in this moby's group (probably an
   alert passed to the whole group). */
void alert_group_members(struct Moby *moby) {
    u16 *member;
    struct Moby *other;
    if (moby->group == 0xFF)
        return;
    member = moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_count_aquatos && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other->oclass == moby->oclass)
            ((AlertGroupMembersVars *)other->pvar)->unk_45C = 1;
        member++;
    }
}
/* localdecomp:end func_L27_0039EF90 */
