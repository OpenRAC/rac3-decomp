#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00672248 (src/levels/shared/L39_00672248.c) */
/* localdecomp:start func_L39_0066F8F8 */
typedef struct { u8 p0[0x1A14]; u8 b1A14; u8 p1A15[0xB33]; s32 w2548; u8 p254C[0xC]; s32 *w2558; } MpRatingPlayer;
typedef struct { u8 p0[0x88]; f32 f88[8]; u8 pA8[0x14]; u8 bBC; u8 bBD; } MpRatingNetState;
extern MpRatingNetState mp_network_state_us;
extern MpRatingPlayer *mp_player_objects_us[] __attribute__((section(".sdata")));
extern f32 D_001A6BDC[];
extern f32 mp_rating_penalty_us[];
extern u8 *D_L39_002417C0_0066F8F8[] __attribute__((section(".sdata")));
extern void *func_0011D534(void *, s32, s32);
extern s32 func_00197640(s32);
extern void func_001962F8(void);

void mp_rating_penalty_apply(void) {
    u8 seen[8];
    s32 i;
    s32 j;
    s32 n = 0;
    s32 teams = 0;
    s32 k = 0;

    func_0011D534(seen, 0, 8);
    mp_network_state_us.bBD = 1;
    for (i = 0; i < 8; i++) {
        if (mp_player_objects_us[i] != 0) {
            s32 first;
            s32 second;
            if (seen[mp_player_objects_us[i]->w2548] == 0) {
                seen[mp_player_objects_us[i]->w2548] = 1;
                teams++;
            }
            n++;
            first = *mp_player_objects_us[i]->w2558;
            second = mp_player_objects_us[i]->w2548;
            if (mp_player_objects_us[i]->b1A14 != 0) k++;
            j = i + 1;
            while (j < 8) {
                if (mp_player_objects_us[j] != 0 && *mp_player_objects_us[j]->w2558 == first) {
                    if (mp_player_objects_us[j]->w2548 != second) {
                        mp_network_state_us.bBD = 0;
                        break;
                    }
                }
                j++;
            }
        }
    }
    if (k >= 2 && D_001A6BDC[0] <= 0.0f) mp_network_state_us.bBD = 0;
    if (mp_network_state_us.bBD == 0 || n < 2 || teams < 2) mp_network_state_us.bBD = 0;
    mp_network_state_us.bBC = 1;
    if (mp_network_state_us.bBD != 0) {
        s32 r = func_00197640(*(s32 *)(D_L39_002417C0_0066F8F8[0] + 0x180));
        mp_network_state_us.f88[r] -= mp_rating_penalty_us[0];
        func_001962F8();
    }
}
/* localdecomp:end func_L39_0066F8F8 */
