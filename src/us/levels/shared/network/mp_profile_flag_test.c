#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00648840 (src/levels/shared/L39_006487E8.c): no *D_L39_00241120 >= 2 test; the flag byte at 0x1A5995 */
/* localdecomp:start func_L39_00645FE0 */
typedef struct { u8 pad[0xF0]; s32 bits[64]; } MpProfileFlags;
extern u8 mp_help_messages_enabled_us __attribute__((section(".data")));
extern s32 D_001D72F4_sda;
extern s32 mp_local_profile_indices_us[] __attribute__((section(".sdata")));
extern MpProfileFlags mp_player_profiles_us_l39[];

s32 mp_profile_flag_test_us(u8 *o, s32 n) {
    if (o[0x1A14] == 0 || mp_help_messages_enabled_us == 0) {
        return 1;
    }
    if (D_001D72F4_sda != 0) {
        return 1;
    }
    return mp_player_profiles_us_l39[mp_local_profile_indices_us[o[0x24C9]]].bits[n / 32] & (1 << (n % 32));
}
/* localdecomp:end func_L39_00645FE0 */
