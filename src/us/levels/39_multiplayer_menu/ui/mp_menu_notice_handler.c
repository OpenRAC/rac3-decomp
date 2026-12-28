#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/hero.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_00684EC0 */
typedef struct S_006879E0_obj {
    u8 pad0[0xE0];
    s32 page;
    u8 padE4[0x1C0 - 0xE4];
    s32 kinds[44];
    s32 kind_index;
    u8 pad274[0x284 - 0x274];
    s32 goto_id;
} S_006879E0_obj;


extern s32 mp_menu_frame_elements_us[];
__asm__(".extern D_L39_0024D860, 16");
extern s32 *mp_lobby_context_us;
extern s32 D_L39_0024D870_00684EC0;
extern s32 D_001E1FE0_sda;
extern struct MpMenuNoticeHandlerD001E1FD0Sda *D_001E1FD0_sda;
__asm__(".extern D_001DC1E4_sda, 4");
extern struct MpMenuManager *D_001DC1E4_sda;
extern char D_L39_00247B10_00684EC0[];
extern char D_L39_00247B18_00684EC0[];
extern char mp_notice_name_line_format_us[];
extern void gui_element_set_flags(int, int, int);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 color_pulse_blend_us(s32, s32, s32, s32, s32, s32);
extern s32 mp_notice_queue_drop_v(void);
extern void mp_notice_queue_take(s32 *, u8 *);
extern s32 mp_clan_refresh_us(void *, s32);
extern s32 text_get_us(s32);
extern s32 mp_sprintf_us();
extern s32 sceTtyHandler();
extern void mp_strncpy_us(char *, char *, s32);
extern s32 mp_strlen_us(s32);
extern void mp_clan_set_opponent(void *arg0, s32 arg1, s32 arg2);
extern s32 mp_channel_join_challenge(s32, s32, s32, s32 *);
extern void mp_city_set_channel_us(s32, s32);
extern struct MpClan *func_L39_006D1BF8_00684EC0(s32, s32);
extern u8 *mp_news_world_security_us(s32, s32, s32);
extern void *mp_game_settings_create(void *object);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_game_settings_get(s32 *a0, s32 a1);
extern void mp_game_settings_dispose(void *, s32);
extern s32 mp_menu_private_message_box(void *a0, s32 a1, void *a2, void *a3, void *a4);
extern void mp_player_lookup_send_private_us(s32, s32, char *, s32);


/* Shows the next notice of the queue and handles the button that opens it. Returns 1 if used. */
s32 mp_menu_notice_handler_us(S_006879E0_obj *arg0, s32 event) {
    s32 slot;
    s32 id;
    s32 v498;
    s32 v49C;
    s32 flag;
    s32 show;
    s32 ret;
    s32 k;
    s32 ok;

    flag = 0;
    ret = 0;
    k = arg0->kinds[arg0->kind_index];
    if (k == 0 || k == 2 || k == 0x12 || k == 0x14 || k == 0x15 || k == 0x16 || k == 0x18 ||
        k == 0x1D || k == 0x21) {
        flag = 1;
        gui_element_set_flags(mp_menu_frame_elements_us[0x44 / 4], 1, 0);
        gui_element_set_flags(mp_menu_frame_elements_us[0x4C / 4], 1, 0);
        gui_element_set_flags(mp_menu_frame_elements_us[0x48 / 4], 1, 0);
    }
    if (flag == 1) {
        mp_notice_queue_drop_v();
        ok = D_L39_0024D870_00684EC0;
    } else {
        ok = D_001E1FE0_sda;
    }
    if (ok != 0) {
    show = 0;
    k = arg0->kinds[arg0->kind_index];
    if (k == 3 || k == 4 || k == 0xC || k == 5 || k == 6 || k == 7 || k == 8 || k == 9 ||
        k == 0xA || k == 0xF || k == 0x10 || k == 0x19 || k == 0x1B || k == 0x1E || k == 0x1F ||
        k == 0x20 || k == 0x23) {
        show = 1;
    }
    if (show == 1) {
        u8 line[0x70];
        char msg[0x70];
        s32 color;

        color = color_pulse_blend_us(0x8066CCFF, 0x80FFFFFF, 0x32, 0, 0, 0);
        gui_element_set_colour(mp_menu_frame_elements_us[0x44 / 4], color);
        gui_element_set_flags(mp_menu_frame_elements_us[0x44 / 4], 1, 1);
        gui_element_set_flags(mp_menu_frame_elements_us[0x4C / 4], 1, 1);
        gui_element_set_flags(mp_menu_frame_elements_us[0x48 / 4], 1, 1);
        gui_element_set_size(mp_menu_frame_elements_us[0x34 / 4], 0.85f, 1.0f);
        gui_element_set_size(mp_menu_frame_elements_us[0x38 / 4], 0.85f, 1.0f);
        if (event == 9) {
        mp_notice_queue_take(&slot, line);
        if (line[0] == 'C') {
            {
                struct MpClan *o;
                s32 owner;
#ifdef VERSION_ASIA
                char title[0x100];
#endif

                o = (struct MpClan *)mp_lobby_context_us[0x38 / 4];
                mp_clan_refresh_us(o, 0);
                sceTtyHandler(line + 1, D_L39_00247B10_00684EC0, &id);
                owner = o->clan_id;
#ifdef VERSION_ASIA
                mp_sprintf_us(title, text_get_us(0x1696), line + 9);
#endif
                if (owner >= 0 && id >= 0) {
                    if (((s32 (*)(void *, s32, char *, s32, char *))mp_menu_private_message_box)(arg0, text_get_us(0xFE0), ASIA_OR(title, line + 9), 0x18, 0) == 8) {
                        if (o->is_leader != 0) {
                            mp_clan_set_opponent(o, id, slot);
                        }
                        if (mp_channel_join_challenge(mp_lobby_context_us[0x4C / 4], id, owner, &v498) != 0) {
                            if (arg0->page != 0) {
                                mp_city_set_channel_us(arg0->page, v498);
                                arg0->goto_id = 0x1F;
                            }
                            return 1;
                        }
                    } else if (o->is_leader != 0) {
                        mp_sprintf_us(msg, D_L39_00247B18_00684EC0, 0x4D, text_get_us(0x1699));
                        mp_player_lookup_send_private_us(mp_lobby_context_us[0x48 / 4], slot, msg, 0);
                    }
                }
                ret = 1;
            }
        } else if (line[0] == 'V') {
            {
                u8 name[0x11];
                u8 title[0x21];
                char text[0xD0];
                s32 state[0x78];
                u8 *p;
                struct MpClan *o;
                MpMenuNoticeHandlerData *q;
                s32 t;
                s32 r;
                struct MpMenuNoticeGameInfoScreen *dst;

                sceTtyHandler(line + 1, D_L39_00247B10_00684EC0, &v49C);
                mp_strncpy_us(name, line + 9, 0x10);
                name[0x10] = 0;
                mp_strncpy_us(title, line + 0x19, 0x20);
                title[0x20] = 0;
                for (p = &name[0x10]; p >= name && *p <= ' '; p--) {
                    *p = 0;
                }
                for (p = &title[0x20]; p >= title && *p <= ' '; p--) {
                    *p = 0;
                }
                mp_sprintf_us(text, text_get_us(0x1331), title);
                if (name[0] != 0) {
                    s32 n = mp_strlen_us((s32)text);
                    text[n] = 1;
                    text[n + 1] = 1;
                    mp_sprintf_us(&text[n + 2], text_get_us(0x16DA), name);
                }
                if (((s32 (*)(void *, s32, char *, s32, char *))mp_menu_private_message_box)(arg0, text_get_us(0xFE0), text, 0x18, 0) == 8) {
                    o = func_L39_006D1BF8_00684EC0(mp_lobby_context_us[0x3C / 4], v49C);
                    if (o != 0) {
                        t = 0;
                        q = mp_news_world_security_us(D_001E1FD0_sda->news, 0, v49C);
                        if (q != 0) {
                            t = q->unk_24;
                        }
                        dst = D_001DC1E4_sda->screens[16];
                        mp_game_settings_create(state);
                        mp_game_settings_unpack(state, o);
                        r = mp_game_settings_get(state, 2);
                        {
                            s32 a = o->unk_188;
                            s32 id = v49C;
                            struct MpMenuManager *s = D_001DC1E4_sda;
                            dst->unk_2A8 = id;
                            dst->unk_2AC = t;
                            dst->unk_2B0 = r;
                            dst->unk_2B4 = a;
                            s->goto_id = 0x10;
                        }
                        mp_game_settings_dispose(state, 2);
                    }
                }
            }
        } else if (line[0] == 'I') {
            {
                u8 name[0x21];
                char text[0x70];
                u8 *p;

                mp_strncpy_us(name, line + 1, 0x20);
                name[0x20] = 0;
                for (p = &name[0x20]; p >= name && *p <= ' '; p--) {
                    *p = 0;
                }
                mp_sprintf_us(text, mp_notice_name_line_format_us, name, text_get_us(0x1170));
                ((s32 (*)(void *, s32, char *, s32, char *))mp_menu_private_message_box)(arg0, text_get_us(0xFE0), text, 5, 0);
            }
        } else {
            msg[1] = 0;
            msg[0] = 'M';
            if (((s32 (*)(void *, s32, char *, s32, char *))mp_menu_private_message_box)(arg0, text_get_us(0xFE0), line + 1, 5, msg + 1) == 4) {
                mp_player_lookup_send_private_us(mp_lobby_context_us[0x48 / 4], slot, msg, 0);
            }
        }
        ret = 1;
        }
    } else {
    gui_element_set_flags(mp_menu_frame_elements_us[0x44 / 4], 1, 0);
    gui_element_set_flags(mp_menu_frame_elements_us[0x4C / 4], 1, 0);
    gui_element_set_flags(mp_menu_frame_elements_us[0x48 / 4], 1, 0);
    gui_element_set_size(mp_menu_frame_elements_us[0x34 / 4], 1.0f, 1.0f);
    gui_element_set_size(mp_menu_frame_elements_us[0x38 / 4], 1.0f, 1.0f);
    }
    }
    return ret;
}
/* localdecomp:end func_L39_00684EC0 */
