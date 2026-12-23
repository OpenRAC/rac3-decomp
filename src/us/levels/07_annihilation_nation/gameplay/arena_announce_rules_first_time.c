#include "common.h"
#include "names/us/levels/level_07.h"

/* localdecomp:start func_L07_003349B0 */
typedef struct {
    u8 pad[0xC];
    u8 f0C;
    u8 pad2[3];
} Ent_002B0D40;

extern Ent_002B0D40 D_L07_002B0D40_003349B0[];
extern u8 *arena_objective_get(s32, s32);
extern s32 sound_stream_queue_add(s32, u8 *, s32, s32);
extern s32 func_0037E208(s32, s32);

/* Picks and starts a sound or speech entry (`sound_stream_queue_add` with a 0x78 argument) for the moby:
 * id 0x3A if its table entry's flag is set, otherwise 0x2B, 0x36, 0x2D or 0x2F by what the
 * looked-up record has set, else a random id 0x27-0x29. */
void arena_announce_rules_first_time_us(u8 *a0) {
    u8 *s = *(u8 **)(a0 + 0x68);
    u8 idx = s[0x9E];
    u8 *r;
    s32 done = 0;

    if (((Ent_002B0D40 *)((u8 *)D_L07_002B0D40_003349B0 + (idx << 4)))->f0C == 0) {
        r = arena_objective_get(idx, s[0x9F]);
        if (*(s32 *)(r + 4) != -1) {
            sound_stream_queue_add(0x2B, a0, 0, 0x78);
            done = 1;
        }
        if (done == 0) {
            if (r[2] != 0) {
                sound_stream_queue_add(0x36, a0, 0, 0x78);
                done = 1;
            }
        }
        if (done == 0) {
            if (*(s32 *)(r + 8) != -1) {
                sound_stream_queue_add(0x2D, a0, 0, 0x78);
                done = 1;
            }
        }
        if (done == 0) {
            if (r[3] != 0) {
                sound_stream_queue_add(0x2F, a0, 0, 0x78);
                done = 1;
            }
        }
    } else {
        sound_stream_queue_add(0x3A, a0, 0, 0x78);
        done = 1;
    }
    if (done == 0) {
        sound_stream_queue_add(func_0037E208(0x27, 0x29) & 0xFF, a0, 0, 0x78);
    }
}
/* localdecomp:end func_L07_003349B0 */
