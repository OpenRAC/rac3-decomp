#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

/* NTSC-U version of `mp_city_check_membership`: retry timer 900 frames (PAL 750). */
/* localdecomp:start func_L39_006B90F0 */
__asm__(".extern D_L39_0024D860, 16");
__asm__(".extern D_L39_00247A74_006B90F0, 16");
extern struct MpLobbyContext *mp_lobby_context_us;
extern s32 *D_L39_00247A74_006B90F0;
extern u8 *D_001E2050_sda;
extern u8 *D_001DC204_sda;
extern u8 mp_city_empty_text_us[];
extern s32 timer_tick_us(void *);
extern s32 text_get_us(s32);
extern s32 mp_clan_refresh_us(void *, s32);
extern s32 mp_clan_get_opponent(void *, void *, void *);
typedef struct {
    u8 pad0[0x2F0];
    s32 state;
    u8 pad2F4[0x308 - 0x2F4];
    s32 opponent_id;
    u8 pad30C[4];
    s32 membership_timer;
} CityScreen;

extern s32 mp_menu_message_box(void *, s32, void *, s32, s32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x284];
    /* 0x284 */ s32 goto_id;
} MpCityCheckMembershipData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ void *clan;
} SdaDataView2View;



/* Recheck clan or challenge eligibility when the timer expires. Return 0 when redirecting out of
   the channel, 1 to stay. */
s32 mp_city_check_membership_us(void *self) {
    CityScreen *arg0 = self;
    s32 buf[2];
    s32 ok;
    u8 *net;

    timer_tick_us(&arg0->membership_timer);
    if (arg0->membership_timer > 0) {
        return 1;
    }
    arg0->membership_timer = 0x384;
    ok = 1;
    net = (void *)mp_lobby_context_us->clan;
    switch (arg0->state) {
    case 1:
        break;
    case 3:
        mp_clan_refresh_us(net, 0);
        if (*(s32 *)net < 0) {
            s32 *p = D_L39_00247A74_006B90F0;

            ok = 0;
            mp_menu_message_box(p, text_get_us(0x1732), mp_city_empty_text_us, 4, 0, 0.6f);
        } else if (!mp_clan_get_opponent(((SdaDataView2View *)D_001E2050_sda)->clan, &buf[0], &buf[1])
                   || buf[0] != arg0->opponent_id) {
            s32 *p = D_L39_00247A74_006B90F0;

            ok = 0;
            mp_menu_message_box(p, text_get_us(0x1733), mp_city_empty_text_us, 4, 0, 0.6f);
        }
        break;
    case 2:
        mp_clan_refresh_us(net, 0);
        if (*(s32 *)net < 0) {
            s32 *p = D_L39_00247A74_006B90F0;

            ok = 0;
            mp_menu_message_box(p, text_get_us(0x1732), mp_city_empty_text_us, 4, 0, 0.6f);
        }
        break;
    default:
        ok = 0;
        break;
    }
    if (!ok) {
        MpCityCheckMembershipData *g = D_001DC204_sda;

        if ((u32)arg0->state >= 2) {
            if (*(s32 *)net < 0) {
                g->goto_id = 0x19;
            } else if (net[0x34] != 0) {
                g->goto_id = 9;
            } else {
                g->goto_id = 6;
            }
        } else {
            g->goto_id = 0x19;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_006B90F0 */
