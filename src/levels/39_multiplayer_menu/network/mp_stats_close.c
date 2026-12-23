#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006C5B30 */
extern void mp_menu_close(void *);
extern void mp_stats_close(void *);

extern s32 mp_menu_slot_pop();
/* mp_stats_close: (screen) Pop the GUI slot and close the Stats widgets. */
void mp_stats_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006C5B30 */

/* localdecomp:start func_L39_006C5B60 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 pad[2];
} MpStatDefinition;

typedef struct {
    u8 pad[0xB8];
    void (*setEditText)(void *, void *);
} StatsWidgetMethods;

typedef struct {
    u8 pad[0x60];
    StatsWidgetMethods *methods;
} StatsWidget;

extern MpStatDefinition mp_stats_definitions[][25];
extern u8 mp_stats_single_rank_format[];
extern u8 mp_stats_rank_range_format[];
extern u8 mp_stats_empty_text[];
extern char mp_stats_range_text[256] __attribute__((section(".sdata")));
extern void *text_get(s32);
extern s32 mp_sprintf(char *, char *, ...);

/* mp_stats_set_heading: (screen) Read the stat id and title for the current tab and choice.
 * Label the rank range and clear the local score and rank. */
void mp_stats_set_heading(u8 *screen) {
    *(u8 *)(screen + 0xBB0) = *(s32 *)(screen + 0xD4C) == 1;
    (*(StatsWidget **)(screen + 0x130))->methods->setEditText(*(StatsWidget **)(screen + 0x130), text_get(mp_stats_definitions[*(s32 *)(screen + 0xD4C)][*(s32 *)(screen + 0xB64)].f4));
    if (*(s32 *)(screen + 0xBA8) == 1) {
        mp_sprintf(mp_stats_range_text, (char *)mp_stats_single_rank_format, text_get(0x190A));
    } else {
        mp_sprintf(mp_stats_range_text, (char *)mp_stats_rank_range_format, text_get(0x190B),
                      *(s32 *)(screen + 0xBA8), *(s32 *)(screen + 0xBA8) + *(s32 *)(screen + 0x2B8) - 1);
    }
    (*(StatsWidget **)(screen + 0x140))->methods->setEditText(*(StatsWidget **)(screen + 0x140), mp_stats_range_text);
    (*(StatsWidget **)(screen + 0x148))->methods->setEditText(*(StatsWidget **)(screen + 0x148), mp_stats_empty_text);
    (*(StatsWidget **)(screen + 0x144))->methods->setEditText(*(StatsWidget **)(screen + 0x144), mp_stats_empty_text);
    *(s32 *)(screen + 0xBA4) = mp_stats_definitions[*(s32 *)(screen + 0xD4C)][*(s32 *)(screen + 0xB64)].f0;
}
/* localdecomp:end func_L39_006C5B60 */
