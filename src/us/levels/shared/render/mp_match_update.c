#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_hero.h"
#include "structs/render_types.h"

/*
 * NTSC-U version of `mp_match_update` in src/levels/shared/render/mp_status_messages_draw.c.
 * Constants changed from PAL to NTSC-U: 250 -> 300.
 */
extern s32 mp_status_message_count_us;
extern s32 mp_status_message_timers_us[] __attribute__((section(".sdata")));

/* localdecomp:start func_L39_0066DAE8 */
typedef struct {
    /* 0x00 */ s16 a;
    /* 0x02 */ s16 b;
} MpKillDeathPair;
typedef struct {
    s32 unk_00;
    s32 time;
    s32 unk_08;
    s32 client_count;
    s32 unk_10;
    u8 pad14[4];
    MpKillDeathPair unk_18[8];
    u8 pad38[0x198 - 0x38];
    s16 unk_198[8];
    s32 timer;
    u8 pad1AC[0x1B8 - 0x1AC];
    MpFeedTimer unk_1B8[3];
    u8 pad1F4[0x210 - 0x1F4];
    s32 *unk_210;
} MpMatchState;
typedef struct {
    u8 pad0[0xD0];
    s16 unk_D0[8];
    s16 unk_E0[8];
    u8 padF0[0x180 - 0xF0];
    s32 state;
    u8 pad184[0x197 - 0x184];
    s8 unk_197;
    s8 unk_198;
    u8 pad199[4];
    s8 unk_19D;
} MpGameRules;
typedef struct {
    /* 0x0000 */ u8 pad[0x2524];
    /* 0x2524 */ s32 body_moby;
    /* 0x2528 */ u8 pad2528[0x2534 - 0x2528];
    /* 0x2534 */ s32 unk_2534;
} X_00670438;

extern MpMatchState D_L39_00352A40_0066DAE8;
extern u8 D_L39_00352C58_0066DAE8[][0x30];
extern s32 *mp_local_player_count_us;
extern MpGameRules *D_L39_002417C0_0066DAE8;
extern struct MpNetworkState mp_network_state_us;
extern s32 D_001A5FC0[];
extern f32 mp_rating_penalty_after_seconds_us[];
__asm__(".extern D_L39_00246540, 1");
extern s32 mp_profiles_start_state_us;
extern s32 mp_last_local_player_index_us;
extern u8 mp_match_end_requested_us;
extern struct MpHero *mp_player_objects_us[] __attribute__((section(".sdata")));

extern X_00670438 *hero_local_get_us(s32);
extern void rumble_stop_all(s32);
extern void frame_draw_callback_add(void (*)(void), s32);
extern void mp_match_result_banner_draw(void);
extern s32 mp_status_messages_draw(void);
extern void mp_kill_feed_draw(void);
extern void level_request_mp_us(s32, s32);
extern void mp_strcpy_us(u8 *, u8 *);
extern void mp_match_state_send_us(s32);
extern void mp_match_end_broadcast_us(s32);
extern void mp_rating_penalty_apply_us(void);

/* Per-frame update for a timed screen: counts a timer and adds a draw callback, and at 300 frames
 * sets a global mode and calls `level_request_mp_us`; otherwise ticks down a list of timers, removing
 * finished ones. */
void mp_match_update_us(void) {
    s32 i;
    if (D_L39_00352A40_0066DAE8.unk_1B8[2].counter != 0) {
        for (i = 0; i < *mp_local_player_count_us; i++) {
            rumble_stop_all(hero_local_get_us(i)->unk_2534);
        }
        do { D_L39_00352A40_0066DAE8.unk_1B8[2].counter++; } while (0);
        frame_draw_callback_add(mp_match_result_banner_draw, hero_local_get_us(0)->body_moby);
        if (D_L39_00352A40_0066DAE8.unk_1B8[2].counter >= 300) {
            do {
                if (D_001A5FC0[0] != 0) { mp_profiles_start_state_us = 3; } else { mp_profiles_start_state_us = 4; }
                mp_last_local_player_index_us = 0;
            } while (0);
            level_request_mp_us(0x27, 1);
        }
        return;
    }
    if (mp_status_message_count_us != 0) {
        for (i = 0; i < mp_status_message_count_us; i++) {
            if (--mp_status_message_timers_us[i] == 0) {
                s32 n = mp_status_message_count_us - 1;
                mp_status_message_count_us = n;
                if (i < n) {
                    mp_status_message_timers_us[i] = mp_status_message_timers_us[n];
                    mp_strcpy_us(D_L39_00352C58_0066DAE8[i], D_L39_00352C58_0066DAE8[n]);
                }
            }
        }
        frame_draw_callback_add((void (*)(void))mp_status_messages_draw, 0);
    }
    D_L39_00352A40_0066DAE8.client_count = mp_network_state_us.client_count;
    if (D_L39_00352A40_0066DAE8.time == -1) {
        D_L39_00352A40_0066DAE8.time = mp_network_state_us.time;
        D_L39_00352A40_0066DAE8.unk_08 = 1;
        if (mp_network_state_us.host != 0) {
            mp_match_state_send_us(-1);
        }
    }
    if (mp_match_end_requested_us != 0 || (D_L39_00352A40_0066DAE8.unk_00 != -1 && mp_network_state_us.time - D_L39_00352A40_0066DAE8.time >= D_L39_00352A40_0066DAE8.unk_00)) {
        mp_match_end_broadcast_us(1);
    }
    {
        s32 d = mp_network_state_us.time - D_L39_00352A40_0066DAE8.time;
        if (mp_network_state_us.unk_BC == 0 && d > 0 && mp_rating_penalty_after_seconds_us[0] * 1000.0f < (f32)d) {
            mp_rating_penalty_apply_us();
        }
    }
    if (mp_network_state_us.host != 0 && D_L39_00352A40_0066DAE8.unk_1B8[2].counter == 0) {
        switch (D_L39_002417C0_0066DAE8->state) {
        case 0:
            if (D_L39_00352A40_0066DAE8.unk_10 != -1) {
                mp_match_end_broadcast_us(3);
            }
            break;
        case 1: {
            s32 n = D_L39_002417C0_0066DAE8->unk_198;
            if (n > 0) {
                s32 *r = D_L39_00352A40_0066DAE8.unk_210;
                if (r[2] >= n) {
                    D_L39_00352A40_0066DAE8.unk_10 = 0;
                } else {
                    if (r[3] < n) {
                        break;
                    }
                    D_L39_00352A40_0066DAE8.unk_10 = 1;
                }
                mp_match_end_broadcast_us(4);
            }
            break;
        }
        case 2:
            if (D_L39_002417C0_0066DAE8 != 0 && D_L39_002417C0_0066DAE8->unk_197 > 0) {
                s32 i;
                for (i = 0; i < 8; i++) {
                    if (D_L39_002417C0_0066DAE8->unk_19D != 0) {
                        s32 sum = 0;
                        s32 j;
                        for (j = 0; j < 8; j++) {
                            if (D_L39_002417C0_0066DAE8->unk_E0[j] != -1 && D_L39_002417C0_0066DAE8->unk_D0[j] == i) {
                                sum += D_L39_00352A40_0066DAE8.unk_18[j].a - D_L39_00352A40_0066DAE8.unk_198[j];
                            }
                        }
                        if (sum >= D_L39_002417C0_0066DAE8->unk_197) {
                            D_L39_00352A40_0066DAE8.unk_10 = i;
                            mp_match_end_broadcast_us(2);
                            break;
                        }
                    } else if (D_L39_002417C0_0066DAE8->unk_E0[i] != -1 && D_L39_00352A40_0066DAE8.unk_18[i].a - D_L39_00352A40_0066DAE8.unk_198[i] >= D_L39_002417C0_0066DAE8->unk_197) {
                        D_L39_00352A40_0066DAE8.unk_10 = ((MpMatchUpdateView *)mp_player_objects_us[i]->net_data)->unk_04->unk_40;
                        mp_match_end_broadcast_us(2);
                        break;
                    }
                }
            }
            break;
        }
    }
    if (D_L39_00352A40_0066DAE8.timer != 0 && D_L39_002417C0_0066DAE8 != 0) {
        s32 k;
        frame_draw_callback_add(mp_kill_feed_draw, 0);
        for (k = 0; k < 3; k++) {
            if (D_L39_00352A40_0066DAE8.unk_1B8[k].b != 0) {
                D_L39_00352A40_0066DAE8.unk_1B8[k].b--;
            } else if (D_L39_00352A40_0066DAE8.unk_1B8[k].a != 0) {
                if (--D_L39_00352A40_0066DAE8.unk_1B8[k].a == 0) {
                    D_L39_00352A40_0066DAE8.timer--;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0066DAE8 */
