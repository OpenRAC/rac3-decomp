#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_00605B20 */
extern s32 sound_reset_movie_us(void);

/* Calls `sound_reset_movie_us`, then zeroes eight words (offsets 0, 0x30, 0x38, 0x3C, 0x44, 0x50, 0x58,
 * 0x5C) of the given structure. */
void audio_dec_reset_mp_us(struct AudioDecResetRecord *p) {
    sound_reset_movie_us();
    p->unk_00 = 0;
    p->unk_30 = 0;
    p->unk_38 = 0;
    p->unk_3C = 0;
    p->unk_44 = 0;
    p->unk_50 = 0;
    p->unk_58 = 0;
    p->unk_5C = 0;
}
/* localdecomp:end func_L39_00605B20 */
