#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0068D6D8 (src/levels/39_multiplayer_menu/L39_0068D6D8.c) */
/* localdecomp:start func_L39_0068AFE8 */
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad1[0x169 - 0xC];
    u8 b169;
    u8 pad2[0x2EC - 0x16A];
    s32 w2EC;
} S_0068D6D8_g;

typedef struct {
    u8 pad[0xE0];
    s16 eE0[8];
    s16 eF0[8];
} S_0068D6D8_p;

extern S_0068D6D8_g mp_network_state_us;
__asm__(".extern D_L39_002417C0, 16");
extern S_0068D6D8_p *mp_match_settings_ptr_us;
extern u8 *D_001DC1E4_sda;
__asm__(".extern D_L39_00247A74_0068AFE8, 16");
extern u8 *D_L39_00247A74_0068AFE8;
extern s32 mp_menu_input(void *, s32);

/* Finds the entry index in `mp_match_settings_ptr_us` matching `mp_network_state_us`.w8; returns 0 when none, otherwise
 * returns `mp_menu_input`(a0, a1) != 0 when allowed, else sets 0x2C at offset 0x284 of a slot and
 * returns 1. */
s32 mp_rules_screen_input(void *a0, s32 a1)
{
    s32 idx = -1;
    s32 i;
    u8 *slot;

    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us->eE0[i] == mp_network_state_us.w8) {
            idx = i;
            break;
        }
    }
    if (idx < 0) {
        return 0;
    }
    if ((mp_match_settings_ptr_us == 0 || mp_match_settings_ptr_us->eF0[idx] != 5) && mp_network_state_us.b169 == 0 && mp_network_state_us.w2EC == 0) {
        if ((mp_match_settings_ptr_us == 0 || mp_match_settings_ptr_us->eF0[0] < 7) && a1 != 7) {
            return mp_menu_input(a0, a1) != 0;
        }
        slot = D_L39_00247A74_0068AFE8;
    } else {
        slot = D_001DC1E4_sda;
    }
    *(s32 *)(slot + 0x284) = 0x2C;
    return 1;
}
/* localdecomp:end func_L39_0068AFE8 */
