#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef struct { u8 pad0[0x18]; u16 h18; u8 pad1a[0x12E]; s32 f148; u8 pad14c[0x18]; s32 f164; s32 f168; u8 pad16c[8]; s32 f174; } S_003ADCB0;
extern void func_003B4218(void);
/* --- end of declarations from other files --- */



extern s32 D_001D4CE8_003B3BF8;
extern u8 D_001D9FA0_003B3BF8;
extern u8 D_001D5BDC_003B3BF8;
extern u8 D_001D5BDD_003B3BF8;
extern u8 D_001D88A0[];
extern u8 D_001D88A8[];
extern s32 func_003823D0();
extern void func_11B2E8();
extern void func_0038EBC8_003B3BF8(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, rest:21; } F_003B2F50;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } P_003B2F50;
typedef struct { u8 pad0[8]; s32 f8; u8 pad0c[4]; s32 f10; } S_142430_003AE8A8;
extern s32 D_001D4CE8;
extern F_003B2F50 D_001D4CEC;
extern s32 D_001D888C;
extern u8 D_001D5BDC;
extern u8 D_001D5BDD;
extern u8 D_001D9FA0_003B3BF8;
extern P_003B2F50 *D_001D52FC;
extern S_003ADCB0 D_00142430;
extern s32 func_0039C050(s32, s32);
extern void func_0039C6E0(void);
extern void func_003A9308(void);
/* localdecomp:start func_003B4218 */
/* the copy of func_003B3E60 */
__asm__(".extern D_001D888C, 4");
extern u8 D_001D9FA0_003B4218_a003B4218 __asm__("D_001D9FA0_003B4218");
/* Handles button presses for the memory card prompt according to its state D_001D4CE8: cross
   (0x40), triangle (0x10) or circle (0x20) sets request bits in D_001D4CEC, moves to the next
   task step or calls func_003A9308. */
void func_003B4218(void) {
    u32 pressed;
    switch (D_001D4CE8) {
    case 3:
        if (D_001D52FC->f1A4 & 0x40) {
            D_001D4CEC.b0 = 0;
            D_001D888C++;
        }
        break;
    case 8:
        pressed = D_001D52FC->f1A4;
        if (pressed & 0x20) {
            D_001D4CEC.b3 = 1;
        } else if (pressed & 0x10) {
            if (D_001D5BDD) { func_003A9308(); break; }
            D_001D4CEC.b5 = 1;
            D_001D4CEC.b1 = 0;
            D_001D4CEC.b2 = 0;
            if (D_001D5BDC == 0) D_001D888C++;
        }
        break;
    case 15:
        pressed = D_001D52FC->f1A4;
        if (pressed & 0x20) {
            func_0039C050(0, 0);
        } else if (pressed & 0x10) {
            if (D_001D5BDD) { func_003A9308(); break; }
            D_001D4CEC.b5 = 1;
            D_001D4CEC.b1 = 0;
            D_001D4CEC.b2 = 0;
            if (D_001D5BDC == 0) D_001D888C++;
        }
        break;
    case 22:
        if (D_001D52FC->f1A4 & 0x40) {
            D_001D4CEC.b6 = 0;
            D_001D4CEC.b10 = 0;
            D_001D4CEC.b1 = 0;
            D_001D4CEC.b2 = 0;
            /* both arms merge; retail keeps the dead D_001D5BDC load */
            if (D_001D5BDC == 0) D_001D888C++; else D_001D888C++;
        }
        break;
    case 19: case 20: case 24: {
        S_142430_003AE8A8 *card = (S_142430_003AE8A8 *)&D_00142430;
        if (card->f8 != 2) { func_003A9308(); break; }
        if (card->f10 == 0) D_001D4CE8 = 11;
        else if (card->f10 == -1) { card->f10 = 0; D_001D4CE8 = 11; }
        else if (card->f10 == -2) D_001D4CE8 = 7;
        else D_001D4CE8 = 14;
        D_001D888C++;
        break;
    }
    case 14:
        if (D_001D9FA0_003B4218_a003B4218 == 0) break;
    case 4: case 5: case 7:
        if (D_001D52FC->f1A4 & 0x10) {
            D_001D4CEC.b1 = 0;
            D_001D4CEC.b2 = 0;
            D_001D888C++;
        }
        break;
    case 21:
        if (D_001D5BDC != 0 && D_001D9FA0_003B4218_a003B4218 == 0) {
            pressed = D_001D52FC->f1A4;
            if (pressed & 0x40) {
                func_0039C6E0();
                D_001D4CEC.b1 = 0;
                D_001D4CEC.b2 = 0;
                D_001D4CEC.b5 = 1;
                func_003A9308();
                break;
            }
            if (pressed & 0x10) {
                D_001D4CEC.b1 = 0;
                D_001D4CEC.b2 = 0;
                D_001D888C++;
            }
        } else if (D_001D5BDD) {
            if (D_001D52FC->f1A4 & 0x40) func_003A9308();
        } else if (D_001D52FC->f1A4 & 0x10) {
            D_001D4CEC.b1 = 0;
            D_001D4CEC.b2 = 0;
            D_001D888C++;
        }
        break;
    case 26: case 27:
        pressed = D_001D52FC->f1A4;
        if (pressed & 0x40) {
            func_0039C6E0();
            D_001D4CEC.b1 = 0;
            D_001D4CEC.b2 = 0;
            D_001D4CEC.b5 = 1;
            func_003A9308();
        } else if (pressed & 0x10) {
            D_001D4CEC.b5 = 1;
            D_001D888C++;
        }
        break;
    case 6:
        if (D_001D5BDC != 0) {
            if (D_001D9FA0_003B4218_a003B4218 == 0 && (D_001D52FC->f1A4 & 0x40)) {
                func_0039C6E0();
                D_001D4CEC.b1 = 0;
                D_001D4CEC.b2 = 0;
                func_003A9308();
            }
            if (D_001D52FC->f1A4 & 0x10) {
                D_001D4CEC.b5 = 1;
                D_001D4CEC.b1 = 0;
                D_001D4CEC.b2 = 0;
                D_001D888C++;
            }
        } else if (D_001D5BDD) {
            if (D_001D52FC->f1A4 & 0x20) func_003A9308();
        } else if (D_001D52FC->f1A4 & 0x10) {
            D_001D4CEC.b5 = 1;
            D_001D4CEC.b1 = 0;
            D_001D4CEC.b2 = 0;
            D_001D888C++;
        }
        break;
    case 1: case 11: case 18:
        if (!D_001D4CEC.b1 && !D_001D4CEC.b2) D_001D888C++;
        break;
    case 2: case 9: case 10: case 12: case 13: case 16: case 17: case 23: case 25:
    case 28: case 29: case 30: case 31: case 32:
        break;
    }
}
/* localdecomp:end func_003B4218 */
