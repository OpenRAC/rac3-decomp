#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0058A8B0. Subtitle cues use 60 Hz frames. */
/* localdecomp:start func_L39_00589740 */
typedef struct { s16 start, end, text[7]; } SubtitleRecord;
typedef struct { u8 pad[0x34]; s32 time; u8 pad38[0x14]; u8 *subs; } SubtitleScene;
extern SubtitleScene D_L39_0025CFC0_00589740;
/* Shared objects also use D_L39_001A5990 at a different NTSC-U address. */
extern u8 D_L39_001A5990_00589740[];
typedef struct { s32 w, h; } SubtitleScreenSize;
extern SubtitleScreenSize D_L39_00240480_00589740;
extern void func_0038C628(s32, s32, unsigned long, u8 *, s32);
extern void func_0038C778(s32, s32, s32, u8 *, s32);
extern void func_0038C888(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0038C8F8(u16 *, unsigned long, u8 *, s32);
extern u32 func_00120884(u8 *);
extern void func_00387C78(s32, s32, s32, s32, s32, s32);

void subtitles_draw_mp(void) {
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
                func_0038C628(0x100, ty, alpha | 0xE0E0E0, (D_L39_0025CFC0_00589740.subs + p->text[idx]) + 1, -1);
                ty += 0x14;
            } else {
                func_0038C778(0x20, y, alpha | 0xE0E0E0, (D_L39_0025CFC0_00589740.subs + p->text[idx]) + 2, -1);
            }
        } else {
            u16 win[16];
            s32 fade = 0x80;
            s32 color, hh, hw, w, n;
            s32 ext = D_L39_00240480_00589740.h;
            n = D_L39_001A5990_00589740[0xAD] ? ext - 0x36 : ext - 0x64;
            if (e - t < 8) fade = (s32)(e - (long)(t - 1)) << 4;
            else if (t - s < 8) fade = (s32)(t - (long)(s - 1)) << 4;
            func_0038C888(win, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          n, 0x12, 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            func_0038C8F8(win, color, D_L39_0025CFC0_00589740.subs + p->text[idx], -1);
            win[5] -= 4;
            hh = ((s16)win[7] >> 1) + 5;
            w = (s16)win[6] >> 1;
            hw = w + 10;
            if ((s16)win[5] + hh > D_L39_00240480_00589740.h - 0x14)
                win[5] = D_L39_00240480_00589740.h - (((s16)win[7] >> 1) + 0x19);
            win[9] &= ~4;
            if (func_00120884(D_L39_0025CFC0_00589740.subs + p->text[idx]) < 0x96) {
                func_00387C78((s16)win[5] - hh, (s16)win[5] + hh, 0x100 - hw, 0x100 + hw,
                              (fade >> 1) + (fade >> 2), 0x40404);
                func_0038C8F8(win, color, D_L39_0025CFC0_00589740.subs + p->text[idx], -1);
            }
            return;
        }
    }
}
/* localdecomp:end func_L39_00589740 */
