#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/gameplay/challenge_message_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 challenge_current_round;
extern s32 challenge_message_text_id;
extern s32 challenge_message_amount;
extern s32 challenge_message_item;
extern s32 challenge_message_extra_phrase;
extern s32 challenge_message_frame;
extern s32 frame_counter[];

/* localdecomp:start func_L01_003B4718 */
extern s32 frame_counter_003B4718;
extern void challenge_message_draw(s32, s32, s32, s32);

/* Returns the current frame number. */
static __inline__ s32 Frame_003B4718(void) {
    return frame_counter[0];
}

/* Shows the challenge text for this frame: the round's intro message for its first 250 frames,
   then an optional reminder that repeats on a period, otherwise any freshly queued message.
   Always returns 1. */
s32 challenge_message_update(s32 unused) {
    struct ChallengeMessageRecord *vars;
    s32 elapsed;
    s32 intro_text; /* p->0x10, set once: its load keeps sched1's birthing boost */
    s32 reminder_text;
    s32 text_or_period; /* the call argument: p->0x10, the period at 0x1C, then p->0x14 */

    if (challenge_current_round == 0) {
        if (challenge_message_frame != 0) {
            if (challenge_message_frame + 1 < frame_counter_003B4718) {
                challenge_message_text_id = 0;
                challenge_message_amount = 0;
                challenge_message_item = 0;
                challenge_message_extra_phrase = 0;
                challenge_message_frame = 0;
            } else {
                challenge_message_draw(challenge_message_text_id, challenge_message_amount, challenge_message_item, challenge_message_extra_phrase);
            }
        }
        return 1;
    }
    vars = ((struct Moby *)challenge_current_round)->pvar;
    elapsed = Frame_003B4718() - vars->unk_04;
    intro_text = vars->intro_text;
    if (intro_text != 0) {
        text_or_period = intro_text;
        if (elapsed < 0xFA) {
            goto show;
        }
    }
    reminder_text = vars->reminder_text;
    if (reminder_text != 0 && vars->unk_18 < elapsed) {
        elapsed -= vars->unk_18;
        text_or_period = vars->text_or_period;
        if (elapsed % text_or_period < 0xFA) {
            text_or_period = reminder_text;
show:
            challenge_message_draw(text_or_period, 0, 0, 0);
            return 1;
        }
    }
    if (challenge_message_frame != 0) {
        if (challenge_message_frame + 1 < Frame_003B4718()) {
            challenge_message_text_id = 0;
            challenge_message_amount = 0;
            challenge_message_item = 0;
            challenge_message_extra_phrase = 0;
            challenge_message_frame = 0;
        } else {
            challenge_message_draw(challenge_message_text_id, challenge_message_amount, challenge_message_item, challenge_message_extra_phrase);
        }
    }
    return 1;
}
/* localdecomp:end func_L01_003B4718 */

/* localdecomp:start func_L01_003B4818 */
extern s32 level_current[];

/* Returns 1 on level 26 when the round's pvars set a time limit, else 0. */
s32 challenge_has_extra_hud(struct Moby *moby, struct ChallengeVars *vars) {
    if (level_current[0] != 26) {
        return 0;
    }
    return vars->unk_24 != 0;
}
/* localdecomp:end func_L01_003B4818 */
