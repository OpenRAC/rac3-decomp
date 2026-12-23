#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006CC018 (src/levels/39_multiplayer_menu/L39_006CC018.c) */
/* localdecomp:start func_L39_006C9528 */
extern s32 mp_match_settings_ptr_us;
extern s32 mp_slot_update_channel_us;
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

struct S_006CC018 {
    s32 w;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad[0x19];
};

typedef struct S_006CC018G {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x168 - 8];
    u8 f168;
    u8 pad169[0x644 - 0x169];
    s32 slot[8];
    u8 pad664[8];
} S_006CC018G;
extern S_006CC018G mp_network_state_us;

/* When a global is set and the session flag is on, sends a 0x20-byte message for each of seven
 * slots in use (with a byte from the slot) via func_0014AD08 and marks each slot as -1. */
void mp_team_skin_flush_updates_us(void *object)
{
    s32 i;
    struct S_006CC018 st;

    if (mp_match_settings_ptr_us != 0) {
        if (mp_network_state_us.f168 != 0) {
            for (i = 0; i < 7; i++) {
                if (mp_network_state_us.slot[i] != -1) {
                    st.b6 = *(u8 *)(&mp_network_state_us.slot[i] + 8);
                    st.w = 0;
                    st.b5 = 0;
                    st.b4 = 0;
                    func_0014AD08(0x50, mp_network_state_us.f4, mp_network_state_us.slot[i], mp_slot_update_channel_us, 0x20, &st);
                    mp_network_state_us.slot[i] = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006C9528 */
