#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/render_types.h"

/* localdecomp:start func_L39_00606118 */
extern s32 func_003B0470_00606118();
extern s32 func_003B0530_00606118();
extern u32 sound_movie_position_us();

/* from rac4-decomp's func_004EFE28, renamed */
/* Advances a ring-buffer streaming state: for modes 1 and 2 it works out how much data is ready (in
 * 1024 blocks), calls `audio_copy_spans` to transfer it, and updates the counters; mode 3 does nothing. */
void audio_dec_send_ring_mp_us(s32 *arg0) {
    AudioDecPcmView *o = (AudioDecPcmView *)arg0;
    s32 s0, s1, s2, s3;
    s32 n = 0;
    s32 var1, pos;
    s32 v, sz, mod, len, var2;
    s32 t;
    switch (o->state) {
    case 1:
        s0 = o->unk_48 + o->unk_50 % o->unk_4C;
        s1 = o->unk_4C - o->unk_50;
        s2 = 0;
        s3 = 0;
        break;
    case 2:
        t = sound_movie_position_us() & 0xFFFFFF;
        func_003B0470_00606118(&s0, &s1, &s2, &s3, o, t - o->unk_48);
        break;
    case 3:
        return;
    }
    v = o->buffered;
    sz = v / 1024 * 1024;
    mod = (o->unk_38 - v + o->unk_40) % o->unk_40;
    len = o->unk_40 - mod;
    if (sz < len) len = sz;
    var2 = sz - len;
    var1 = o->ring_start;
    pos = var1 + mod;
    if (s1 + s3 >= 0x400 && len + var2 >= 0x400) {
        n = func_003B0530_00606118(o, s0, s1, s2, s3, pos, len, var1, var2);
    }
    o->buffered -= n;
    o->unk_50 += n;
    o->unk_58 = (o->unk_58 + n) % o->unk_4C;
}
/* localdecomp:end func_L39_00606118 */
