#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_00411778 */
extern s16 D_001A4DEE[];
extern s32 phoenix_scene_frame[];

/* On the sequence frame matching arg0, stores the length of the span to arg1 in D_001A4DEE. Both
   times are 60 Hz frames converted to 50 Hz. */
void sequence_span_set_at_frame(s32 start, s32 end) {
    if (phoenix_scene_frame[0] == ((s32) ((start * 5) + 2) / 6)) {
        D_001A4DEE[0] = (s16) ((s32) (((end - start) * 5) + 2) / 6);
    }
}
/* localdecomp:end func_L03_00411778 */
