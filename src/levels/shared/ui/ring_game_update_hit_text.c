#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003AE810 */
extern u8 ring_game_hit_text[];
extern s32 text_get(s32);
extern void func_L03_0044DC40(u8 *, s32, s32, s32, s32);
/* Writes the hit counter, hits so far out of the number the current round needs, into the HUD
   text buffer `ring_game_hit_text`. */
void ring_game_update_hit_text(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    s32 hits = *(s32 *)(vars + 80);
    vars = vars + 496 + *(s32 *)(vars + 44) * 32;
    if (vars[26] < hits) {
        hits = vars[26];
    }
    func_L03_0044DC40(ring_game_hit_text, text_get(4269), hits, vars[26], -1);
}
/* localdecomp:end func_L03_003AE810 */

/* localdecomp:start func_L03_003AE880 */
typedef struct { u8 pad[0x28]; s32 x28; s32 x2C; } RingGameRoundTextVars;
typedef struct { u8 pad[0x68]; RingGameRoundTextVars *x68; } RingGameRoundTextMoby;
extern u8 ring_game_round_text[];
extern s32 text_get(s32);
extern void func_L03_0044DC40(u8 *, s32, s32, s32, s32);
/* Writes the round counter, current round out of the round count, into the HUD text buffer
   `ring_game_round_text`. */
void ring_game_update_round_text(RingGameRoundTextMoby *moby) {
    RingGameRoundTextVars *vars = moby->x68;
    s32 round_number = vars->x2C + 1;
    if (vars->x28 < round_number) {
        round_number = vars->x28;
    }
    func_L03_0044DC40(ring_game_round_text, text_get(5072), round_number, vars->x28, -1);
}
/* localdecomp:end func_L03_003AE880 */
