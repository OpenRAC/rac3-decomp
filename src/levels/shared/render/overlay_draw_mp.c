#include "common.h"

/* declared by functions of L39_00598780.c, which this file was cut from */
typedef struct S_00598780 {
     char pad0[0x40];
     s32 f40;
     char pad44[0x10];
     s32 f54;
     s32 f58;
     s32 a5C[4];
     s32 a6C[4];
     s16 f7C;
     s16 f7E;
     s32 f80;
     char pad84[4];
     s32 f88;
} S_00598780;
extern S_00598780 D_L39_0025F440;

/* localdecomp:start func_L39_005988B0 */
typedef struct S_005988B0 {
    /* 0x00 */ char pad0[0x40];
    /* 0x40 */ s32 f40;
    /* 0x44 */ s32 f44;
    /* 0x48 */ char pad48[0x14];
    /* 0x5C */ s32 a5C[4];
    /* 0x6C */ s32 a6C[4];
    /* 0x7C */ s16 f7C;
    /* 0x7E */ s16 f7E;
} S_005988B0;
typedef struct Box_005988B0 {
    u16 h[14];
} Box_005988B0;
extern char D_L39_002428C0[];
extern char D_L39_002428C8[];
extern u8 D_L39_002429AC;
__asm__(".extern D_L39_002429AC, 16");
extern u8 D_L39_002429AD;
__asm__(".extern D_L39_002429AD, 16");
extern u8 D_L39_002439FC;
__asm__(".extern D_L39_002439FC, 16");
extern u8 D_L39_0024BE70;
__asm__(".extern D_L39_0024BE70, 16");
extern s32 D_L39_002403F8;
__asm__(".extern D_L39_002403F8, 16");
extern s32 D_L39_00240304;
__asm__(".extern D_L39_00240304, 16");
extern s32 D_L39_0024CBD0;
__asm__(".extern D_L39_0024CBD0, 16");
extern f32 D_L39_0024CBD4;
__asm__(".extern D_L39_0024CBD4, 16");
extern s32 D_001D7200_sda;
__asm__(".extern D_001D7200_sda, 4");
extern char *D_001D717C_sda;
__asm__(".extern D_001D717C_sda, 4");
extern char *D_001D7180_sda;
__asm__(".extern D_001D7180_sda, 4");
extern char *D_001D7184_sda;
__asm__(".extern D_001D7184_sda, 4");
extern u8 D_001D7188_sda;
__asm__(".extern D_001D7188_sda, 1");
extern u8 D_L39_0024BE70_005988B0 __attribute__((section(".sdata")));
extern u8 D_001D729D_sda;
__asm__(".extern D_001D729D_sda, 1");
extern void func_L39_0058B1B8(s32, s32, s32, s32);
extern void func_L39_00589538(s32);
extern void func_003A9440(s32, unsigned long);
extern void func_L01_003B84E8_005988B0(void);
extern char *func_00381FF0(s32);
extern char *func_L01_0047F3D8(s32);
extern void func_003910C0(u16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_0038E150(s32);
extern void func_003AF408(void *, s32, char *, s32, s32, s32, s32, char *, char *, s32);
extern void func_00389370(void);
extern void *func_0011D534(void *, s32, s32);
extern s32 func_00120048(char *, char *, ...);

/* Draws the overlay: dims the screen, then for a message state picks the text and button labels
   from the current prompt step (D_L39_002403F8), and for states 9 and 10 draws a confirmation
   box with default labels where none were supplied. */
void func_L39_005988B0(void) {
    char message[0x200];
    Box_005988B0 text_box;
    char *text;
    char *confirm_label;
    char *cancel_label;
    s32 confirm_text_id;
    s32 cancel_text_id;
    s32 show_box;
    u8 v;
    f32 z0, z1;

    if (!D_L39_0025F440.f7E) {
        func_L39_0058B1B8(0, 0, 0, 0x30);
    }
    if (D_L39_0025F440.f7C) {
        return;
    }
    func_L39_00589538(0);
    func_003A9440(0x42, 0x8000000044UL);
    func_003A9440(0x47, 0x5360B);
    switch (D_L39_0025F440.f40) {
    case 1:
        if (D_001D7200_sda == -2) {
            show_box = 1;
            if (D_L39_0025F440.a5C[0] <= 0) {
                break;
            }
            confirm_text_id = 0;
            text = D_L39_002428C0;
            cancel_text_id = 0;
            func_L01_003B84E8_005988B0();
            switch (D_L39_002403F8) {
            case 8:
                confirm_text_id = 0x8E3;
                cancel_text_id = 0x8DF;
                text = func_L01_0047F3D8(0x1A3);
                break;
            case 14:
                if (D_L39_0024BE70) {
                    break;
                }
            case 15:
                confirm_text_id = 0x8E3;
                cancel_text_id = 0x8DF;
                text = func_L01_0047F3D8(0x1A0);
                break;
            case 33:
                confirm_text_id = 0x8E3;
                cancel_text_id = 0x8DF;
                text = func_L01_0047F3D8(0x11E9);
                break;
            case 12:
            case 13:
            case 31:
            case 32:
                text = func_L01_0047F3D8(0x1AF);
                break;
            case 9:
            case 10:
                text = func_L01_0047F3D8(0x1AD);
                break;
            case 16:
            case 17:
                text = func_L01_0047F3D8(0x1AE);
                break;
            case 25:
            case 29:
                if (D_L39_002439FC) {
                    text = func_00381FF0(0x1EBB);
                } else {
                    text = func_L01_0047F3D8(0x1AB);
                }
                break;
            case 23:
            case 30:
                text = func_L01_0047F3D8(0x1AC);
                break;
            case 19:
                confirm_text_id = 0x8DE;
                text = func_L01_0047F3D8(0x1B0);
                break;
            case 20:
                confirm_text_id = 0x8DE;
                text = func_L01_0047F3D8(0x1B2);
                break;
            case 3:
                confirm_text_id = 0x8DE;
                text = func_L01_0047F3D8(0x194);
                if (((S_005988B0 *)&D_L39_0025F440)->f44) {
                    confirm_text_id = 0;
                }
                break;
            case 21:
                if (D_L39_0024BE70) {
                    confirm_text_id = 0x11E8;
                    text = func_L01_0047F3D8(0x196);
                } else if (D_L39_002429AC) {
                    char *fmt = D_L39_002428C8;
                    confirm_text_id = 0x8E2;
                    cancel_text_id = 0x8DF;
                    cancel_label = func_L01_0047F3D8(0x199);
                    func_00120048(message, fmt, cancel_label, 1, 1, func_L01_0047F3D8(0x19A));
                    text = message;
                } else {
                    confirm_text_id = 0x11E8;
                    text = func_L01_0047F3D8(0x199);
                }
                break;
            case 24:
                confirm_text_id = 0x8DE;
                text = func_L01_0047F3D8(0x1B2);
                break;
            case 22:
                confirm_text_id = 0x8DE;
                text = func_L01_0047F3D8(0x1B1);
                break;
            case 27: {
                char *fmt = D_L39_002428C8;
                confirm_text_id = 0x8E2;
                cancel_text_id = 0x8DF;
                cancel_label = func_L01_0047F3D8(0x1A2);
                func_00120048(message, fmt, cancel_label, 1, 1, func_L01_0047F3D8(0x11E8));
                text = message;
                break;
            }
            case 26:
                confirm_text_id = 0x8E2;
                cancel_text_id = 0x8DF;
                text = func_L01_0047F3D8(0x1A5);
                break;
            case 4:
            case 5:
            case 6:
                if (D_L39_002429AC && !D_L39_0024BE70_005988B0) {
                    confirm_text_id = 0x8E2;
                    cancel_text_id = 0x8DF;
                    text = func_L01_0047F3D8(0x19C);
                } else {
                    v = D_L39_002429AC ? D_001D729D_sda : D_L39_002429AD;
                    if (v) {
                        confirm_text_id = 0x8E2;
                        text = func_L01_0047F3D8(0x19C);
                    } else if (D_L39_0024BE70) {
                        confirm_text_id = 0x11E8;
                        text = func_L01_0047F3D8(0x196);
                    } else {
                        confirm_text_id = 0x254;
                        cancel_text_id = 0x194A;
                        text = func_L01_0047F3D8(0x19E);
                    }
                }
                break;
            case 7:
                confirm_text_id = 0x11E8;
                text = func_L01_0047F3D8(0x196);
                break;
            default:
                show_box = 0;
                break;
            }
            if (show_box) {
                Box_005988B0 new_box;
                func_0011D534(&new_box, 0, sizeof(new_box));
                new_box.h[1] = D_L39_00240304;
                new_box.h[2] = 0x4C;
                new_box.h[3] = 0x1B4;
                new_box.h[4] = 0x100;
                new_box.h[5] = 0x68;
                new_box.h[8] = 0x10;
                new_box.h[9] = 1;
                text_box = new_box;
                confirm_label = confirm_text_id ? func_L01_0047F3D8(confirm_text_id) : 0;
                cancel_label = cancel_text_id ? func_L01_0047F3D8(cancel_text_id) : 0;
                func_0038E150(1);
                func_003AF408(&text_box, 0x8066CCFF, text, 1, 1, -1, 0, confirm_label, cancel_label, 0);
            }
        }
        break;
    case 9: {
        u16 *box_fields;
        s32 box_param;
        char *confirm_label;
        char *cancel_label;

        z0 = 0.0f;
        z1 = 0.0f;
        box_param = D_L39_0024CBD4 * 100.0f + 0.5f + (D_L39_0024CBD0 == 1 ? z0 : z1);
        box_fields = text_box.h;
        func_003910C0(box_fields, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, box_param, 0x10, 3);
        confirm_label = D_001D717C_sda;
        if (!confirm_label) {
            confirm_label = func_L01_0047F3D8(0x8E2);
        }
        cancel_label = D_001D7180_sda;
        if (!cancel_label) {
            cancel_label = func_L01_0047F3D8(0x8DF);
        }
        text = D_001D7184_sda;
        if (!text) {
            text = func_L01_0047F3D8(0x17C);
        }
        func_0038E150(1);
        func_003AF408(box_fields, 0x80F0F0F0, text, 1, 1, -1, 0, confirm_label, cancel_label, D_001D7188_sda);
        break;
    }
    case 10: {
        u16 *box_fields;
        s32 box_param;
        char *confirm_label;

        z0 = 0.0f;
        z1 = 0.0f;
        box_param = D_L39_0024CBD4 * 100.0f + 0.5f + (D_L39_0024CBD0 == 1 ? z0 : z1);
        box_fields = text_box.h;
        func_003910C0(box_fields, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, box_param, 0x10, 3);
        confirm_label = D_001D717C_sda;
        if (!confirm_label) {
            confirm_label = func_L01_0047F3D8(0x8E2);
        }
        text = D_001D7184_sda;
        if (!text) {
            text = func_L01_0047F3D8(0x17C);
        }
        func_0038E150(1);
        func_003AF408(box_fields, 0x80F0F0F0, text, 1, 1, -1, 0, confirm_label, 0, D_001D7188_sda);
        break;
    }
    }
    func_00389370();
}
/* localdecomp:end func_L39_005988B0 */
