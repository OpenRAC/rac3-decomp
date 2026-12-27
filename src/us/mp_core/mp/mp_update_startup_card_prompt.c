#include "common.h"
#include "names/us/mp_core.h"
#include "structs/save_types.h"

/* NTSC-U version of func_0027B410 (src/mp_core/mp/front_end.c): 75 -> 90; 76 -> 91; 414 -> 413; 409 -> 408 */

typedef unsigned int U128_0027B100 __attribute__((mode(TI)));
extern s32 D_U_00241B88;
extern void mp_update_startup_card_prompt_us(void);
__asm__(".extern D_U_00241B88, 4");
/* localdecomp:start func_U_0027B450 */
typedef struct {
    u8 unk_00[0x1A4];
    s32 unk_1A4;
} S_pad;
extern BootMemoryCardState D_U_001A4560_0027B410;
extern S_pad *D_U_002412E4_0027B410;
__asm__(".extern D_U_002412E4_0027B410, 16");
extern s32 D_U_00241B80;
__asm__(".extern D_U_00241B80, 4");
extern s32 D_U_00241B84;
__asm__(".extern D_U_00241B84, 4");
extern char D_U_00244C00[];
extern char D_U_00241B90[];
extern void func_U_00280DD8(s32);
extern s32 func_U_0027B958(s32 id);
extern s32 func_U_00120048(char *dst, const char *format, ...);
extern void func_U_002831D8(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void mp_layout_text_box_us(void *arg, f32 sx, f32 sy, long color, char *text, s32 len, unsigned long arg6);

/* Check the first memory card before entering the lobby. Show a localized warning for a missing
   card or insufficient space and allow the player to dismiss it. */
void mp_update_startup_card_prompt_us(void) {
    s16 buf[16];
    s32 x;
    s32 state;

    if (D_U_00241B84 < 0x5A) {
        x = (D_U_00241B84 - 0xC) * 0xE0 / 0x19;
    } else {
        x = (0x8A - D_U_00241B84) * 0xE0 / 0x19;
    }
    if (x < 0) x = 0;
    if (x > 0xE0) x = 0xE0;
    D_U_00241B84++;
    func_U_00280DD8(1);
    switch (D_U_00241B80) {
    case 0:
        D_U_00241B88 = 1;
        if (D_U_001A4560_0027B410.unk_15C != 2 || D_U_001A4560_0027B410.unk_164 >= 0) {
            D_U_00241B80 = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        D_U_00241B88 = 1;
        if (D_U_001A4560_0027B410.unk_15C == 2 && D_U_001A4560_0027B410.unk_164 < 0) {
            if (D_U_001A4560_0027B410.unk_08 != 2 || (D_U_001A4560_0027B410.unk_14 != 0 && D_U_001A4560_0027B410.unk_18 < -1 && D_U_001A4560_0027B410.unk_0C < 600)) {
                if (D_U_001A4560_0027B410.unk_08 != 2) {
                    D_U_00241B80 = 2;
                } else if (D_U_001A4560_0027B410.unk_18 != -4) {
                    D_U_00241B80 = 3;
                }
                D_U_001A4560_0027B410.unk_10 = 0;
                if (D_U_001A4560_0027B410.unk_164 < 0) {
                    D_U_001A4560_0027B410.unk_168 = 0;
                    D_U_001A4560_0027B410.unk_164 = 7;
                }
            } else {
                D_U_001A4560_0027B410.unk_10 = 0;
                if (D_U_001A4560_0027B410.unk_164 < 0) {
                    D_U_001A4560_0027B410.unk_168 = 0;
                    D_U_001A4560_0027B410.unk_164 = 7;
                }
                D_U_00241B88 = 0;
                D_U_00241B84 = 0;
            }
        }
    check:
        if (D_U_00241B84 >= 0x5B && (D_U_002412E4_0027B410->unk_1A4 & 0xFFFF0FFF)) {
            D_U_001A4560_0027B410.unk_10 = 0;
            if (D_U_001A4560_0027B410.unk_164 < 0) {
                D_U_001A4560_0027B410.unk_168 = 0;
                D_U_001A4560_0027B410.unk_164 = 7;
            }
            D_U_00241B88 = 0;
            D_U_00241B84 = 0;
        }
        state = D_U_00241B80;
        if (state == 2) {
            func_U_00120048(D_U_00244C00, D_U_00241B90, func_U_0027B958(0x19D), func_U_0027B958(0x24F));
            func_U_002831D8(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            mp_layout_text_box_us(buf, 1.0f, 1.0f, 0x80B0B0B0UL, D_U_00244C00, -1, 0x80000000UL);
        } else if (state == 3) {
            func_U_00120048(D_U_00244C00, D_U_00241B90, func_U_0027B958(0x198), func_U_0027B958(0x24F));
            func_U_002831D8(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            mp_layout_text_box_us(buf, 1.0f, 1.0f, 0x80B0B0B0UL, D_U_00244C00, -1, 0x80000000UL);
        }
        break;
    }
}
/* localdecomp:end func_U_0027B450 */
