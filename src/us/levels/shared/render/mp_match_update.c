#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00670438 (src/levels/shared/L39_006702A0.c): 250 -> 300 */
extern s32 mp_status_message_count_us;
extern s32 mp_status_message_count_us;
extern s32 mp_status_message_timers_us[] __attribute__((section(".sdata")));

/* localdecomp:start func_L39_0066DAE8 */
typedef struct { s16 a; s16 b; } MpKillDeathPair;
typedef struct { s32 a; s32 b; s32 pad[2]; s32 f10; } MpFeedTimer;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[4];
    MpKillDeathPair f18[8];
    u8 pad38[0x198 - 0x38];
    s16 f198[8];
    s32 f1A8;
    u8 pad1AC[0x1B8 - 0x1AC];
    MpFeedTimer f1B8[3];
    u8 pad1F4[0x210 - 0x1F4];
    s32 *f210;
} MpMatchState;
typedef struct {
    u8 pad0[0xD0];
    s16 hD0[8];
    s16 hE0[8];
    u8 padF0[0x180 - 0xF0];
    s32 f180;
    u8 pad184[0x197 - 0x184];
    s8 b197;
    s8 b198;
    u8 pad199[4];
    s8 b19D;
} MpGameRules;
typedef struct {
    u8 pad0[0xBC];
    u8 bBC;
    u8 padBD[0x128 - 0xBD];
    s32 f128;
    s32 f12C;
    u8 pad130[0x168 - 0x130];
    u8 b168;
} MpMatchNetState;
typedef struct { u8 pad0[0x40]; s32 f40; } V_00670438;
typedef struct { s32 f0; V_00670438 *f4; } W_00670438;
typedef struct { u8 pad[0x2558]; W_00670438 *f2558; } Z_00670438;
typedef struct { u8 pad[0x2524]; s32 f2524; u8 pad2528[0x2534 - 0x2528]; s32 f2534; } X_00670438;

extern MpMatchState D_L39_00352A40_0066DAE8;
extern u8 D_L39_00352C58_0066DAE8[][0x30];
extern s32 mp_status_message_timers_us[] __attribute__((section(".sdata")));
extern s32 mp_status_message_count_us;
extern s32 *mp_local_player_count_us;
extern MpGameRules *D_L39_002417C0_0066DAE8;
extern MpMatchNetState mp_network_state_us;
extern s32 D_001A5FC0[];
extern f32 mp_rating_penalty_after_seconds_us[];
__asm__(".extern D_L39_00246540, 1");
extern s32 mp_profiles_start_state_us;
extern s32 mp_last_local_player_index_us;
extern u8 mp_match_end_requested_us;
extern Z_00670438 *mp_player_objects_us[] __attribute__((section(".sdata")));

extern X_00670438 *hero_local_get(s32);
extern void rumble_stop_all(s32);
extern void frame_draw_callback_add(void (*)(void), s32);
extern void mp_match_result_banner_draw(void);
extern s32 mp_status_messages_draw(void);
extern void mp_kill_feed_draw(void);
extern void level_request_mp(s32, s32);
extern void func_001206F4(u8 *, u8 *);
extern void mp_match_state_send_us(s32);
extern void mp_match_end_broadcast_us(s32);
extern void mp_rating_penalty_apply(void);

/* Per-frame update for a timed screen: counts a timer and adds a draw callback, and at 300 frames
 * sets a global mode and calls `level_request_mp`; otherwise ticks down a list of timers, removing
 * finished ones. */
void mp_match_update_us(void) {
    s32 i;
    if (D_L39_00352A40_0066DAE8.f1B8[2].f10 != 0) {
        for (i = 0; i < *mp_local_player_count_us; i++) {
            rumble_stop_all(hero_local_get(i)->f2534);
        }
        do { D_L39_00352A40_0066DAE8.f1B8[2].f10++; } while (0);
        frame_draw_callback_add(mp_match_result_banner_draw, hero_local_get(0)->f2524);
        if (D_L39_00352A40_0066DAE8.f1B8[2].f10 >= 300) {
            do {
                if (D_001A5FC0[0] != 0) { mp_profiles_start_state_us = 3; } else { mp_profiles_start_state_us = 4; }
                mp_last_local_player_index_us = 0;
            } while (0);
            level_request_mp(0x27, 1);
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
                    func_001206F4(D_L39_00352C58_0066DAE8[i], D_L39_00352C58_0066DAE8[n]);
                }
            }
        }
        frame_draw_callback_add((void (*)(void))mp_status_messages_draw, 0);
    }
    D_L39_00352A40_0066DAE8.fC = mp_network_state_us.f12C;
    if (D_L39_00352A40_0066DAE8.f4 == -1) {
        D_L39_00352A40_0066DAE8.f4 = mp_network_state_us.f128;
        D_L39_00352A40_0066DAE8.f8 = 1;
        if (mp_network_state_us.b168 != 0) {
            mp_match_state_send_us(-1);
        }
    }
    if (mp_match_end_requested_us != 0 || (D_L39_00352A40_0066DAE8.f0 != -1 && mp_network_state_us.f128 - D_L39_00352A40_0066DAE8.f4 >= D_L39_00352A40_0066DAE8.f0)) {
        mp_match_end_broadcast_us(1);
    }
    {
        s32 d = mp_network_state_us.f128 - D_L39_00352A40_0066DAE8.f4;
        if (mp_network_state_us.bBC == 0 && d > 0 && mp_rating_penalty_after_seconds_us[0] * 1000.0f < (f32)d) {
            mp_rating_penalty_apply();
        }
    }
    if (mp_network_state_us.b168 != 0 && D_L39_00352A40_0066DAE8.f1B8[2].f10 == 0) {
        switch (D_L39_002417C0_0066DAE8->f180) {
        case 0:
            if (D_L39_00352A40_0066DAE8.f10 != -1) {
                mp_match_end_broadcast_us(3);
            }
            break;
        case 1: {
            s32 n = D_L39_002417C0_0066DAE8->b198;
            if (n > 0) {
                s32 *r = D_L39_00352A40_0066DAE8.f210;
                if (r[2] >= n) {
                    D_L39_00352A40_0066DAE8.f10 = 0;
                } else {
                    if (r[3] < n) {
                        break;
                    }
                    D_L39_00352A40_0066DAE8.f10 = 1;
                }
                mp_match_end_broadcast_us(4);
            }
            break;
        }
        case 2:
            if (D_L39_002417C0_0066DAE8 != 0 && D_L39_002417C0_0066DAE8->b197 > 0) {
                s32 i;
                for (i = 0; i < 8; i++) {
                    if (D_L39_002417C0_0066DAE8->b19D != 0) {
                        s32 sum = 0;
                        s32 j;
                        for (j = 0; j < 8; j++) {
                            if (D_L39_002417C0_0066DAE8->hE0[j] != -1 && D_L39_002417C0_0066DAE8->hD0[j] == i) {
                                sum += D_L39_00352A40_0066DAE8.f18[j].a - D_L39_00352A40_0066DAE8.f198[j];
                            }
                        }
                        if (sum >= D_L39_002417C0_0066DAE8->b197) {
                            D_L39_00352A40_0066DAE8.f10 = i;
                            mp_match_end_broadcast_us(2);
                            break;
                        }
                    } else if (D_L39_002417C0_0066DAE8->hE0[i] != -1 && D_L39_00352A40_0066DAE8.f18[i].a - D_L39_00352A40_0066DAE8.f198[i] >= D_L39_002417C0_0066DAE8->b197) {
                        D_L39_00352A40_0066DAE8.f10 = mp_player_objects_us[i]->f2558->f4->f40;
                        mp_match_end_broadcast_us(2);
                        break;
                    }
                }
            }
            break;
        }
    }
    if (D_L39_00352A40_0066DAE8.f1A8 != 0 && D_L39_002417C0_0066DAE8 != 0) {
        s32 k;
        frame_draw_callback_add(mp_kill_feed_draw, 0);
        for (k = 0; k < 3; k++) {
            if (D_L39_00352A40_0066DAE8.f1B8[k].b != 0) {
                D_L39_00352A40_0066DAE8.f1B8[k].b--;
            } else if (D_L39_00352A40_0066DAE8.f1B8[k].a != 0) {
                if (--D_L39_00352A40_0066DAE8.f1B8[k].a == 0) {
                    D_L39_00352A40_0066DAE8.f1A8--;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0066DAE8 */
