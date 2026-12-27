#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_game_settings_dispose(void *, s32);

/* localdecomp:start func_L39_006BBB38 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_0024D764, 16");
extern u8 mp_chat_text_enabled;
extern struct MpLobbyContext *mp_lobby_context;


void *mp_game_settings_create(void *);
s32 mp_game_settings_apply_filters(void *);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
s32 mp_menu_select_item(void *, s32, s32);
s32 mp_menu_slot_pop(void);
void mp_menu_close(void *);
void mp_game_settings_dispose(void *, s32);

/* Clear the active game filters and arrows, restore focus and pop the city page. */
void mp_city_close(struct MpMainMenuInputItem *screen) {
    u8 filters[0x1E0];

    mp_chat_text_enabled = 0;
    screen->unk_318 = 0;
    mp_game_settings_create(filters);
    mp_game_settings_apply_filters(filters);
    mp_lobby_context->channels->unk_04[356] = 0;
    ((MpLobbyContextBrowser *)mp_lobby_context->browser)->unk_10 = 0;
    mp_menu_highlight_move(screen, 0, 3, 3, 0.0f, 0.0f);
    mp_menu_select_item(screen, 4, 0);
    mp_menu_slot_pop();
    mp_menu_close(screen);
    mp_game_settings_dispose(filters, 2);
}
/* localdecomp:end func_L39_006BBB38 */

/* localdecomp:start func_L39_006BBBE0 */
/* Return nonzero for a channel with a valid world id and a recognized lobby type. */
long mp_city_is_active(struct MpCityScreen *screen) {
    long active = 0;

    if (screen->world_id != -1) {
        s32 knownType = screen->unk_2F0 != 0;
        active = knownType;
    }
    return active;
}
/* localdecomp:end func_L39_006BBBE0 */
