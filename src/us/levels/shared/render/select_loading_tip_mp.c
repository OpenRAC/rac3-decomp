#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00679DA0 (src/levels/shared/L39_00677F28.c) */
extern s32 select_loading_tip_mp_us(void);

/* localdecomp:start func_L39_006773A8 */
typedef struct {
    u8 pad0[0x174];
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 f184;
    s32 f188;
} MpProfileTipsSeen;
extern void func_00139328(u8 *);
extern void func_0019D640(s32);
extern s32 rand_below_mp_us(s32);
extern u8 *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
extern MpProfileTipsSeen mp_player_profiles_us_l39;

s32 select_loading_tip_mp_us(void) {
    u8 buf[8];
    u8 *p;
    func_00139328(buf);
    func_0019D640((buf[1] << 24 | buf[2] << 16 | buf[3] << 8 | buf[5]) ^ *(volatile s32 *)0x10000800 /* T0_COUNT */);
    p = mp_match_settings_ptr_us;
    switch (*(s32 *)(p + 0x180)) {
    case 0:
        if (*(s8 *)(p + 0x196) == 0) {
            if (mp_player_profiles_us_l39.f174 == 0) {
                mp_player_profiles_us_l39.f174 = 1;
                return 0x18DE;
            }
        } else {
            if (mp_player_profiles_us_l39.f178 == 0) {
                mp_player_profiles_us_l39.f178 = 1;
                return 0x18DF;
            }
        }
        break;
    case 1:
        if (*(s8 *)(p + 0x196) == 0) {
            if (mp_player_profiles_us_l39.f17C == 0) {
                mp_player_profiles_us_l39.f17C = 1;
                return 0x18E0;
            }
        } else {
            if (mp_player_profiles_us_l39.f180 == 0) {
                mp_player_profiles_us_l39.f180 = 1;
                return 0x18E1;
            }
        }
        break;
    case 2:
        if (*(s8 *)(p + 0x197) != 0) {
            if (mp_player_profiles_us_l39.f184 == 0) {
                mp_player_profiles_us_l39.f184 = 1;
                return 0x18E2;
            }
        } else {
            if (mp_player_profiles_us_l39.f188 == 0) {
                mp_player_profiles_us_l39.f188 = 1;
                return 0x18E3;
            }
        }
        break;
    }
    return rand_below_mp_us(0x24) + 0x18E4;
}
/* localdecomp:end func_L39_006773A8 */
