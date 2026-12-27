#include "common.h"
#include "names/levels/data_08.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003A3BD8 */
extern s16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L08_001DF21C, 16");
extern s32 moby_group_last_index;

typedef struct {
    /* 0x000 */ u8 pad_00[0x314];
    /* 0x314 */ s32 unk_314;
} VarsView;


/* Sets the word at pvars +0x314 on every moby of this moby's group that has the same class. Does
   nothing for a moby without a group (+0x21 is 0xFF). */
void func_L08_003A3BD8(struct Moby *moby) {
    s16 *member_list;
    struct Moby *member;

    if (moby->group == 0xFF) {
        return;
    }
    member_list = moby_group_member_lists[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && member_list != 0 && (member_list[-1] >= 0 || member_list == moby_group_member_lists[moby->group])) {
        member = moby_array + ((*(u16 *)member_list & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        member_list++;
        if (member->oclass == moby->oclass) {
            ((VarsView *)member->pvar)->unk_314 = 1;
        }
    }
}
/* localdecomp:end func_L08_003A3BD8 */
