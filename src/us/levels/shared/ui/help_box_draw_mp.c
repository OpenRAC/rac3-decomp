#include "common.h"

/* localdecomp:start func_L39_0059A090 */
typedef struct {
    u8 p0[5];
    u8 b5;
} SettingsB_0059B428;
typedef struct {
    s32 state;        /* 0x00 */
    s32 timer;        /* 0x04 */
    s32 half_width;   /* 0x08 */
    s32 half_height;  /* 0x0C */
    s32 x10;          /* 0x10 */
    s32 top;          /* 0x14 */
    s32 open_frames;  /* 0x18 */
    s32 close_frames; /* 0x1C */
    s32 index;        /* 0x20 */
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

extern Help_0059B428 D_L39_00498AA0;
extern s32 D_001A5990[];
__asm__(".extern D_001D5A10_sda, 4");
extern s32 *D_001D5A10_sda;
extern s32 *D_L39_002412A0;
__asm__(".extern D_L39_002412A0, 16");
extern HelpRow_0059B428 *D_L39_0024BDC0;
__asm__(".extern D_L39_0024BDC0, 16");
extern s32 D_L39_002429D0;
__asm__(".extern D_L39_002429D0, 16");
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

extern void func_L01_003DDC50(void);
extern void func_00387C78(s32, s32, s32, s32, s32, s32);
extern void func_L01_00432FE8(s32, s32, f32, f32, f32, f32);
extern void func_0038C888(TextBox_0059B428 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern long func_L39_00588720(s32);
extern void func_00386D98(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void func_00389920(s32);
extern void func_L39_005921C0(TextBox_0059B428 *, unsigned long, char *, s32, unsigned long, f32, f32);

/* NTSC-U counterpart of func_L39_0059B428: the same code, with NTSC-U addresses. */
void func_L39_0059A090(void) {
    TextBox_0059B428 box;

    D_L39_00498AA0.yoff_timer--;
    if (D_L39_00498AA0.yoff_timer < 0) {
        D_L39_00498AA0.yoff_timer = 0;
    }
    if (D_L39_00498AA0.yoff_timer == 0) {
        D_L39_00498AA0.yoff = 0;
    }
    if (D_L39_00498AA0.state == 0) {
        return;
    }
    if (D_L39_00498AA0.ready == 0) {
        return;
    }
    if (((SettingsB_0059B428 *)D_001A5990)->b5 == 0) {
        return;
    }
    if (*D_001D5A10_sda >= 2) {
        return;
    }
    switch (D_L39_00498AA0.state) {
    case 1:
        if (((SettingsB_0059B428 *)D_001A5990)->b5 != 0) {
            D_L39_00498AA0.open_frames = 8;
            D_L39_00498AA0.close_frames = 8;
            func_00387C78(D_L39_00498AA0.top - D_L39_00498AA0.close_frames + D_L39_00498AA0.yoff,
                          D_L39_00498AA0.top + D_L39_00498AA0.close_frames + D_L39_00498AA0.yoff,
                          D_L39_00498AA0.x10 - D_L39_00498AA0.open_frames,
                          D_L39_00498AA0.x10 + D_L39_00498AA0.open_frames, 0x60, 0x600E5092);
            func_L01_00432FE8(0x33, 0x332299DE,
                              (f32)(D_L39_00498AA0.top - D_L39_00498AA0.close_frames + D_L39_00498AA0.yoff),
                              (f32)(D_L39_00498AA0.top + D_L39_00498AA0.close_frames + D_L39_00498AA0.yoff),
                              (f32)(D_L39_00498AA0.x10 - D_L39_00498AA0.open_frames),
                              (f32)(D_L39_00498AA0.x10 + D_L39_00498AA0.open_frames));
        } else {
            func_L01_003DDC50();
        }
        break;
    case 2:
        func_L01_003DDC50();
        break;
    case 3:
        if (((SettingsB_0059B428 *)D_001A5990)->b5 != 0) {
            s32 t = D_L39_00498AA0.timer;
            if (t > 8) {
                t = 8;
            }
            if (t < 0) {
                t = 0;
            }
            D_L39_00498AA0.open_frames = ((D_L39_00498AA0.half_width - 0x20) * t) / 8 + 0x20;
            D_L39_00498AA0.close_frames = ((D_L39_00498AA0.half_height - 0x20) * t) / 8 + 0x20;
            func_00387C78(D_L39_00498AA0.top - D_L39_00498AA0.close_frames + D_L39_00498AA0.yoff,
                          D_L39_00498AA0.top + D_L39_00498AA0.close_frames + D_L39_00498AA0.yoff,
                          D_L39_00498AA0.x10 - D_L39_00498AA0.open_frames,
                          D_L39_00498AA0.x10 + D_L39_00498AA0.open_frames, 0x60, 0x600E5092);
            func_L01_00432FE8(0x33, 0x332299DE,
                              (f32)(D_L39_00498AA0.top - D_L39_00498AA0.close_frames + D_L39_00498AA0.yoff),
                              (f32)(D_L39_00498AA0.top + D_L39_00498AA0.close_frames + D_L39_00498AA0.yoff),
                              (f32)(D_L39_00498AA0.x10 - D_L39_00498AA0.open_frames),
                              (f32)(D_L39_00498AA0.x10 + D_L39_00498AA0.open_frames));
        } else {
            func_L01_003DDC50();
        }
        break;
    case 4:
    case 5:
    case 6:
        if (((SettingsB_0059B428 *)D_001A5990)->b5 != 0) {
            s32 off = 0;
            s32 flag = 0;
            s32 y0 = 0xF0;
            s32 y1 = 0x1E0;
            s32 x0 = 0x2C;
            s32 h = 0x10;
            s32 icon_h = 0x3D;
            s32 x1;
            s32 cx;
            char *text;
            switch (D_L39_0024BDC0[D_L39_00498AA0.index].icon) {
            case 0x1DC:
            case 0xB0E:
            case 0x150E:
            case 0x166A:
            case 0x1736:
                flag = 1;
                break;
            }
            if (flag != 0) {
                s32 border = 2;
                off = 0xA;
                if (D_L39_00498AA0.half_height + 0xA < border + 0x20) {
                    off = (border + 0x20) - D_L39_00498AA0.half_height;
                }
                D_L39_00498AA0.half_width = 0xD4;
            }
            D_L39_00498AA0.open_frames = D_L39_00498AA0.half_width;
            D_L39_00498AA0.close_frames = D_L39_00498AA0.half_height;
            func_00387C78(D_L39_00498AA0.top - D_L39_00498AA0.half_height + D_L39_00498AA0.yoff - off,
                          D_L39_00498AA0.top + D_L39_00498AA0.half_height + D_L39_00498AA0.yoff + off,
                          D_L39_00498AA0.x10 - D_L39_00498AA0.half_width,
                          D_L39_00498AA0.x10 + D_L39_00498AA0.half_width,
                          0x60, 0x600E5092);
            func_L01_00432FE8(0x33, 0x332299DE,
                              (f32)(D_L39_00498AA0.top - D_L39_00498AA0.close_frames + D_L39_00498AA0.yoff - off),
                              (f32)(D_L39_00498AA0.top + D_L39_00498AA0.close_frames + D_L39_00498AA0.yoff + off),
                              (f32)(D_L39_00498AA0.x10 - D_L39_00498AA0.open_frames),
                              (f32)(D_L39_00498AA0.x10 + D_L39_00498AA0.open_frames));
            /* icon_h is still constant here, so this test only folds once gcse has run. Until
               then it starts the block in which gcse copies the row table pointer for the icon
               test (retail's move $t0,$a1); max_players is retail's early li 4. */
            if (icon_h > 0) {
                s32 max_players = 4;

                x1 = D_001D7364_sda + 0x1D4;
                cx = D_001D7360_sda + 0x100;
                text = D_L39_0024BDC0[D_L39_00498AA0.index].text;
                if (*D_L39_002412A0 == 2) {
                    y0 = D_001D7368_sda;
                    y1 = D_001D736C_sda;
                    x0 = D_001D7370_sda;
                    x1 = D_001D7374_sda;
                    cx = D_001D7378_sda;
                    h = D_001D7380_sda;
                } else if (*D_L39_002412A0 == max_players) {
                    y0 = D_001D7384_sda;
                    y1 = D_001D7388_sda;
                    x0 = D_001D738C_sda;
                    x1 = D_001D7390_sda;
                    cx = D_001D7394_sda;
                    h = D_001D739C_sda;
                }
                if (D_L39_0024BDC0[D_L39_00498AA0.index].icon > 0) {
                    func_0038C888(&box, y0 + D_L39_00498AA0.yoff, y1 + D_L39_00498AA0.yoff,
                                  x0 + 0x44, x1, x0 + 0x44, D_L39_00498AA0.top + D_L39_00498AA0.yoff, h, 2);
                } else {
                    func_0038C888(&box, y0 + D_L39_00498AA0.yoff, y1 + D_L39_00498AA0.yoff,
                                  x0, x1, cx, D_L39_00498AA0.top + D_L39_00498AA0.yoff, h, 3);
                }
                box.f18 = 2;
                box.f1A = 2;
                box.flags |= 0x20;
                if (D_L39_0024BDC0[D_L39_00498AA0.index].icon > 0) {
                    switch (D_L39_0024BDC0[D_L39_00498AA0.index].icon) {
                    case 0x1DC:
                        func_00386D98(x0 + 6, D_L39_00498AA0.top - (icon_h / 2) + D_L39_00498AA0.yoff,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, func_L39_00588720(0x5C));
                        break;
                    case 0xB0E:
                        func_00386D98(x0 + 6, D_L39_00498AA0.top - (icon_h / 2) + D_L39_00498AA0.yoff,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, func_L39_00588720(0x61));
                        break;
                    case 0x150E:
                        func_00386D98(x0 + 6, D_L39_00498AA0.top - (icon_h / 2) + D_L39_00498AA0.yoff,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, func_L39_00588720(0x5D));
                        break;
                    case 0x166A:
                        func_00386D98(x0 + 6, D_L39_00498AA0.top - (icon_h / 2) + D_L39_00498AA0.yoff,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, func_L39_00588720(0x62));
                        break;
                    case 0x1736:
                        func_00386D98(x0 + 6, D_L39_00498AA0.top - (icon_h / 2) + D_L39_00498AA0.yoff,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, func_L39_00588720(0x5E));
                        break;
                    default:
                        func_0038C888(&box, y0 + D_L39_00498AA0.yoff, y1 + D_L39_00498AA0.yoff,
                                      x0, x1, cx, D_L39_00498AA0.top + D_L39_00498AA0.yoff, h, 3);
                        box.f18 = 2;
                        box.f1A = 2;
                        box.flags |= 0x20;
                        break;
                    }
                }
                if (D_L39_00498AA0.state == 4) {
                    D_L39_002429D0 = 1;
                } else {
                    D_L39_002429D0 = 2;
                }
                func_00389920(1);
                func_L39_005921C0(&box, 0x8066CCFFUL, text, -1, 0x80000000UL, 1.0f, 1.0f);
            }
        } else {
            func_L01_003DDC50();
        }
        break;
    case 7:
        if (((SettingsB_0059B428 *)D_001A5990)->b5 != 0) {
            s32 t = D_L39_00498AA0.timer;
            s32 c, w, hh;
            if (t > 8) {
                t = 8;
            }
            if (t < 0) {
                t = 0;
            }
            c = (8 - t) * 12;
            w = D_L39_00498AA0.open_frames - ((D_L39_00498AA0.open_frames - 8) * t) / 8;
            hh = D_L39_00498AA0.close_frames - ((D_L39_00498AA0.close_frames - 8) * t) / 8;
            func_00387C78(D_L39_00498AA0.top - hh + D_L39_00498AA0.yoff,
                          D_L39_00498AA0.top + hh + D_L39_00498AA0.yoff,
                          D_L39_00498AA0.x10 - w, D_L39_00498AA0.x10 + w, c, 0x600E5092);
            func_L01_00432FE8(c, 0x332299DE,
                              (f32)(D_L39_00498AA0.top - hh + D_L39_00498AA0.yoff),
                              (f32)(D_L39_00498AA0.top + hh + D_L39_00498AA0.yoff),
                              (f32)(D_L39_00498AA0.x10 - w),
                              (f32)(D_L39_00498AA0.x10 + w));
        } else {
            func_L01_003DDC50();
        }
        break;
    }
}
/* localdecomp:end func_L39_0059A090 */
