#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006AB050 */
typedef struct LocalPlayersWidget LocalPlayersWidget;
typedef struct LocalPlayersWidgetMethods {
    u8 pad0[0x1C];
    void (*unk_1C)(LocalPlayersWidget *, s32, s32);
    u8 pad20[4];
    void (*unk_24)(LocalPlayersWidget *, s32);
    u8 pad28[0x18];
    void (*unk_40)(LocalPlayersWidget *, s32);
    void (*unk_44)(LocalPlayersWidget *, s32, f32, f32);
    void (*unk_48)(LocalPlayersWidget *, s32, s32);
    u8 pad4C[0x90];
    s32 (*unk_DC)(LocalPlayersWidget *, s32);
} LocalPlayersWidgetMethods;
struct LocalPlayersWidget {
    u8 pad[0x60];
    LocalPlayersWidgetMethods *vt;
};
typedef struct LocalPlayersScreen {
    u8 pad0[0x110];
    LocalPlayersWidget *unk_110;
    LocalPlayersWidget *unk_114;
    LocalPlayersWidget *unk_118;
    u8 pad11C[4];
    LocalPlayersWidget *unk_120;
    LocalPlayersWidget *slot;
    LocalPlayersWidget *slot2;
    LocalPlayersWidget *slot3;
    LocalPlayersWidget *grid[4][4];
    u8 pad170[0x138];
    s32 unk_2A8[4];
    s32 unk_2B8[8];
    u8 unk_2D8[4];
    char unk_2DC[4][32];
    s32 unk_35C[4];
    s32 unk_36C[4];
    s32 unk_37C[4];
    u8 pad38C_[0];
    s32 unk_38C;
    s32 unk_390;
} LocalPlayersScreen;
typedef struct LocalPlayersLabelsRef {
    /* 0x00 */ s32 s[10];
} LocalPlayersLabelsRef;

typedef struct LocalPlayersWordsRef {
    /* 0x00 */ s32 w[4];
} LocalPlayersWordsRef;
extern LocalPlayersWordsRef mp_match_rules_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_002417C0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern f32 D_001DD3BC_sda;
extern f32 D_001DD3C0_sda;
extern f32 D_001DD3C4_sda;
extern f32 D_001DD3C8_sda;
extern f32 D_001DD3CC_sda;
extern f32 D_001DD3D0_sda;
extern f32 D_001DD3D4_sda;
extern f32 D_001DD3D8_sda;
extern f32 D_001DD3DC_sda;
extern f32 D_001DD3E0_sda;
extern f32 D_001DD3E4_sda;
extern f32 D_001DD3E8_sda;
extern f32 D_001DD3EC_sda;
extern f32 D_001DD3F0_sda;
extern f32 D_001DD3F4_sda_006AB050;
extern f32 D_001DD3F8_sda_006AB050;
extern f32 D_001DD3FC_sda_006AB050;
extern f32 D_001DD400_sda_006AB050;
extern f32 D_001DD404_sda_006AB050;
extern f32 D_001DD408_sda_006AB050;
extern f32 D_001DD40C_sda_006AB050;
extern f32 D_001DD414_sda_006AB050;
extern f32 D_L39_00248CBC[] __attribute__((section(".sdata")));
extern f32 D_L39_00248CC0[] __attribute__((section(".sdata")));
extern f32 D_001DD428_sda_006AB050;
extern char D_L39_00248CD8[];
extern char D_L39_00248CE0[];
extern char D_L39_00248CE8[];
extern char D_L39_00248CF0[];
extern char D_L39_00248CF8[];
extern char D_001A5F0E[];
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get_us(s32);
extern void mp_menu_set_title(LocalPlayersScreen *, s32);
extern void mp_menu_set_footer_left(LocalPlayersScreen *, s32);
extern void mp_menu_footer_centre_set(LocalPlayersScreen *, char *, u32, f32, f32);
extern void mp_menu_set_footer_right(LocalPlayersScreen *, s32);
extern void mp_menu_scroll_arrow_set(LocalPlayersScreen *, s32, u32, f32, f32, f32, f32);
extern void mp_menu_row_bars_set(LocalPlayersScreen *, s32, s32, u32, f32, f32, f32, f32);
extern void mp_menu_enter(LocalPlayersScreen *);
extern s32 mp_sprintf_us(char *, const char *, ...);
extern void fast_mem_zero_us(char *, s32);
extern void mp_strncpy_us(char *, s32, s32);
extern void mp_local_players_load_profiles(LocalPlayersScreen *, s32, s32);
extern void mp_local_players_enable_start(u8 *);
extern void music_play_random_mp(s32, s32, s32);

/* Format a localized label in the buffer and install it on the widget. */
static __inline__ void label_006AD9A0(LocalPlayersWidget **slot, char *fmt, s32 id) {
    char buf[0x50];
    mp_sprintf_us(buf, fmt, text_get_us(id));
    (*slot)->vt->unk_24(*slot, (s32)buf);
}

/* Screen 23 (local staging). Show the map and mode and prepare the four local slots. Allow eight
   team choices for Deathmatch, two otherwise. */
void mp_local_players_open_us(LocalPlayersScreen *this) {
    s32 s;
    f32 d;
    s32 i;
    s32 j;
    s32 k;
    LocalPlayersWidget **p;

    mp_menu_slot_push(0x410000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(this, text_get_us(0xFF4));
    mp_menu_set_footer_left(this, text_get_us(0x124));
    mp_menu_footer_centre_set(this, D_L39_00248CD8, 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_right(this, text_get_us(0xCD5));
    mp_menu_scroll_arrow_set(this, 0, 0x332299DE, D_001DD3BC_sda, D_001DD3C0_sda, D_001DD3C4_sda, D_001DD3C8_sda);
    mp_menu_scroll_arrow_set(this, 1, 0x332299DE, D_001DD3CC_sda, D_001DD3D0_sda, D_001DD3D4_sda, D_001DD3D8_sda);
    mp_menu_scroll_arrow_set(this, 2, 0x332299DE, D_001DD3DC_sda, D_001DD3E0_sda, D_001DD3E4_sda, D_001DD3E8_sda);
    mp_menu_scroll_arrow_set(this, 3, 0x332299DE, D_001DD3EC_sda, D_001DD3F0_sda, D_001DD3F4_sda_006AB050, D_001DD3F8_sda_006AB050);
    mp_menu_scroll_arrow_set(this, 4, 0x332299DE, D_001DD3FC_sda_006AB050, D_001DD400_sda_006AB050, D_001DD404_sda_006AB050, D_001DD408_sda_006AB050);
    d = D_001DD408_sda_006AB050 - D_001DD40C_sda_006AB050;
    mp_menu_row_bars_set(this, 1, 4, 0x332299DE, D_001DD3FC_sda_006AB050,
                      D_001DD400_sda_006AB050 + d * -1.5f / 5.0f + D_001DD414_sda_006AB050,
                      (D_001DD400_sda_006AB050 + -d / 5.0f) - (D_001DD400_sda_006AB050 + d * -2.0f / 5.0f),
                      D_001DD404_sda_006AB050 - (D_001DD40C_sda_006AB050 + D_001DD40C_sda_006AB050));
    mp_menu_enter(this);

    label_006AD9A0(&this->slot, D_L39_00248CE0, 0x1332);
    label_006AD9A0(&this->slot2, D_L39_00248CE8, 0x1631);
    label_006AD9A0(&this->slot3, D_L39_00248CF0, 0x1632);

    for (p = this->grid[3], j = 0; j < 4; j++, p++) {
        p[-12]->vt->unk_1C(p[-12], 0, 0);
        p[-4]->vt->unk_1C(p[-4], 0, 0);
        p[-8]->vt->unk_1C(p[-8], 0, 0);
        p[0]->vt->unk_1C(p[0], 0, 0);
        p[-12]->vt->unk_48(p[-12], 1, 3);
        p[0]->vt->unk_48(p[0], 3, 3);
        p[-12]->vt->unk_44(p[-12], 1, D_001DD428_sda_006AB050, 0.0f);
        p[0]->vt->unk_44(p[0], 1, D_L39_00248CC0[0], 0.0f);
        p[-12]->vt->unk_40(p[-12], 1);
        p[0]->vt->unk_40(p[0], 1);
    }

    this->unk_120->vt->unk_DC(this->unk_120, mp_match_settings_ptr_us->level % 10 + 0x25);
    this->unk_110->vt->unk_1C(this->unk_110, 1, 0);
    this->unk_114->vt->unk_1C(this->unk_114, 1, 0);
    this->unk_114->vt->unk_40(this->unk_114, 1);
    this->unk_118->vt->unk_1C(this->unk_118, 1, 0);
    this->unk_118->vt->unk_40(this->unk_118, 1);
    this->slot->vt->unk_48(this->slot, 1, 3);
    this->slot->vt->unk_1C(this->slot, 1, 0);
    this->slot->vt->unk_40(this->slot, 1);
    this->slot->vt->unk_44(this->slot, 1, D_001DD428_sda_006AB050, 0.0f);
    this->slot2->vt->unk_1C(this->slot2, 1, 0);
    this->slot2->vt->unk_40(this->slot2, 1);
    this->slot2->vt->unk_44(this->slot2, 1, D_L39_00248CBC[0], 0.0f);
    this->slot3->vt->unk_1C(this->slot3, 1, 0);
    this->slot3->vt->unk_40(this->slot3, 1);
    this->slot3->vt->unk_44(this->slot3, 1, D_L39_00248CC0[0], 0.0f);

    {
    LocalPlayersLabelsRef names = {{
        text_get_us(0xBB1), text_get_us(0xBB2), text_get_us(0xDA),
        text_get_us(0xBB4), text_get_us(0xD8), text_get_us(0xD4),
        text_get_us(0x18C4), text_get_us(0x18C5), text_get_us(0x18C6),
        text_get_us(0x18C7)
    }};
    s = names.s[mp_match_settings_ptr_us->level % 10];
    this->unk_114->vt->unk_24(this->unk_114, s);
    }

    s = text_get_us(0x1328);
    switch (mp_match_rules_us.w[0]) {
    case 0: s = text_get_us(0x1024); break;
    case 1: s = text_get_us(0x10E2); break;
    case 2: s = text_get_us(0x1026); break;
    }
    this->unk_118->vt->unk_24(this->unk_118, s);
    this->unk_110->vt->unk_24(this->unk_110, text_get_us(0xF58));
    fast_mem_zero_us(D_001A5F0E, 0x40);
    mp_strncpy_us(D_001A5F0E, text_get_us(0xF58), 0x10);

    for (i = 0; i < 4; i++) {
        this->unk_2D8[i] = 0;
        mp_sprintf_us(this->unk_2DC[i], D_L39_00248CF8, text_get_us(0x1424), i + 1);
        this->unk_35C[i] = 0;
        if (mp_match_settings_ptr_us->mode == 2 && mp_match_settings_ptr_us->options.team_play == 0) {
            this->unk_36C[i] = i;
        } else {
            this->unk_36C[i] = i % 2;
        }
        this->unk_2A8[i] = -1;
        this->unk_37C[i] = -1;
    }
    for (k = 7; k >= 0; k--) {
        this->unk_2B8[k] = -1;
    }
    this->unk_2A8[0] = 0;
    this->unk_2D8[0] = 1;
    this->unk_2B8[0] = 0;
    if (mp_match_settings_ptr_us->mode == 2) {
        this->unk_390 = 8;
    } else {
        this->unk_390 = 2;
    }
    this->unk_38C = 0x16;
    mp_local_players_load_profiles(this, 1, -1);
    mp_local_players_enable_start((u8 *)this);
    music_play_random_mp(1, 1, 0x400);
}
/* localdecomp:end func_L39_006AB050 */
