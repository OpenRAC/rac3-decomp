#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_city_check_membership.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_game_settings_dispose(void *, s32);

/* declared by functions of L39_006BBB38.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;

/* localdecomp:start func_L39_006BBC08 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00247914, 16");
extern s32 *mp_menu_manager;
extern u8 *mp_lobby_context_sda;
extern u8 *mp_menu_manager_sda;
extern u8 mp_city_empty_text[];
extern s32 timer_tick(void *);
extern s32 text_get(s32);
extern s32 mp_clan_refresh(void *, s32);
extern s32 mp_clan_get_opponent(void *, void *, void *);
typedef struct {
    u8 pad0[0x2F0];
    s32 channelType;
    u8 pad2F4[0x308 - 0x2F4];
    s32 opponentId;
    u8 pad30C[4];
    s32 membershipTimer;
} CityScreen;

extern s32 mp_menu_message_box(void *, s32, void *, s32, s32, f32);

/*
 * Recheck clan or challenge eligibility when the timer expires. Return 0 when redirecting out of
 * the channel, 1 to stay.
 */
s32 mp_city_check_membership(void *page) {
    CityScreen *screen = page;
    s32 challenge[2];
    s32 ok;
    u8 *clan;

    timer_tick(&screen->membershipTimer);
    if (screen->membershipTimer > 0) {
        return 1;
    }
    screen->membershipTimer = 0x2EE;
    ok = 1;
    clan = mp_lobby_context->clan;
    switch (screen->channelType) {
    case 1:
        break;
    case 3:
        mp_clan_refresh(clan, 0);
        if (*(s32 *)clan < 0) {
            struct MpMenuManager *manager = mp_menu_manager;

            ok = 0;
            mp_menu_message_box(manager, text_get(0x1732), mp_city_empty_text, 4, 0, 0.6f);
        } else if (!mp_clan_get_opponent(((struct MpLobbyContext *)mp_lobby_context_sda)->clan, &challenge[0], &challenge[1])
                   || challenge[0] != screen->opponentId) {
            struct MpMenuManager *manager = mp_menu_manager;

            ok = 0;
            mp_menu_message_box(manager, text_get(0x1733), mp_city_empty_text, 4, 0, 0.6f);
        }
        break;
    case 2:
        mp_clan_refresh(clan, 0);
        if (*(s32 *)clan < 0) {
            struct MpMenuManager *manager = mp_menu_manager;

            ok = 0;
            mp_menu_message_box(manager, text_get(0x1732), mp_city_empty_text, 4, 0, 0.6f);
        }
        break;
    default:
        ok = 0;
        break;
    }
    if (!ok) {
        struct MpMenuManager *stack = mp_menu_manager_sda;

        if ((u32)screen->channelType >= 2) {
            if (*(s32 *)clan < 0) {
                stack->goto_id = 0x19;
            } else if (clan[0x34] != 0) {
                stack->goto_id = 9;
            } else {
                stack->goto_id = 6;
            }
        } else {
            stack->goto_id = 0x19;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_006BBC08 */
