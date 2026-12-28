#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"
#include "structs/cutscene.h"

/*
 * NTSC-U version of `draw_subtitles` in src/frontbin/collision/point_in_cuboid.c: the subtitle
 * times are frames, no 5/6 scaling.
 */
/* localdecomp:start func_U_00385E40 */
typedef struct {
    /* 0x00 */ s16 start;
    /* 0x02 */ s16 end;
    /* 0x04 */ s16 text[7];
} SubtitleCueUs;
extern CutscenePlayback D_U_00225780_00385E40;
extern u8 D_00143950_00385E40[];
typedef struct {
    /* 0x00 */ s32 w, h;
} SubtitleScreenSizeUs;
extern SubtitleScreenSizeUs D_001D4BC0_00385E40;
extern void font1_draw_centered(s32, s32, unsigned long, u8 *, s32);
extern void font1_draw_string(s32, s32, s32, u8 *, s32);
extern void font_set_window_forward(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font1_text_box_draw(u16 *, unsigned long, u8 *, s32);
extern u32 libc_strlen(u8 *);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);

/* Draws the subtitle lines that are active at the current playback time, in the selected
   language. Cue times are converted from 60 Hz to 50 Hz ticks. Lines starting with '*' show even
   with subtitles off ('**' ones at the upper left); a normal line gets a fading backing box, and
   only the first one active is drawn. */
void draw_subtitles_us(void) {
    SubtitleCueUs *end;
    SubtitleCueUs *p;
    s32 idx;
    s32 ty;
    s32 t, s, e;

    if (!D_U_00225780_00385E40.subtitles) return;
#ifdef VERSION_ASIA
    /* The text in the disc's own language is the sixth. */
    idx = BY_VERSION(5, 5, 6);
#else
    idx = 0;
    if (D_00143950_00385E40[0xB7] == 5) idx = D_00143950_00385E40[0xB7] - 2;
    else if (D_00143950_00385E40[0xB7] == 4) idx = D_00143950_00385E40[0xB7];
    else if (D_00143950_00385E40[0xB7] >= 2 && D_00143950_00385E40[0xB7] < 6) idx = D_00143950_00385E40[0xB7] - 1;
#endif

    end = (SubtitleCueUs *)(D_U_00225780_00385E40.subtitles + ((SubtitleCueUs *)D_U_00225780_00385E40.subtitles)->text[ASIA_OR(5, 0)]);
    p = (SubtitleCueUs *)D_U_00225780_00385E40.subtitles;
    ty = 0xD0;
    for (; p < end; p++) {
        s = p->start;
        t = D_U_00225780_00385E40.frame;
        if (t < s) continue;
        e = p->end;
        if (e < t) continue;
        if (!D_00143950_00385E40[6] && D_U_00225780_00385E40.subtitles[p->text[idx]] != '*') continue;
        if (D_U_00225780_00385E40.subtitles[p->text[idx]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (D_U_00225780_00385E40.subtitles[p->text[idx] + 1] != '*') y = D_001D4BC0_00385E40.h - 0xC8;
            else if (D_00143950_00385E40[0xAD]) y = 0x18;
            now = D_U_00225780_00385E40.frame;
            if (p->end - now < 0x12)
                alpha = (s32)(p->end - (long)(now - 1)) << 27;
            else if (now - p->start < 0x12)
                alpha = (s32)(now - (long)(p->start - 1)) << 27;
            if ((D_U_00225780_00385E40.subtitles + p->text[idx])[1] != '*') {
                font1_draw_centered(0x100, ty, alpha | 0xE0E0E0, (D_U_00225780_00385E40.subtitles + p->text[idx]) + 1, -1);
                ty += 0x14;
            } else {
                font1_draw_string(0x20, y, alpha | 0xE0E0E0, (D_U_00225780_00385E40.subtitles + p->text[idx]) + 2, -1);
            }
        } else {
            u16 win[16];
            s32 fade = 0x80;
            s32 c, color, hh, hw, w, n;
            s32 ext = D_001D4BC0_00385E40.h;
            n = D_00143950_00385E40[0xAD] ? ext - 0x36 : ext - 0x64;
            if (e - t < 8) fade = (s32)(e - (long)(t - 1)) << 4;
            else if (t - s < 8) fade = (s32)(t - (long)(s - 1)) << 4;
            font_set_window_forward(win, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          n, BY_VERSION(0x12, 0x12, 0x14), 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            font1_text_box_draw(win, color, D_U_00225780_00385E40.subtitles + p->text[idx], -1);
            win[5] -= 4;
            hh = ((s16)win[7] >> 1) + 5;
            w = (s16)win[6] >> 1;
            hw = w + 10;
            if ((s16)win[5] + hh > D_001D4BC0_00385E40.h - 0x14)
                win[5] = D_001D4BC0_00385E40.h - (((s16)win[7] >> 1) + 0x19);
            win[9] &= ~4;
            if (libc_strlen(D_U_00225780_00385E40.subtitles + p->text[idx]) < 0x96) {
                draw_rounded_box((s16)win[5] - hh, (s16)win[5] + hh, 0x100 - hw, 0x100 + hw,
                              (fade >> 1) + (fade >> 2), 0x40404);
                font1_text_box_draw(win, color, D_U_00225780_00385E40.subtitles + p->text[idx], -1);
            }
            return;
        }
    }
}
/* localdecomp:end func_U_00385E40 */
