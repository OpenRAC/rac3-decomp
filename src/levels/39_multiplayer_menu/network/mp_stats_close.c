#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006C5B30 */
extern void mp_menu_close(void *);
extern void mp_stats_close(void *);

extern s32 mp_menu_slot_pop();
extern u8 font_color_codes_locked;
__asm__(".extern font_color_codes_locked, 16");
/* Pop the GUI slot and close the Stats widgets. */
void mp_stats_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
#ifdef VERSION_ASIA
    font_color_codes_locked = 0;
#endif
}
/* localdecomp:end func_L39_006C5B30 */

/* localdecomp:start func_L39_006C5B60 */


extern struct MpStatsDefinitions mp_stats_definitions[][25];
extern u8 mp_stats_single_rank_format[];
extern u8 mp_stats_rank_range_format[];
extern u8 mp_stats_empty_text[];
extern char mp_stats_range_text[256] __attribute__((section(".sdata")));
extern void *text_get(s32);
extern s32 mp_sprintf(char *, char *, ...);

/*
 * Read the stat id and title for the current tab and choice. Label the rank range and clear the
 * local score and rank.
 */
void mp_stats_set_heading(struct MpStatsSetScreen *screen) {
    screen->unk_BB0 = screen->unk_D4C == 1;
    ((struct MpWidget *)screen->unk_130)->vtable->set_text(screen->unk_130, text_get(mp_stats_definitions[screen->unk_D4C][screen->unk_B64].text_id));
    if (screen->unk_BA8 == 1) {
        mp_sprintf(mp_stats_range_text, mp_stats_single_rank_format, text_get(0x190A));
    } else {
        mp_sprintf(mp_stats_range_text, mp_stats_rank_range_format, text_get(0x190B),
                      screen->unk_BA8, screen->unk_BA8 + screen->unk_2B8 - 1);
    }
    ((struct MpWidget *)screen->unk_140)->vtable->set_text(screen->unk_140, mp_stats_range_text);
    ((struct MpWidget *)screen->unk_148)->vtable->set_text(screen->unk_148, mp_stats_empty_text);
    ((struct MpWidget *)screen->unk_144)->vtable->set_text(screen->unk_144, mp_stats_empty_text);
    screen->unk_BA4 = mp_stats_definitions[screen->unk_D4C][screen->unk_B64].stat_id;
}
/* localdecomp:end func_L39_006C5B60 */
