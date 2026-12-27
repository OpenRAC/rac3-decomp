#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003AE810 */
extern u8 ring_game_hit_text[];
extern s32 text_get(s32);
extern void format_numbers(u8 *, s32, s32, s32, s32);
/* Writes the hit counter, hits so far out of the number the current round needs, into the HUD
   text buffer `ring_game_hit_text`. */
void ring_game_update_hit_text(struct Moby *moby) {
    struct RingGame3Vars *vars = moby->pvar;
    s32 hits = vars->hits_50;
    vars = (u8 *)vars + 496 + vars->unk_2C * 32;
    if (vars->hits_1A < hits) {
        hits = vars->hits_1A;
    }
    format_numbers(ring_game_hit_text, text_get(4269), hits, vars->hits_1A, -1);
}
/* localdecomp:end func_L03_003AE810 */

/* localdecomp:start func_L03_003AE880 */
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ s32 round_number;
    /* 0x2C */ s32 unk_2C;
} RingGameRoundTextVars;
extern u8 ring_game_round_text[];
/* Writes the round counter, current round out of the round count, into the HUD text buffer
   `ring_game_round_text`. */
void ring_game_update_round_text(struct Moby *moby) {
    RingGameRoundTextVars *vars = moby->pvar;
    s32 round_number = vars->unk_2C + 1;
    if (vars->round_number < round_number) {
        round_number = vars->round_number;
    }
    format_numbers(ring_game_round_text, text_get(5072), round_number, vars->round_number, -1);
}
/* localdecomp:end func_L03_003AE880 */
