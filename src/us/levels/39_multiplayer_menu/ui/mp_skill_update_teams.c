#include "common.h"
#include "names/us/levels/level_39.h"

/* localdecomp:start func_L39_006DD738 */
#include "vu0.h"
typedef struct {
    f32 unk_00[8];
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    char pad38[0x6C];
} S_006E0298_ent;

typedef struct {
    char pad0[0x120];
    s32 sel[34];
    s32 cur;
    char pad1AC[0x19C];
    S_006E0298_ent ent[2];
} S_006E0298_cam;

typedef struct {
    char pad0[0xC];
    s32 unk_0C;
    char pad10[0x78];
    f32 unk_88[4];
    f32 unk_98[4];
} S_006E0298_in;

typedef struct {
    char pad0[0x88];
    f32 unk_88[3];
    f32 unk_94[3];
    f32 unk_A0[3];
    f32 unk_AC[3];
    f32 unk_B8[3];
    f32 unk_C4[3];
    char padD0[0xC];
    f32 unk_DC;
    char padE0[4];
    f32 unk_E4;
    f32 unk_E8;
} S_006E0298_cfg;

extern S_006E0298_cam D_L39_001FD968_006DD738;
extern S_006E0298_in D_001A5E50_006DD738;
extern S_006E0298_cfg D_001A6AD0_006DD738;
__asm__(".extern D_L39_0024A1E4, 16");
extern f32 (*mp_skill_delta_callback_us)(f32, f32, f32, f32, f32);

/* Computes a pair of output x and y values for a pad slot from the pad's stick state and the other
 * entry's range, clamping them to global limits and weighting by whether the slot is the current
 * one. */
void mp_skill_update_teams_us(f32 *outX, f32 *outY, s32 arg2, s32 arg3, s32 slot, s32 ent, s32 pad)
{
    s32 sel;
    s32 other;
    f32 x, y, a, b, w, ret, t, hi, lo, v, g, f, sum, dif;

    sel = D_L39_001FD968_006DD738.sel[slot];
    other = sel == 0;
    x = D_001A5E50_006DD738.unk_88[pad];
    y = D_001A5E50_006DD738.unk_98[pad];
    a = D_L39_001FD968_006DD738.ent[other].unk_24;
    b = D_L39_001FD968_006DD738.ent[other].unk_28;
    *outX = x;
    *outY = y;
    w = 0.0f;
    if (D_L39_001FD968_006DD738.cur == D_L39_001FD968_006DD738.sel[slot]) {
        w = 1.0f;
    } else if (D_L39_001FD968_006DD738.cur == -1) {
        w = 0.5f;
    }
    if (b < D_L39_001FD968_006DD738.ent[other].unk_20) {
        b = D_L39_001FD968_006DD738.ent[other].unk_20;
    }
    if (D_001A6AD0_006DD738.unk_DC < b) {
        b = D_001A6AD0_006DD738.unk_DC;
    }
    if (b < D_001A6AD0_006DD738.unk_E4) {
        b = D_001A6AD0_006DD738.unk_E4;
    }
    ret = mp_skill_delta_callback_us(x, a, y, b, w);

    t = ret * D_001A6AD0_006DD738.unk_88[pad];
    if (0.0f < t) {
        t = t * D_001A6AD0_006DD738.unk_B8[pad];
    } else {
        t = t * D_001A6AD0_006DD738.unk_C4[pad];
    }
    *outX = *outX + t;

    g = fabs_asm(ret) * D_001A6AD0_006DD738.unk_94[pad];
    hi = D_L39_001FD968_006DD738.ent[sel].unk_30;
    lo = D_L39_001FD968_006DD738.ent[sel].unk_34;
    v = D_L39_001FD968_006DD738.ent[sel].unk_00[ent];
    dif = hi - lo;
    sum = hi + lo;
    f = 0.5f;
    if (D_001A5E50_006DD738.unk_0C < 2) {
        if (v < sum) {
            f = 0.0f;
        } else if (sum <= v && v <= dif) {
            if (0.0f < dif - sum) {
                f = (v - sum) / (dif - sum);
            }
        } else {
            f = 1.0f;
        }
    }
    f = f - 0.5f;
    t = g * f;
    if (0.0f < t) {
        t = t * D_001A6AD0_006DD738.unk_A0[pad];
    } else {
        t = t * D_001A6AD0_006DD738.unk_AC[pad];
    }
    *outX = *outX + t;

    if (D_001A6AD0_006DD738.unk_E4 < y) {
        *outY = y - D_001A6AD0_006DD738.unk_E8;
    }
    if (*outY > D_001A6AD0_006DD738.unk_DC) {
        *outY = D_001A6AD0_006DD738.unk_DC;
    }
    if (*outY < D_001A6AD0_006DD738.unk_E4) {
        *outY = D_001A6AD0_006DD738.unk_E4;
    }
}
/* localdecomp:end func_L39_006DD738 */
