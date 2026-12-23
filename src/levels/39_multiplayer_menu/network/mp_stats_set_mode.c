#include "common.h"
#include "names/levels/level_39.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C69B8 */
/* mp_stats_set_mode: (screen, mode) Store the entry mode supplied by the calling menu. */
void mp_stats_set_mode(void *screen, s32 mode) {
    *(s32 *)((u8 *)screen + 0x2A8) = mode;
}
/* localdecomp:end func_L39_006C69B8 */
