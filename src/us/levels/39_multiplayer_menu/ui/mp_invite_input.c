#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006A34D0 */
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern u8 *D_L39_00247A74_006A34D0;
typedef struct S_006A5CE0_G {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ void *unk_60;
} MpInviteInputData;


/* Menu input handler: refreshes the menu, returns 1 when the selected player's state is 5, handles
 * button 7 by running the handler for the selected item (0-4), else passes the input on and updates
 * the arrow flags at the selected item's position. */
s32 mp_invite_input_us(struct MpTitledListScreen *this, s32 arg)
{
    MpInviteInputData *p;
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
        if (mp_match_settings_ptr_us->clients[i] == mp_network_state_us.unk_08) {
            idx = i;
            break;
        }
    }
    if (mp_match_settings_ptr_us != 0 && idx >= 0 && mp_match_settings_ptr_us->slot_states[idx] == 5) {
        ((DataView2View2View2View2 *)D_L39_00247A74_006A34D0)->unk_284 = 0x2C;
        return 1;
    }
    mp_invite_refresh_buddies(this);
    mp_invite_refresh_clan(this);
    mp_invite_refresh_recent(this);
    if (arg == 7 KOREA_ONLY(|| arg == 6)) {
        switch (this->state) {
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
            ((DataView2View2View2View2 *)D_L39_00247A74_006A34D0)->unk_284 = 0x2C;
            return 1;
        }
    }
    if (mp_menu_input(this, arg)) {
        return 1;
    }
    sel = this->state;
    if (sel == -1) {
        return 0;
    }
    items = (u8 **)(&this->unk_64[172]);
    p = *(u8 **)((u8 *)items + (sel << 2));
    (((S_006A5CE0_VT *)p->unk_60))->getpos(p, &pos[0], &pos[1]);
    first = -1;
    last = -1;
    for (j = 0; j < 5; j++) {
        if (((struct MpWidget *)items[j])->state == 3) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (((struct MpWidget *)items[j])->state == 4) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (((struct MpWidget *)items[j])->state == 5) {
            if (first == -1) {
                first = j;
            }
            last = j;
        }
    }
    flags = this->state != first;
    if (this->state != last) {
        flags |= 2;
    }
    y = pos[1];
    mp_menu_highlight_move(this, flags, 3, 3, pos[0], y);
    return 0;
}
/* localdecomp:end func_L39_006A34D0 */
