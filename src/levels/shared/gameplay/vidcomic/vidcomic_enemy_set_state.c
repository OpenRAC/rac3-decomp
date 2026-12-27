#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"


/* localdecomp:start func_L30_003A2C68 */
extern s32 vidcomic_enemy_anim_blend_ticks;
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/*
 * Puts the vid-comic enemy into a state and blends in that state's animation unless it is already
 * playing; states 0x42, 4, 5 and 7 also set the word to 1.0.
 */
void vidcomic_enemy_set_state(struct Moby *moby, s32 state) {
    struct VidcomicEnemyBytes *bytes = (struct VidcomicEnemyBytes *)moby;

    moby_set_state(moby, state, -1);
    switch (bytes->state) {
    case 1:
        if (bytes->unk_43 == 1) {
            return;
        }
        moby_anim_blend(moby, 1, 0, (vidcomic_enemy_anim_blend_ticks * 5 + 2) / 6);
        return;
    case 66:
        if (bytes->unk_43 != 5) {
            moby_anim_blend(moby, 5, 0, (vidcomic_enemy_anim_blend_ticks * 5 + 2) / 6);
        }
        bytes->unk_48 = 1.0f;
        return;
    case 2:
    case 3:
        if (bytes->unk_43 == 3) {
            return;
        }
        moby_anim_blend(moby, 3, 0, (vidcomic_enemy_anim_blend_ticks * 5 + 2) / 6);
        return;
    case 4:
        if (bytes->unk_43 != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        bytes->unk_48 = 1.0f;
        return;
    case 5:
        if (bytes->unk_43 != 4) {
            moby_anim_blend(moby, 4, 0, (vidcomic_enemy_anim_blend_ticks * 5 + 2) / 6);
        }
        bytes->unk_48 = 1.0f;
        return;
    case 6:
        if (bytes->unk_43 == 5) {
            return;
        }
        moby_anim_blend(moby, 5, 0, 2);
        return;
    case 7:
        if (bytes->unk_43 != 2) {
            moby_anim_blend(moby, 2, 0, (vidcomic_enemy_anim_blend_ticks * 5 + 2) / 6);
        }
        bytes->unk_48 = 1.0f;
        return;
    case 0:
        break;
    }
}
/* localdecomp:end func_L30_003A2C68 */
