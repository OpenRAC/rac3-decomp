#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[4];
    s16 active;
    u8 flag;
    u8 pad7[2];
} DiscReadBreakRecord;

/* localdecomp:start func_L39_005C0918 */
extern DiscReadBreakRecord mp_stream_state_us;
extern s32 sound_disc_break_us(void);

/* Calls `sound_disc_break_us` and sets a flag byte to 1 when the global record's active field is non-zero. */
void disc_read_break_pending_mp_us(void) {
    if (mp_stream_state_us.active != 0) {
        sound_disc_break_us();
        mp_stream_state_us.flag = 1;
    }
}
/* localdecomp:end func_L39_005C0918 */
