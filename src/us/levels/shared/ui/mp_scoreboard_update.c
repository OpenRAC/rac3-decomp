#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005DF8F8 (src/levels/shared/L39_005DF060.c) */
extern void gui_element_set_flags(int, int, int);
extern void gui_element_set_flags(s32, s32, s32);
extern void mp_scoreboard_hide(void);
extern s32 func_0037DF98(s32);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern void mp_scoreboard_hide(void);
typedef struct PlayerRow PlayerRow;
typedef struct { void *f0; s32 f4, f8, fC, f10; PlayerRow *f14; } TeamRow;
struct PlayerRow { void *f0; s32 f4, f8, fC, f10, f14; PlayerRow *f18; };
extern u8 *mp_match_settings_ptr_us;

/* localdecomp:start func_L39_005DD350 */
typedef s32 (*Fn3_005DF8F8)(s32, s32, s32);
typedef union { u32 w[2]; u16 h[4]; u8 b[8]; } DecodeBuffer;

extern s32 D_001D81C0_sda[2];
__asm__(".extern D_001D81C0_sda, 8");
extern u8 D_001D81D0_sda[8];
__asm__(".extern D_001D81D0_sda, 8");
extern char D_001D81E0_sda_005DD350[4];
__asm__(".extern D_001D81E0_sda_005DD350, 4");
extern u8 D_L39_0024C5E0_005DD350[] __attribute__((section(".sdata")));
extern u8 hero_value_decode_table_us[];
extern char mp_scoreboard_respawn_format_us[];
extern char mp_scoreboard_score_format_us[];
extern char D_L39_002B5AB0_005DD350[][64];
extern char mp_scoreboard_score_text_us[][10];
extern char mp_scoreboard_team_second_score_text_us[][10];
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");

extern s32 gui_context_index(void);
extern s32 gui_screen_get_state_mp(void *);
extern s32 mp_scoreboard_screen_get(s32);
extern u8 *hero_local_get(s32);
extern s32 func_0037DF98(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 team_color_rgba(s32);
extern s32 func_00120048(char *, char *, ...);
extern s32 func_001321C8(f32);

void mp_scoreboard_update_us(void) {
    DecodeBuffer buf;
    TeamRow arr[8];
    PlayerRow scratch[8];
    s32 pl;
    s32 mode = 0;
    u8 *g;
    s32 n;
    s32 cnt = 0;
    s32 i = 0;
    f32 y;
    f32 sub;
    f32 z;
    f32 dy;
    PlayerRow *node = 0;

    pl = gui_context_index();
    if (D_001D81C0_sda[pl] != 0) {
        D_001D81C0_sda[pl]--;
    } else {
        mp_scoreboard_hide();
        D_001D81D0_sda[pl] = 1;
    }
    if (D_001D81D0_sda[pl] != 0) {
        return;
    }
    mode = gui_screen_get_state_mp((void *)mp_scoreboard_screen_get(pl));
    if (mode != 1) {
        return;
    }
    g = hero_local_get(pl);
    if (mp_match_settings_ptr_us != 0) {
        s32 t = *(s32 *)(mp_match_settings_ptr_us + 0x180);
        if (t == 2) {
            gui_element_set_text(0x60006, func_0037DF98(0x1336));
            gui_element_set_text(0x60007, func_0037DF98(0x1337));
        } else if (t == mode) {
            gui_element_set_text(0x60006, func_0037DF98(0x1B73));
            gui_element_set_text(0x60007, func_0037DF98(0x1B74));
        }
    }
    if (D_L39_0024C5E0_005DD350[pl] != 0) {
        u32 x;
        {
            u8 *q = g + 0x19E4;
            s32 k, m, ii, nn;
            u8 *d;
            if (*q == 0) {
                x = 0;
            } else {
                nn = *q;
                k = ((u32)q - nn) & 7;
                m = nn + 1;
                d = buf.b;
                for (ii = 0; ii < 40; ii += 5) {
                    *d++ = hero_value_decode_table_us[m + ((k + ii) & 7) * 255];
                }
                buf.w[0] ^= (u32)q;
                buf.w[1] ^= buf.w[0];
                x = buf.w[1];
            }
        }
        if ((x ^ 0x90) == 0) {
            u16 v;
            ((Fn3_005DF8F8)gui_element_set_flags)(0x60038, 1, 1);
            {
                u8 *q = g + 0x31C;
                s32 k, m, ii, nn;
                u32 a, b;
                u8 *d;
                if (*q == 0) {
                    v = 0;
                } else {
                    nn = *q;
                    k = ((u32)q - nn) & 7;
                    m = nn + 1;
                    d = buf.b;
                    for (ii = 0; ii < 24; ii += 3) {
                        *d++ = hero_value_decode_table_us[m + ((k + ii) & 7) * 255];
                    }
                    a = buf.w[0] ^ (u32)q;
                    b = buf.w[1] ^ a;
                    buf.w[0] = a;
                    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                    v = buf.h[2];
                }
            }
            if ((s16)v <= 0) {
                gui_element_set_text(0x60038, func_0037DF98(0x12A5));
                { s32 d = *mp_local_player_count_us; if (d >= 3) gui_element_set_size(0x60038, 0.6f, 0.6f); else if (d >= 2) gui_element_set_size(0x60038, 0.8f, 0.8f); else gui_element_set_size(0x60038, 1.0f, 1.0f); }
            } else {
                s32 r;
                char *out;
                {
                    u8 *q = g + 0x31C;
                    s32 k, m, ii, nn;
                    u32 a, b;
                    u8 *d;
                    if (*q == 0) {
                        v = 0;
                    } else {
                        nn = *q;
                        k = ((u32)q - nn) & 7;
                        m = nn + 1;
                        d = buf.b;
                        for (ii = 0; ii < 24; ii += 3) {
                            *d++ = hero_value_decode_table_us[m + ((k + ii) & 7) * 255];
                        }
                        a = buf.w[0] ^ (u32)q;
                        b = buf.w[1] ^ a;
                        buf.w[0] = a;
                        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                        v = buf.h[2];
                    }
                }
                out = D_L39_002B5AB0_005DD350[pl];
                r = func_001321C8((f32)(s16)v / 60.0f);
                func_00120048(out, mp_scoreboard_respawn_format_us, r, func_0037DF98(0x12BD));
                gui_element_set_text(0x60038, (s32)out);
                { s32 d = *mp_local_player_count_us; if (d >= 3) gui_element_set_size(0x60038, 0.6f, 0.6f); else if (d >= 2) gui_element_set_size(0x60038, 0.8f, 0.8f); else gui_element_set_size(0x60038, 1.0f, 1.0f); }
            }
        } else {
            ((Fn3_005DF8F8)gui_element_set_flags)(0x60038, 1, 0);
        }
    } else {
        ((Fn3_005DF8F8)gui_element_set_flags)(0x60038, 1, 0);
    }

    gui_element_set_position(0x60005, 0.28f, 0.25f);
    y = 0.06f;
    n = 0;
    gui_element_set_position(0x60006, 0.62f, 0.25f);
    sub = 0.0f;
    gui_element_set_position(0x60007, 0.83f, 0.25f);
    ((Fn3_005DF8F8)gui_element_set_flags)(0x60005, 1, 1);
    ((Fn3_005DF8F8)gui_element_set_flags)(0x60006, 1, 1);
    ((Fn3_005DF8F8)gui_element_set_flags)(0x60007, 1, 1);
    cnt = mp_scoreboard_sort_teams(arr, scratch);
    if (((s8 *)mp_match_settings_ptr_us)[0x19D] != 0) {
        sub = 0.13f;
    }
    for (i = 0; i < cnt; i++) {
        node = arr[i].f14;
        if (((s8 *)mp_match_settings_ptr_us)[0x19D] != 0) {
            s32 a = 0x60008 + n;
            s32 b = 0x60018 + n;
            func_00120048(mp_scoreboard_score_text_us[n], D_001D81E0_sda_005DD350, arr[i].f4);
            z = y + 0.25f;
            func_00120048(mp_scoreboard_team_second_score_text_us[n], D_001D81E0_sda_005DD350, arr[i].f8);
            gui_element_set_text(a, (s32)arr[i].f0);
            gui_element_set_text(b, (s32)mp_scoreboard_score_text_us[n]);
            gui_element_set_text(0x60028 + n, (s32)mp_scoreboard_team_second_score_text_us[n]);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 0x200, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 0x400, 0);
            gui_element_set_position(a, 0.28f - sub, z);
            gui_element_set_position(b, 0.62f, z);
            gui_element_set_position(0x60028 + n, 0.83f, z);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 1, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(b, 1, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(0x60028 + n, 1, 1);
            {
                s32 col = team_color_rgba(arr[i].f10);
                gui_element_set_colour(a, col);
                gui_element_set_colour(b, col);
                gui_element_set_colour(0x60028 + n, col);
            }
            dy = 0.04f;
            y += dy;
            n++;
        }
        for (; node != 0; node = node->f18) {
            s32 a = 0x60008 + n;
            s32 b = 0x60018 + n;
            s32 c = 0x60028 + n;
            func_00120048(mp_scoreboard_score_text_us[n], mp_scoreboard_score_format_us, node->f4);
            z = y + 0.25f;
            func_00120048(mp_scoreboard_score_text_us[n + 16], mp_scoreboard_score_format_us, node->f8);
            gui_element_set_text(a, (s32)node->f0);
            gui_element_set_text(b, (s32)mp_scoreboard_score_text_us[n]);
            gui_element_set_text(c, (s32)mp_scoreboard_score_text_us[n + 16]);
            gui_element_set_position(a, 0.28f, z);
            gui_element_set_position(b, 0.62f, z);
            gui_element_set_position(c, 0.83f, z);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 0x200, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 0x400, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 1, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(b, 1, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(c, 1, 1);
            if (node->f10 == *(s32 *)(g + 0x2544)) {
                gui_element_set_colour(a, 0x8000FF00);
                gui_element_set_colour(b, 0x8000FF00);
                gui_element_set_colour(c, 0x8000FF00);
            } else {
                gui_element_set_colour(a, 0x8066CCFF);
                gui_element_set_colour(b, 0x8066CCFF);
                gui_element_set_colour(c, 0x8066CCFF);
            }
            dy = 0.04f;
            y += dy;
            n++;
        }
    }
    for (i = n; i < 16; i++) {
        ((Fn3_005DF8F8)gui_element_set_flags)(0x60008 + i, 1, 0);
        ((Fn3_005DF8F8)gui_element_set_flags)(0x60018 + i, 1, 0);
        ((Fn3_005DF8F8)gui_element_set_flags)(0x60028 + i, 1, 0);
    }
}
/* localdecomp:end func_L39_005DD350 */
