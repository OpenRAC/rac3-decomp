#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_005E0C70 */
extern s32 D_L39_00240578;
extern ScreenLayout D_L39_00240480 __attribute__((section(".sdata")));
extern u8 D_L39_00242B2C;
extern u8 D_L39_0024BF70_005E0C70;
extern char D_L39_00243B38[];
extern char card_dialog_message_format_mp_us[];
extern char card_dialog_message_buffer_mp_us[];
extern char D_L39_00243B68[];
extern char D_L39_002B5D70[];
extern u8 D_L39_00242B2D;
extern char *text_get_us(s32);
extern s32 mp_sprintf_us(char *, char *, ...);
extern void font_draw_string_us(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* Draws the memory card dialog for the current state: a message and up to two button prompts. */
void mp_card_dialog_draw_us(void) {
    char *a = D_L39_00243B38;
    char *b = 0;
    s32 ok = 1;
    char *c = 0;
    switch (D_L39_00240578) {
    case 8:
        b = text_get_us(0x8E3);
        c = text_get_us(0x8DF);
        a = text_get_us(0x1A3);
        break;
    case 14:
        if (D_L39_0024BF70_005E0C70 != 0) {
            a = text_get_us(0x195);
            b = text_get_us(0x11E8);
            break;
        }
    case 15:
        b = text_get_us(0x8E3);
        c = text_get_us(0x8DF);
        a = text_get_us(0x19F);
        break;
    case 12: case 13:
#ifndef VERSION_ASIA
    case 31: case 32:
#endif
        a = text_get_us(0x1AF);
        break;
    case 9: case 10:
        a = text_get_us(0x1AD);
        break;
    case 16: case 17:
        a = text_get_us(0x1AE);
        break;
    case 25: case 29:
        a = text_get_us(0x1AB);
        break;
    case 23: case 30:
        a = text_get_us(0x1AC);
        break;
    case 19:
        a = text_get_us(0x1B0);
        b = text_get_us(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 20:
        a = text_get_us(0x1B2);
        b = text_get_us(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 3:
        a = text_get_us(0x194);
        break;
    case 21:
        if (D_L39_0024BF70_005E0C70 != 0) {
            a = text_get_us(0x195);
            b = text_get_us(0x11E8);
            break;
        }
        if (D_L39_00242B2C != 0) {
            mp_sprintf_us(D_L39_002B5D70, card_dialog_message_format_mp_us, card_dialog_message_buffer_mp_us, 1, 1, text_get_us(0x19A));
            a = D_L39_002B5D70;
            b = text_get_us(ASIA_OR(0x8E3, 0x8E2));
            c = text_get_us(0x8DF);
        } else {
            a = text_get_us(0x198);
            b = text_get_us(0x11E8);
        }
        break;
    case 24:
        a = text_get_us(0x1B2);
        b = text_get_us(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 22:
        a = text_get_us(0x1B1);
        b = text_get_us(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 27:
        b = text_get_us(ASIA_OR(0x8E3, 0x8E2));
        c = text_get_us(0x8DF);
        mp_sprintf_us(D_L39_002B5D70, card_dialog_message_format_mp_us, D_L39_00243B68, 1, 1, text_get_us(0x11E8));
        a = D_L39_002B5D70;
        break;
    case 26:
        b = text_get_us(ASIA_OR(0x8E3, 0x8E2));
        c = text_get_us(0x8DF);
        a = text_get_us(0x1A5);
        break;
    case 4: case 5: case 6:
        if (D_L39_00242B2C != 0 && D_L39_0024BF70_005E0C70 == 0) {
            b = text_get_us(ASIA_OR(0x8E3, 0x8E2));
            c = text_get_us(0x8DF);
            a = text_get_us(0x19B);
        } else if (D_L39_00242B2D != 0) {
            b = text_get_us(ASIA_OR(0x8E3, 0x8E2));
            a = text_get_us(0x19B);
        } else {
            if (D_L39_0024BF70_005E0C70 != 0) {
                a = text_get_us(0x195);
            } else {
                a = text_get_us(0x19D);
            }
            b = text_get_us(0x11E8);
        }
        break;
    case 7:
        a = text_get_us(0x195);
        b = text_get_us(0x11E8);
        break;
    default:
        ok = 0;
        break;
    }
    if (ok) {
        if (a != 0) font_draw_string_us((f32)D_L39_00240480.x, (f32)D_L39_00240480.y, 0x8066CCFF, a, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (b != 0) font_draw_string_us((f32)(D_L39_00240480.x - 100), (f32)(D_L39_00240480.y + 70), 0x8066CCFF, b, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (c != 0) font_draw_string_us((f32)(D_L39_00240480.x + 100), (f32)(D_L39_00240480.y + 70), 0x8066CCFF, c, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_005E0C70 */
