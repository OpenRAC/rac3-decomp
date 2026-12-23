#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_local_players_leave.h"

typedef struct {
    u8 pad0[0x20];
    void (*f20)(void *, s32, s32);
    u8 pad24[0x4C - 0x24];
    void (*f4C)(void *, s32, s32);
} MpStartWidgetMethods;
typedef struct {
    u8 pad0[0x60];
    MpStartWidgetMethods *vt;
} MpStartWidget;

/* declared by functions of L39_006AE3D8.c, which this file was cut from */
extern s32 *mp_local_player_count;
extern u8 *text_get(s32);

/* localdecomp:start func_L39_006AEF70 */
__asm__(".extern D_L39_00247914, 16");
extern s32 *mp_menu_manager;
extern s32 *mp_menu_manager_sda;
extern s32 *mp_local_player_count;
extern u8 mp_local_players_footer_text[];
extern s32 mp_menu_message_box(s32 *, u8 *, u8 *, s32, s32, f32);
extern void net_leave_session(void);
extern void net_reset_room_data(void);
extern s32 music_play_random_mp(s32, s32, s32);
/* mp_local_players_leave: (screen, unused, confirm, messageId) Return 0 if the player declines
 * to leave. Otherwise release the local game, restore one player and return 1. */
s32 mp_local_players_leave(s32 screen, s32 unused, s32 confirm, s32 messageId) {
    if (confirm != 0) {
        s32 *manager = mp_menu_manager;
        u8 *title = mp_local_players_footer_text;
        u8 *prompt = text_get(0x1643);

        if (mp_menu_message_box(manager, title, prompt, 3, 0, 0.6f) != 1) {
            return 0;
        }
    }
    net_leave_session();
    net_reset_room_data();
    *mp_local_player_count = 1;
    if (messageId >= 0) {
        s32 *manager = mp_menu_manager_sda;
        u8 *title = mp_local_players_footer_text;
        u8 *prompt = text_get(messageId);

        mp_menu_message_box(manager, title, prompt, 4, 0, 0.6f);
    }
    mp_menu_manager[0x284 / 4] = 0x15;
    music_play_random_mp(0, 0, 0x400);
    return 1;
}
/* localdecomp:end func_L39_006AEF70 */
