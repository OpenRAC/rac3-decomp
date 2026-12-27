#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_render_records.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

extern s32 select_loading_tip_mp_us(void);

/* localdecomp:start func_L39_006773A8 */
extern void sce_cd_read_clock_us(u8 *);
extern void mp_srand_us(s32);
extern s32 rand_below_mp_us(s32);
extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
extern struct MpPlayerProfiles mp_player_profiles_us_l39;

/* Returns the text id of the tip to show: the one for this match mode and variant the first time,
   marking it seen in the profile, and afterwards a random one of 36 general tips. */
s32 select_loading_tip_mp_us(void) {
    u8 buf[8];
    struct MpMatchSettings *p;
    sce_cd_read_clock_us(buf);
    mp_srand_us((buf[1] << 24 | buf[2] << 16 | buf[3] << 8 | buf[5]) ^ *(volatile s32 *)0x10000800 /* T0_COUNT */);
    p = mp_match_settings_ptr_us;
    switch (p->mode) {
    case 0:
        if (p->options.variant == 0) {
            if (mp_player_profiles_us_l39.siege_seen == 0) {
                mp_player_profiles_us_l39.siege_seen = 1;
                return 0x18DE;
            }
        } else {
            if (mp_player_profiles_us_l39.siege_variant_seen == 0) {
                mp_player_profiles_us_l39.siege_variant_seen = 1;
                return 0x18DF;
            }
        }
        break;
    case 1:
        if (p->options.variant == 0) {
            if (mp_player_profiles_us_l39.ctf_seen == 0) {
                mp_player_profiles_us_l39.ctf_seen = 1;
                return 0x18E0;
            }
        } else {
            if (mp_player_profiles_us_l39.ctf_variant_seen == 0) {
                mp_player_profiles_us_l39.ctf_variant_seen = 1;
                return 0x18E1;
            }
        }
        break;
    case 2:
        if (p->options.frag_limit != 0) {
            if (mp_player_profiles_us_l39.limited_deathmatch_seen == 0) {
                mp_player_profiles_us_l39.limited_deathmatch_seen = 1;
                return 0x18E2;
            }
        } else {
            if (mp_player_profiles_us_l39.unlimited_deathmatch_seen == 0) {
                mp_player_profiles_us_l39.unlimited_deathmatch_seen = 1;
                return 0x18E3;
            }
        }
        break;
    }
    return rand_below_mp_us(0x24) + 0x18E4;
}
/* localdecomp:end func_L39_006773A8 */
