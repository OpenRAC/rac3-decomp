#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_005BF880 */
extern u8 mp_stream_state_level_us[];
extern void copy_memory_aligned_us(void *, void *, s32);
extern void fill_words_us(void *, s32, s32);
extern void sound_resume_vag_us(s32);

/*
 * If the state's flag is 0, its mode is 3 and a pending entry exists, moves that 0x28-byte entry
 * to +0x6C, clears the old one, marks it taken, sets +0x76 to 4 and returns 1; else returns 0.
 */
s32 mp_pending_entry_take_us(void) {
    struct ClassL39_005bf880Record *state = mp_stream_state_level_us;
    if (state->unk_76 == 0) {
        if (state->unk_9E == 3) {
            if (state->unk_94 != 0) {
                copy_memory_aligned_us(&state->unk_6C, &state->unk_94, 0x28);
                fill_words_us(&state->unk_94, 0, 0x28);
                state->unk_98 = -1;
                state->unk_B4 = -1;
                sound_resume_vag_us(state->unk_6C);
                state->unk_76 = 4;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005BF880 */
