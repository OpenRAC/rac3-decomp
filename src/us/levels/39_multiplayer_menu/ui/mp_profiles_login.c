#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_0068C4E0. */
/* localdecomp:start func_L39_00689A88 */
typedef struct {
    u8 key[0x20];
    char name[0x13];
    u8 flags;
    u8 pad34[0x1BC];
} Entry_00689A88;

typedef struct {
    u8 pad0[0x6C];
    s32 error;
} Connection_00689A88;

typedef struct {
    u8 pad0[0x30];
    Connection_00689A88 *connection;
    u8 pad34[4];
    u8 *p38;
    u8 pad3C[0x18];
    void *p54;
} Network_00689A88;

typedef struct {
    u8 pad0[0x2B9];
    u8 connected;
    u8 pad2BA[0x7E];
    s32 pending;
} Menu_00689A88;

extern Entry_00689A88 D_L39_001FC84D[];
extern Network_00689A88 *mp_lobby_context_us;
extern void *D_001DC204_sda;
__asm__(".extern D_001DC204_sda, 4");
extern void *D_L39_00247A74_00689A88;
extern char D_L39_00247C70[];
extern void func_0011D534(void *, s32, s32);
extern void func_00120D28(void *, const void *, s32);
extern s32 func_00120884(const void *);
extern char *func_0037DF98(s32);
extern s32 mp_menu_text_input(void *, char *, void *, s32, s32, s32, s32);
extern s32 mp_menu_message_box(void *, char *, char *, s32, f32, s32);
extern void mp_menu_status_line_set(void *, char *);
extern s32 func_L39_006CA580(void *, void *, void *);
extern s32 mp_news_chat_mode_zero_us(void *);
extern s32 mp_clan_refresh_us(void *, s32);
extern void mp_clan_set_opponent(void *, s32, s32);
extern void mp_local_profile_assign(s32, s32);
extern s32 func_L39_00689D88(void *, void *, char *);

s32 func_L39_00689A88(Menu_00689A88 *menu, s32 index)
{
    char name[0x11];
    s32 repeat = 1;
    Entry_00689A88 *entry = &D_L39_001FC84D[index];
    s32 result;
    u8 *player;

    menu->pending++;
    func_0011D534(name, 0, sizeof(name));
    if (D_L39_001FC84D[index].flags & 1) {
        func_00120D28(name, D_L39_001FC84D[index].name, 0x10);
    } else {
        while (!func_00120884(name)) {
            void *ui = D_001DC204_sda;
            mp_menu_text_input(ui, func_0037DF98(0x1183), name, 3, 0x11, 0, 0);
            if (!func_00120884(name)) {
                ui = D_001DC204_sda;
                mp_menu_message_box(ui, 0, func_0037DF98(0x1B9E), 4, 0.6f, 0);
            }
        }
    }

    do {
        mp_menu_status_line_set(menu, func_0037DF98(0xF76));
        result = func_L39_006CA580(mp_lobby_context_us->connection, entry, name);
        if (result != 0) {
            menu->connected = 1;
            mp_news_chat_mode_zero_us(mp_lobby_context_us->p54);
            mp_clan_refresh_us(mp_lobby_context_us->p38, 1);
            player = mp_lobby_context_us->p38;
            if (*(s32 *)player >= 0 && player[0x34]) {
                mp_clan_set_opponent(player, -1, -1);
            }
            mp_local_profile_assign(index, 0);
            repeat = 0;
            mp_menu_status_line_set(menu, func_0037DF98(0xF77));
        } else {
            switch (mp_lobby_context_us->connection->error) {
            case -0x3E6: {
                char *prompt;
                void *ui;

                mp_menu_status_line_set(menu, func_0037DF98(0x12D5));
                prompt = func_0037DF98(0xF61);
                ui = D_L39_00247A74_00689A88;
                mp_menu_message_box(ui, D_L39_00247C70, func_0037DF98(0x12D5), 4, 0.6f, 0);
                if (mp_menu_message_box(D_L39_00247A74_00689A88, D_L39_00247C70, prompt, 3, 0.6f, 0) == 2) {
                    repeat = 0;
                    mp_menu_status_line_set(menu, func_0037DF98(0xF78));
                } else if (func_L39_00689D88(menu, entry, name) == 0) {
                    repeat = 0;
                    mp_menu_status_line_set(menu, func_0037DF98(0xF78));
                }
                break;
            }
            case -0x3D2:
                repeat = 0;
                mp_menu_status_line_set(menu, func_0037DF98(0x12D0));
                break;
            default:
                mp_menu_status_line_set(menu, func_0037DF98(0xF78));
                repeat = 0;
                break;
            }
        }
    } while (repeat);
    menu->pending--;
    return result;
}
/* localdecomp:end func_L39_00689A88 */
