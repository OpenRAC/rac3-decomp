#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_005C2960 */
typedef struct DiscReadBreakRecord {
    s16 pad0;
    s16 pad2;
    s16 unk_04;
    u8 unk_06;
} DiscReadBreakRecord;
extern DiscReadBreakRecord mp_stream_state[];
extern s32 sound_disc_break(void);

/*
 * Stops a disc read that is still going on and marks it as broken off. If the first record of
 * `mp_stream_state` has a nonzero value at +4, calls `sound_disc_break` and sets the record's byte
 * at +6 to 1. Run by the start-up (`mp_startup`).
 */
void disc_read_break_pending_mp(void)
{
    DiscReadBreakRecord *rec = mp_stream_state;
    if (rec->unk_04 != 0) {
        sound_disc_break();
        rec->unk_06 = 1;
    }
}
/* localdecomp:end func_L39_005C2960 */
