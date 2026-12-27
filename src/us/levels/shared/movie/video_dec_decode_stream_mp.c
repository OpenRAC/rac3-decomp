#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/movie_types.h"

/* localdecomp:start func_L39_00605A80 */
extern void sound_start_movie_us(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_004EF790, renamed */
/* Starts a transfer from a record: calls `sound_start_movie_us` with its address, its size rounded down to a
 * multiple of 1024 and type-dependent extra values (type 3 differs), then sets the record state to
 * 2. */
void video_dec_decode_stream_mp_us(Type1 *a) {
    if (a->unk_04 != 3) {
        sound_start_movie_us(a->unk_48, (a->unk_4C / 1024) * 1024, a->unk_48 + a->unk_5C, 0, 0);
    } else {
        sound_start_movie_us(a->unk_48, (a->unk_4C / 1024) * 1024, a->unk_5C, a->format_arg_a, a->format_arg_b);
    }
    a->unk_00 = 2;
}
/* localdecomp:end func_L39_00605A80 */
