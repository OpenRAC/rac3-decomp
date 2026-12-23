#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0059A090 */
typedef struct {
    u8 p0[5];
    u8 b5;
} HelpSettingsMp;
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
} HelpBoxMp;
typedef struct {
    char *text;
    s32 id;
    s32 voice;
    s16 next;
    s16 icon;
} HelpMessageMp;
typedef struct {
    u8 pad0[0x12];
    u16 flags;
    u8 pad14[4];
    s16 f18;
    s16 f1A;
    u8 pad1C[4];
} HelpTextBoxMp;

extern HelpBoxMp help_box_mp_us;
extern s32 mp_player_settings_us[];
__asm__(".extern D_001D5A10_sda, 4");
extern s32 *D_001D5A10_sda;
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern HelpMessageMp *help_messages_mp_us;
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

extern void burst_effect_draw_empty(void);
extern void func_00387C78(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern void func_0038C888(HelpTextBoxMp *, s32, s32, s32, s32, s32, s32, s32, s32);
extern long texture_tex0_get_us(s32);
extern void func_00386D98(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void func_00389920(s32);
extern void font_print_window_mp(HelpTextBoxMp *, unsigned long, char *, s32, unsigned long, f32, f32);

/* NTSC-U counterpart of func_L39_0059B428: the same code, with NTSC-U addresses. */
void help_box_draw_mp(void) {
    HelpTextBoxMp box;

    help_box_mp_us.yoff_timer--;
    if (help_box_mp_us.yoff_timer < 0) {
        help_box_mp_us.yoff_timer = 0;
    }
    if (help_box_mp_us.yoff_timer == 0) {
        help_box_mp_us.yoff = 0;
    }
    if (help_box_mp_us.state == 0) {
        return;
    }
    if (help_box_mp_us.ready == 0) {
        return;
    }
    if (((HelpSettingsMp *)mp_player_settings_us)->b5 == 0) {
        return;
    }
    if (*D_001D5A10_sda >= 2) {
        return;
    }
    switch (help_box_mp_us.state) {
    case 1:
        if (((HelpSettingsMp *)mp_player_settings_us)->b5 != 0) {
            help_box_mp_us.open_frames = 8;
            help_box_mp_us.close_frames = 8;
            func_00387C78(help_box_mp_us.top - help_box_mp_us.close_frames + help_box_mp_us.yoff,
                          help_box_mp_us.top + help_box_mp_us.close_frames + help_box_mp_us.yoff,
                          help_box_mp_us.x10 - help_box_mp_us.open_frames,
                          help_box_mp_us.x10 + help_box_mp_us.open_frames, 0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_box_mp_us.top - help_box_mp_us.close_frames + help_box_mp_us.yoff),
                              (f32)(help_box_mp_us.top + help_box_mp_us.close_frames + help_box_mp_us.yoff),
                              (f32)(help_box_mp_us.x10 - help_box_mp_us.open_frames),
                              (f32)(help_box_mp_us.x10 + help_box_mp_us.open_frames));
        } else {
            burst_effect_draw_empty();
        }
        break;
    case 2:
        burst_effect_draw_empty();
        break;
    case 3:
        if (((HelpSettingsMp *)mp_player_settings_us)->b5 != 0) {
            s32 t = help_box_mp_us.timer;
            if (t > 8) {
                t = 8;
            }
            if (t < 0) {
                t = 0;
            }
            help_box_mp_us.open_frames = ((help_box_mp_us.half_width - 0x20) * t) / 8 + 0x20;
            help_box_mp_us.close_frames = ((help_box_mp_us.half_height - 0x20) * t) / 8 + 0x20;
            func_00387C78(help_box_mp_us.top - help_box_mp_us.close_frames + help_box_mp_us.yoff,
                          help_box_mp_us.top + help_box_mp_us.close_frames + help_box_mp_us.yoff,
                          help_box_mp_us.x10 - help_box_mp_us.open_frames,
                          help_box_mp_us.x10 + help_box_mp_us.open_frames, 0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_box_mp_us.top - help_box_mp_us.close_frames + help_box_mp_us.yoff),
                              (f32)(help_box_mp_us.top + help_box_mp_us.close_frames + help_box_mp_us.yoff),
                              (f32)(help_box_mp_us.x10 - help_box_mp_us.open_frames),
                              (f32)(help_box_mp_us.x10 + help_box_mp_us.open_frames));
        } else {
            burst_effect_draw_empty();
        }
        break;
    case 4:
    case 5:
    case 6:
        if (((HelpSettingsMp *)mp_player_settings_us)->b5 != 0) {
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
            switch (help_messages_mp_us[help_box_mp_us.index].icon) {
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
                if (help_box_mp_us.half_height + 0xA < border + 0x20) {
                    off = (border + 0x20) - help_box_mp_us.half_height;
                }
                help_box_mp_us.half_width = 0xD4;
            }
            help_box_mp_us.open_frames = help_box_mp_us.half_width;
            help_box_mp_us.close_frames = help_box_mp_us.half_height;
            func_00387C78(help_box_mp_us.top - help_box_mp_us.half_height + help_box_mp_us.yoff - off,
                          help_box_mp_us.top + help_box_mp_us.half_height + help_box_mp_us.yoff + off,
                          help_box_mp_us.x10 - help_box_mp_us.half_width,
                          help_box_mp_us.x10 + help_box_mp_us.half_width,
                          0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_box_mp_us.top - help_box_mp_us.close_frames + help_box_mp_us.yoff - off),
                              (f32)(help_box_mp_us.top + help_box_mp_us.close_frames + help_box_mp_us.yoff + off),
                              (f32)(help_box_mp_us.x10 - help_box_mp_us.open_frames),
                              (f32)(help_box_mp_us.x10 + help_box_mp_us.open_frames));
            /* icon_h is still constant here, so this test only folds once gcse has run. Until
               then it starts the block in which gcse copies the row table pointer for the icon
               test (retail's move $t0,$a1); max_players is retail's early li 4. */
            if (icon_h > 0) {
                s32 max_players = 4;

                x1 = D_001D7364_sda + 0x1D4;
                cx = D_001D7360_sda + 0x100;
                text = help_messages_mp_us[help_box_mp_us.index].text;
                if (*mp_local_player_count_us == 2) {
                    y0 = D_001D7368_sda;
                    y1 = D_001D736C_sda;
                    x0 = D_001D7370_sda;
                    x1 = D_001D7374_sda;
                    cx = D_001D7378_sda;
                    h = D_001D7380_sda;
                } else if (*mp_local_player_count_us == max_players) {
                    y0 = D_001D7384_sda;
                    y1 = D_001D7388_sda;
                    x0 = D_001D738C_sda;
                    x1 = D_001D7390_sda;
                    cx = D_001D7394_sda;
                    h = D_001D739C_sda;
                }
                if (help_messages_mp_us[help_box_mp_us.index].icon > 0) {
                    func_0038C888(&box, y0 + help_box_mp_us.yoff, y1 + help_box_mp_us.yoff,
                                  x0 + 0x44, x1, x0 + 0x44, help_box_mp_us.top + help_box_mp_us.yoff, h, 2);
                } else {
                    func_0038C888(&box, y0 + help_box_mp_us.yoff, y1 + help_box_mp_us.yoff,
                                  x0, x1, cx, help_box_mp_us.top + help_box_mp_us.yoff, h, 3);
                }
                box.f18 = 2;
                box.f1A = 2;
                box.flags |= 0x20;
                if (help_messages_mp_us[help_box_mp_us.index].icon > 0) {
                    switch (help_messages_mp_us[help_box_mp_us.index].icon) {
                    case 0x1DC:
                        func_00386D98(x0 + 6, help_box_mp_us.top - (icon_h / 2) + help_box_mp_us.yoff,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, texture_tex0_get_us(0x5C));
                        break;
                    case 0xB0E:
                        func_00386D98(x0 + 6, help_box_mp_us.top - (icon_h / 2) + help_box_mp_us.yoff,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, texture_tex0_get_us(0x61));
                        break;
                    case 0x150E:
                        func_00386D98(x0 + 6, help_box_mp_us.top - (icon_h / 2) + help_box_mp_us.yoff,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, texture_tex0_get_us(0x5D));
                        break;
                    case 0x166A:
                        func_00386D98(x0 + 6, help_box_mp_us.top - (icon_h / 2) + help_box_mp_us.yoff,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, texture_tex0_get_us(0x62));
                        break;
                    case 0x1736:
                        func_00386D98(x0 + 6, help_box_mp_us.top - (icon_h / 2) + help_box_mp_us.yoff,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, texture_tex0_get_us(0x5E));
                        break;
                    default:
                        func_0038C888(&box, y0 + help_box_mp_us.yoff, y1 + help_box_mp_us.yoff,
                                      x0, x1, cx, help_box_mp_us.top + help_box_mp_us.yoff, h, 3);
                        box.f18 = 2;
                        box.f1A = 2;
                        box.flags |= 0x20;
                        break;
                    }
                }
                if (help_box_mp_us.state == 4) {
                    D_L39_002429D0 = 1;
                } else {
                    D_L39_002429D0 = 2;
                }
                func_00389920(1);
                font_print_window_mp(&box, 0x8066CCFFUL, text, -1, 0x80000000UL, 1.0f, 1.0f);
            }
        } else {
            burst_effect_draw_empty();
        }
        break;
    case 7:
        if (((HelpSettingsMp *)mp_player_settings_us)->b5 != 0) {
            s32 t = help_box_mp_us.timer;
            s32 c, w, hh;
            if (t > 8) {
                t = 8;
            }
            if (t < 0) {
                t = 0;
            }
            c = (8 - t) * 12;
            w = help_box_mp_us.open_frames - ((help_box_mp_us.open_frames - 8) * t) / 8;
            hh = help_box_mp_us.close_frames - ((help_box_mp_us.close_frames - 8) * t) / 8;
            func_00387C78(help_box_mp_us.top - hh + help_box_mp_us.yoff,
                          help_box_mp_us.top + hh + help_box_mp_us.yoff,
                          help_box_mp_us.x10 - w, help_box_mp_us.x10 + w, c, 0x600E5092);
            hud_box_frame_draw(c, 0x332299DE,
                              (f32)(help_box_mp_us.top - hh + help_box_mp_us.yoff),
                              (f32)(help_box_mp_us.top + hh + help_box_mp_us.yoff),
                              (f32)(help_box_mp_us.x10 - w),
                              (f32)(help_box_mp_us.x10 + w));
        } else {
            burst_effect_draw_empty();
        }
        break;
    }
}
/* localdecomp:end func_L39_0059A090 */
