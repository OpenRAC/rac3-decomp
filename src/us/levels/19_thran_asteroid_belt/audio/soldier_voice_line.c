#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/audio_types.h"
#include "structs/stream.h"
/* localdecomp:start func_L19_003ADEF0 */
extern StreamState sound_stream_state_us;
extern s32 soldier_pain_line_frame_us;
extern s32 soldier_combat_line_frame_us;
extern s32 soldier_pain_line_index_us;
extern s32 soldier_combat_line_index_us;
__asm__(".extern D_L19_001E1970, 16");
extern s32 soldier_combat_line_order_us;
extern s32 frame_counter_thran_us;
extern s32 D_L19_001DED64;
extern s32 rand_below_us(s32);
extern void stream_voice_request_us(s32, struct Moby *);

/* Plays a soldier's voice line unless the voice stream is busy: mode 0 alternates its two lines
   (at most every 1200 frames), mode 2 cycles through the five shuffled ones (every 600 frames),
   mode 1 plays nothing. */
void soldier_voice_line_us(struct Moby *obj, s32 mode) {
    SoldierVoicePvars *p = obj->pvar;
    s32 sel;

    if (sound_stream_state_us.channels[1].handle != 0)
        return;
    if (sound_stream_state_us.voice_request != -1)
        return;
    if (sound_stream_state_us.channels[2].handle != 0)
        return;
    sel = -1;
    if (mode == 0 && rand_below_us(2) == 0 && soldier_pain_line_frame_us + 1200 < frame_counter_thran_us) {
        sel = p->a[soldier_pain_line_index_us];
        soldier_pain_line_index_us = soldier_pain_line_index_us + 1;
        if (soldier_pain_line_index_us >= 2)
            soldier_pain_line_index_us = 0;
        soldier_pain_line_frame_us = frame_counter_thran_us;
    } else if (mode == 1) {
    } else if (mode == 2) {
        if (rand_below_us(2) == 0 && soldier_combat_line_frame_us + 600 < frame_counter_thran_us) {
            sel = (&soldier_combat_line_order_us)[soldier_combat_line_index_us++];
            if (soldier_combat_line_index_us >= 5)
                soldier_combat_line_index_us = 0;
            soldier_combat_line_frame_us = frame_counter_thran_us;
        }
    }
    if (sel != -1) {
        stream_voice_request_us(sel + 2000, obj);
        D_L19_001DED64 = 1;
    }
}
/* localdecomp:end func_L19_003ADEF0 */
