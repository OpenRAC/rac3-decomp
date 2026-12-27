#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_0066CCD8 */
typedef struct {
    char pad0[0x40];
    s32 unk_40[8];
    s32 unk_60[8];
    s32 unk_80;
    s32 unk_84;
    s32 unk_88[8];
    s32 unk_A8[8];
    s32 unk_C8[8];
    s32 unk_E8[8];
    s32 unk_108;
    char pad10C[0x168 - 0x10C];
    s32 counter;
} S_0066F628_A;

typedef struct {
    s32 unk_00[64];
    s32 unk_100;
    s32 unk_104;
    s32 unk_108;
} S_0066F628_B;

typedef struct {
    s32 unk_00, unk_04, unk_08, unk_0C, unk_10, unk_14;
    u16 unk_18[8][2];
    u8 unk_38[8];
    u8 unk_40[8];
    u8 unk_48[8];
    u8 unk_50[8];
    s32 unk_58[8];
    char unk_78[0x120];
    u16 unk_198[8];
    s32 unk_1A8;
    struct { s32 a, b, c, d, e; } e[3];
    s32 unk_1E8, unk_1EC, unk_1F0, counter;
    s32 unk_1F8[2];
    s32 unk_200, unk_204, unk_208;
    S_0066F628_A *unk_20C;
    s32 unk_210;
    S_0066F628_B *unk_214;
} S_0066F628_G;


extern S_0066F628_G D_L39_00352A40;
extern s32 mp_status_message_count_us;
extern struct MpNetworkState mp_network_state_us;
extern s32 current_level_mp_us;
extern void mp_memset_us(void *, s32, s32);

/* Resets the global session record (counters, per-slot arrays, entry list) and stores a0 and the
 * three pointers a1, a2, a3 in it; sets default values in a1's per-slot arrays. */
void mp_match_state_init_us(s32 a0, S_0066F628_A *a1, s32 a2, S_0066F628_B *a3) {
    s32 i, j, k, l, m, n, lim, v;
    D_L39_00352A40.unk_00 = a0;
    D_L39_00352A40.unk_04 = -1;
    D_L39_00352A40.unk_10 = -1;
    D_L39_00352A40.unk_1A8 = 0;
    D_L39_00352A40.unk_1E8 = 0;
    D_L39_00352A40.unk_1EC = 0;
    D_L39_00352A40.unk_0C = 0;
    D_L39_00352A40.unk_14 = 0;
    D_L39_00352A40.unk_1F0 = 0;
    D_L39_00352A40.counter = 0;
    mp_status_message_count_us = 0;
    for (j = 2; j >= 0; j--) D_L39_00352A40.e[j].d = 0;
    for (k = 0; k < 8; k++) {
        if (a1->unk_60[k] != -1) D_L39_00352A40.counter++;
    }
    for (l = 1; l >= 0; l--) D_L39_00352A40.unk_1F8[l] = 0;
    for (i = 0; i < 8; i++) {
        D_L39_00352A40.unk_18[i][0] = 0;
        D_L39_00352A40.unk_18[i][1] = 0;
        D_L39_00352A40.unk_58[i] = 0;
        D_L39_00352A40.unk_38[i] = 0;
        D_L39_00352A40.unk_40[i] = 0;
        D_L39_00352A40.unk_48[i] = 0;
        D_L39_00352A40.unk_50[i] = 0;
        D_L39_00352A40.unk_198[i] = 0;
    }
    mp_network_state_us.unk_B8 = 0;
    D_L39_00352A40.unk_200 = 0;
    D_L39_00352A40.unk_204 = 0;
    D_L39_00352A40.unk_208 = 0;
    mp_memset_us(D_L39_00352A40.unk_78, 0, 0x120);
    D_L39_00352A40.unk_20C = a1;
    D_L39_00352A40.unk_210 = a2;
    D_L39_00352A40.unk_214 = a3;
    for (i = 0; i < 8; i++) {
        D_L39_00352A40.unk_20C->unk_88[i] = 6;
        D_L39_00352A40.unk_20C->unk_A8[i] = -1;
        D_L39_00352A40.unk_20C->unk_E8[i] = 100;
        if (D_L39_00352A40.unk_20C->unk_40[i] != -1) D_L39_00352A40.unk_20C->counter++;
    }
    D_L39_00352A40.unk_20C->unk_88[D_L39_00352A40.unk_20C->unk_80] = 0;
    D_L39_00352A40.unk_20C->unk_C8[D_L39_00352A40.unk_20C->unk_80] = 0;
    D_L39_00352A40.unk_20C->unk_E8[D_L39_00352A40.unk_20C->unk_80] = 100;
    D_L39_00352A40.unk_20C->unk_88[D_L39_00352A40.unk_20C->unk_84] = 1;
    D_L39_00352A40.unk_20C->unk_C8[D_L39_00352A40.unk_20C->unk_84] = 1;
    D_L39_00352A40.unk_20C->unk_E8[D_L39_00352A40.unk_20C->unk_84] = 100;
    D_L39_00352A40.unk_214->unk_104 = 0;
    lim = 8;
    if (D_L39_00352A40.unk_214->unk_108 <= lim) {
        n = 0;
        for (m = 0; m < 64; m++) {
            if (D_L39_00352A40.unk_214->unk_00[m] != -1) n++;
        }
        if ((u32)(current_level_mp_us - 0x2E) <= 3) lim = 4;
        v = (s32)((f32)n * 0.33f);
        D_L39_00352A40.unk_214->unk_108 = (lim < v) ? v : lim;
    }
}
/* localdecomp:end func_L39_0066CCD8 */
