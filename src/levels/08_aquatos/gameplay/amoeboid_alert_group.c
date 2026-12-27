#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003A7A50 */
extern u16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L08_001DF258, 4");
extern s32 moby_group_last_index;
extern void alert_group_e81e0(s32, s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
} AmoeboidAlertGroupVars;


/* Writes 0 to byte +0xBC of the moby's group, then sets the alert word (pvars +0x2D8) on every
   member of the same class. Does nothing for a moby without a group. */
void amoeboid_alert_group(struct Moby *moby)
{
    u16 *member_list;
    struct Moby *member;
    if (moby->group == 0xFF)
        return;
    alert_group_e81e0(moby->group, 0);
    member_list = moby_group_member_lists[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && member_list != 0 &&
           ((member_list != 0 && (s16)member_list[-1] >= 0) || member_list == moby_group_member_lists[moby->group])) {
        member = moby_array + ((*member_list & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (member->oclass == moby->oclass)
            ((AmoeboidAlertGroupVars *)member->pvar)->unk_2D8 = 1;
        member_list++;
    }
}
/* localdecomp:end func_L08_003A7A50 */
