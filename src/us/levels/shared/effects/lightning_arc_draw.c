#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L01_00399380 */
extern u8 lightning_strand_points_us[];
/* Draw callback of the lightning bolt: draws its strands as glowing ribbons. The flag at pvars
   +0x1C selects the three-strand look, whose brightness follows the timer while under 5;
   otherwise four strands are drawn. */
void lightning_bolt_draw_callback_us(struct Moby *obj) {
    extern void lightning_strand_draw(u8 *, s32, s32, f32, f32, f32, s32, u32, u32);
    struct LightningBoltDrawCallbackVars *state = obj->pvar;
    if (state->unk_1C) {
        if (state->unk_10 < 5) {
            lightning_strand_draw(lightning_strand_points_us, state->unk_10 * 7, state->unk_10 * 7, 0.06f, 0.11f, 0.2f, 10, 0x7F7F7F, 0xFF8040);
            lightning_strand_draw(lightning_strand_points_us + 0xA0, state->unk_10 * 3, state->unk_10 * 3, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
            lightning_strand_draw(lightning_strand_points_us + 0x140, state->unk_10 * 3, state->unk_10 * 3, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        } else {
            lightning_strand_draw(lightning_strand_points_us, 70, 70, 0.06f, 0.11f, 0.15f, 10, 0x7F7F7F, 0xFF8040);
            lightning_strand_draw(lightning_strand_points_us + 0xA0, 32, 32, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
            lightning_strand_draw(lightning_strand_points_us + 0x140, 32, 32, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        }
    } else {
        lightning_strand_draw(lightning_strand_points_us, 50, 50, 0.07f, 0.15f, 0.2f, 10, 0x7F7F7F, 0xFF8040);
        lightning_strand_draw(lightning_strand_points_us + 0xA0, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        lightning_strand_draw(lightning_strand_points_us + 0x140, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        lightning_strand_draw(lightning_strand_points_us + 0x1E0, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
    }
}
/* localdecomp:end func_L01_00399380 */
