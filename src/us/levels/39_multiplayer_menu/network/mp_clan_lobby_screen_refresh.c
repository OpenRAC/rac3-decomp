#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_00697E10 (src/levels/39_multiplayer_menu/L39_00697E10.c) */
typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} S_00697B28_inner;
typedef struct {
    char pad[0x38];
    S_00697B28_inner *f38;
} S_00697B28_outer;
extern S_00697B28_outer *mp_lobby_context_us;

/* localdecomp:start func_L39_00695700 */
typedef struct MpClanLobbyTextWidget MpClanLobbyTextWidget;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*unk1C)(MpClanLobbyTextWidget *, s32, s32);
    /* 0x20 */ u8 pad20[0x94];
    /* 0xB4 */ void (*unkB4)(MpClanLobbyTextWidget *);
    /* 0xB8 */ void (*unkB8)(MpClanLobbyTextWidget *, char *);
    /* 0xBC */ u8 padBC[0x28];
    /* 0xE4 */ void (*unkE4)(MpClanLobbyTextWidget *, f32);
} MpClanLobbyTextWidgetVtbl;

struct MpClanLobbyTextWidget {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ MpClanLobbyTextWidgetVtbl *vtbl;
};

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 unk4[0x2C];
    /* 0x30 */ char unk30[4];
} MpClanRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[0x20];
    /* 0x38 */ MpClanRecord *unk38;
    /* 0x3C */ u8 pad3C[8];
    /* 0x44 */ void *unk44;
} MpClanLobbyServices;

typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ u8 pad10[0x180];
} MpClanStats;

typedef struct {
    /* 0x000 */ u8 pad0[0x124];
    /* 0x124 */ MpClanLobbyTextWidget *unk124;
    /* 0x128 */ MpClanLobbyTextWidget *unk128;
    /* 0x12C */ MpClanLobbyTextWidget *unk12C;
    /* 0x130 */ MpClanLobbyTextWidget *unk130;
    /* 0x134 */ u8 pad134[0xC];
    /* 0x140 */ MpClanLobbyTextWidget *unk140;
    /* 0x144 */ MpClanLobbyTextWidget *unk144;
    /* 0x148 */ MpClanLobbyTextWidget *unk148;
    /* 0x14C */ u8 pad14C[0x26C];
    /* 0x3B8 */ s32 unk3B8;
} MpClanLobbyHeaderScreen;

extern char mp_clan_tag_format_us[];
extern char mp_clan_record_format_us[];

extern s32 func_00388398(s32 *);
extern s32 mp_clan_refresh_us(MpClanRecord *, s32);
extern void mp_menu_set_title(MpClanLobbyHeaderScreen *, u8 *);
extern s32 mp_clan_get_opponent(MpClanRecord *, s32 *, s32 *);
extern char *mp_clan_find_by_id_us(MpClanRecord *, s32, s32);
extern s32 mp_clan_set_opponent(MpClanRecord *, s32, s32);
extern char *func_0037DF98(s32);
extern void func_00120D28(char *, char *, s32);
extern s32 func_00120048(char *, char *, ...);
extern s32 mp_ladder_read_stats_us(void *, s32, s32, MpClanStats *);

/* Updates a menu screen of widgets (text_get, timer_tick and the widgets' virtual methods) to show
 * text and stats; probably part of an online or network screen. */
void mp_clan_lobby_screen_refresh(MpClanLobbyHeaderScreen *this) {
    char tag[8];
    char tagText[0x10];
    MpClanStats stats;
    char text[0x10];
    s32 a;
    s32 b;
    MpClanRecord *net = ((MpClanLobbyServices *)mp_lobby_context_us)->unk38;
    char *name;

    func_00388398(&this->unk3B8);
    if (this->unk3B8 > 0) {
        return;
    }
    mp_clan_refresh_us(net, 0);
    this->unk3B8 = 0x384;
    mp_menu_set_title(this, net->unk4);
    if (mp_clan_get_opponent(net, &a, &b) != 0) {
        name = mp_clan_find_by_id_us(net, b, a);
        if (name != 0) {
            this->unk130->vtbl->unkB8(this->unk130, name + 0x20);
            this->unk140->vtbl->unk1C(this->unk140, 0, 0);
            this->unk144->vtbl->unk1C(this->unk144, 3, 0);
            this->unk148->vtbl->unk1C(this->unk148, 3, 0);
        } else {
            ((MpClanLobbyServices *)mp_lobby_context_us)->unk14 = 0;
            mp_clan_set_opponent(net, -1, -1);
            this->unk130->vtbl->unkB8(this->unk130, func_0037DF98(0x1328));
            this->unk140->vtbl->unk1C(this->unk140, 3, 0);
            this->unk144->vtbl->unk1C(this->unk144, 0, 0);
            this->unk148->vtbl->unk1C(this->unk148, 2, 0);
        }
    } else {
        this->unk140->vtbl->unk1C(this->unk140, 3, 0);
        this->unk144->vtbl->unk1C(this->unk144, 0, 0);
        this->unk148->vtbl->unk1C(this->unk148, 2, 0);
        this->unk130->vtbl->unkB8(this->unk130, func_0037DF98(0x1328));
    }
    func_00120D28(tag, net->unk30, 4);
    tag[4] = 0;
    func_00120048(tagText, mp_clan_tag_format_us, tag);
    this->unk12C->vtbl->unkB8(this->unk12C, tagText);
    if (mp_ladder_read_stats_us(((MpClanLobbyServices *)mp_lobby_context_us)->unk44, net->unk0, 1, &stats) != 0) {
        func_00120048(text, mp_clan_record_format_us, stats.unk8, stats.unkC);
        this->unk124->vtbl->unkB8(this->unk124, text);
        func_00120048(text, mp_clan_record_format_us, stats.unk0, stats.unk4);
        this->unk128->vtbl->unkB8(this->unk128, text);
    } else {
        this->unk124->vtbl->unkB4(this->unk124);
        this->unk128->vtbl->unkB4(this->unk128);
    }
}
/* localdecomp:end func_L39_00695700 */
