#include "common.h"

/* localdecomp:start func_L39_0068D6D8 */
/*
 * mp_rules_screen_input: Handles one menu event for the rules page (screen 1, vtable
 * D_L39_0047C520). It finds the local player's slot in the room's player table (D_L39_00241640,
 * eight ids) and returns 0 when there is none. Unless the player's state is 5, the player is
 * signed out or the game has started (slot 0 state 7 or more), or the event is Cross (7), the
 * event goes to mp_menu_input and its result is returned. In the other cases it asks for back
 * (0x2C) and returns 1.
 */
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

extern S_0068D6D8_g D_001A5CD0;
__asm__(".extern D_L39_00241640, 16");
extern S_0068D6D8_p *D_L39_00241640;
extern u8 *D_001DC204_sda;
__asm__(".extern D_L39_00247914, 16");
extern u8 *D_L39_00247914;
extern s32 func_L39_0068AEF8(void *, s32);

s32 func_L39_0068D6D8(void *menu, s32 event)
{
    s32 slot_index = -1;
    s32 i;
    u8 *manager;

    for (i = 0; i < 8; i++) {
        if (D_L39_00241640->eE0[i] == D_001A5CD0.w8) {
            slot_index = i;
            break;
        }
    }
    if (slot_index < 0) {
        return 0;
    }
    if ((D_L39_00241640 == 0 || D_L39_00241640->eF0[slot_index] != 5) && D_001A5CD0.b169 == 0 && D_001A5CD0.w2EC == 0) {
        if ((D_L39_00241640 == 0 || D_L39_00241640->eF0[0] < 7) && event != 7) {
            return func_L39_0068AEF8(menu, event) != 0;
        }
        manager = D_L39_00247914;
    } else {
        manager = D_001DC204_sda;
    }
    *(s32 *)(manager + 0x284) = 0x2C;
    return 1;
}
/* localdecomp:end func_L39_0068D6D8 */
