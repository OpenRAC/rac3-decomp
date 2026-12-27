#include "common.h"
#include "names/levels/level_39.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2A8];
    /* 0x2A8 */ s32 mode;
} MpStatsSetModeScreen;


/* localdecomp:start func_L39_006C69B8 */
/* Store the entry mode supplied by the calling menu. */
void mp_stats_set_mode(MpStatsSetModeScreen *screen, s32 mode) {
    screen->mode = mode;
}
/* localdecomp:end func_L39_006C69B8 */
