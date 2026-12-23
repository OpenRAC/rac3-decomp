#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A5CE0 (src/levels/39_multiplayer_menu/L39_006A5CE0.c) */
/* localdecomp:start func_L39_006A34D0 */
typedef struct S_006A5CE0_P {
    u8 pad[0xE0];
    s16 id[8];
    s16 state[8];
} S_006A5CE0_P;
extern S_006A5CE0_P *mp_match_settings_ptr_us;
extern u8 *D_L39_00247A74_006A34D0;
typedef struct S_006A5CE0_G {
    s32 f0;
    s32 f4;
    s32 f8;
} S_006A5CE0_G;
extern S_006A5CE0_G mp_network_state_us;
extern void mp_invite_send_slot_notices_us(void *);
extern void mp_invite_refresh_buddies(void *);
extern void mp_invite_refresh_clan(void *);
extern void mp_invite_refresh_recent(void *);
extern void mp_invite_pick_buddy(void *);
extern void mp_invite_pick_member(void *);
extern void mp_invite_pick_recent(void *);
extern void mp_invite_find_player(void *);
extern s32 mp_menu_input(void *, s32);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

typedef struct S_006A5CE0_VT {
    u8 pad[0x30];
    void (*getpos)(void *, f32 *, f32 *);
} S_006A5CE0_VT;

/* Menu input handler: refreshes the menu, returns 1 when the selected player's state is 5, handles
 * button 7 by running the handler for the selected item (0-4), else passes the input on and updates
 * the arrow flags at the selected item's position. */
s32 mp_invite_input_us(u8 *this, s32 arg)
{
    u8 *p;
    s32 i;
    s32 j;
    s32 idx;
    s32 sel;
    s32 first;
    s32 last;
    s32 flags;
    u8 **items;
    f32 pos[2];
    f32 y;

    mp_invite_send_slot_notices_us(this);
    idx = -1;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us->id[i] == mp_network_state_us.f8) {
            idx = i;
            break;
        }
    }
    if (mp_match_settings_ptr_us != 0 && idx >= 0 && mp_match_settings_ptr_us->state[idx] == 5) {
        *(s32 *)(D_L39_00247A74_006A34D0 + 0x284) = 0x2C;
        return 1;
    }
    mp_invite_refresh_buddies(this);
    mp_invite_refresh_clan(this);
    mp_invite_refresh_recent(this);
    if (arg == 7) {
        switch (*(u32 *)(this + 0x290)) {
        case 0:
            mp_invite_pick_buddy(this);
            return 1;
        case 1:
            mp_invite_pick_member(this);
            return 1;
        case 2:
            mp_invite_pick_recent(this);
            return 1;
        case 3:
            mp_invite_find_player(this);
            return 1;
        case 4:
            *(s32 *)(D_L39_00247A74_006A34D0 + 0x284) = 0x2C;
            return 1;
        }
    }
    if (mp_menu_input(this, arg)) {
        return 1;
    }
    sel = *(s32 *)(this + 0x290);
    if (sel == -1) {
        return 0;
    }
    items = (u8 **)(this + 0x110);
    p = *(u8 **)((u8 *)items + (sel << 2));
    (*(S_006A5CE0_VT **)(p + 0x60))->getpos(p, &pos[0], &pos[1]);
    first = -1;
    last = -1;
    for (j = 0; j < 5; j++) {
        if (*(s32 *)(items[j] + 4) == 3) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (*(s32 *)(items[j] + 4) == 4) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (*(s32 *)(items[j] + 4) == 5) {
            if (first == -1) {
                first = j;
            }
            last = j;
        }
    }
    flags = *(s32 *)(this + 0x290) != first;
    if (*(s32 *)(this + 0x290) != last) {
        flags |= 2;
    }
    y = pos[1];
    mp_menu_highlight_move(this, flags, 3, 3, pos[0], y);
    return 0;
}
/* localdecomp:end func_L39_006A34D0 */
