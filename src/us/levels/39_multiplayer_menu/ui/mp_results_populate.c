#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A83B8. */
/* localdecomp:start func_U_L39_006A5AA0 */
typedef struct S_006A83B8_obj S_006A83B8_obj;
typedef struct {
    u8 pad0[0x1C];
    void (*f1C)(S_006A83B8_obj *, s32, s32);
    u8 pad20[0x4];
    void (*f24)(S_006A83B8_obj *, char *);
    u8 pad28[0x10];
    void (*f38)(S_006A83B8_obj *, f32, f32);
    u8 pad3C[0x14];
    void (*f50)(S_006A83B8_obj *, u32);
    u8 pad54[0x64];
    void (*fB8)(S_006A83B8_obj *, char *);
    u8 padBC[0x20];
    s32 (*fDC)(S_006A83B8_obj *, s32);
} S_006A83B8_vt;
struct S_006A83B8_obj {
    u8 pad0[0x60];
    S_006A83B8_vt *vt;
};
typedef struct {
    u8 pad0[0x24];
    s32 f24;
} S_006A83B8_e;
typedef struct {
    u8 pad0[0x110];
    S_006A83B8_obj *w[0x42];
    u8 pad218[0x2A8 - 0x218];
    char names[8][0x10];
    u8 pad328[0x450 - 0x328];
    s32 order[8];
    u8 pad470[0x484 - 0x470];
    s32 f484;
    s32 f488;
} S_006A83B8;
typedef struct {
    s16 a;
    s16 b;
} S_006A83B8_pair;
typedef struct {
    u8 pad0[0x120];
    s32 team[8];
    S_006A83B8_pair f140[8];
    u8 f160[8];
    u8 pad168[8];
    u8 f170[8];
    u8 f178[8];
    f32 f180[8];
    f32 f1A0[2];
    s32 f1A8;
    u8 pad1AC[0xC];
    s16 f1B8[8];
    u8 pad1C8[0x808 - 0x1C8];
    s32 f808;
    s32 f80C;
    u8 pad810[4];
    s32 f814;
    s32 f818;
    u8 pad81C[0x828 - 0x81C];
    s32 f828;
} S_006A83B8_g;
extern S_006A83B8_g mp_results_block_us;
extern u8 mp_menu_language_index_us[];
extern s32 mp_previous_level_mp_us;
typedef struct {
    u8 pad0[0xE0];
    s16 fE0[8];
    u8 padF0[0x150 - 0xF0];
    s32 f150[8];
} S_006A83B8_n;
extern S_006A83B8_n *mp_match_settings_ptr_us;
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
extern char *func_0037DF98(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_results_sort(void *);
extern void music_play_random_mp(s32, s32, s32);
extern s32 mp_clan_refresh_us(void *, s32);
extern void *func_001206F4(void *, void *);
extern s32 func_00120048(char *, char *, ...);
extern s32 func_00120884(char *);
extern s32 mp_results_account_stats(s32, s32);
extern s32 mp_team_name_get(s32);
extern u32 team_color_rgba(s32);
extern u8 *mp_clan_find_by_id_us(void *, s32, s32);
extern s32 func_001321C8(f32);

void func_U_L39_006A5AA0(void *a0)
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
    f32 pct;

    mp_menu_set_title(p, (s32)func_0037DF98(0x11F5));
    mp_menu_set_footer_right(p, (s32)func_0037DF98(0xCD5));
    mp_results_sort(p);
    p->f488 = 0;
    p->f484 = mp_results_block_us.f80C;
    mode = mp_results_block_us.f808;
    sel = -1;
    for (k = 0; k < 8; k++) {
        if (mp_match_settings_ptr_us->fE0[k] == mp_network_state_us[2]) {
            sel = k;
            break;
        }
    }
    if (mp_results_block_us.f1A8 == -1) {
        music_play_random_mp(0, 0, 0x400);
    } else if (sel >= 0 && mp_results_block_us.team[sel] == mp_results_block_us.f1A8) {
        music_play_random_mp(2, 2, 0x400);
    } else {
        music_play_random_mp(3, 3, 0x400);
    }

    if (mp_network_state_us[0x174 / 4] == 0) {
        mp_clan_refresh_us((void *)mp_lobby_context_us[0x38 / 4], 0);
        func_001206F4(tmp, (u8 *)mp_network_state_us + 0xBE);
        j = 0x11;
        while (tmp[j] == ' ') {
            j--;
        }
        tmp[j + 1] = 0;
        p->w[0]->vt->fB8(p->w[0], tmp);
    }

    if (mp_results_block_us.f1A8 == -1) {
        func_001206F4(buf, func_0037DF98(0xF3A));
    } else {
        if (p->f484 == 2 && mp_results_block_us.f828 == 0) {
            func_001206F4(tmp, p->names[mp_results_block_us.f1A8]);
        } else if (mode == 2) {
            S_006A83B8_e *e = 0;
            for (n = 0; n < 8; n++) {
                if (mp_results_block_us.team[n] == mp_results_block_us.f1A8) {
                    e = (S_006A83B8_e *)mp_results_account_stats((s32)p, n);
                    break;
                }
            }
            if (e == 0 || e->f24 < 0) {
                s = (char *)mp_team_name_get(mp_results_block_us.f1A8);
            } else {
                u8 *r = mp_clan_find_by_id_us((void *)D_L39_0024D860_006A5AA0[0x38 / 4],
                                          D_L39_002417C0_006A5AA0->f150[n], e->f24);
                if (r != 0) {
                    func_001206F4(tmp, r + 0x20);
                    goto done;
                }
                s = (char *)mp_team_name_get(mp_results_block_us.f1A8);
            }
            func_001206F4(tmp, s);
          done:;
        } else {
            func_001206F4(tmp, (char *)mp_team_name_get(mp_results_block_us.f1A8));
        }
        func_00120048(buf, mp_keyboard_row2_x, tmp, func_0037DF98(0x1334));
    }
    p->w[1]->vt->f24(p->w[1], buf);

    t = mp_results_block_us.f814;
    mins = t / 60000;
    secs = t % 60000 / 1000;
    func_00120048(buf, mp_keyboard_row0_y, func_0037DF98(0x1100), mins, secs < 10 ? mp_keyboard_row0_spacing : (char *)mp_results_empty_text_us, secs);
    total = 0.0f;
    p->w[2]->vt->fB8(p->w[2], buf);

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
    p->w[4]->vt->fDC(p->w[4], lim + 7);

    if (p->f484 == 0) {
        for (j = 0; j < 8; j++) {
            if (mp_results_block_us.team[j] == mp_results_block_us.f1A8) {
                total += mp_results_block_us.f180[j];
            }
        }
        if (total <= 0.0f) {
            total = 1.0f;
        }
        if (mp_results_block_us.f818 == 1) {
            f32 f = total + 5.0f;
            if (f < mp_results_block_us.f1A0[mp_results_block_us.f1A8]) {
                f = mp_results_block_us.f1A0[mp_results_block_us.f1A8];
            }
            total = f;
        }
    }

    one = 1.0f;
    p->w[0x15]->vt->fB8(p->w[0x15], func_0037DF98(0x1332));
    p->w[0x16]->vt->fB8(p->w[0x16], func_0037DF98(0x1336));
    p->w[0x17]->vt->fB8(p->w[0x17], func_0037DF98(0x1337));
    p->w[0x19]->vt->f38(p->w[0x19], one, one);
    if (p->f484 == 1) {
        p->w[0x18]->vt->fB8(p->w[0x18], func_0037DF98(0x11C3));
        s = func_0037DF98(0x1765);
        p->w[0x19]->vt->fB8(p->w[0x19], s);
    } else if (p->f484 == 2) {
        p->w[0x18]->vt->fB8(p->w[0x18], (char *)mp_results_empty_text_us);
        p->w[0x19]->vt->fB8(p->w[0x19], (char *)mp_results_empty_text_us);
    } else if (p->f484 == 0) {
        p->w[0x18]->vt->fB8(p->w[0x18], func_0037DF98(0xF37));
        p->w[0x19]->vt->fB8(p->w[0x19], func_0037DF98(0x133D));
        if (mp_menu_language_index_us[0] == 2) {
            p->w[0x19]->vt->f38(p->w[0x19], 0.725f, one);
        }
    }

    for (i = 0; i < 8; i++) {
        s32 idx = p->order[i];
        char *name = p->names[idx];
        if (func_00120884(name) == 0) {
            continue;
        }
        p->w[5 + i]->vt->f1C(p->w[5 + i], 1, 0);
        p->w[13 + i]->vt->f1C(p->w[13 + i], 1, 0);
        p->w[13 + i]->vt->f50(p->w[13 + i], team_color_rgba(mp_results_block_us.team[idx]));
        p->w[0x1A + i * 5]->vt->fB8(p->w[0x1A + i * 5], name);
        func_00120048(tmp, mp_keyboard_row2_spacing, mp_results_block_us.f140[idx].a - mp_results_block_us.f1B8[idx]);
        p->w[0x1B + i * 5]->vt->fB8(p->w[0x1B + i * 5], tmp);
        func_00120048(tmp, mp_keyboard_row2_spacing, mp_results_block_us.f140[idx].b);
        p->w[0x1C + i * 5]->vt->fB8(p->w[0x1C + i * 5], tmp);
        if (p->f484 == 1) {
            func_00120048(tmp, mp_keyboard_row2_spacing, mp_results_block_us.f170[idx]);
            p->w[0x1D + i * 5]->vt->fB8(p->w[0x1D + i * 5], tmp);
            func_00120048(tmp, mp_keyboard_row2_spacing, mp_results_block_us.f178[idx]);
            p->w[0x1E + i * 5]->vt->fB8(p->w[0x1E + i * 5], tmp);
        } else if (p->f484 == 2) {
            p->w[0x1D + i * 5]->vt->fB8(p->w[0x1D + i * 5], D_L39_00248A10_006A5AA0);
            p->w[0x1E + i * 5]->vt->fB8(p->w[0x1E + i * 5], D_L39_00248A10_006A5AA0);
        } else if (p->f484 == 0) {
            func_00120048(tmp, mp_keyboard_row2_spacing, mp_results_block_us.f160[idx]);
            p->w[0x1D + i * 5]->vt->fB8(p->w[0x1D + i * 5], tmp);
            if (mp_results_block_us.team[idx] == mp_results_block_us.f1A8) {
                pct = mp_results_block_us.f180[idx] / total;
                pct *= 100.0f;
            } else {
                pct = mp_results_block_us.f180[idx] / mp_results_block_us.f1A0[mp_results_block_us.team[idx]];
                pct *= 100.0f;
            }
            if (pct > 100.0f) {
                pct = 100.0f;
            }
            if (pct < 0.0f) {
                pct = 0.0f;
            }
            func_00120048(tmp, D_L39_00248A48, func_001321C8(pct));
            p->w[0x1E + i * 5]->vt->fB8(p->w[0x1E + i * 5], tmp);
        }
    }
}
/* localdecomp:end func_U_L39_006A5AA0 */
