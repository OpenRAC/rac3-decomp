#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006DC008 */
typedef struct {
    char _p0[0x120];
    s32 unk_120[8];
    s16 unk_140[8][2];
    u8 unk_160[16];
    u8 unk_170[8];
    u8 unk_178[8];
    f32 unk_180[8];
    char _p1A0[0x1A8 - 0x1A0];
    s32 unk_1A8;
    s32 unk_1AC;
    char _p1B0[0x80C - 0x1B0];
    s32 unk_80C;
} S_006DEB68;
extern S_006DEB68 D_L39_001FD968_006DC008;
typedef struct {
    f32 w[7][3];
    f32 maxA[3];
    f32 maxB[3];
    f32 maxC[3];
    f32 maxF[3];
    f32 maxE;
    char _p88[0xD8 - 0x88];
    f32 scale;
} T_006DEB68;
extern T_006DEB68 D_001A6AD0_006DC008;
s32 net_rating_index_us(s32);

/* Return the scaled performance score from the result and six clamped match statistics using the
   weights for this game mode. */
f32 mp_skill_performance_us(s32 slot) {
    s32 r = net_rating_index_us(D_L39_001FD968_006DC008.unk_80C);
    f32 res = 0.0f;
    f32 w = 0.0f;
    f32 a = D_L39_001FD968_006DC008.unk_140[slot][0];
    f32 b = D_L39_001FD968_006DC008.unk_140[slot][1];
    f32 f = D_L39_001FD968_006DC008.unk_180[slot];
    f32 c = D_L39_001FD968_006DC008.unk_160[slot];
    f32 d = D_L39_001FD968_006DC008.unk_170[slot];
    f32 e = D_L39_001FD968_006DC008.unk_178[slot];
    f32 fn;
    s32 n;

    if (D_001A6AD0_006DC008.maxA[r] < a) a = D_001A6AD0_006DC008.maxA[r];
    if (a < 0.0f) a = 0.0f;
    if (D_001A6AD0_006DC008.maxB[r] < b) b = D_001A6AD0_006DC008.maxB[r];
    if (b < 0.0f) b = 0.0f;
    if (D_001A6AD0_006DC008.maxF[r] < f) f = D_001A6AD0_006DC008.maxF[r];
    if (f < 0.0f) f = 0.0f;
    if (D_001A6AD0_006DC008.maxC[r] < c) c = D_001A6AD0_006DC008.maxC[r];
    if (c < 0.0f) c = 0.0f;
    n = D_L39_001FD968_006DC008.unk_1AC;
    fn = n;
    if (fn < d) d = fn;
    if (d < 0.0f) d = 0.0f;
    if (D_001A6AD0_006DC008.maxE < e) e = D_001A6AD0_006DC008.maxE;
    if (e < 0.0f) e = 0.0f;
    if (D_L39_001FD968_006DC008.unk_1A8 == D_L39_001FD968_006DC008.unk_120[slot]) w = 1.0f;
    f /= D_001A6AD0_006DC008.maxF[r];
    c /= D_001A6AD0_006DC008.maxC[r];
    a /= D_001A6AD0_006DC008.maxA[r];
    b /= D_001A6AD0_006DC008.maxB[r];
    if (n > 0) d /= fn;
    e /= D_001A6AD0_006DC008.maxE;
    res = D_001A6AD0_006DC008.scale * (D_001A6AD0_006DC008.w[0][r] * w + D_001A6AD0_006DC008.w[1][r] * a
        + D_001A6AD0_006DC008.w[2][r] * b + D_001A6AD0_006DC008.w[3][r] * f + D_001A6AD0_006DC008.w[4][r] * c
        + D_001A6AD0_006DC008.w[5][r] * d + D_001A6AD0_006DC008.w[6][r] * e);
    return res;
}
/* localdecomp:end func_L39_006DC008 */
