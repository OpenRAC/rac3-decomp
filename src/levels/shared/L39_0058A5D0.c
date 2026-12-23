#include "common.h"

/* localdecomp:start func_L39_0058A5D0 */
__asm__(".extern D_L39_0024B9C8_b, 4");
__asm__(".extern D_L39_0024CAD0_b, 4");
extern s32 D_L39_0024B9C8;
extern s32 D_L39_0024B9C8_b;
extern u32 *D_L39_0024CAD0;
extern u32 *D_L39_0024CAD0_b;
extern u8 D_1A3940[];
extern void func_003A92F0(s32);
extern s32 func_139E08(s32);
extern void func_003A9108(void);
extern void func_003A9150(void);
extern void func_L39_00597E70(void);
extern void func_00392350(s32);
extern void func_003923D0(void);
extern void func_003A9440(s32, unsigned long);
extern void func_L39_005FCDF8(void);

/* Fades the screen to black over the given number of frames, drawing and presenting each one,
   and leaves the next frame started. */
void func_L39_0058A5D0(s32 frame_count) {
    s32 i;
    s32 alpha_complement;

    func_003A92F0(1);
    i = frame_count - 1;
    func_139E08(0);
    D_L39_0024B9C8_b = D_L39_0024B9C8 + 1;
    func_003A9108();

    while (i >= 0) {
        func_L39_00597E70();
        func_00392350(1);
        func_003923D0();
        func_003A9440(0x42, 0x8000000044UL);
        alpha_complement = (i << 7) / (i + 1);
        i--;
        func_003A9440(1, (long)(0x80 - alpha_complement) << 24);

        D_L39_0024CAD0[0] = 0x30000014;
        D_L39_0024CAD0[1] = (u32)D_1A3940;
        D_L39_0024CAD0[2] = 0;
        D_L39_0024CAD0[3] = 0x50000014;
        D_L39_0024CAD0_b = D_L39_0024CAD0 + 4;

        func_003A92F0(1);
        func_139E08(0);
        D_L39_0024B9C8_b = D_L39_0024B9C8 + 1;
        func_L39_005FCDF8();
        func_003A9150();
    }

    func_003A92F0(1);
    func_139E08(0);
    D_L39_0024B9C8_b = D_L39_0024B9C8 + 1;
    func_003A9108();
    func_L39_00597E70();
    func_00392350(1);
}
/* localdecomp:end func_L39_0058A5D0 */

/* localdecomp:start func_L39_0058A750 */
extern s32 D_L39_00240468;
extern s32 D_L39_0025CEF4[];
extern s32 D_L39_00241470;
extern u8 D_001A58BD[];
extern f32 func_0038D098(f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern void func_0038E150(s32);
extern s32 func_00381FF0(s32);
extern void func_0038E7E8_0058A750(long, f32, s32, f32, s32, f32, f32, s32, s32, unsigned long, f32, f32);

/* When D_L39_00240468 is 1, draws text 0x244 right-aligned near the top, its color pulsing
   between two shades every 100 frames of scene time. Probably the prompt to skip a cutscene. */
void func_L39_0058A750(void) {
    s32 color;
    f32 y;
    f32 phase;
    s32 saved_font;

    if (D_L39_00240468 == 1) {
        /* col holds the text's y position until the color is computed. */
        color = 0x5A;
        phase = (f32)(D_L39_0025CEF4[0] % 100) / 50.0f - 1.0f;
        if (D_001A58BD[0] != 0) {
            color = 0x30;
        }
        if (phase < -1.0f) phase = -1.0f;
        if (phase > 1.0f) phase = 1.0f;
        y = (f32)color;
        color = func_0038DBD8((func_0038D098(phase * 3.14159274f) + 1.0f) * 0.5f, 0x7FE0E0E0, 0x5F66CCFF);
        saved_font = D_L39_00241470;
        func_0038E150(0);
        func_0038E7E8_0058A750(color, 480.0f, func_00381FF0(0x244), y, -1, 1.0f, 1.0f, 2, 1, 0x80000000, 1.0f, 1.0f);
        func_0038E150(saved_font);
    }
}
/* localdecomp:end func_L39_0058A750 */

/* localdecomp:start func_L39_0058A8B0 */
typedef struct { s16 start, end, text[7]; } R_0058A8B0;
typedef struct { u8 pad[0x34]; s32 scene_time; u8 pad38[0x14]; u8 *subtitles; } S_0058A8B0;
extern S_0058A8B0 D_L39_0025CEC0_0058A8B0;
extern u8 D_001A5810_0058A8B0[];
typedef struct { s32 w, h; } Z_0058A8B0;
extern Z_0058A8B0 D_L39_00240300_0058A8B0;
extern void func_00390E60_0058A8B0(s32, s32, unsigned long, u8 *, s32);
extern void func_00390FB0_0058A8B0(s32, s32, s32, u8 *, s32);
extern void func_003910C0_0058A8B0(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00391130_0058A8B0(u16 *, unsigned long, u8 *, s32);
extern u32 func_00120884_0058A8B0(u8 *);
extern void func_0038C3B0_0058A8B0(s32, s32, s32, s32, s32, s32);

/* Draws the scene's subtitle for the current time in the player's language. Strings starting
   with '*' show even with subtitles off; '**' strings go at the top or bottom corner. Plain
   subtitles are centered with a backing box, and all of them fade in and out. */
void func_L39_0058A8B0(void) {
    R_0058A8B0 *records_end;
    R_0058A8B0 *record;
    s32 language_slot;
    s32 line_y;
    s32 time, start_time, end_time;

    if (!D_L39_0025CEC0_0058A8B0.subtitles) return;
    language_slot = 0;
    if (D_001A5810_0058A8B0[0xB7] == 5) language_slot = D_001A5810_0058A8B0[0xB7] - 2;
    else if (D_001A5810_0058A8B0[0xB7] == 4) language_slot = D_001A5810_0058A8B0[0xB7];
    else if (D_001A5810_0058A8B0[0xB7] >= 2 && D_001A5810_0058A8B0[0xB7] < 6) language_slot = D_001A5810_0058A8B0[0xB7] - 1;

    records_end = (R_0058A8B0 *)(D_L39_0025CEC0_0058A8B0.subtitles + ((R_0058A8B0 *)D_L39_0025CEC0_0058A8B0.subtitles)->text[0]);
    record = (R_0058A8B0 *)D_L39_0025CEC0_0058A8B0.subtitles;
    line_y = 0xD0;
    for (; record < records_end; record++) {
        time = D_L39_0025CEC0_0058A8B0.scene_time;
        start_time = (record->start * 5 + 2) / 6;
        if (time < start_time) continue;
        end_time = (record->end * 5 + 2) / 6;
        if (end_time < time) continue;
        if (!D_001A5810_0058A8B0[6] && D_L39_0025CEC0_0058A8B0.subtitles[record->text[language_slot]] != '*') continue;
        if (D_L39_0025CEC0_0058A8B0.subtitles[record->text[language_slot]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (D_L39_0025CEC0_0058A8B0.subtitles[record->text[language_slot] + 1] != '*') y = D_L39_00240300_0058A8B0.h - 0xC8;
            else if (D_001A5810_0058A8B0[0xAD]) y = 0x18;
            now = D_L39_0025CEC0_0058A8B0.scene_time;
            if ((record->end * 5 + 2) / 6 - now < 0x12)
                alpha = (s32)((record->end * 5 + 2) / 6 - (long)(now - 1)) << 27;
            else if (now - (record->start * 5 + 2) / 6 < 0x12)
                alpha = (s32)(now - (long)((record->start * 5 + 2) / 6 - 1)) << 27;
            if ((D_L39_0025CEC0_0058A8B0.subtitles + record->text[language_slot])[1] != '*') {
                func_00390E60_0058A8B0(0x100, line_y, alpha | 0xE0E0E0, (D_L39_0025CEC0_0058A8B0.subtitles + record->text[language_slot]) + 1, -1);
                line_y += 0x14;
            } else {
                func_00390FB0_0058A8B0(0x20, y, alpha | 0xE0E0E0, (D_L39_0025CEC0_0058A8B0.subtitles + record->text[language_slot]) + 2, -1);
            }
        } else {
            u16 window[16];
            s32 fade = 0x80;
            s32 c, color, half_height, box_half_width, half_width, text_y;
            s32 screen_height = D_L39_00240300_0058A8B0.h;
            text_y = D_001A5810_0058A8B0[0xAD] ? screen_height - 0x36 : screen_height - 0x64;
            if (end_time - time < 8) fade = (s32)(end_time - (long)(time - 1)) << 4;
            else if (time - start_time < 8) fade = (s32)(time - (long)(start_time - 1)) << 4;
            func_003910C0_0058A8B0(window, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          text_y, 0x12, 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            func_00391130_0058A8B0(window, color, D_L39_0025CEC0_0058A8B0.subtitles + record->text[language_slot], -1);
            window[5] -= 4;
            half_height = ((s16)window[7] >> 1) + 5;
            half_width = (s16)window[6] >> 1;
            box_half_width = half_width + 10;
            if ((s16)window[5] + half_height > D_L39_00240300_0058A8B0.h - 0x14)
                window[5] = D_L39_00240300_0058A8B0.h - (((s16)window[7] >> 1) + 0x19);
            window[9] &= ~4;
            if (func_00120884_0058A8B0(D_L39_0025CEC0_0058A8B0.subtitles + record->text[language_slot]) < 0x96) {
                func_0038C3B0_0058A8B0((s16)window[5] - half_height, (s16)window[5] + half_height, 0x100 - box_half_width, 0x100 + box_half_width,
                              (fade >> 1) + (fade >> 2), 0x40404);
                func_00391130_0058A8B0(window, color, D_L39_0025CEC0_0058A8B0.subtitles + record->text[language_slot], -1);
            }
            return;
        }
    }
}
/* localdecomp:end func_L39_0058A8B0 */

/* localdecomp:start func_L39_0058ACE0 */
typedef int u128_t __attribute__((mode(TI)));
__asm__(".extern D_L39_0024B9E0_0058ACE0, 4");
extern s32 D_L39_0024B9E0_0058ACE0;
__asm__(".extern D_L39_0024CAD0_0058ACE0, 4");
extern u32 *D_L39_0024CAD0_0058ACE0;
/* Retail stores the packet pointer back with lui; this file's D_L39_0024CAD0_b is $gp-small. */
extern u32 *D_L39_0024CAD0_0058ACE0_b;
extern s32 D_L39_0024B9DC;
extern s32 D_L39_0024B9E0;
extern s32 D_L39_0024B9E0_b;
extern u8 D_1A58BD __attribute__((section(".data")));
extern u128_t D_L39_00244420;
extern u128_t D_L39_00244430;
extern s32 D_L39_00240310;
extern s32 D_L39_00240314;
extern s32 D_L39_00240318;
extern s32 D_L39_0024031C;

/* Slides the letterbox bars in while D_L39_0024B9DC is set and out again afterwards, then draws
   the top and bottom bars at their current height. Nothing is drawn with the full-height
   setting. */
void func_L39_0058ACE0(void) {
    s32 bar_height;
    u32 *tmp;
    u32 *p;
    long *tmp2;
    long *packet_words;
    long *n;
    long *packet_longs;
    if (D_L39_0024B9DC != 0) {
        if (D_L39_0024B9E0_0058ACE0 < 0x34) {
            D_L39_0024B9E0_0058ACE0++;
        }
    } else {
        if (D_L39_0024B9E0 == 0) return;
        D_L39_0024B9E0_b = D_L39_0024B9E0 - 1;
    }
    bar_height = D_L39_0024B9E0;
    if (bar_height == 0) return;
    if (D_1A58BD != 0) return;
    D_L39_0024CAD0_0058ACE0[0] = 0x10000007;
    D_L39_0024CAD0[1] = 0;
    D_L39_0024CAD0[2] = 0;
    D_L39_0024CAD0[3] = 0x50000007;
    p = D_L39_0024CAD0;
    D_L39_0024CAD0_0058ACE0_b = p + 4;
    *(u128_t *)(p + 4) = D_L39_00244420;
    *(short *)D_L39_0024CAD0 = -0x7FFF;
    packet_longs = (long *)D_L39_0024CAD0;
    tmp2 = packet_longs + 2;
    n = tmp2;
    D_L39_0024CAD0_0058ACE0_b = (u32 *)n;
    packet_longs[2] = 0x104;
    n[1] = 0x80000000L;
    tmp = D_L39_0024CAD0;
    p = tmp;
    D_L39_0024CAD0_0058ACE0_b = p + 4;
    *(u128_t *)(p + 4) = D_L39_00244430;
    *(short *)D_L39_0024CAD0 = -0x7FF8;
    packet_words = (long *)D_L39_0024CAD0;
    n = packet_words + 2;
    D_L39_0024CAD0_0058ACE0_b = (u32 *)n;
    packet_words[2] = (long)D_L39_00240310 | ((long)D_L39_00240314 << 16) | 0xFFFFF300000000L;
    n[1] = (long)D_L39_00240310 | ((long)(D_L39_00240314 + (bar_height << 4)) << 16) | 0xFFFFF300000000L;
    n[2] = (long)D_L39_00240318 | ((long)D_L39_00240314 << 16) | 0xFFFFF300000000L;
    n[3] = (long)D_L39_00240318 | ((long)(D_L39_00240314 + (bar_height << 4)) << 16) | 0xFFFFF300000000L;
    n[4] = (long)D_L39_00240318 | ((long)D_L39_0024031C << 16) | 0xFFFFF300000000L;
    n[5] = (long)D_L39_00240318 | ((long)(D_L39_0024031C - (bar_height << 4)) << 16) | 0xFFFFF300000000L;
    n[6] = (long)D_L39_00240310 | ((long)D_L39_0024031C << 16) | 0xFFFFF300000000L;
    n[7] = (long)D_L39_00240310 | ((long)(D_L39_0024031C - (bar_height << 4)) << 16) | 0xFFFFF300000000L;
    D_L39_0024CAD0_0058ACE0_b = D_L39_0024CAD0 + 0x10;
}
/* localdecomp:end func_L39_0058ACE0 */
