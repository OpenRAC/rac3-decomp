#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/movie_types.h"

/* localdecomp:start func_L39_00608180 */
extern void sound_start_movie(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_004EF790, renamed */
void audio_dec_start_mp(Type1 *a) {
    if (a->unk_04 != 3) {
        sound_start_movie(a->unk_48, (a->unk_4C / 1024) * 1024, a->unk_48 + a->unk_5C, 0, 0);
    } else {
        sound_start_movie(a->unk_48, (a->unk_4C / 1024) * 1024, a->unk_5C, a->format_arg_a, a->format_arg_b);
    }
    a->unk_00 = 2;
}
/* localdecomp:end func_L39_00608180 */

/* localdecomp:start func_L39_00608220 */
typedef struct {
    s32 unk_00;
    char _p4[0x2C];
    s32 unk_30;
    char _p34[4];
    s32 unk_38;
    s32 unk_3C;
    char _p40[4];
    s32 unk_44;
    char _p48[8];
    s32 unk_50;
    char _p54[4];
    s32 unk_58;
    s32 unk_5C;
} AudioDecoderMp;

extern s32 sound_reset_movie(void);

/* from rac2-decomp's func_0034F918 */
void audio_dec_reset_mp(AudioDecoderMp *arg0) {
    sound_reset_movie();
    arg0->unk_00 = 0;
    arg0->unk_30 = 0;
    arg0->unk_38 = 0;
    arg0->unk_3C = 0;
    arg0->unk_44 = 0;
    arg0->unk_50 = 0;
    arg0->unk_58 = 0;
    arg0->unk_5C = 0;
}
/* localdecomp:end func_L39_00608220 */
