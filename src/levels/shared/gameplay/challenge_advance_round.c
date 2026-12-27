#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/gameplay/challenge_advance_round.h"
#include "pvars/levels.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern void challenge_advance_round(void *a0, struct Challenge2Vars *a1);
extern void challenge_fail(struct Moby *, struct Challenge2Vars *);
extern s32 challenge_message_text_id;
extern s32 challenge_message_amount;
extern s32 challenge_message_item;
extern s32 challenge_message_extra_phrase;
extern s32 challenge_message_frame;

/* localdecomp:start func_L01_003B41E0 */
extern u8 *moby_array_003B41E0[];
extern void challenge_round_end(void *a0, u8 *a1);
extern void challenge_round_start(u8 *m);
extern void mission_result_show(struct Moby *m, s32 value);

/* Advances after a successful round: ends it, then starts the next round, or, if the next moby
   is the class 0x19E4 end moby, reports success to it. */
void challenge_advance_round(void *moby, struct Challenge2Vars *vars) {
    struct Moby *next_round = moby_array_003B41E0[0] + (vars->round_vars << 8);
    challenge_round_end(moby, next_round);
    if (next_round->oclass == 0x19E4) {
        mission_result_show(next_round, 1);
    } else {
        challenge_round_start(next_round);
    }
}
/* localdecomp:end func_L01_003B41E0 */

/* localdecomp:start func_L01_003B4240 */
extern u8 *moby_array_003B4240;
__asm__(".extern D_L01_001E001C_003B4240, 16");

/* Fails the challenge: ends the current round, follows the chain to the class 0x19E4 end moby
   and reports failure to it. */
void challenge_fail(struct Moby *moby, struct Challenge2Vars *vars) {
    struct Moby *link;
    challenge_round_end(moby, 0);
    link = moby_array_003B4240 + (vars->round_vars << 8);
    while (link->oclass != 6628) {
        link = moby_array_003B4240 + (*(s32 *)link->pvar << 8);
    }
    mission_result_show(link, 0);
}
/* localdecomp:end func_L01_003B4240 */

LINKER_REMNANT("asm/levels", func_L01_003B42C0);

/* localdecomp:start func_L01_003B42C8 */
extern s32 frame_counter[];
/* Queues a challenge message (text and three arguments) and stamps it with the current frame. */
void challenge_message_set(s32 text_id, s32 amount, s32 item, s32 extra_phrase) {
    challenge_message_text_id = text_id;
    challenge_message_amount = amount;
    challenge_message_item = item;
    challenge_message_extra_phrase = extra_phrase;
    challenge_message_frame = frame_counter[0];
}
/* localdecomp:end func_L01_003B42C8 */
