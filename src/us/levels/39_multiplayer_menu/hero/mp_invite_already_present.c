#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A6938 (src/levels/39_multiplayer_menu/L39_006A61A0.c) */
/* localdecomp:start func_L39_006A4128 */
typedef struct { u8 pad0[0xE0]; s16 f_E0[8]; u8 pad1[0x150 - 0xF0]; s32 f_150[8]; } MpInviteData;
typedef struct { u8 pad0[0x34]; s32 f34; } MpInviteLocalRecord;
extern MpInviteData *mp_match_settings_ptr_us;
extern MpInviteLocalRecord mp_network_state_us;

/* Returns 1 when any of 8 entries of the global state is active (nonnegative) and either its stored
 * value or a global value equals a1, else 0. */
s32 mp_invite_already_present_us(s32 a0, s32 a1)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us->f_E0[i] >= 0 && (mp_match_settings_ptr_us->f_150[i] == a1 || mp_network_state_us.f34 == a1)) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006A4128 */
