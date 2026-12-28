#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"

void mp_game_settings_dispose(void *, s32);

/* localdecomp:start func_L39_006B9028 */
__asm__(".extern D_L39_0024D860, 16");
__asm__(".extern D_L39_0024D864, 16");
extern u8 mp_chat_text_enabled_us;
extern struct MpLobbyContext *mp_lobby_context_us;


void mp_game_settings_create(void *);
void mp_game_settings_apply_filters(void *);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
void mp_menu_select_item_us(void *, s32, s32);
void mp_menu_slot_pop(void);
void mp_menu_close(void *);
void mp_game_settings_dispose(void *, s32);

/* Resets a menu screen: clears a flag, builds a 0x1E0 byte buffer with `mp_game_settings_create` and
 * `mp_game_settings_apply_filters`, clears two status bytes, runs the layout and redraw calls on arg0 and finishes
 * with `mp_game_settings_dispose`. */
void mp_city_close_us(u8 *menu) {
    u8 buf[0x1E0];

    mp_chat_text_enabled_us = 0;
#ifdef VERSION_ASIA
    *(s32 *)&menu[0x318] = 0;
#endif
    mp_game_settings_create(buf);
    mp_game_settings_apply_filters(buf);
    mp_lobby_context_us->channels->unk_04[356] = 0;
    ((MpLobbyContextBrowser *)mp_lobby_context_us->browser)->unk_10 = 0;
    mp_menu_highlight_move(menu, 0, 3, 3, 0.0f, 0.0f);
    mp_menu_select_item_us(menu, 4, 0);
    mp_menu_slot_pop();
    mp_menu_close(menu);
    mp_game_settings_dispose(buf, 2);
}
/* localdecomp:end func_L39_006B9028 */
