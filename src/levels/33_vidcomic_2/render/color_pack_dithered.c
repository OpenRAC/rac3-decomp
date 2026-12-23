#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"

/* localdecomp:start func_L33_003453C8 */
#include "vu0.h"
/* Packs four float color channels into a 32-bit color, clamping each to 0..128. The fraction of
   each is the chance of rounding it up, so averages are preserved. */
void color_pack_dithered(s32 *out_color, f32 *channels) {
    extern f32 rand_range(f32, f32);
    s32 a, b, c, d, round_up;
    s32 t0, t1, t2, t3;
    f32 roll;
    if (channels != 0) {
        t0 = (s32)channels[0];
        roll = rand_range(0.0f, 1.0f);
        round_up = roll < channels[0] - cvtsw_asm(cvtws_asm(channels[0]));
        a = round_up + t0;
        t1 = (s32)channels[1];
        roll = rand_range(0.0f, 1.0f);
        round_up = roll < channels[1] - cvtsw_asm(cvtws_asm(channels[1]));
        b = round_up + t1;
        t2 = (s32)channels[2];
        roll = rand_range(0.0f, 1.0f);
        round_up = roll < channels[2] - cvtsw_asm(cvtws_asm(channels[2]));
        c = round_up + t2;
        t3 = (s32)channels[3];
        roll = rand_range(0.0f, 1.0f);
        round_up = roll < channels[3] - cvtsw_asm(cvtws_asm(channels[3]));
        d = round_up + t3;
        if (a > 128) a = 128; else if (a < 0) a = 0;
        if (b > 128) b = 128; else if (b < 0) b = 0;
        if (c > 128) c = 128; else if (c < 0) c = 0;
        if (d > 128) d = 128; else if (d < 0) d = 0;
        *out_color = (d << 24) | (c << 16) | (b << 8) | a;
    }
}
/* localdecomp:end func_L33_003453C8 */
