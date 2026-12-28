#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/hero.h"
#include "structs/save_types.h"
#include "structs/mp_match.h"

extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern u8 mp_staging_empty_text_us[];
extern s32 mp_staging_local_row_us(void *, s32);
extern s32 mp_staging_row_to_slot(void *, s32);

/* localdecomp:start func_L39_006C0588 */
extern struct MpLobbyContext *mp_lobby_context_us;
__asm__(".extern D_L39_002407C0, 16");
extern s32 mp_slot_update_channel_us;
__asm__(".extern D_L39_002412F0, 16");
extern s32 mp_local_player_pads_us[] __attribute__((section(".sdata")));
extern u8 D_L39_00225900[];
extern u8 *D_L39_00247A74_006C0588;
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern void mp_menu_run_invite_screen(void *, void *, s32, s32);
extern void mp_staging_edit_player(struct MpStagingScreen *, s32, s32);
extern void mp_staging_request_slot_change_us(struct MpStagingScreen *, s32, s32);
extern s32 mp_staging_local_player_us(void *, s32, s32 *);
extern void mp_room_slot_update_us(void *, s32, void *, s32, s32, s32, void *);

/* the game-state block at `mp_network_state_us` */
extern struct Hero D_001A5CD0_006C30A0 __attribute__((section(".data")));


/* Return the network state for the current match. */
static __inline__ struct Hero *game_006C30A0(void) {
    return &D_001A5CD0_006C30A0;
}

/* Count ready slots for the host, service slot notices and check local controllers. Return 1 when
   a change consumes the update, otherwise 0. */
s32 mp_staging_update_ready_us(struct MpStagingScreen *obj) {
    void *h = mp_lobby_context_us->games;
    s32 i;
    s32 a;
    s32 b;
    struct MpStagingUpdateReadyController *p;

    if (mp_match_settings_ptr_us == 0) {
        return 0;
    }
    if (*(u8 *)&game_006C30A0()->momentum.z != 0) {
            s32 cnt = 1;
            s32 j;
            for (j = 1; j < 8; j++) {
                s32 *e = &((s32 *)&game_006C30A0()->target_yaw)[j];
                struct MpMatchSettings *q;
                if (*e != -1) {
                    MpStagingRequestSlotChangeStagingPlayerData s;
                    s.unk_06 = ((s32 *)&game_006C30A0()->unk_660)[j];
                    s.unk_00 = 0;
                    s.unk_05 = 0;
                    s.unk_04 = 0;
                    dme_send_app_us(0x50, *(s32 *)&game_006C30A0()->facing_dir.y, *e, mp_slot_update_channel_us, 0x20, &s);
                    *e = -1;
                }
                q = mp_match_settings_ptr_us;
                if (q->clients[j] != -1 && q->slot_states[j] == 6) {
                    cnt++;
                }
            }
            obj->unk_2A8 = cnt == mp_match_settings_ptr_us->player_count;
    }
    if (obj->action != 0) {
        if (*(s32 *)&game_006C30A0()->zip_last_step.x != 0) {
            if (*(s32 *)&game_006C30A0()->zip_last_step.y == 2) {
                switch (obj->action) {
                case 1:
                    mp_staging_edit_player(obj, mp_staging_local_row_us(obj, 0), 0);
                    break;
                case 3:
                    mp_staging_edit_player(obj, mp_staging_local_row_us(obj, 1), 1);
                    break;
                case 2:
                    mp_staging_edit_player(obj, mp_staging_local_row_us(obj, 1), 0);
                    break;
                case 4:
                    mp_menu_run_invite_screen(D_L39_00247A74_006C0588, mp_staging_empty_text_us, 3, obj->unk_2CC - 1 < 2);
                    break;
                case 5:
                    break;
                }
            }
            obj->action = 0;
            *(s32 *)&game_006C30A0()->zip_last_step.x = 0;
        }
    } else {
        if (*(s32 *)&game_006C30A0()->zip_last_step.x != 0 && *(s32 *)&game_006C30A0()->zip_last_step.y == 4) {
            u32 k = *(u32 *)&game_006C30A0()->zip_last_step.z;
            if (k < 2) {
                *((u8 *)obj + k + 0x2C8) = 1;
            }
            *(s32 *)&game_006C30A0()->zip_last_step.x = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        a = -1;
        mp_staging_local_player_us(obj, i, &a);
        b = mp_staging_row_to_slot(obj, i);
        if (a < 0 || b < 0) {
            continue;
        }
        if (a == 0) {
            if (mp_local_player_pads_us[0] == 0) {
                mp_local_player_pads_us[0] = (s32)D_L39_00225900;
            }
            p = mp_local_player_pads_us[a];
        } else {
            if (mp_local_player_pads_us[a] != 0 && ((u8 *)mp_local_player_pads_us[a])[0x558] == 0) {
                struct MpMatchSettings *q = mp_match_settings_ptr_us;
                s16 *st = q->slot_states;
                s16 *e = &st[b];
                if (*e == 6) {
                    if (*(u8 *)&game_006C30A0()->momentum.z != 0) {
                        *e = 0;
                        mp_room_slot_update_us(h, a, q->names[b], q->skins[b], q->teams[b], 0, q->clan_tags[b]);
                    } else {
                        mp_staging_request_slot_change_us(obj, 5, a);
                    }
                }
                mp_local_player_pads_us[a] = 0;
            }
            if (mp_local_player_pads_us[a] == 0) {
                s32 k;
                for (k = 0; k < 8; k++) {
                    struct MpStagingUpdateReadyController *c = D_L39_00225900 + k * 0x5C0;
                    if ((c->unk_558 != 0 && (c->unk_1C4 & 0x20)) || (c->unk_1C4 & 0x40)) {
                        s32 found = 0;
                        s32 j;
                        for (j = 0; j < 4; j++) {
                            if (mp_local_player_pads_us[j] == (s32)c) {
                                found = 1;
                                break;
                            }
                        }
                        if (!found) {
                            mp_local_player_pads_us[a] = (s32)(D_L39_00225900 + k * 0x5C0);
                            break;
                        }
                    }
                }
            }
            p = mp_local_player_pads_us[a];
        }
        if (p == 0) {
            continue;
        }
        if (p->unk_1C4 & BY_VERSION(0x20, 0x20, 0x80)) {
            struct MpMatchSettings *q;
            s16 *e;
            s16 *st;
            level_sound_play_now(4, 0, 0);
            q = mp_match_settings_ptr_us;
            st = q->slot_states;
            e = &st[b];
            if (*e == 6) {
                if (*(u8 *)&game_006C30A0()->momentum.z != 0) {
                    *e = 0;
                    mp_room_slot_update_us(h, a, q->names[b], q->skins[b], q->teams[b], 0, q->clan_tags[b]);
                } else {
                    mp_staging_request_slot_change_us(obj, 5, a);
                }
            } else {
                *e = 6;
                mp_room_slot_update_us(h, a, q->names[b], q->skins[b], q->teams[b], 6, q->clan_tags[b]);
            }
        }
        if (a > 0 && (p->unk_1C4 & 0x40)) {
            struct MpMatchSettings *q = mp_match_settings_ptr_us;
            s16 *st = q->slot_states;
            s16 *e = &st[b];
            if (*e != 6) {
                mp_staging_edit_player(obj, i, 0);
            } else if (*(u8 *)&game_006C30A0()->momentum.z != 0) {
                *e = 0;
                mp_room_slot_update_us(h, a, q->names[b], q->skins[b], q->teams[b], 0, q->clan_tags[b]);
                mp_staging_edit_player(obj, i, 0);
            } else {
                mp_staging_request_slot_change_us(obj, 2, a);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006C0588 */
