#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0059B428 */
typedef struct {
    u8 p0[5];
    u8 b5;
} HelpSettingsMp;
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

extern HelpBoxMp help_box_mp;
extern s32 mp_player_settings[];
__asm__(".extern D_001D5A10_sda, 4");
extern s32 *D_001D5A10_sda;
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern HelpMessageMp *help_messages_mp;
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

extern void burst_effect_draw_empty(void);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern void font_set_window_forward(HelpTextBoxMp *, s32, s32, s32, s32, s32, s32, s32, s32);
extern long texture_tex0_get(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void font_select(s32);
extern void font_print_window_mp(HelpTextBoxMp *, unsigned long, char *, s32, unsigned long, f32, f32);

/* Draws the help message box according to the help state: a small box while waiting, one growing
   while opening, the full box with its text and optional icon while shown, and a shrinking,
   fading one while closing. Draws nothing when help is off or more than one player is on screen. */
void help_box_draw_mp(void) {
    HelpTextBoxMp text_box;

    help_box_mp.yoff_timer--;
    if (help_box_mp.yoff_timer < 0) {
        help_box_mp.yoff_timer = 0;
    }
    if (help_box_mp.yoff_timer == 0) {
        help_box_mp.yoff = 0;
    }
    if (help_box_mp.state == 0) {
        return;
    }
    if (help_box_mp.ready == 0) {
        return;
    }
    if (((HelpSettingsMp *)mp_player_settings)->b5 == 0) {
        return;
    }
    if (*D_001D5A10_sda >= 2) {
        return;
    }
    switch (help_box_mp.state) {
    case 1:
        if (((HelpSettingsMp *)mp_player_settings)->b5 != 0) {
            help_box_mp.current_half_width = 8;
            help_box_mp.current_half_height = 8;
            draw_rounded_box(help_box_mp.center_y - help_box_mp.current_half_height + help_box_mp.yoff,
                          help_box_mp.center_y + help_box_mp.current_half_height + help_box_mp.yoff,
                          help_box_mp.center_x - help_box_mp.current_half_width,
                          help_box_mp.center_x + help_box_mp.current_half_width, 0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_box_mp.center_y - help_box_mp.current_half_height + help_box_mp.yoff),
                              (f32)(help_box_mp.center_y + help_box_mp.current_half_height + help_box_mp.yoff),
                              (f32)(help_box_mp.center_x - help_box_mp.current_half_width),
                              (f32)(help_box_mp.center_x + help_box_mp.current_half_width));
        } else {
            burst_effect_draw_empty();
        }
        break;
    case 2:
        burst_effect_draw_empty();
        break;
    case 3:
        if (((HelpSettingsMp *)mp_player_settings)->b5 != 0) {
            s32 step = help_box_mp.timer;
            if (step > 8) {
                step = 8;
            }
            if (step < 0) {
                step = 0;
            }
            help_box_mp.current_half_width = ((help_box_mp.half_width - 0x20) * step) / 8 + 0x20;
            help_box_mp.current_half_height = ((help_box_mp.half_height - 0x20) * step) / 8 + 0x20;
            draw_rounded_box(help_box_mp.center_y - help_box_mp.current_half_height + help_box_mp.yoff,
                          help_box_mp.center_y + help_box_mp.current_half_height + help_box_mp.yoff,
                          help_box_mp.center_x - help_box_mp.current_half_width,
                          help_box_mp.center_x + help_box_mp.current_half_width, 0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_box_mp.center_y - help_box_mp.current_half_height + help_box_mp.yoff),
                              (f32)(help_box_mp.center_y + help_box_mp.current_half_height + help_box_mp.yoff),
                              (f32)(help_box_mp.center_x - help_box_mp.current_half_width),
                              (f32)(help_box_mp.center_x + help_box_mp.current_half_width));
        } else {
            burst_effect_draw_empty();
        }
        break;
    case 4:
    case 5:
    case 6:
        if (((HelpSettingsMp *)mp_player_settings)->b5 != 0) {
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
            switch (help_messages_mp[help_box_mp.row].icon) {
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
                if (help_box_mp.half_height + 0xA < border + 0x20) {
                    extra_height = (border + 0x20) - help_box_mp.half_height;
                }
                help_box_mp.half_width = 0xD4;
            }
            help_box_mp.current_half_width = help_box_mp.half_width;
            help_box_mp.current_half_height = help_box_mp.half_height;
            draw_rounded_box(help_box_mp.center_y - help_box_mp.half_height + help_box_mp.yoff - extra_height,
                          help_box_mp.center_y + help_box_mp.half_height + help_box_mp.yoff + extra_height,
                          help_box_mp.center_x - help_box_mp.half_width,
                          help_box_mp.center_x + help_box_mp.half_width,
                          0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_box_mp.center_y - help_box_mp.current_half_height + help_box_mp.yoff - extra_height),
                              (f32)(help_box_mp.center_y + help_box_mp.current_half_height + help_box_mp.yoff + extra_height),
                              (f32)(help_box_mp.center_x - help_box_mp.current_half_width),
                              (f32)(help_box_mp.center_x + help_box_mp.current_half_width));
            /* icon_height is still constant here, so this test only folds once gcse has run. Until
               then it starts the block in which gcse copies the row table pointer for the icon
               test (retail's move $t0,$a1); max_players is retail's early li 4. */
            if (icon_height > 0) {
                s32 max_players = 4;

                x1 = D_001D7364_sda + 0x1D4;
                cx = D_001D7360_sda + 0x100;
                text = help_messages_mp[help_box_mp.row].text;
                if (*mp_local_player_count == 2) {
                    y0 = D_001D7368_sda;
                    y1 = D_001D736C_sda;
                    x0 = D_001D7370_sda;
                    x1 = D_001D7374_sda;
                    cx = D_001D7378_sda;
                    h = D_001D7380_sda;
                } else if (*mp_local_player_count == max_players) {
                    y0 = D_001D7384_sda;
                    y1 = D_001D7388_sda;
                    x0 = D_001D738C_sda;
                    x1 = D_001D7390_sda;
                    cx = D_001D7394_sda;
                    h = D_001D739C_sda;
                }
                if (help_messages_mp[help_box_mp.row].icon > 0) {
                    font_set_window_forward(&text_box, y0 + help_box_mp.yoff, y1 + help_box_mp.yoff,
                                  x0 + 0x44, x1, x0 + 0x44, help_box_mp.center_y + help_box_mp.yoff, h, 2);
                } else {
                    font_set_window_forward(&text_box, y0 + help_box_mp.yoff, y1 + help_box_mp.yoff,
                                  x0, x1, cx, help_box_mp.center_y + help_box_mp.yoff, h, 3);
                }
                text_box.f18 = 2;
                text_box.f1A = 2;
                text_box.flags |= 0x20;
                if (help_messages_mp[help_box_mp.row].icon > 0) {
                    switch (help_messages_mp[help_box_mp.row].icon) {
                    case 0x1DC:
                        fx_screen_rect_textured(x0 + 6, help_box_mp.center_y - (icon_height / 2) + help_box_mp.yoff,
                                      0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, texture_tex0_get(0x5C));
                        break;
                    case 0xB0E:
                        fx_screen_rect_textured(x0 + 6, help_box_mp.center_y - (icon_height / 2) + help_box_mp.yoff,
                                      0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, texture_tex0_get(0x61));
                        break;
                    case 0x150E:
                        fx_screen_rect_textured(x0 + 6, help_box_mp.center_y - (icon_height / 2) + help_box_mp.yoff,
                                      0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, texture_tex0_get(0x5D));
                        break;
                    case 0x166A:
                        fx_screen_rect_textured(x0 + 6, help_box_mp.center_y - (icon_height / 2) + help_box_mp.yoff,
                                      0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, texture_tex0_get(0x62));
                        break;
                    case 0x1736:
                        fx_screen_rect_textured(x0 + 6, help_box_mp.center_y - (icon_height / 2) + help_box_mp.yoff,
                                      0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, texture_tex0_get(0x5E));
                        break;
                    default:
                        font_set_window_forward(&text_box, y0 + help_box_mp.yoff, y1 + help_box_mp.yoff,
                                      x0, x1, cx, help_box_mp.center_y + help_box_mp.yoff, h, 3);
                        text_box.f18 = 2;
                        text_box.f1A = 2;
                        text_box.flags |= 0x20;
                        break;
                    }
                }
                if (help_box_mp.state == 4) {
                    D_L39_00242850 = 1;
                } else {
                    D_L39_00242850 = 2;
                }
                font_select(1);
                font_print_window_mp(&text_box, 0x8066CCFFUL, text, -1, 0x80000000UL, 1.0f, 1.0f);
            }
        } else {
            burst_effect_draw_empty();
        }
        break;
    case 7:
        if (((HelpSettingsMp *)mp_player_settings)->b5 != 0) {
            s32 step = help_box_mp.timer;
            s32 alpha, half_width, half_height;
            if (step > 8) {
                step = 8;
            }
            if (step < 0) {
                step = 0;
            }
            alpha = (8 - step) * 12;
            half_width = help_box_mp.current_half_width - ((help_box_mp.current_half_width - 8) * step) / 8;
            half_height = help_box_mp.current_half_height - ((help_box_mp.current_half_height - 8) * step) / 8;
            draw_rounded_box(help_box_mp.center_y - half_height + help_box_mp.yoff,
                          help_box_mp.center_y + half_height + help_box_mp.yoff,
                          help_box_mp.center_x - half_width, help_box_mp.center_x + half_width, alpha, 0x600E5092);
            hud_box_frame_draw(alpha, 0x332299DE,
                              (f32)(help_box_mp.center_y - half_height + help_box_mp.yoff),
                              (f32)(help_box_mp.center_y + half_height + help_box_mp.yoff),
                              (f32)(help_box_mp.center_x - half_width),
                              (f32)(help_box_mp.center_x + half_width));
        } else {
            burst_effect_draw_empty();
        }
        break;
    }
}
/* localdecomp:end func_L39_0059B428 */
