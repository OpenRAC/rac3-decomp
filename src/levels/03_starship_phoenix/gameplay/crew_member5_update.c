#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003B28D0 */
typedef struct CrewMember5Vars { char pad[0x128]; s32 fidget_frames; s32 f12C; } CrewMember5Vars;
typedef struct CrewMember5Moby { char p0[0x20]; u8 k20; char p1[0x10]; u8 k31; char p2[2]; u16 f34; char p3[0x0D]; u8 k43; char p4[0x1C]; u8 k60; char p5[7]; CrewMember5Vars *p68; } CrewMember5Moby;
extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern s32 game_mode_current;
__asm__(".extern D_L03_001D6694, 16");

void crew_member5_attach(CrewMember5Moby *);

/* Update for a further ship character: removed on state 0 unless pvars+0x12C or a progress flag
   is set. Plays idle, fidget and gesture animations; hidden in mode 2, otherwise shown outside
   cutscenes and kept attached to its parent. */
void crew_member5_update(CrewMember5Moby *moby) {
    CrewMember5Vars *pvars = moby->p68;
    switch (moby->k20) {
    case 0:
        if (pvars->f12C != 0 || item_owned_1e_us[0] == 0) {
            if (moby->k43 != 1) moby_anim_blend(moby, 1, 0, 8);
            moby_set_state(moby, 2, -1);
        } else {
            moby_remove(moby);
            return;
        }
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (moby->k43 != 1) moby_anim_blend(moby, 1, 0, 8);
            pvars->fidget_frames = (rand_int(0x226, 0x352) * 5 + 2) / 6;
        }
        if (timer_tick(&pvars->fidget_frames) != 0) {
            pvars->fidget_frames = (rand_int(0x226, 0x352) * 5 + 2) / 6;
            if (moby->k43 != 2) {
                moby_anim_blend(moby, 2, 0, 0x11);
            }
        } else if ((moby->k60 & 2) && moby->k43 != 1) {
            moby_anim_blend(moby, 1, 0, 0x11);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0 && moby->k43 != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0 && moby->k43 != 4) {
            moby_anim_blend(moby, 4, 0, 8);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0 && moby->k43 != 5) moby_anim_blend(moby, 5, 0, 8);
        break;
    }
    if (game_mode_current == 2) {
        moby->k31 = 0;
        moby->f34 |= 1;
    } else {
        if (game_mode_in_cutscene() == 0) {
            moby->k31 = 1;
            moby->f34 &= 0xFFFE;
        }
        crew_member5_attach(moby);
    }
}
/* localdecomp:end func_L03_003B28D0 */
