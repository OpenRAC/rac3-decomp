#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L01_004410E8 */
extern s32 challenge_mode_active(void);
extern void hud_bolts_show_us(s32);
extern u8 player_bolts_us[];

/*
 * In challenge mode, bumps a byte counter in the global state each call; when twice the counter
 * reaches the level byte plus 1 it shows the bolts HUD (0xB4), resets the counter and raises the
 * level, up to 20.
 */
void challenge_mult_kill_us(void) {
    struct PlayerBolt *state;
    if (challenge_mode_active() != 0) {
        state = player_bolts_us;
        if (state->unk_5A + 1 < 0x14) {
            state->unk_5B = state->unk_5B + 1;
            if (((state->unk_5B & 0xFF) << 1) >= state->unk_5A + 1) {
                hud_bolts_show_us(0xB4);
                state->unk_5B = 0;
                state->unk_5A = state->unk_5A + 1;
            }
        }
    }
}
/* localdecomp:end func_L01_004410E8 */
