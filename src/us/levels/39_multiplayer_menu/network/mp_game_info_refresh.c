#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* NTSC-U version of `mp_game_info_refresh`: calls `mp_net_pump_us`, NTSC-U data addresses. */
/* localdecomp:start func_L39_006A1D00 */
typedef struct GameInfoWidget GameInfoWidget;
typedef struct GameInfoWidgetMethods {
    u8 pad0[0x6C];
    void (*setItems)(GameInfoWidget *, s32, char **);
    u8 pad70[0x18];
    void (*setSel)(GameInfoWidget *, s32);
    s32 (*getSel)(GameInfoWidget *);
    u8 pad90[0x28];
    void (*setText)(GameInfoWidget *, char *);
} GameInfoWidgetMethods;
struct GameInfoWidget {
    u8 pad0[0x60];
    GameInfoWidgetMethods *vt;
};

typedef struct GameInfoNameData {
    s32 pad0[8];
    u8 pad20[2];
    u8 unk_22;
    u8 pad23;
    s32 pad24[4];
} GameInfoNameData;

typedef struct GameInfoAccountIdData {
    char name[0x20];
    s32 unk_20;
    GameInfoNameData e;
    u8 pad58[0x124 - 0x58];
} GameInfoAccountIdData;

typedef struct GameInfoPendingData {
    u8 unk_00;
    u8 pad1[0xC];
    u8 unk_0D;
    u8 padE[6];
    u8 unk_14[1];
} GameInfoPendingData;



typedef struct GameInfoNameItemData {
    u8 pad0[0x144];
    GameInfoWidget *unk_144;
    GameInfoWidget *unk_148;
    GameInfoWidget *unk_14C;
    GameInfoWidget *unk_150;
    u8 pad154[0xC];
    u8 *unk_160;
    GameInfoWidget *unk_164;
    u8 pad168[0x2A8 - 0x168];
    s32 unk_2A8;
    u8 pad2AC[0xC];
    u8 *unk_2B8;
    s32 total;
    s32 unk_2C0;
    GameInfoAccountIdData *unk_2C4;
    s32 state;
    s32 unk_2CC;
    s32 unk_2D0[16];
    s32 unk_310;
    u8 pad314[4];
    u8 unk_318[8];
    s32 unk_320;
    s32 unk_324;
    s32 unk_328;
    s32 unk_32C;
    u8 unk_330;
    u8 unk_331;
    u8 pad332[2];
    s32 unk_334;
    s32 unk_338;
    u8 unk_33C;
    u8 unk_33D;
    u8 unk_33E;
    u8 unk_33F;
} GameInfoNameItemData;

__asm__(".extern D_L39_0024D860_006A1D00, 16");
extern struct S_006A1D00_g *D_L39_0024D860_006A1D00;
extern char mp_game_info_unknown_map_text_us[];
extern char mp_game_info_empty_text_us[];
extern char mp_game_info_pair_row_format_us[];
extern char mp_game_info_single_row_format_us[];
extern char mp_game_info_player_count_format_us[];
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void mp_net_pump_us(void);
extern s32 mp_strlen_us(void *);
extern s32 mp_sprintf_us(char *, char *, ...);
extern s32 text_get_us(s32);
extern void *func_L39_006D1BF8_006A1D00(void *, s32);
extern void *mp_game_get_players_us(void *, s32, s32 *);
extern void *mp_game_settings_create(void *);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_game_settings_get(s32 *, s32);
void mp_game_settings_dispose(void *, s32);
struct S_006A1D00_net;
struct S_006A1D00_g;
extern s32 mp_cities_request_us(struct S_006A1D00_net *);
extern void mp_lobby_update_us(struct S_006A1D00_g *);
extern void text_from_utf8_n(u8 *, u8 *, s32);
u8 *mp_game_info_city_name_us(void);

/* Refresh the game and its players on demand or after five seconds. Keep the same account
   selected. */
void mp_game_info_refresh_us(GameInfoNameItemData *this, s32 force) {
    void *list;
    s32 total;
    s32 i;
    s32 id;
    s32 sel;
    s32 selIdx;
    GameInfoWidget *w;

    if (!force) {
        s32 now = divide_u64_us(timer_ticks_us(), 0x24000);
        if (this->unk_2CC + 5000 >= now) {
            return;
        }
    }
    total = 0;
    this->unk_2CC = divide_u64_us(timer_ticks_us(), 0x24000);
    list = ((struct MpLobbyContext *)D_L39_0024D860_006A1D00)->games;
    this->unk_2B8 = func_L39_006D1BF8_006A1D00(list, this->unk_2A8);
    if (this->unk_2B8 != 0) {
      {
        char str[0x50];
        s32 buf[0x78];
        u8 *src;
        u8 *s;

        mp_game_settings_create(buf);
        mp_game_settings_unpack(buf, this->unk_2B8);
        if (mp_game_settings_get(buf, 12) == 0) {
            GameInfoPendingData *q = ((struct MpLobbyContext *)D_L39_0024D860_006A1D00)->cities;
            void *l = q->unk_0D ? q->unk_14 : 0;
            while (l == 0) {
                mp_cities_request_us((struct S_006A1D00_net *)q);
                while (q->unk_00) {
                    mp_net_pump_us();
                    if (D_L39_0024D860_006A1D00 != 0) {
                        mp_lobby_update_us(D_L39_0024D860_006A1D00);
                    }
                }
                l = q->unk_0D ? q->unk_14 : 0;
            }
        }
        this->state = mp_game_settings_get(buf, 16) + 0x27;
        this->unk_2B8[0x146] = 0;
        {
            u8 name[0x20];
            s32 j;

            {
                src = this->unk_2B8 + 0x134;
                text_from_utf8_n(name, src, mp_strlen_us(src));
                for (j = 0x11; name[j] == ' '; j--) {
                }
                name[j + 1] = 0;
                this->unk_144->vt->setText(this->unk_144, name);
            }
        }
        switch (this->state) {
        case 0x28:
            mp_sprintf_us(str, (char *)text_get_us(0xBB1));
            break;
        case 0x29:
            mp_sprintf_us(str, (char *)text_get_us(0xBB2));
            break;
        case 0x2A:
            mp_sprintf_us(str, (char *)text_get_us(0xDA));
            break;
        case 0x2B:
            mp_sprintf_us(str, (char *)text_get_us(0xBB4));
            break;
        case 0x2C:
            mp_sprintf_us(str, (char *)text_get_us(0xD8));
            break;
        case 0x2D:
            mp_sprintf_us(str, (char *)text_get_us(0xD4));
            break;
        case 0x2E:
            mp_sprintf_us(str, (char *)text_get_us(0x18C4));
            break;
        case 0x2F:
            mp_sprintf_us(str, (char *)text_get_us(0x18C5));
            break;
        case 0x30:
            mp_sprintf_us(str, (char *)text_get_us(0x18C6));
            break;
        case 0x31:
            mp_sprintf_us(str, (char *)text_get_us(0x18C7));
            break;
        default:
            mp_sprintf_us(str, mp_game_info_unknown_map_text_us);
            break;
        }
        this->unk_148->vt->setText(this->unk_148, str);
        s = ((u8 *(*)(GameInfoNameItemData *, s32))mp_game_info_city_name_us)(this, mp_game_settings_get(buf, 2));
        if (s != 0) {
            this->unk_150->vt->setText(this->unk_150, (char *)s);
        } else {
            this->unk_150->vt->setText(this->unk_150, mp_game_info_empty_text_us);
        }
        this->unk_330 = mp_game_settings_get(buf, 0x13) == 0;
        this->unk_331 = mp_game_settings_get(buf, 0x12) == 0;
        this->unk_324 = mp_game_settings_get(buf, 0xF) * 5;
        this->unk_328 = mp_game_settings_get(buf, 0x15) * 5;
        this->unk_32C = mp_game_settings_get(buf, 0x17);
        this->unk_334 = mp_game_settings_get(buf, 0x18);
        this->unk_33E = mp_game_settings_get(buf, 0x19) == 1;
        this->unk_33C = mp_game_settings_get(buf, 0x1A) == 1;
        this->unk_33D = mp_game_settings_get(buf, 0x1B) == 1;
        this->unk_33F = mp_game_settings_get(buf, 0x1C) == 1;
        this->unk_338 = mp_game_settings_get(buf, 0x14);
        {
            char *opts[3] = { (char *)text_get_us(0x1024), (char *)text_get_us(0x10E2), (char *)text_get_us(0x1026) };
            this->unk_320 = mp_game_settings_get(buf, 0x11);
            if (this->unk_338 != 0 && this->unk_320 == 2) {
                this->unk_14C->vt->setText(this->unk_14C, (char *)text_get_us(0x162A));
            } else {
                this->unk_14C->vt->setText(this->unk_14C, opts[this->unk_320]);
            }
        }
        this->unk_2C0 = mp_game_settings_get(buf, 1);
        this->unk_310 = mp_game_settings_get(buf, 3);
        if (this->unk_310 > 8) {
            this->unk_310 -= 8;
        }
        this->unk_318[0] = mp_game_settings_get(buf, 4) == 0;
        this->unk_318[1] = mp_game_settings_get(buf, 5) == 0;
        this->unk_318[2] = mp_game_settings_get(buf, 6) == 0;
        this->unk_318[3] = mp_game_settings_get(buf, 7) == 0;
        this->unk_318[4] = mp_game_settings_get(buf, 8) == 0;
        this->unk_318[5] = mp_game_settings_get(buf, 9) == 0;
        this->unk_318[6] = mp_game_settings_get(buf, 10) == 0;
        this->unk_318[7] = mp_game_settings_get(buf, 11) == 0;
        mp_game_settings_dispose(buf, 2);
      }
    }
    this->unk_2C4 = mp_game_get_players_us(list, this->unk_2A8, &this->total);
    if (this->unk_2C4 != 0) {
        char names[8][15];
        char *ptrs[8];
        char **items;
        GameInfoNameData e;

        if (this->total > 8) {
            this->total = 8;
        }
        items = ptrs;
        for (i = 7; i >= 0; i--) {
            items[i] = names[i];
        }
        w = this->unk_164;
        sel = -1;
        id = w->vt->getSel(w);
        if (id != -1) {
            sel = this->unk_2D0[id];
        }
        total = this->total;
        selIdx = 0;
        for (i = 0; i < this->total; i++) {
            e = this->unk_2C4[i].e;
            if (e.unk_22 != 0) {
                total++;
                mp_sprintf_us(names[i], mp_game_info_pair_row_format_us, i + 1, this->unk_2C4[i].name);
            } else {
                mp_sprintf_us(names[i], mp_game_info_single_row_format_us, i + 1, this->unk_2C4[i].name);
            }
            this->unk_2D0[i] = this->unk_2C4[i].unk_20;
            if (this->unk_2D0[i] == sel) {
                selIdx = i;
            }
        }
        this->unk_164->vt->setItems(this->unk_164, this->total, items);
        this->unk_164->vt->setSel(this->unk_164, selIdx);
    }
    mp_sprintf_us((char *)(this->unk_160 + 0x14), mp_game_info_player_count_format_us, text_get_us(0x1005), total, this->unk_2C0);
}
/* localdecomp:end func_L39_006A1D00 */
