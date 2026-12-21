#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern s32 mp_loading_weapon_enabled();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_loading_weapon_enabled */
extern u8 *net_game_settings[];
extern s32 mp_weapon_mask_index(void);

/* mp_loading_weapon_enabled: Read the selected weapon bit at settings offset 0x199. Return 1
   when there are no settings. The caller supplies a weapon ID through the unprototyped
   declaration. */
s32 mp_loading_weapon_enabled(void) {
    u8 *settings = net_game_settings[0];
    s32 enabled = 1;
    if (settings != 0) {
        s32 weaponMask = settings[409];
        /* The matched call leaves the incoming weapon ID implicit. */
        enabled = (weaponMask >> mp_weapon_mask_index()) & 1;
    }
    return enabled;
}
/* localdecomp:end mp_loading_weapon_enabled */

LINKER_REMNANT("asm/mp_core/remnants", func_00298AD0);
