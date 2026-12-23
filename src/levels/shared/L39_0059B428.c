#include "common.h"

/* localdecomp:start func_L39_0059B428 */
typedef struct {
    u8 p0[5];
    u8 b5;
} SettingsB_0059B428;
typedef struct {
    s32 state;               /* 0x00 */
    s32 timer;               /* 0x04 */
    s32 half_width;          /* 0x08 */
    s32 half_height;         /* 0x0C */
    s32 center_x;            /* 0x10 */
    s32 center_y;            /* 0x14 */
    s32 current_half_width;  /* 0x18 */
    s32 current_half_height; /* 0x1C */
    s32 row;                 /* 0x20 */
    u8 pad24[0xC];
    s32 ready;        /* 0x30 */
    u8 pad34[0xC];
    s32 yoff;         /* 0x40 */
    s32 yoff_timer;   /* 0x44 */
} Help_0059B428;
typedef struct {
    char *text;
    s32 id;
    s32 voice;
    s16 next;
    s16 icon;
} HelpRow_0059B428;
typedef struct {
    u8 pad0[0x12];
    u16 flags;
    u8 pad14[4];
    s16 f18;
    s16 f1A;
    u8 pad1C[4];
} TextBox_0059B428;

extern Help_0059B428 D_L39_004989E0;
extern s32 D_001A5810[];
__asm__(".extern D_001D5A10_sda, 4");
extern s32 *D_001D5A10_sda;
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241120, 16");
extern HelpRow_0059B428 *D_L39_0024BCC0;
__asm__(".extern D_L39_0024BCC0, 16");
extern s32 D_L39_00242850;
__asm__(".extern D_L39_00242850, 16");
extern s32 D_001D7360_sda;
extern s32 D_001D7364_sda;
extern s32 D_001D7368_sda;
extern s32 D_001D736C_sda;
extern s32 D_001D7370_sda;
extern s32 D_001D7374_sda;
extern s32 D_001D7378_sda;
extern s32 D_001D7380_sda;
extern s32 D_001D7384_sda;
extern s32 D_001D7388_sda;
extern s32 D_001D738C_sda;
extern s32 D_001D7390_sda;
extern s32 D_001D7394_sda;
extern s32 D_001D739C_sda;

extern void func_L01_003DF8B8(void);
extern void func_0038C3B0(s32, s32, s32, s32, s32, s32);
extern void func_L01_00436020(s32, s32, f32, f32, f32, f32);
extern void func_003910C0(TextBox_0059B428 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern long func_L39_00589890(s32);
extern void func_0038B4D0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void func_0038E150(s32);
extern void func_L39_00593468(TextBox_0059B428 *, unsigned long, char *, s32, unsigned long, f32, f32);

/* Draws the help message box according to the help state: a small box while waiting, one growing
   while opening, the full box with its text and optional icon while shown, and a shrinking,
   fading one while closing. Draws nothing when help is off or more than one player is on screen. */
void func_L39_0059B428(void) {
    TextBox_0059B428 text_box;

    D_L39_004989E0.yoff_timer--;
    if (D_L39_004989E0.yoff_timer < 0) {
        D_L39_004989E0.yoff_timer = 0;
    }
    if (D_L39_004989E0.yoff_timer == 0) {
        D_L39_004989E0.yoff = 0;
    }
    if (D_L39_004989E0.state == 0) {
        return;
    }
    if (D_L39_004989E0.ready == 0) {
        return;
    }
    if (((SettingsB_0059B428 *)D_001A5810)->b5 == 0) {
        return;
    }
    if (*D_001D5A10_sda >= 2) {
        return;
    }
    switch (D_L39_004989E0.state) {
    case 1:
        if (((SettingsB_0059B428 *)D_001A5810)->b5 != 0) {
            D_L39_004989E0.current_half_width = 8;
            D_L39_004989E0.current_half_height = 8;
            func_0038C3B0(D_L39_004989E0.center_y - D_L39_004989E0.current_half_height + D_L39_004989E0.yoff,
                          D_L39_004989E0.center_y + D_L39_004989E0.current_half_height + D_L39_004989E0.yoff,
                          D_L39_004989E0.center_x - D_L39_004989E0.current_half_width,
                          D_L39_004989E0.center_x + D_L39_004989E0.current_half_width, 0x60, 0x600E5092);
            func_L01_00436020(0x33, 0x332299DE,
                              (f32)(D_L39_004989E0.center_y - D_L39_004989E0.current_half_height + D_L39_004989E0.yoff),
                              (f32)(D_L39_004989E0.center_y + D_L39_004989E0.current_half_height + D_L39_004989E0.yoff),
                              (f32)(D_L39_004989E0.center_x - D_L39_004989E0.current_half_width),
                              (f32)(D_L39_004989E0.center_x + D_L39_004989E0.current_half_width));
        } else {
            func_L01_003DF8B8();
        }
        break;
    case 2:
        func_L01_003DF8B8();
        break;
    case 3:
        if (((SettingsB_0059B428 *)D_001A5810)->b5 != 0) {
            s32 step = D_L39_004989E0.timer;
            if (step > 8) {
                step = 8;
            }
            if (step < 0) {
                step = 0;
            }
            D_L39_004989E0.current_half_width = ((D_L39_004989E0.half_width - 0x20) * step) / 8 + 0x20;
            D_L39_004989E0.current_half_height = ((D_L39_004989E0.half_height - 0x20) * step) / 8 + 0x20;
            func_0038C3B0(D_L39_004989E0.center_y - D_L39_004989E0.current_half_height + D_L39_004989E0.yoff,
                          D_L39_004989E0.center_y + D_L39_004989E0.current_half_height + D_L39_004989E0.yoff,
                          D_L39_004989E0.center_x - D_L39_004989E0.current_half_width,
                          D_L39_004989E0.center_x + D_L39_004989E0.current_half_width, 0x60, 0x600E5092);
            func_L01_00436020(0x33, 0x332299DE,
                              (f32)(D_L39_004989E0.center_y - D_L39_004989E0.current_half_height + D_L39_004989E0.yoff),
                              (f32)(D_L39_004989E0.center_y + D_L39_004989E0.current_half_height + D_L39_004989E0.yoff),
                              (f32)(D_L39_004989E0.center_x - D_L39_004989E0.current_half_width),
                              (f32)(D_L39_004989E0.center_x + D_L39_004989E0.current_half_width));
        } else {
            func_L01_003DF8B8();
        }
        break;
    case 4:
    case 5:
    case 6:
        if (((SettingsB_0059B428 *)D_001A5810)->b5 != 0) {
            s32 extra_height = 0;
            s32 has_tall_icon = 0;
            s32 y0 = 0xF0;
            s32 y1 = 0x1E0;
            s32 x0 = 0x2C;
            s32 h = 0x10;
            s32 icon_height = 0x3D;
            s32 x1;
            s32 cx;
            char *text;
            switch (D_L39_0024BCC0[D_L39_004989E0.row].icon) {
            case 0x1DC:
            case 0xB0E:
            case 0x150E:
            case 0x166A:
            case 0x1736:
                has_tall_icon = 1;
                break;
            }
            if (has_tall_icon != 0) {
                s32 border = 2;
                extra_height = 0xA;
                if (D_L39_004989E0.half_height + 0xA < border + 0x20) {
                    extra_height = (border + 0x20) - D_L39_004989E0.half_height;
                }
                D_L39_004989E0.half_width = 0xD4;
            }
            D_L39_004989E0.current_half_width = D_L39_004989E0.half_width;
            D_L39_004989E0.current_half_height = D_L39_004989E0.half_height;
            func_0038C3B0(D_L39_004989E0.center_y - D_L39_004989E0.half_height + D_L39_004989E0.yoff - extra_height,
                          D_L39_004989E0.center_y + D_L39_004989E0.half_height + D_L39_004989E0.yoff + extra_height,
                          D_L39_004989E0.center_x - D_L39_004989E0.half_width,
                          D_L39_004989E0.center_x + D_L39_004989E0.half_width,
                          0x60, 0x600E5092);
            func_L01_00436020(0x33, 0x332299DE,
                              (f32)(D_L39_004989E0.center_y - D_L39_004989E0.current_half_height + D_L39_004989E0.yoff - extra_height),
                              (f32)(D_L39_004989E0.center_y + D_L39_004989E0.current_half_height + D_L39_004989E0.yoff + extra_height),
                              (f32)(D_L39_004989E0.center_x - D_L39_004989E0.current_half_width),
                              (f32)(D_L39_004989E0.center_x + D_L39_004989E0.current_half_width));
            /* icon_height is still constant here, so this test only folds once gcse has run. Until
               then it starts the block in which gcse copies the row table pointer for the icon
               test (retail's move $t0,$a1); max_players is retail's early li 4. */
            if (icon_height > 0) {
                s32 max_players = 4;

                x1 = D_001D7364_sda + 0x1D4;
                cx = D_001D7360_sda + 0x100;
                text = D_L39_0024BCC0[D_L39_004989E0.row].text;
                if (*D_L39_00241120 == 2) {
                    y0 = D_001D7368_sda;
                    y1 = D_001D736C_sda;
                    x0 = D_001D7370_sda;
                    x1 = D_001D7374_sda;
                    cx = D_001D7378_sda;
                    h = D_001D7380_sda;
                } else if (*D_L39_00241120 == max_players) {
                    y0 = D_001D7384_sda;
                    y1 = D_001D7388_sda;
                    x0 = D_001D738C_sda;
                    x1 = D_001D7390_sda;
                    cx = D_001D7394_sda;
                    h = D_001D739C_sda;
                }
                if (D_L39_0024BCC0[D_L39_004989E0.row].icon > 0) {
                    func_003910C0(&text_box, y0 + D_L39_004989E0.yoff, y1 + D_L39_004989E0.yoff,
                                  x0 + 0x44, x1, x0 + 0x44, D_L39_004989E0.center_y + D_L39_004989E0.yoff, h, 2);
                } else {
                    func_003910C0(&text_box, y0 + D_L39_004989E0.yoff, y1 + D_L39_004989E0.yoff,
                                  x0, x1, cx, D_L39_004989E0.center_y + D_L39_004989E0.yoff, h, 3);
                }
                text_box.f18 = 2;
                text_box.f1A = 2;
                text_box.flags |= 0x20;
                if (D_L39_0024BCC0[D_L39_004989E0.row].icon > 0) {
                    switch (D_L39_0024BCC0[D_L39_004989E0.row].icon) {
                    case 0x1DC:
                        func_0038B4D0(x0 + 6, D_L39_004989E0.center_y - (icon_height / 2) + D_L39_004989E0.yoff,
                                      0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, func_L39_00589890(0x5C));
                        break;
                    case 0xB0E:
                        func_0038B4D0(x0 + 6, D_L39_004989E0.center_y - (icon_height / 2) + D_L39_004989E0.yoff,
                                      0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, func_L39_00589890(0x61));
                        break;
                    case 0x150E:
                        func_0038B4D0(x0 + 6, D_L39_004989E0.center_y - (icon_height / 2) + D_L39_004989E0.yoff,
                                      0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, func_L39_00589890(0x5D));
                        break;
                    case 0x166A:
                        func_0038B4D0(x0 + 6, D_L39_004989E0.center_y - (icon_height / 2) + D_L39_004989E0.yoff,
                                      0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, func_L39_00589890(0x62));
                        break;
                    case 0x1736:
                        func_0038B4D0(x0 + 6, D_L39_004989E0.center_y - (icon_height / 2) + D_L39_004989E0.yoff,
                                      0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, func_L39_00589890(0x5E));
                        break;
                    default:
                        func_003910C0(&text_box, y0 + D_L39_004989E0.yoff, y1 + D_L39_004989E0.yoff,
                                      x0, x1, cx, D_L39_004989E0.center_y + D_L39_004989E0.yoff, h, 3);
                        text_box.f18 = 2;
                        text_box.f1A = 2;
                        text_box.flags |= 0x20;
                        break;
                    }
                }
                if (D_L39_004989E0.state == 4) {
                    D_L39_00242850 = 1;
                } else {
                    D_L39_00242850 = 2;
                }
                func_0038E150(1);
                func_L39_00593468(&text_box, 0x8066CCFFUL, text, -1, 0x80000000UL, 1.0f, 1.0f);
            }
        } else {
            func_L01_003DF8B8();
        }
        break;
    case 7:
        if (((SettingsB_0059B428 *)D_001A5810)->b5 != 0) {
            s32 step = D_L39_004989E0.timer;
            s32 alpha, half_width, half_height;
            if (step > 8) {
                step = 8;
            }
            if (step < 0) {
                step = 0;
            }
            alpha = (8 - step) * 12;
            half_width = D_L39_004989E0.current_half_width - ((D_L39_004989E0.current_half_width - 8) * step) / 8;
            half_height = D_L39_004989E0.current_half_height - ((D_L39_004989E0.current_half_height - 8) * step) / 8;
            func_0038C3B0(D_L39_004989E0.center_y - half_height + D_L39_004989E0.yoff,
                          D_L39_004989E0.center_y + half_height + D_L39_004989E0.yoff,
                          D_L39_004989E0.center_x - half_width, D_L39_004989E0.center_x + half_width, alpha, 0x600E5092);
            func_L01_00436020(alpha, 0x332299DE,
                              (f32)(D_L39_004989E0.center_y - half_height + D_L39_004989E0.yoff),
                              (f32)(D_L39_004989E0.center_y + half_height + D_L39_004989E0.yoff),
                              (f32)(D_L39_004989E0.center_x - half_width),
                              (f32)(D_L39_004989E0.center_x + half_width));
        } else {
            func_L01_003DF8B8();
        }
        break;
    }
}
/* localdecomp:end func_L39_0059B428 */
