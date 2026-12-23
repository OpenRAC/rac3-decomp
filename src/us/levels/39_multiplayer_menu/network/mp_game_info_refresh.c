#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006A4510 (src/levels/39_multiplayer_menu/L39_006A4510.c): calls func_00195500, NTSC-U data addresses */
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
    u8 f22;
    u8 pad23;
    s32 pad24[4];
} GameInfoNameData;

typedef struct GameInfoAccountIdData {
    char name[0x20];
    s32 f20;
    GameInfoNameData e;
    u8 pad58[0x124 - 0x58];
} GameInfoAccountIdData;

typedef struct GameInfoPendingData {
    u8 f0;
    u8 pad1[0xC];
    u8 fD;
    u8 padE[6];
    u8 f14[1];
} GameInfoPendingData;

typedef struct GameInfoGamesData {
    u8 pad0[0x3C];
    void *f3C;
    u8 pad40[0x38];
    GameInfoPendingData *f78;
} GameInfoGamesData;

typedef struct GameInfoLabelRef {
    char *s[3];
} GameInfoLabelRef;

typedef struct GameInfoNameItemData {
    u8 pad0[0x144];
    GameInfoWidget *f144;
    GameInfoWidget *f148;
    GameInfoWidget *f14C;
    GameInfoWidget *f150;
    u8 pad154[0xC];
    u8 *f160;
    GameInfoWidget *f164;
    u8 pad168[0x2A8 - 0x168];
    s32 f2A8;
    u8 pad2AC[0xC];
    u8 *f2B8;
    s32 f2BC;
    s32 f2C0;
    GameInfoAccountIdData *f2C4;
    s32 f2C8;
    s32 f2CC;
    s32 f2D0[16];
    s32 f310;
    u8 pad314[4];
    u8 f318[8];
    s32 f320;
    s32 f324;
    s32 f328;
    s32 f32C;
    u8 f330;
    u8 f331;
    u8 pad332[2];
    s32 f334;
    s32 f338;
    u8 f33C;
    u8 f33D;
    u8 f33E;
    u8 f33F;
} GameInfoNameItemData;

__asm__(".extern D_L39_0024D860_006A1D00, 16");
extern void *D_L39_0024D860_006A1D00;
extern char mp_game_info_unknown_map_text_us[];
extern char mp_game_info_empty_text_us[];
extern char mp_game_info_pair_row_format_us[];
extern char mp_game_info_single_row_format_us[];
extern char mp_game_info_player_count_format_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_00195500(void);
extern s32 func_00120884(void *);
extern s32 func_00120048(char *, char *, ...);
extern s32 func_0037DF98(s32);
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

void mp_game_info_refresh_us(GameInfoNameItemData *this, s32 force) {
    void *list;
    s32 total;
    s32 i;
    s32 id;
    s32 sel;
    s32 selIdx;
    GameInfoWidget *w;

    if (!force) {
        s32 now = func_00130760(func_0012DCB0(), 0x24000);
        if (this->f2CC + 5000 >= now) {
            return;
        }
    }
    total = 0;
    this->f2CC = func_00130760(func_0012DCB0(), 0x24000);
    list = ((GameInfoGamesData *)D_L39_0024D860_006A1D00)->f3C;
    this->f2B8 = func_L39_006D1BF8_006A1D00(list, this->f2A8);
    if (this->f2B8 != 0) {
      {
        char str[0x50];
        s32 buf[0x78];
        u8 *src;
        u8 *s;

        mp_game_settings_create(buf);
        mp_game_settings_unpack(buf, this->f2B8);
        if (mp_game_settings_get(buf, 12) == 0) {
            GameInfoPendingData *q = ((GameInfoGamesData *)D_L39_0024D860_006A1D00)->f78;
            void *l = q->fD ? q->f14 : 0;
            while (l == 0) {
                mp_cities_request_us((struct S_006A1D00_net *)q);
                while (q->f0) {
                    func_00195500();
                    if (D_L39_0024D860_006A1D00 != 0) {
                        mp_lobby_update_us((struct S_006A1D00_g *)D_L39_0024D860_006A1D00);
                    }
                }
                l = q->fD ? q->f14 : 0;
            }
        }
        this->f2C8 = mp_game_settings_get(buf, 16) + 0x27;
        this->f2B8[0x146] = 0;
        {
            u8 name[0x20];
            s32 j;

            {
                src = this->f2B8 + 0x134;
                text_from_utf8_n(name, src, func_00120884(src));
                for (j = 0x11; name[j] == ' '; j--) {
                }
                name[j + 1] = 0;
                this->f144->vt->setText(this->f144, (char *)name);
            }
        }
        switch (this->f2C8) {
        case 0x28:
            func_00120048(str, (char *)func_0037DF98(0xBB1));
            break;
        case 0x29:
            func_00120048(str, (char *)func_0037DF98(0xBB2));
            break;
        case 0x2A:
            func_00120048(str, (char *)func_0037DF98(0xDA));
            break;
        case 0x2B:
            func_00120048(str, (char *)func_0037DF98(0xBB4));
            break;
        case 0x2C:
            func_00120048(str, (char *)func_0037DF98(0xD8));
            break;
        case 0x2D:
            func_00120048(str, (char *)func_0037DF98(0xD4));
            break;
        case 0x2E:
            func_00120048(str, (char *)func_0037DF98(0x18C4));
            break;
        case 0x2F:
            func_00120048(str, (char *)func_0037DF98(0x18C5));
            break;
        case 0x30:
            func_00120048(str, (char *)func_0037DF98(0x18C6));
            break;
        case 0x31:
            func_00120048(str, (char *)func_0037DF98(0x18C7));
            break;
        default:
            func_00120048(str, mp_game_info_unknown_map_text_us);
            break;
        }
        this->f148->vt->setText(this->f148, str);
        s = ((u8 *(*)(GameInfoNameItemData *, s32))mp_game_info_city_name_us)(this, mp_game_settings_get(buf, 2));
        if (s != 0) {
            this->f150->vt->setText(this->f150, (char *)s);
        } else {
            this->f150->vt->setText(this->f150, mp_game_info_empty_text_us);
        }
        this->f330 = mp_game_settings_get(buf, 0x13) == 0;
        this->f331 = mp_game_settings_get(buf, 0x12) == 0;
        this->f324 = mp_game_settings_get(buf, 0xF) * 5;
        this->f328 = mp_game_settings_get(buf, 0x15) * 5;
        this->f32C = mp_game_settings_get(buf, 0x17);
        this->f334 = mp_game_settings_get(buf, 0x18);
        this->f33E = mp_game_settings_get(buf, 0x19) == 1;
        this->f33C = mp_game_settings_get(buf, 0x1A) == 1;
        this->f33D = mp_game_settings_get(buf, 0x1B) == 1;
        this->f33F = mp_game_settings_get(buf, 0x1C) == 1;
        this->f338 = mp_game_settings_get(buf, 0x14);
        {
            char *opts[3] = { (char *)func_0037DF98(0x1024), (char *)func_0037DF98(0x10E2), (char *)func_0037DF98(0x1026) };
            this->f320 = mp_game_settings_get(buf, 0x11);
            if (this->f338 != 0 && this->f320 == 2) {
                this->f14C->vt->setText(this->f14C, (char *)func_0037DF98(0x162A));
            } else {
                this->f14C->vt->setText(this->f14C, opts[this->f320]);
            }
        }
        this->f2C0 = mp_game_settings_get(buf, 1);
        this->f310 = mp_game_settings_get(buf, 3);
        if (this->f310 > 8) {
            this->f310 -= 8;
        }
        this->f318[0] = mp_game_settings_get(buf, 4) == 0;
        this->f318[1] = mp_game_settings_get(buf, 5) == 0;
        this->f318[2] = mp_game_settings_get(buf, 6) == 0;
        this->f318[3] = mp_game_settings_get(buf, 7) == 0;
        this->f318[4] = mp_game_settings_get(buf, 8) == 0;
        this->f318[5] = mp_game_settings_get(buf, 9) == 0;
        this->f318[6] = mp_game_settings_get(buf, 10) == 0;
        this->f318[7] = mp_game_settings_get(buf, 11) == 0;
        mp_game_settings_dispose(buf, 2);
      }
    }
    this->f2C4 = mp_game_get_players_us(list, this->f2A8, &this->f2BC);
    if (this->f2C4 != 0) {
        char names[8][15];
        char *ptrs[8];
        char **items;
        GameInfoNameData e;

        if (this->f2BC > 8) {
            this->f2BC = 8;
        }
        items = ptrs;
        for (i = 7; i >= 0; i--) {
            items[i] = names[i];
        }
        w = this->f164;
        sel = -1;
        id = w->vt->getSel(w);
        if (id != -1) {
            sel = this->f2D0[id];
        }
        total = this->f2BC;
        selIdx = 0;
        for (i = 0; i < this->f2BC; i++) {
            e = this->f2C4[i].e;
            if (e.f22 != 0) {
                total++;
                func_00120048(names[i], mp_game_info_pair_row_format_us, i + 1, this->f2C4[i].name);
            } else {
                func_00120048(names[i], mp_game_info_single_row_format_us, i + 1, this->f2C4[i].name);
            }
            this->f2D0[i] = this->f2C4[i].f20;
            if (this->f2D0[i] == sel) {
                selIdx = i;
            }
        }
        this->f164->vt->setItems(this->f164, this->f2BC, items);
        this->f164->vt->setSel(this->f164, selIdx);
    }
    func_00120048((char *)(this->f160 + 0x14), mp_game_info_player_count_format_us, func_0037DF98(0x1005), total, this->f2C0);
}
/* localdecomp:end func_L39_006A1D00 */
