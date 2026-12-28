#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_ui.h"

/*
 * NTSC-U version of `mp_profile_flag_test`: no *D_L39_00241120 >= 2 test; the flag byte at
 * 0x1A5995.
 */
/* localdecomp:start func_L39_00645FE0 */
#ifdef VERSION_ASIA
extern s32 *local_player_count_ptr;
__asm__(".extern local_player_count_ptr, 4");
#endif
extern u8 mp_help_messages_enabled_us __attribute__((section(".data")));
extern s32 D_001D72F4_sda;
extern s32 mp_local_profile_indices_us[] __attribute__((section(".sdata")));
extern struct MpPlayerProfiles mp_player_profiles_us_l39[];

/* Tests bit flag of the local player's profile flags. Returns 1 for a remote player, with more
   than one local player and in the other cases where the flag does not apply. */
s32 mp_profile_flag_test_us(struct MpHero *o, s32 n) {
    if (o->is_local == 0 || mp_help_messages_enabled_us == 0) {
        return 1;
    }
    if (D_001D72F4_sda != 0) {
        return 1;
    }
#ifdef VERSION_ASIA
    if (*local_player_count_ptr >= 2) {
        return 1;
    }
#endif
    return mp_player_profiles_us_l39[mp_local_profile_indices_us[o->local_player]].bits[n / 32] & (1 << (n % 32));
}
/* localdecomp:end func_L39_00645FE0 */
