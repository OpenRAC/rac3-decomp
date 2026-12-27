#include "common.h"
#include "names/levels/data_22.h"
#include "names/levels/level_22.h"
#include "structs/moby.h"

/* localdecomp:start func_L22_003B6C58 */
extern s16 *moby_group_lists_mylon[];
extern u8 *moby_array;
__asm__(".extern D_L22_001DFD9C, 16");
extern s32 moby_group_last_index;

typedef struct {
    /* 0x000 */ u8 pad_00[0x45C];
    /* 0x45C */ s32 unk_45C;
} MobyGroupFlagSameClassMylonVars;


/* Walks the moby group named by byte +0x21 and sets the word at pvars +0x45C to 1 on every
   member of the same class as this moby. */
void moby_group_flag_same_class_mylon(struct Moby *moby) {
    s16 *member_ref;
    struct Moby *member;

    if (moby->group == 0xFF) {
        return;
    }
    member_ref = moby_group_lists_mylon[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && member_ref != 0 && (member_ref[-1] >= 0 || member_ref == moby_group_lists_mylon[moby->group])) {
        member = moby_array + ((*(u16 *)member_ref & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        member_ref++;
        if (member->oclass == moby->oclass) {
            ((MobyGroupFlagSameClassMylonVars *)member->pvar)->unk_45C = 1;
        }
    }
}
/* localdecomp:end func_L22_003B6C58 */
