#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/globals_movie.h"

/* localdecomp:start func_L39_0059A090 */
#ifdef VERSION_KR
__asm__(".extern D_001D7360_sda, 4");
__asm__(".extern D_001D7364_sda, 4");
__asm__(".extern D_001D7368_sda, 4");
__asm__(".extern D_001D736C_sda, 4");
__asm__(".extern D_001D7370_sda, 4");
__asm__(".extern D_001D7374_sda, 4");
__asm__(".extern D_001D7378_sda, 4");
__asm__(".extern D_001D7384_sda, 4");
__asm__(".extern D_001D7388_sda, 4");
__asm__(".extern D_001D738C_sda, 4");
__asm__(".extern D_001D7390_sda, 4");
__asm__(".extern D_001D7394_sda, 4");
__asm__(".extern D_001D739C_sda, 4");
#endif
extern struct HelpBoxMp help_box_mp_us;
extern struct MpPlayerSettings mp_player_settings_us[];
__asm__(".extern D_001D5A10_sda, 4");
extern s32 *D_001D5A10_sda;
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern struct HelpMessagesMp *help_messages_mp_us;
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
extern void draw_rounded_box_us(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern void font_set_window_forward_us(HelpTextBoxMp *, s32, s32, s32, s32, s32, s32, s32, s32);
extern long texture_tex0_get_us(s32);
extern void fx_screen_rect_textured_us(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void func_00389920(s32);
extern void font_print_window_mp_us(HelpTextBoxMp *, unsigned long, char *, s32, unsigned long, f32, f32);

/* NTSC-U version of `help_box_draw_mp`: the same code, with NTSC-U addresses. */
void help_box_draw_mp_us(void) {
    HelpTextBoxMp box;

    help_box_mp_us.yoff_timer--;
#ifdef VERSION_ASIA
    help_box_mp_us.unk_48--;
#endif
    if (help_box_mp_us.yoff_timer < 0) {
        help_box_mp_us.yoff_timer = 0;
    }
#ifdef VERSION_ASIA
    if (help_box_mp_us.unk_48 < 0) {
        help_box_mp_us.unk_48 = 0;
    }
#endif
    if (help_box_mp_us.yoff_timer == 0) {
        help_box_mp_us.unk_40 = 0;
    }
#ifdef VERSION_ASIA
    if (help_box_mp_us.unk_48 == 0) {
        help_box_mp_us.text_scale = 1.0f;
    }
#endif
    if (help_box_mp_us.state == 0) {
        return;
    }
    if (help_box_mp_us.ready == 0) {
        return;
    }
    if (mp_player_settings_us->flag == 0) {
        return;
    }
    if (*D_001D5A10_sda >= 2) {
        return;
    }
    switch (help_box_mp_us.state) {
    case 1:
        if (mp_player_settings_us->flag != 0) {
            help_box_mp_us.current_half_width = 8;
            help_box_mp_us.current_half_height = 8;
            draw_rounded_box_us(help_box_mp_us.center_y - help_box_mp_us.current_half_height + help_box_mp_us.unk_40,
                          help_box_mp_us.center_y + help_box_mp_us.current_half_height + help_box_mp_us.unk_40,
                          help_box_mp_us.center_x - help_box_mp_us.current_half_width,
                          help_box_mp_us.center_x + help_box_mp_us.current_half_width, 0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_box_mp_us.center_y - help_box_mp_us.current_half_height + help_box_mp_us.unk_40),
                              (f32)(help_box_mp_us.center_y + help_box_mp_us.current_half_height + help_box_mp_us.unk_40),
                              (f32)(help_box_mp_us.center_x - help_box_mp_us.current_half_width),
                              (f32)(help_box_mp_us.center_x + help_box_mp_us.current_half_width));
        } else {
            burst_effect_draw_empty();
        }
        break;
    case 2:
        burst_effect_draw_empty();
        break;
    case 3:
        if (mp_player_settings_us->flag != 0) {
            s32 t = help_box_mp_us.timer;
            if (t > 8) {
                t = 8;
            }
            if (t < 0) {
                t = 0;
            }
            help_box_mp_us.current_half_width = ((help_box_mp_us.half_width - 0x20) * t) / 8 + 0x20;
            help_box_mp_us.current_half_height = ((help_box_mp_us.half_height - 0x20) * t) / 8 + 0x20;
            draw_rounded_box_us(help_box_mp_us.center_y - help_box_mp_us.current_half_height + help_box_mp_us.unk_40,
                          help_box_mp_us.center_y + help_box_mp_us.current_half_height + help_box_mp_us.unk_40,
                          help_box_mp_us.center_x - help_box_mp_us.current_half_width,
                          help_box_mp_us.center_x + help_box_mp_us.current_half_width, 0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_box_mp_us.center_y - help_box_mp_us.current_half_height + help_box_mp_us.unk_40),
                              (f32)(help_box_mp_us.center_y + help_box_mp_us.current_half_height + help_box_mp_us.unk_40),
                              (f32)(help_box_mp_us.center_x - help_box_mp_us.current_half_width),
                              (f32)(help_box_mp_us.center_x + help_box_mp_us.current_half_width));
        } else {
            burst_effect_draw_empty();
        }
        break;
    case 4:
    case 5:
    case 6:
        if (mp_player_settings_us->flag != 0) {
            s32 off = 0;
            s32 flag = 0;
            s32 y0 = 0xF0;
            s32 y1 = 0x1E0;
            s32 x0 = 0x2C;
#ifdef VERSION_KR
            s32 h;
#else
            s32 h = 0x10;
#endif
            s32 icon_h = 0x3D;
            s32 x1;
            s32 cx;
            char *text;
            switch (help_messages_mp_us[help_box_mp_us.row].icon) {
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
#ifdef VERSION_KR
            h = 0x14;
#endif
            help_box_mp_us.current_half_width = help_box_mp_us.half_width;
            help_box_mp_us.current_half_height = help_box_mp_us.half_height;
            draw_rounded_box_us(help_box_mp_us.center_y - help_box_mp_us.half_height + help_box_mp_us.unk_40 - off,
                          help_box_mp_us.center_y + help_box_mp_us.half_height + help_box_mp_us.unk_40 + off,
                          help_box_mp_us.center_x - help_box_mp_us.half_width,
                          help_box_mp_us.center_x + help_box_mp_us.half_width,
                          0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_box_mp_us.center_y - help_box_mp_us.current_half_height + help_box_mp_us.unk_40 - off),
                              (f32)(help_box_mp_us.center_y + help_box_mp_us.current_half_height + help_box_mp_us.unk_40 + off),
                              (f32)(help_box_mp_us.center_x - help_box_mp_us.current_half_width),
                              (f32)(help_box_mp_us.center_x + help_box_mp_us.current_half_width));
            /* icon_h is still constant here, so this test only folds once gcse has run. Until
               then it starts the block in which gcse copies the row table pointer for the icon
               test (retail's move $t0,$a1); max_players is retail's early li 4. */
            if (icon_h > 0) {
                s32 max_players = 4;

                x1 = D_001D7364_sda + 0x1D4;
                cx = D_001D7360_sda + 0x100;
                text = help_messages_mp_us[help_box_mp_us.row].text;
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
                if (help_messages_mp_us[help_box_mp_us.row].icon > 0) {
                    font_set_window_forward_us(&box, y0 + help_box_mp_us.unk_40, y1 + help_box_mp_us.unk_40,
                                  x0 + 0x44, x1, x0 + 0x44, help_box_mp_us.center_y + help_box_mp_us.unk_40, h, 2);
                } else {
                    font_set_window_forward_us(&box, y0 + help_box_mp_us.unk_40, y1 + help_box_mp_us.unk_40,
                                  x0, x1, cx, help_box_mp_us.center_y + help_box_mp_us.unk_40, h, 3);
                }
                box.unk_18 = 2;
                box.unk_1A = 2;
                box.flags |= 0x20;
                if (help_messages_mp_us[help_box_mp_us.row].icon > 0) {
                    switch (help_messages_mp_us[help_box_mp_us.row].icon) {
                    case 0x1DC:
                        fx_screen_rect_textured_us(x0 + 6, help_box_mp_us.center_y - (icon_h / 2) + help_box_mp_us.unk_40,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (s32)0x80808080, texture_tex0_get_us(0x5C));
                        break;
                    case 0xB0E:
                        fx_screen_rect_textured_us(x0 + 6, help_box_mp_us.center_y - (icon_h / 2) + help_box_mp_us.unk_40,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (s32)0x80808080, texture_tex0_get_us(0x61));
                        break;
                    case 0x150E:
                        fx_screen_rect_textured_us(x0 + 6, help_box_mp_us.center_y - (icon_h / 2) + help_box_mp_us.unk_40,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (s32)0x80808080, texture_tex0_get_us(0x5D));
                        break;
                    case 0x166A:
                        fx_screen_rect_textured_us(x0 + 6, help_box_mp_us.center_y - (icon_h / 2) + help_box_mp_us.unk_40,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (s32)0x80808080, texture_tex0_get_us(0x62));
                        break;
                    case 0x1736:
                        fx_screen_rect_textured_us(x0 + 6, help_box_mp_us.center_y - (icon_h / 2) + help_box_mp_us.unk_40,
                                      0x38, icon_h, 0, 0, 0x40, 0x40, (s32)0x80808080, texture_tex0_get_us(0x5E));
                        break;
                    default:
                        font_set_window_forward_us(&box, y0 + help_box_mp_us.unk_40, y1 + help_box_mp_us.unk_40,
                                      x0, x1, cx, help_box_mp_us.center_y + help_box_mp_us.unk_40, h, 3);
                        box.unk_18 = 2;
                        box.unk_1A = 2;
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
                font_print_window_mp_us(&box, 0x8066CCFFUL, text, -1, 0x80000000UL, ASIA_OR(help_box_mp_us.text_scale, 1.0f),
                                         ASIA_OR(help_box_mp_us.text_scale, 1.0f));
            }
        } else {
            burst_effect_draw_empty();
        }
        break;
    case 7:
        if (mp_player_settings_us->flag != 0) {
            s32 t = help_box_mp_us.timer;
            s32 c, w, hh;
            if (t > 8) {
                t = 8;
            }
            if (t < 0) {
                t = 0;
            }
            c = (8 - t) * 12;
            w = help_box_mp_us.current_half_width - ((help_box_mp_us.current_half_width - 8) * t) / 8;
            hh = help_box_mp_us.current_half_height - ((help_box_mp_us.current_half_height - 8) * t) / 8;
            draw_rounded_box_us(help_box_mp_us.center_y - hh + help_box_mp_us.unk_40,
                          help_box_mp_us.center_y + hh + help_box_mp_us.unk_40,
                          help_box_mp_us.center_x - w, help_box_mp_us.center_x + w, c, 0x600E5092);
            hud_box_frame_draw(c, 0x332299DE,
                              (f32)(help_box_mp_us.center_y - hh + help_box_mp_us.unk_40),
                              (f32)(help_box_mp_us.center_y + hh + help_box_mp_us.unk_40),
                              (f32)(help_box_mp_us.center_x - w),
                              (f32)(help_box_mp_us.center_x + w));
        } else {
            burst_effect_draw_empty();
        }
        break;
    }
}
/* localdecomp:end func_L39_0059A090 */
