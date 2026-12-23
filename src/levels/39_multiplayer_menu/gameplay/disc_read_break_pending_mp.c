#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_005C2960 */
/*
 * If the first record of `mp_stream_state` has a nonzero value at +4, calls `sound_disc_break` and sets the
 * record's byte at +6 to 1. Run by the start-up (`mp_startup`).
 */
typedef struct DiscReadBreakRecord {
    s16 pad0;
    s16 pad2;
    s16 f4;
    u8 f6;
} DiscReadBreakRecord;
extern DiscReadBreakRecord mp_stream_state[];
extern s32 sound_disc_break(void);

void disc_read_break_pending_mp(void)
{
    DiscReadBreakRecord *rec = mp_stream_state;
    if (rec->f4 != 0) {
        sound_disc_break();
        rec->f6 = 1;
    }
}
/* localdecomp:end func_L39_005C2960 */
