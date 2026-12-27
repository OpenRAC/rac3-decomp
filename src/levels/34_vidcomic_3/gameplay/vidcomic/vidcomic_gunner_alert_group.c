#include "common.h"
#include "names/levels/level_34.h"
#include "structs/moby.h"

/* localdecomp:start func_L34_003509D8 */
extern u16 *vidcomic_moby_group_lists_l34[];
extern u8 *vidcomic_moby_table_base_l34;
__asm__(".extern D_L34_001DF79C, 16");
extern s32 D_001DF7D8_sda;

typedef struct {
    /* 0x000 */ u8 pad_00[0x270];
    /* 0x270 */ s32 unk_270;
} VidcomicGunnerAlertGroupVars;


/* Sets the triggered word (pvars+0x270) on every member of the moby's group that has the same
   class. */
void vidcomic_gunner_alert_group(struct Moby *moby) {
    u16 *member_index;
    struct Moby *member;
    if (moby->group == 0xFF)
        return;
    member_index = vidcomic_moby_group_lists_l34[moby->group];
    while (moby->group != 0xFF && moby->group <= D_001DF7D8_sda && member_index != 0 &&
           ((s16)member_index[-1] >= 0 || member_index == vidcomic_moby_group_lists_l34[moby->group])) {
        member = vidcomic_moby_table_base_l34 + ((*member_index & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (member->oclass == moby->oclass)
            ((VidcomicGunnerAlertGroupVars *)member->pvar)->unk_270 = 1;
        member_index++;
    }
}
/* localdecomp:end func_L34_003509D8 */
