#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006C30A0 (src/levels/39_multiplayer_menu/L39_006C20B0.c) */
extern u8 *mp_match_settings_ptr_us;
extern u8 mp_staging_empty_text_us[];
extern u8 *mp_match_settings_ptr_us;
extern s32 mp_staging_local_row_us(void *, s32);
extern s32 mp_staging_row_to_slot(void *, s32);

/* localdecomp:start func_L39_006C0588 */
extern u8 *mp_lobby_context_us;
__asm__(".extern D_L39_002407C0, 16");
extern s32 mp_slot_update_channel_us;
__asm__(".extern D_L39_002412F0, 16");
extern s32 mp_local_player_pads_us[] __attribute__((section(".sdata")));
extern u8 D_L39_00225900[];
extern u8 mp_staging_empty_text_us[];
extern u8 *D_L39_00247A74_006C0588;
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern void mp_menu_run_invite_screen(void *, void *, s32, s32);
extern void mp_staging_edit_player(u8 *, s32, s32);
extern void mp_staging_request_slot_change_us(u8 *, s32, s32);
extern s32 mp_staging_local_player_us(void *, s32, s32 *);
extern s32 mp_staging_local_row_us(void *, s32);
extern void mp_room_slot_update_us(void *, s32, void *, s32, s32, s32, void *);

/* the game-state block at `mp_network_state_us` */
typedef struct {
    s32 w0;
    s32 w4;
    u8 pad8[0x160];
    u8 b168;
    u8 pad169[0x640 - 0x169];
    s32 msg[8];     /* 0x640: pending message target per slot, -1 = none */
    s32 msgArg[8];  /* 0x660 */
    s32 w680;
    s32 w684;
    u32 w688;
} StagingNetworkData;
extern StagingNetworkData D_001A5CD0_006C30A0 __attribute__((section(".data")));

/* the lobby table at `mp_match_settings_ptr_us` */
typedef struct {
    u8 names[8][16];
    u8 e80[8][8];
    s16 hC0[8];
    s16 hD0[8];
    s16 hE0[8];
    s16 hF0[8];
    u8 pad100[0x78];
    s32 w178;
} StagingClanTagsData;

typedef struct {
    s32 f0;
    u8 b4;
    u8 b5;
    u8 b6;
    char pad[0x11];
} StagingPlayerData;

static __inline__ StagingNetworkData *game_006C30A0(void) {
    return &D_001A5CD0_006C30A0;
}

s32 mp_staging_update_ready_us(u8 *obj) {
    void *h = *(void **)(mp_lobby_context_us + 0x3C);
    s32 i;
    s32 a;
    s32 b;
    u8 *p;

    if (mp_match_settings_ptr_us == 0) {
        return 0;
    }
    if (game_006C30A0()->b168 != 0) {
            s32 cnt = 1;
            s32 j;
            for (j = 1; j < 8; j++) {
                s32 *e = &game_006C30A0()->msg[j];
                StagingClanTagsData *q;
                if (*e != -1) {
                    StagingPlayerData s;
                    s.b6 = game_006C30A0()->msgArg[j];
                    s.f0 = 0;
                    s.b5 = 0;
                    s.b4 = 0;
                    func_0014AD08(0x50, game_006C30A0()->w4, *e, mp_slot_update_channel_us, 0x20, &s);
                    *e = -1;
                }
                q = (StagingClanTagsData *)mp_match_settings_ptr_us;
                if (q->hE0[j] != -1 && q->hF0[j] == 6) {
                    cnt++;
                }
            }
            obj[0x2A8] = cnt == ((StagingClanTagsData *)mp_match_settings_ptr_us)->w178;
    }
    if (*(s32 *)(obj + 0x2B8) != 0) {
        if (game_006C30A0()->w680 != 0) {
            if (game_006C30A0()->w684 == 2) {
                switch (*(s32 *)(obj + 0x2B8)) {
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
                    mp_menu_run_invite_screen(D_L39_00247A74_006C0588, mp_staging_empty_text_us, 3, *(u32 *)(obj + 0x2CC) - 1 < 2);
                    break;
                case 5:
                    break;
                }
            }
            *(s32 *)(obj + 0x2B8) = 0;
            game_006C30A0()->w680 = 0;
        }
    } else {
        if (game_006C30A0()->w680 != 0 && game_006C30A0()->w684 == 4) {
            u32 k = game_006C30A0()->w688;
            if (k < 2) {
                *(obj + k + 0x2C8) = 1;
            }
            game_006C30A0()->w680 = 0;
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
            p = (u8 *)mp_local_player_pads_us[a];
        } else {
            if (mp_local_player_pads_us[a] != 0 && ((u8 *)mp_local_player_pads_us[a])[0x558] == 0) {
                StagingClanTagsData *q = (StagingClanTagsData *)mp_match_settings_ptr_us;
                s16 *st = q->hF0;
                s16 *e = &st[b];
                if (*e == 6) {
                    if (game_006C30A0()->b168 != 0) {
                        *e = 0;
                        mp_room_slot_update_us(h, a, q->names[b], q->hC0[b], q->hD0[b], 0, q->e80[b]);
                    } else {
                        mp_staging_request_slot_change_us(obj, 5, a);
                    }
                }
                mp_local_player_pads_us[a] = 0;
            }
            if (mp_local_player_pads_us[a] == 0) {
                s32 k;
                for (k = 0; k < 8; k++) {
                    u8 *c = D_L39_00225900 + k * 0x5C0;
                    if ((c[0x558] != 0 && (*(s32 *)(c + 0x1C4) & 0x20)) || (*(s32 *)(c + 0x1C4) & 0x40)) {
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
            p = (u8 *)mp_local_player_pads_us[a];
        }
        if (p == 0) {
            continue;
        }
        if (*(s32 *)(p + 0x1C4) & 0x20) {
            StagingClanTagsData *q;
            s16 *e;
            s16 *st;
            level_sound_play_now(4, 0, 0);
            q = (StagingClanTagsData *)mp_match_settings_ptr_us;
            st = q->hF0;
            e = &st[b];
            if (*e == 6) {
                if (game_006C30A0()->b168 != 0) {
                    *e = 0;
                    mp_room_slot_update_us(h, a, q->names[b], q->hC0[b], q->hD0[b], 0, q->e80[b]);
                } else {
                    mp_staging_request_slot_change_us(obj, 5, a);
                }
            } else {
                *e = 6;
                mp_room_slot_update_us(h, a, q->names[b], q->hC0[b], q->hD0[b], 6, q->e80[b]);
            }
        }
        if (a > 0 && (*(s32 *)(p + 0x1C4) & 0x40)) {
            StagingClanTagsData *q = (StagingClanTagsData *)mp_match_settings_ptr_us;
            s16 *st = q->hF0;
            s16 *e = &st[b];
            if (*e != 6) {
                mp_staging_edit_player(obj, i, 0);
            } else if (game_006C30A0()->b168 != 0) {
                *e = 0;
                mp_room_slot_update_us(h, a, q->names[b], q->hC0[b], q->hD0[b], 0, q->e80[b]);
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
