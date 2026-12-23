#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A7928 (src/levels/39_multiplayer_menu/L39_006A7928.c) */
/* localdecomp:start func_L39_006A5070 */
__asm__(".extern D_L39_0024D860, 16");
__asm__(".extern D_L39_00247A74_006A5070, 16");
extern s32 **mp_lobby_context_us;
extern s32 *D_L39_00247A74_006A5070;
extern s32 mp_network_state_us[];
extern s32 *D_001DC1E4_sda;
extern void func_00199190(void);
extern void mp_game_leave_us(s32);
extern void mp_channel_join_us(s32, s32, s32);
extern void mp_city_set_channel_us(s32, s32);

/* Per-frame menu step: calls func_00199190, then either sets one global to 0x15 when a flag is set,
 * or runs three menu helpers on its tables and sets that global to 0x1F. */
void mp_results_return_to_city_us(void)
{
    s32 s;

    func_00199190();
    if (mp_network_state_us[0x174 / 4] != 0) {
        D_001DC1E4_sda[0x284 / 4] = 0x15;
    } else {
        mp_game_leave_us(((s32 *)mp_lobby_context_us)[0x3C / 4]);
        s = D_L39_00247A74_006A5070[0xE0 / 4];
        mp_channel_join_us(((s32 *)mp_lobby_context_us)[0x4C / 4], mp_network_state_us[0x78 / 4], 0);
        mp_city_set_channel_us(s, mp_network_state_us[0x78 / 4]);
        D_L39_00247A74_006A5070[0x284 / 4] = 0x1F;
    }
}
/* localdecomp:end func_L39_006A5070 */
