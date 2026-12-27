#include "common.h"
#include "names/us/mp_core.h"
#include "structs/mp_loading_types.h"
#include "structs/globals_gameplay.h"

/* NTSC-U version of func_00296AF8 (src/mp_core/loading/match_screen.c): its fields +0x6A4.. are a word lower than PAL's +0x6A8.. */

void mp_load_transition_scene_us(s32, s32);
extern struct MpMatchLoadingScreen mp_match_loading_screen_us;
extern void mp_select_loading_rows_us(void);
/* localdecomp:start func_U_00296AE8 */

#include "vu0.h"
extern MpTipGameSettings *D_U_002417C0_00296AF8;
__asm__(".extern D_U_002417C0_00296AF8, 16");

/* Mark rows to hide on the match preview. Siege omits the score target and each mode suppresses
   its default rules. */
void mp_select_loading_rows_us(void) {
    MpTipGameSettings *o = D_U_002417C0_00296AF8;
    switch (o->state) {
    case 0: {
        MpPreviewHiddenRows *t;
        *(u8 *)&mp_match_loading_screen_us = 0;
        t = (MpPreviewHiddenRows *)&mp_match_loading_screen_us;
        t->mode = 0;
        t->score = 1;
        t->time = t->time_limit == 0;
        t->unk_04 = o->player_names != 0;
        t->unk_05 = o->unk_188 != 0;
        t->unk_06 = o->nodes != 0;
        t->unk_07 = o->unk_194 != 0;
        t->unk_08 = o->unk_19B == 0;
        t->unk_09 = o->unk_19A == 0;
        t->unk_0A = o->spawn_with_weapons == 0;
        break;
    }
    case 1: {
        MpPreviewHiddenRows *t;
        *(u8 *)&mp_match_loading_screen_us = 0;
        t = (MpPreviewHiddenRows *)&mp_match_loading_screen_us;
        t->mode = 0;
        t->score = 0;
        t->time = t->time_limit == 0;
        t->unk_04 = o->player_names != 0;
        t->unk_05 = o->unk_188 != 0;
        t->unk_06 = o->nodes != 0;
        t->unk_07 = o->unk_194 == 0;
        t->unk_08 = o->unk_19B == 0;
        t->unk_09 = o->unk_19A == 0;
        t->unk_0A = o->spawn_with_weapons == 0;
        break;
    }
    case 2: {
        MpPreviewHiddenRows *t;
        *(u8 *)&mp_match_loading_screen_us = 0;
        t = (MpPreviewHiddenRows *)&mp_match_loading_screen_us;
        t->mode = 0;
        t->score = 0;
        t->time = t->time_limit == 0;
        t->unk_04 = o->player_names != 0;
        t->unk_05 = o->unk_188 != 0;
        t->unk_06 = o->nodes == 0;
        t->unk_07 = o->unk_194 == 0;
        t->unk_08 = o->unk_19B == 0;
        t->unk_09 = o->unk_19A == 0;
        t->unk_0A = o->spawn_with_weapons == 0;
        break;
    }
    }
}
/* localdecomp:end func_U_00296AE8 */
