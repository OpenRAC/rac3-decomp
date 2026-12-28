#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/render_types.h"
#include "structs/cutscene.h"

/*
 * NTSC-U version of `subtitles_draw_mp` in src/levels/shared/gameplay/fade_to_black.c: subtitle
 * cues use 60 Hz frames.
 */
/* localdecomp:start func_L39_00589740 */
#ifdef VERSION_ASIA
typedef struct {
     s16 start;
     s16 end;
     s16 text[7];
} SubtitleCueUs;
extern CutscenePlayback D_U_00225780_00589740;
extern u8 D_00143950_00589740[];
typedef struct {
     s32 w, h;
} SubtitleScreenSizeUs;
extern SubtitleScreenSizeUs D_001D4BC0_00589740;
extern void font1_draw_centered(s32, s32, unsigned long, u8 *, s32);
extern void font1_draw_string(s32, s32, s32, u8 *, s32);
extern void font_set_window_forward(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font1_text_box_draw(u16 *, unsigned long, u8 *, s32);
extern u32 libc_strlen(u8 *);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);

void subtitles_draw_mp_us(void) {
    SubtitleCueUs *end;
    SubtitleCueUs *p;
    s32 idx;
    s32 ty;
    s32 t, s, e;

    if (!D_U_00225780_00589740.subtitles) return;
        idx = BY_VERSION(5, 5, 6);

    end = (SubtitleCueUs *)(D_U_00225780_00589740.subtitles + ((SubtitleCueUs *)D_U_00225780_00589740.subtitles)->text[ASIA_OR(5, 0)]);
    p = (SubtitleCueUs *)D_U_00225780_00589740.subtitles;
    ty = 0xD0;
    for (; p < end; p++) {
        s = p->start;
        t = D_U_00225780_00589740.frame;
        if (t < s) continue;
        e = p->end;
        if (e < t) continue;
        if (!D_00143950_00589740[6] && D_U_00225780_00589740.subtitles[p->text[idx]] != '*') continue;
        if (D_U_00225780_00589740.subtitles[p->text[idx]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (D_U_00225780_00589740.subtitles[p->text[idx] + 1] != '*') y = D_001D4BC0_00589740.h - 0xC8;
            else if (D_00143950_00589740[0xAD]) y = 0x18;
            now = D_U_00225780_00589740.frame;
            if (p->end - now < 0x12)
                alpha = (s32)(p->end - (long)(now - 1)) << 27;
            else if (now - p->start < 0x12)
                alpha = (s32)(now - (long)(p->start - 1)) << 27;
            if ((D_U_00225780_00589740.subtitles + p->text[idx])[1] != '*') {
                font1_draw_centered(0x100, ty, alpha | 0xE0E0E0, (D_U_00225780_00589740.subtitles + p->text[idx]) + 1, -1);
                ty += 0x14;
            } else {
                font1_draw_string(0x20, y, alpha | 0xE0E0E0, (D_U_00225780_00589740.subtitles + p->text[idx]) + 2, -1);
            }
        } else {
            u16 win[16];
            s32 fade = 0x80;
            s32 c, color, hh, hw, w, n;
            s32 ext = D_001D4BC0_00589740.h;
            n = D_00143950_00589740[0xAD] ? ext - 0x36 : ext - 0x64;
            if (e - t < 8) fade = (s32)(e - (long)(t - 1)) << 4;
            else if (t - s < 8) fade = (s32)(t - (long)(s - 1)) << 4;
            font_set_window_forward(win, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          n, BY_VERSION(0x12, 0x12, 0x14), 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            font1_text_box_draw(win, color, D_U_00225780_00589740.subtitles + p->text[idx], -1);
            win[5] -= 4;
            hh = ((s16)win[7] >> 1) + 5;
            w = (s16)win[6] >> 1;
            hw = w + 10;
            if ((s16)win[5] + hh > D_001D4BC0_00589740.h - 0x14)
                win[5] = D_001D4BC0_00589740.h - (((s16)win[7] >> 1) + 0x19);
            win[9] &= ~4;
            if (libc_strlen(D_U_00225780_00589740.subtitles + p->text[idx]) < 0x96) {
                draw_rounded_box((s16)win[5] - hh, (s16)win[5] + hh, 0x100 - hw, 0x100 + hw,
                              (fade >> 1) + (fade >> 2), 0x40404);
                font1_text_box_draw(win, color, D_U_00225780_00589740.subtitles + p->text[idx], -1);
            }
            return;
        }
    }
}
#else
typedef struct {
    /* 0x00 */ u8 pad[0x34];
    /* 0x34 */ s32 time;
    /* 0x38 */ u8 pad38[0x14];
    /* 0x4C */ u8 *subs;
} SubtitleScene;
extern SubtitleScene D_L39_0025CFC0_00589740;
/* Shared objects also use D_L39_001A5990 at a different NTSC-U address. */
extern u8 D_L39_001A5990_00589740[];
extern ScreenExtent D_L39_00240480_00589740;
extern void font1_draw_centered_us(s32, s32, unsigned long, u8 *, s32);
extern void font1_draw_string_us(s32, s32, s32, u8 *, s32);
extern void font_set_window_forward_us(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font1_text_box_draw_us(u16 *, unsigned long, u8 *, s32);
extern u32 mp_strlen_us(u8 *);
extern void draw_rounded_box_us(s32, s32, s32, s32, s32, s32);

/* Draws the scene's subtitle for the current time in the player's language. Strings starting with
   '*' show even with subtitles off; '**' strings go at the top or bottom corner. Plain subtitles
   are centered with a backing box, and all of them fade in and out. */
void subtitles_draw_mp_us(void) {
    SubtitleRecord *end;
    SubtitleRecord *p;
    s32 idx;
    s32 ty;
    s32 t, s, e;

    if (!D_L39_0025CFC0_00589740.subs) return;
    idx = 0;
    if (D_L39_001A5990_00589740[0xB7] == 5) idx = D_L39_001A5990_00589740[0xB7] - 2;
    else if (D_L39_001A5990_00589740[0xB7] == 4) idx = D_L39_001A5990_00589740[0xB7];
    else if (D_L39_001A5990_00589740[0xB7] >= 2 && D_L39_001A5990_00589740[0xB7] < 6) idx = D_L39_001A5990_00589740[0xB7] - 1;

    end = (SubtitleRecord *)(D_L39_0025CFC0_00589740.subs + ((SubtitleRecord *)D_L39_0025CFC0_00589740.subs)->text[0]);
    p = (SubtitleRecord *)D_L39_0025CFC0_00589740.subs;
    ty = 0xD0;
    for (; p < end; p++) {
        s = p->start;
        t = D_L39_0025CFC0_00589740.time;
        if (t < s) continue;
        e = p->end;
        if (e < t) continue;
        if (!D_L39_001A5990_00589740[6] && D_L39_0025CFC0_00589740.subs[p->text[idx]] != '*') continue;
        if (D_L39_0025CFC0_00589740.subs[p->text[idx]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (D_L39_0025CFC0_00589740.subs[p->text[idx] + 1] != '*') y = D_L39_00240480_00589740.h - 0xC8;
            else if (D_L39_001A5990_00589740[0xAD]) y = 0x18;
            now = D_L39_0025CFC0_00589740.time;
            if (p->end - now < 0x12)
                alpha = (s32)(p->end - (long)(now - 1)) << 27;
            else if (now - p->start < 0x12)
                alpha = (s32)(now - (long)(p->start - 1)) << 27;
            if ((D_L39_0025CFC0_00589740.subs + p->text[idx])[1] != '*') {
                font1_draw_centered_us(0x100, ty, alpha | 0xE0E0E0, (D_L39_0025CFC0_00589740.subs + p->text[idx]) + 1, -1);
                ty += 0x14;
            } else {
                font1_draw_string_us(0x20, y, alpha | 0xE0E0E0, (D_L39_0025CFC0_00589740.subs + p->text[idx]) + 2, -1);
            }
        } else {
            u16 win[16];
            s32 fade = 0x80;
            s32 color, hh, hw, w, n;
            s32 ext = D_L39_00240480_00589740.h;
            n = D_L39_001A5990_00589740[0xAD] ? ext - 0x36 : ext - 0x64;
            if (e - t < 8) fade = (s32)(e - (long)(t - 1)) << 4;
            else if (t - s < 8) fade = (s32)(t - (long)(s - 1)) << 4;
            font_set_window_forward_us(win, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          n, BY_VERSION(0x12, 0x12, 0x14), 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            font1_text_box_draw_us(win, color, D_L39_0025CFC0_00589740.subs + p->text[idx], -1);
            win[5] -= 4;
            hh = ((s16)win[7] >> 1) + 5;
            w = (s16)win[6] >> 1;
            hw = w + 10;
            if ((s16)win[5] + hh > D_L39_00240480_00589740.h - 0x14)
                win[5] = D_L39_00240480_00589740.h - (((s16)win[7] >> 1) + 0x19);
            win[9] &= ~4;
            if (mp_strlen_us(D_L39_0025CFC0_00589740.subs + p->text[idx]) < 0x96) {
                draw_rounded_box_us((s16)win[5] - hh, (s16)win[5] + hh, 0x100 - hw, 0x100 + hw,
                              (fade >> 1) + (fade >> 2), 0x40404);
                font1_text_box_draw_us(win, color, D_L39_0025CFC0_00589740.subs + p->text[idx], -1);
            }
            return;
        }
    }
}
#endif
/* localdecomp:end func_L39_00589740 */
