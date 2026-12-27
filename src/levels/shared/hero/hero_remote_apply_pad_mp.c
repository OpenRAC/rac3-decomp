#include "common.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_audio_records.h"

typedef void (*Fn_6600D8)(void *, void *);

/* localdecomp:start func_L39_00663900 */
extern void pad_process_report_mp(u8 *a, u8 *b, int c);

/* Loads the next received input into a remote player's stand-in pad: saves the previous button
   words, clears the current ones and applies the 20 bytes held in his player data. */
void hero_remote_apply_pad_mp(struct MpHero *ratchet)
{
    ((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1AC = ((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_348;
    ((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 = 0;
    ((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1BC = ((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1B0;
    ((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1B0 = 0;
    pad_process_report_mp(ratchet->pad, ratchet->net_data + 3148, 20);
}
/* localdecomp:end func_L39_00663900 */
