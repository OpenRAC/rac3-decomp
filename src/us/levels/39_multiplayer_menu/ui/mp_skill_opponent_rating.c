#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006E05C0 (src/levels/39_multiplayer_menu/L39_006E0298.c) */
#include "vu0.h"

/* localdecomp:start func_L39_006DDA60 */
typedef struct {
    s32 ids[8];
    f32 a[8];
    f32 b[8];
    char pad60[0x8C - 0x60];
    s32 count;
    char pad90[0xA4 - 0x90];
} S_006E05C0_Ent;
typedef struct {
    s32 sel[0x1C8 / 4];
    S_006E05C0_Ent ent[8];
} OpponentRatingRecord6;
extern OpponentRatingRecord6 mp_results_team_view_us;
extern f32 net_rating_settings_us[];

/* Returns a weighted average of the stored values of the 8 entries, skipping the entry selected by
 * arg0, with each weight taken from global constants minus the entry's second value. */
f32 mp_skill_opponent_rating_us(s32 arg0) {
    s32 skip = mp_results_team_view_us.sel[arg0];
    f32 num = 0.0f;
    f32 den = num;
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 j;
        if (skip != i) {
            for (j = 0; j < *(&mp_results_team_view_us.ent[i].count); j++) {
                f32 w = net_rating_settings_us[0xDC / 4] - (mp_results_team_view_us.ent + i)->b[j] + net_rating_settings_us[0xE4 / 4];
                num += mp_results_team_view_us.ent[i].a[j] * w;
                den += w;
            }
        }
    }
    return num / den;
}
/* localdecomp:end func_L39_006DDA60 */
