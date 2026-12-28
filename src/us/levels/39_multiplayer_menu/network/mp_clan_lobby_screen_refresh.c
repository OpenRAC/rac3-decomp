#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

extern struct MpLobbyContext *mp_lobby_context_us;

/* localdecomp:start func_L39_00695700 */
typedef struct MpClanLobbyTextWidget MpClanLobbyTextWidget;


extern char mp_clan_tag_format_us[];
extern char mp_clan_record_format_us[];

extern s32 timer_tick_us(s32 *);
extern s32 mp_clan_refresh_us(MpClanLobbyScreenRefreshMpClanRecord *, s32);
extern void mp_menu_set_title(MpClanLobbyHeaderScreen *, u8 *);
extern s32 mp_clan_get_opponent(MpClanLobbyScreenRefreshMpClanRecord *, s32 *, s32 *);
extern char *mp_clan_find_by_id_us(MpClanLobbyScreenRefreshMpClanRecord *, s32, s32);
extern s32 mp_clan_set_opponent(MpClanLobbyScreenRefreshMpClanRecord *, s32, s32);
extern char *text_get_us(s32);
extern void mp_strncpy_us(char *, char *, s32);
extern s32 mp_sprintf_us(char *, char *, ...);
extern s32 mp_ladder_read_stats_us(void *, s32, s32, MpClanStats *);

/* Updates a menu screen of widgets (text_get, timer_tick and the widgets' virtual methods) to show
 * text and stats; probably part of an online or network screen. */
void mp_clan_lobby_screen_refresh_us(MpClanLobbyHeaderScreen *this) {
    char tag[8];
    char tagText[0x10];
    MpClanStats stats;
    char text[0x10];
    s32 a;
    s32 b;
    MpClanLobbyScreenRefreshMpClanRecord *net = ((struct MpLobbyContext *)mp_lobby_context_us)->clan;
    char *name;

    timer_tick_us(&this->timer);
    if (this->timer > 0) {
        return;
    }
    mp_clan_refresh_us(net, 0);
    this->timer = 0x384;
    mp_menu_set_title(this, net->title);
    if (mp_clan_get_opponent(net, &a, &b) != 0) {
        name = mp_clan_find_by_id_us(net, b, a);
        if (name != 0) {
            this->unk_130->vtbl->unk_B8(this->unk_130, name + 0x20);
#ifdef VERSION_ASIA
            this->unk_130->vtbl->unk_E4(this->unk_130, 0.25f);
#endif
            this->unk_140->vtbl->unk_1C(this->unk_140, 0, 0);
            this->unk_144->vtbl->unk_1C(this->unk_144, 3, 0);
            this->unk_148->vtbl->unk_1C(this->unk_148, 3, 0);
        } else {
            ((struct MpLobbyContext *)mp_lobby_context_us)->first_error = 0;
            mp_clan_set_opponent(net, -1, -1);
            this->unk_130->vtbl->unk_B8(this->unk_130, text_get_us(0x1328));
            this->unk_140->vtbl->unk_1C(this->unk_140, 3, 0);
            this->unk_144->vtbl->unk_1C(this->unk_144, 0, 0);
            this->unk_148->vtbl->unk_1C(this->unk_148, 2, 0);
        }
    } else {
        this->unk_140->vtbl->unk_1C(this->unk_140, 3, 0);
        this->unk_144->vtbl->unk_1C(this->unk_144, 0, 0);
        this->unk_148->vtbl->unk_1C(this->unk_148, 2, 0);
        this->unk_130->vtbl->unk_B8(this->unk_130, text_get_us(0x1328));
    }
    mp_strncpy_us(tag, net->unk_30, 4);
    tag[4] = 0;
    mp_sprintf_us(tagText, mp_clan_tag_format_us, tag);
    this->unk_12C->vtbl->unk_B8(this->unk_12C, tagText);
    if (mp_ladder_read_stats_us(((struct MpLobbyContext *)mp_lobby_context_us)->ladder, net->first_clan, 1, &stats) != 0) {
        mp_sprintf_us(text, mp_clan_record_format_us, stats.unk_08, stats.unk_0C);
        this->unk_124->vtbl->unk_B8(this->unk_124, text);
        mp_sprintf_us(text, mp_clan_record_format_us, stats.unk_00, stats.unk_04);
        this->unk_128->vtbl->unk_B8(this->unk_128, text);
    } else {
        this->unk_124->vtbl->unk_B4(this->unk_124);
        this->unk_128->vtbl->unk_B4(this->unk_128);
    }
}
/* localdecomp:end func_L39_00695700 */
