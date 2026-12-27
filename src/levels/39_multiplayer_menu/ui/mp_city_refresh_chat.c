#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_city_refresh_chat.h"
#include "structs/mp_widgets.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_game_settings_dispose(void *, s32);

/* localdecomp:start func_L39_006BDCF0 */
extern s32 mp_city_chat_pending;
extern s32 mp_city_chat_count;
extern u8 mp_city_chat_lines[];
extern s32 mp_city_chat_pending_sda;

typedef struct {
    u8 pad[0x11C];
    struct MpWidget *chat;
} CityScreen;

/*
 * Follow new chat when already at the bottom. Otherwise preserve the selected line as the 128-line
 * window advances.
 */
void mp_city_refresh_chat(CityScreen *screen) {
    s32 selection, rowCount, overflow;

    if (mp_city_chat_pending > 0) {
        selection = screen->chat->vtable->get_cursor(screen->chat);
        rowCount = screen->chat->vtable->get_count(screen->chat);
        if (selection == rowCount - 1) {
            selection += mp_city_chat_pending_sda;
            if (selection >= 0x80) {
                selection = 0x7F;
            }
        } else {
            overflow = rowCount + mp_city_chat_pending_sda;
            /* Each line lost at the top moves the selected row up one place. */
            if (overflow > 0x80) {
                selection += 0x80 - overflow;
            }
        }
        if (selection < 0) {
            selection = 0;
        }
        screen->chat->vtable->set_entries(screen->chat, mp_city_chat_count, mp_city_chat_lines);
        screen->chat->vtable->set_cursor(screen->chat, selection);
        screen->chat->vtable->set_position(screen->chat, 0.31f, 0.44f);
        mp_city_chat_pending = 0;
    }
}
/* localdecomp:end func_L39_006BDCF0 */
