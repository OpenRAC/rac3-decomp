#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006C9180 */
typedef struct S_006CBC70V {
    u8 pad[0x30];
    void (*unk_30)(void *, f32 *, f32 *);
    u8 pad2[0x88 - 0x34];
    void (*unk_88)(void *, s32);
    s32 (*unk_8C)(void *);
} S_006CBC70V;
typedef struct TeamSkinWidget {
    /* 0x00 */ u8 pad[4];
    /* 0x04 */ s32 kind;
    /* 0x08 */ u8 pad2[0x60 - 8];
    /* 0x60 */ S_006CBC70V *vt;
} TeamSkinWidget;
typedef struct S_006CBC70O {
    u8 pad[0x110];
    TeamSkinWidget *dev[2];
    u8 pad2[0x290 - 0x118];
    s32 dev_index;
    u8 pad3[0x2A8 - 0x294];
    s32 *team_out;
    s32 *skin_out;
    s32 unk_2B0;
    u8 pad4[0x2B9 - 0x2B4];
    u8 unlock_skin21;
    u8 unlock_skin18;
} S_006CBC70O;

extern s32 mp_menu_pad_event(void *, s32);
extern void mp_team_skin_flush_updates_us(void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_next_selectable(void *, s32);
extern s32 mp_menu_prev_selectable(void *, s32);
extern s32 mp_menu_select_item_us(void *, s32, s32);
extern s32 mp_menu_input(void *, s32);
extern void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
extern u8 *D_001DC1E4_sda;
extern s32 D_001DDA10_sda;
extern s32 D_001DDA14_sda;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern s32 D_L39_002492A0_006C9180;
extern u8 *D_L39_00247A74_006C9180;
extern struct MpNetworkState mp_network_state_us;

typedef struct {
    /* 0x000 */ u8 pad_00[0x284];
    /* 0x284 */ s32 goto_id;
} MpTeamSkinInputData;


/* Read the assigned controller, skip locked skins and write selections through the caller's
   pointers. Return 1 for a handled event or secondary controller, otherwise 0. */
s32 mp_team_skin_input_us(S_006CBC70O *object, s32 mode)
{
    s32 sel;
    s32 i;
    s32 j;
    s32 idx;
    s32 first;
    s32 last;
    s32 kind;
    f32 pos[2];
    MpTeamSkinInputData *p;
    s32 sel2;
    s32 r;

    if (object->unk_2B0 != 0) {
        mode = mp_menu_pad_event(D_001DC1E4_sda, object->unk_2B0);
    }
    mp_team_skin_flush_updates_us(object);
    if (object->dev_index == 1) {
        sel = object->dev[1]->vt->unk_8C(object->dev[1]);
        if (mode == 3 || mode == 4 ASIA_ONLY(|| mode == 6)) {
            level_sound_play_now(3, 0, 0);
            if (mode == 3) {
                sel--;
                if (sel < 0) {
                    sel = object->unlock_skin21 ? 0x15 : 0x14;
                }
                if (sel == 0x12 && object->unlock_skin18 == 0) {
                    sel = 0x11;
                }
            } else if (mode == 4 ASIA_ONLY(|| mode == 6)) {
                sel++;
                if (sel == 0x12 && object->unlock_skin18 == 0) {
                    sel = 0x13;
                }
                if (sel == 0x15 && object->unlock_skin21 == 0) {
                    sel = 0x16;
                }
                if (sel >= 0x16) {
                    sel = 0;
                }
            }
            object->dev[1]->vt->unk_88(object->dev[1], sel);
            *object->skin_out = sel;
            D_001DDA10_sda = sel;
            return 1;
        }
    }
    if (object->team_out != 0) {
        *object->team_out = object->dev[0]->vt->unk_8C(object->dev[0]);
    }
    if (object->skin_out != 0) {
        *object->skin_out = object->dev[1]->vt->unk_8C(object->dev[1]);
    }
    D_L39_002492A0_006C9180 = *object->skin_out;
    D_001DDA14_sda = *object->team_out;

    idx = -1;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us->clients[i] == mp_network_state_us.client) {
            idx = i;
            break;
        }
    }
    if (mp_match_settings_ptr_us != 0 && idx >= 0 && mp_match_settings_ptr_us->slot_states[idx] == 5) {
        goto use_sda;
    }
    if (object->unk_2B0 != 0) {
        if (mode == 2) {
            mp_menu_select_item_us(object, mp_menu_next_selectable(object, -1), 0);
            return 1;
        }
        if (mode == 1) {
            mp_menu_select_item_us(object, mp_menu_prev_selectable(object, -1), 0);
            return 1;
        }
        if (mode == 5) {
            goto use_sda;
        }
    }
    if (mode != 7) goto rest;
    p = D_L39_00247A74_006C9180;
    goto tail;
use_sda:
    p = D_001DC1E4_sda;
tail:
    p->goto_id = 0x2C;
    return 1;
rest:
    if (mp_menu_input(object, mode) != 0) {
        return 1;
    }
    object->dev[object->dev_index]->vt->unk_30(object->dev[object->dev_index], &pos[0], &pos[1]);
    first = -1;
    last = -1;
    for (j = 0; j < 2; j++) {
        if ((kind = object->dev[j]->kind) == 3 || kind == 4 || kind == 5) {
            if (first == -1) {
                first = j;
            }
            last = j;
        }
    }
    sel2 = 0;
    if (object->dev_index != first) {
        sel2 |= 1;
    }
    if (object->dev_index != last) {
        sel2 |= 2;
    }
    mp_menu_highlight_move(object, sel2, 3, 3, 0.602f, pos[1] + -0.0015f);
    r = 0;
    if (object->unk_2B0 != 0) {
        r = 1;
    }
    return r;
}
/* localdecomp:end func_L39_006C9180 */
