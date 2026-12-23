#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_city_refresh_chat.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_game_settings_dispose(void *, s32);

/* localdecomp:start func_L39_006BDCF0 */
extern s32 mp_city_chat_pending;
extern s32 mp_city_chat_count;
extern u8 mp_city_chat_lines[];
extern s32 mp_city_chat_pending_sda;

struct CityWidget;
typedef struct {
    u8 pad0[0x28];
    void (*setPosition)(struct CityWidget *, f32, f32);
    u8 pad2c[0x6C - 0x2C];
    s32 (*setChoices)(struct CityWidget *, s32, void *);
    u8 pad70[0x78 - 0x70];
    s32 (*choiceCount)(struct CityWidget *);
    u8 pad7c[0x88 - 0x7C];
    void (*setSelection)(struct CityWidget *, s32);
    s32 (*getSelection)(struct CityWidget *);
} CityWidgetMethods;
typedef struct CityWidget {
    u8 pad[0x60];
    CityWidgetMethods *methods;
} CityWidget;
typedef struct {
    u8 pad[0x11C];
    CityWidget *chat;
} CityScreen;

/* mp_city_refresh_chat: (screen) Follow new chat when already at the bottom. Otherwise preserve
 * the selected line as the 128-line window advances. */
void mp_city_refresh_chat(CityScreen *screen) {
    s32 selection, rowCount, overflow;

    if (mp_city_chat_pending > 0) {
        selection = screen->chat->methods->getSelection(screen->chat);
        rowCount = screen->chat->methods->choiceCount(screen->chat);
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
        screen->chat->methods->setChoices(screen->chat, mp_city_chat_count, mp_city_chat_lines);
        screen->chat->methods->setSelection(screen->chat, selection);
        screen->chat->methods->setPosition(screen->chat, 0.31f, 0.44f);
        mp_city_chat_pending = 0;
    }
}
/* localdecomp:end func_L39_006BDCF0 */
