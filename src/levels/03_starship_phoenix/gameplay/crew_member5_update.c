#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003B28D0 */
typedef struct CrewMember5Vars {
    /* 0x000 */ char pad[0x128];
    /* 0x128 */ s32 fidget_frames;
    /* 0x12C */ s32 unk_12C;
} CrewMember5Vars;
extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern s32 game_mode_current;
__asm__(".extern D_L03_001D6694, 16");

void crew_member5_attach(struct Moby *);

/* Update for a further ship character: removed on state 0 unless pvars+0x12C or a progress flag
   is set. Plays idle, fidget and gesture animations; hidden in mode 2, otherwise shown outside
   cutscenes and kept attached to its parent. */
void crew_member5_update(struct Moby *moby) {
    CrewMember5Vars *pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        if (pvars->unk_12C != 0 || item_owned_1e_us[0] == 0) {
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
            moby_set_state(moby, 2, -1);
        } else {
            moby_remove(moby);
            return;
        }
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
            pvars->fidget_frames = (rand_int(0x226, 0x352) * 5 + 2) / 6;
        }
        if (timer_tick(&pvars->fidget_frames) != 0) {
            pvars->fidget_frames = (rand_int(0x226, 0x352) * 5 + 2) / 6;
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0x11);
            }
        } else if ((moby->anim_flags & 2) && moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 0x11);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 8);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 8);
        break;
    }
    if (game_mode_current == 2) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
    } else {
        if (game_mode_in_cutscene() == 0) {
            moby->in_view = 1;
            moby->mode_flags &= 0xFFFE;
        }
        crew_member5_attach(moby);
    }
}
/* localdecomp:end func_L03_003B28D0 */
