#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_U_L39_006A5AA0 */
typedef struct S_006A83B8_obj S_006A83B8_obj;
typedef struct {
    u8 pad0[0x1C];
    void (*unk_1C)(S_006A83B8_obj *, s32, s32);
    u8 pad20[0x4];
    void (*unk_24)(S_006A83B8_obj *, char *);
    u8 pad28[0x10];
    void (*unk_38)(S_006A83B8_obj *, f32, f32);
    u8 pad3C[0x14];
    void (*unk_50)(S_006A83B8_obj *, u32);
    u8 pad54[0x64];
    void (*unk_B8)(S_006A83B8_obj *, char *);
    u8 padBC[0x20];
    s32 (*unk_DC)(S_006A83B8_obj *, s32);
} S_006A83B8_vt;
struct S_006A83B8_obj {
    u8 pad0[0x60];
    S_006A83B8_vt *vt;
};
typedef struct {
    u8 pad0[0x24];
    s32 clan_id;
} S_006A83B8_e;
typedef struct {
    u8 pad0[0x110];
    S_006A83B8_obj *w[0x42];
    u8 pad218[0x2A8 - 0x218];
    char names[8][0x10];
    u8 pad328[0x450 - 0x328];
    s32 order[8];
    u8 pad470[0x484 - 0x470];
    s32 mode;
    s32 display_state;
} S_006A83B8;
typedef struct {
    u8 pad0[0x120];
    s32 team[8];
    struct MpResultsBlockCombat unk_140[8];
    u8 unk_160[8];
    u8 pad168[8];
    u8 unk_170[8];
    u8 unk_178[8];
    f32 unk_180[8];
    f32 unk_1A0[2];
    s32 unk_1A8;
    u8 pad1AC[0xC];
    s16 unk_1B8[8];
    u8 pad1C8[0x808 - 0x1C8];
    s32 unk_808;
    s32 unk_80C;
    u8 pad810[4];
    s32 unk_814;
    s32 unk_818;
    u8 pad81C[0x828 - 0x81C];
    s32 unk_828;
} S_006A83B8_g;
extern S_006A83B8_g mp_results_block_us;
extern u8 mp_menu_language_index_us[];
extern s32 mp_previous_level_mp_us;
typedef struct {
    u8 pad0[0xE0];
    s16 unk_E0[8];
    u8 padF0[0x150 - 0xF0];
    s32 unk_150[8];
} S_006A83B8_n;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern S_006A83B8_n *D_L39_002417C0_006A5AA0;
extern s32 **D_L39_0024D860_006A5AA0;
__asm__(".extern D_L39_00248A10_006A5AA0, 1");
extern char D_L39_00248A10_006A5AA0[1] __attribute__((section(".sdata")));
extern char mp_keyboard_row2_x[];
extern char mp_keyboard_row0_y[];
extern char mp_keyboard_row0_spacing[];
extern char mp_keyboard_row2_spacing[];
extern char D_L39_00248A48[];
extern s32 mp_network_state_us[];
extern s32 **mp_lobby_context_us;
extern char mp_results_empty_text_us[];
extern char *text_get_us(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_results_sort(void *);
extern void music_play_random_mp(s32, s32, s32);
extern s32 mp_clan_refresh_us(void *, s32);
extern void *mp_strcpy_us(void *, void *);
extern s32 mp_sprintf_us(char *, char *, ...);
extern s32 mp_strlen_us(char *);
extern s32 mp_results_account_stats(s32, s32);
extern s32 mp_team_name_get(s32);
extern u32 team_color_rgba(s32);
extern u8 *mp_clan_find_by_id_us(void *, s32, s32);
extern s32 func_001321C8(f32);

/* Sort the players and display the winner, elapsed time, team colors and mode-specific scores. */
void mp_results_populate_us(struct MpResultsPage *a0)
{
    S_006A83B8 *p = a0;
    u8 tmp[0x20];
    char buf[0x40];
    s32 i;
    s32 k;
    s32 n;
    s32 sel;
    s32 mode;
    s32 j;
    s32 t, mins, secs;
    s32 lim;
    char *s;
    f32 total;
    f32 one;
#ifdef VERSION_ASIA
    f32 narrow;
#endif
    f32 pct;

    mp_menu_set_title(p, (s32)text_get_us(0x11F5));
    mp_menu_set_footer_right(p, (s32)text_get_us(0xCD5));
    mp_results_sort(p);
    p->display_state = 0;
    p->mode = mp_results_block_us.unk_80C;
    mode = mp_results_block_us.unk_808;
    sel = -1;
    for (k = 0; k < 8; k++) {
        if (mp_match_settings_ptr_us->clients[k] == mp_network_state_us[2]) {
            sel = k;
            break;
        }
    }
    if (mp_results_block_us.unk_1A8 == -1) {
        music_play_random_mp(0, 0, 0x400);
    } else if (sel >= 0 && mp_results_block_us.team[sel] == mp_results_block_us.unk_1A8) {
        music_play_random_mp(2, 2, 0x400);
    } else {
        music_play_random_mp(3, 3, 0x400);
    }

    if (mp_network_state_us[0x174 / 4] == 0) {
        mp_clan_refresh_us(mp_lobby_context_us[0x38 / 4], 0);
        mp_strcpy_us(tmp, (u8 *)mp_network_state_us + 0xBE);
        j = 0x11;
        while (tmp[j] == ' ') {
            j--;
        }
        tmp[j + 1] = 0;
        p->w[0]->vt->unk_B8(p->w[0], tmp);
    }

    if (mp_results_block_us.unk_1A8 == -1) {
        mp_strcpy_us(buf, text_get_us(0xF3A));
    } else {
        if (p->mode == 2 && mp_results_block_us.unk_828 == 0) {
            mp_strcpy_us(tmp, p->names[mp_results_block_us.unk_1A8]);
        } else if (mode == 2) {
            S_006A83B8_e *e = 0;
            for (n = 0; n < 8; n++) {
                if (mp_results_block_us.team[n] == mp_results_block_us.unk_1A8) {
                    e = (S_006A83B8_e *)mp_results_account_stats((s32)p, n);
                    break;
                }
            }
            if (e == 0 || e->clan_id < 0) {
                s = (char *)mp_team_name_get(mp_results_block_us.unk_1A8);
            } else {
                u8 *r = mp_clan_find_by_id_us((void *)D_L39_0024D860_006A5AA0[0x38 / 4],
                                          D_L39_002417C0_006A5AA0->unk_150[n], e->clan_id);
                if (r != 0) {
                    mp_strcpy_us(tmp, r + 0x20);
                    goto done;
                }
                s = (char *)mp_team_name_get(mp_results_block_us.unk_1A8);
            }
            mp_strcpy_us(tmp, s);
          done:;
        } else {
            mp_strcpy_us(tmp, (char *)mp_team_name_get(mp_results_block_us.unk_1A8));
        }
        mp_sprintf_us(buf, mp_keyboard_row2_x, tmp, text_get_us(0x1334));
    }
    p->w[1]->vt->unk_24(p->w[1], buf);

    t = mp_results_block_us.unk_814;
    mins = t / 60000;
    secs = t % 60000 / 1000;
    mp_sprintf_us(buf, mp_keyboard_row0_y, text_get_us(0x1100), mins, secs < 10 ? mp_keyboard_row0_spacing : (char *)mp_results_empty_text_us, secs);
    total = 0.0f;
    p->w[2]->vt->unk_B8(p->w[2], buf);

    lim = mp_previous_level_mp_us;
    if (lim >= 0x32) {
        lim -= 10;
    }
    if (lim >= 0x32) {
        lim = 0x31;
    }
    if (lim < 0x28) {
        lim = 0x28;
    }
    p->w[4]->vt->unk_DC(p->w[4], lim + 7);

    if (p->mode == 0) {
        for (j = 0; j < 8; j++) {
            if (mp_results_block_us.team[j] == mp_results_block_us.unk_1A8) {
                total += mp_results_block_us.unk_180[j];
            }
        }
        if (total <= 0.0f) {
            total = 1.0f;
        }
        if (mp_results_block_us.unk_818 == 1) {
#ifdef VERSION_KR
            total += 5.0f;
            total = total < mp_results_block_us.unk_1A0[mp_results_block_us.unk_1A8] ? mp_results_block_us.unk_1A0[mp_results_block_us.unk_1A8] : total;
#else
            f32 f = total + 5.0f;
            f = f < mp_results_block_us.unk_1A0[mp_results_block_us.unk_1A8] ? mp_results_block_us.unk_1A0[mp_results_block_us.unk_1A8] : f;
            total = f;
#endif
        }
    }

#ifdef VERSION_JP
    narrow = (42.0f / 60.0f);
#endif
    one = 1.0f;
#ifdef VERSION_KR
    narrow = 0.7f;
    p->w[0x15]->vt->unk_B8(p->w[0x15], text_get_us(0x1332));
#else
    p->w[0x15]->vt->unk_B8(p->w[0x15], text_get_us(0x1332));
#endif
    p->w[0x16]->vt->unk_B8(p->w[0x16], text_get_us(0x1336));
    p->w[0x17]->vt->unk_B8(p->w[0x17], text_get_us(0x1337));
#ifdef VERSION_ASIA
    p->w[0x19]->vt->unk_38(p->w[0x19], BY_VERSION(one, narrow, one), one);
    p->w[0x18]->vt->unk_38(p->w[0x18], narrow, one);
#else
    p->w[0x19]->vt->unk_38(p->w[0x19], one, one);
#endif
    if (p->mode == 1) {
        p->w[0x18]->vt->unk_B8(p->w[0x18], text_get_us(ASIA_OR(0x1B73, 0x11C3)));
        s = text_get_us(0x1765);
        p->w[0x19]->vt->unk_B8(p->w[0x19], s);
    } else if (p->mode == 2) {
        p->w[0x18]->vt->unk_B8(p->w[0x18], (char *)mp_results_empty_text_us);
        p->w[0x19]->vt->unk_B8(p->w[0x19], (char *)mp_results_empty_text_us);
    } else if (p->mode == 0) {
        p->w[0x18]->vt->unk_B8(p->w[0x18], text_get_us(0xF37));
        p->w[0x19]->vt->unk_B8(p->w[0x19], text_get_us(0x133D));
        if (mp_menu_language_index_us[0] == 2) {
            p->w[0x19]->vt->unk_38(p->w[0x19], 0.725f, one);
        }
#ifdef VERSION_ASIA
        else if (mp_menu_language_index_us[0] == 5) {
            p->w[0x19]->vt->unk_38(p->w[0x19], narrow, 0.9f);
        }
#endif
    }

    for (i = 0; i < 8; i++) {
        s32 idx = p->order[i];
        char *name = p->names[idx];
        if (mp_strlen_us(name) == 0) {
            continue;
        }
        p->w[5 + i]->vt->unk_1C(p->w[5 + i], 1, 0);
        p->w[13 + i]->vt->unk_1C(p->w[13 + i], 1, 0);
        p->w[13 + i]->vt->unk_50(p->w[13 + i], team_color_rgba(mp_results_block_us.team[idx]));
        p->w[0x1A + i * 5]->vt->unk_B8(p->w[0x1A + i * 5], name);
        mp_sprintf_us(tmp, mp_keyboard_row2_spacing, mp_results_block_us.unk_140[idx].kills - mp_results_block_us.unk_1B8[idx]);
        p->w[0x1B + i * 5]->vt->unk_B8(p->w[0x1B + i * 5], tmp);
        mp_sprintf_us(tmp, mp_keyboard_row2_spacing, mp_results_block_us.unk_140[idx].deaths);
        p->w[0x1C + i * 5]->vt->unk_B8(p->w[0x1C + i * 5], tmp);
        if (p->mode == 1) {
            mp_sprintf_us(tmp, mp_keyboard_row2_spacing, mp_results_block_us.unk_170[idx]);
            p->w[0x1D + i * 5]->vt->unk_B8(p->w[0x1D + i * 5], tmp);
            mp_sprintf_us(tmp, mp_keyboard_row2_spacing, mp_results_block_us.unk_178[idx]);
            p->w[0x1E + i * 5]->vt->unk_B8(p->w[0x1E + i * 5], tmp);
        } else if (p->mode == 2) {
            p->w[0x1D + i * 5]->vt->unk_B8(p->w[0x1D + i * 5], D_L39_00248A10_006A5AA0);
            p->w[0x1E + i * 5]->vt->unk_B8(p->w[0x1E + i * 5], D_L39_00248A10_006A5AA0);
        } else if (p->mode == 0) {
            mp_sprintf_us(tmp, mp_keyboard_row2_spacing, mp_results_block_us.unk_160[idx]);
            p->w[0x1D + i * 5]->vt->unk_B8(p->w[0x1D + i * 5], tmp);
            if (mp_results_block_us.team[idx] == mp_results_block_us.unk_1A8) {
                pct = mp_results_block_us.unk_180[idx] / total;
                pct *= 100.0f;
            } else {
                pct = mp_results_block_us.unk_180[idx] / mp_results_block_us.unk_1A0[mp_results_block_us.team[idx]];
                pct *= 100.0f;
            }
            if (pct > 100.0f) {
                pct = 100.0f;
            }
            if (pct < 0.0f) {
                pct = 0.0f;
            }
            mp_sprintf_us(tmp, D_L39_00248A48, func_001321C8(pct));
            p->w[0x1E + i * 5]->vt->unk_B8(p->w[0x1E + i * 5], tmp);
        }
    }
}
/* localdecomp:end func_U_L39_006A5AA0 */
