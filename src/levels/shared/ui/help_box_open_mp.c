#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/ui/help_box_open_mp.h"

typedef struct {
    s32 unk00;
    s32 pad04;
    s32 pad08;
    s32 pad0C;
} Entry_0059AA38;
typedef struct {
    s32 state;
    s32 timer;
    s32 half_width;
    s32 half_height;
    s32 center_x;
    s32 center_y;
    s32 current_half_width;
    s32 current_half_height;
    s32 row;
    s32 pad24[9];
    s32 display_time;
} State_0059AA38;
typedef struct {
    s32 index;
    u8 pad04;
    u8 flag;
    u8 pad06[10];
} Cfg_0059AA38;

LINKER_REMNANT("asm/levels", func_L39_0059AA30);

/* localdecomp:start func_L39_0059AA38 */
extern State_0059AA38 help_box_mp;


extern Cfg_0059AA38 mp_player_settings;
extern Entry_0059AA38 *help_messages_mp;
__asm__(".extern D_001D7360_sda, 4");
__asm__(".extern D_001D7364_sda, 4");
__asm__(".extern D_001D7368_sda, 4");
__asm__(".extern D_001D736C_sda, 4");
__asm__(".extern D_001D7370_sda, 4");
__asm__(".extern D_001D7374_sda, 4");
__asm__(".extern D_001D7378_sda, 4");
__asm__(".extern D_001D737C_sda, 4");
__asm__(".extern D_001D7380_sda, 4");
__asm__(".extern D_001D7384_sda, 4");
__asm__(".extern D_001D7388_sda, 4");
__asm__(".extern D_001D738C_sda, 4");
__asm__(".extern D_001D7390_sda, 4");
__asm__(".extern D_001D7394_sda, 4");
__asm__(".extern D_001D7398_sda, 4");
__asm__(".extern D_001D739C_sda, 4");
extern s32 D_001D7360_sda;
extern s32 D_001D7364_sda;
extern s32 D_001D7368_sda;
extern s32 D_001D736C_sda;
extern s32 D_001D7370_sda;
extern s32 D_001D7374_sda;
extern s32 D_001D7378_sda;
extern s32 D_001D737C_sda;
extern s32 D_001D7380_sda;
extern s32 D_001D7384_sda;
extern s32 D_001D7388_sda;
extern s32 D_001D738C_sda;
extern s32 D_001D7390_sda;
extern s32 D_001D7394_sda;
extern s32 D_001D7398_sda;
extern s32 D_001D739C_sda;
__asm__(".extern D_001D73A0_sda, 8");
extern s32 D_001D73A0_sda[2];

extern void level_sound_play_mp(s32, s32, s32);
extern unsigned long texture_tex0_get(s32);
extern s32 mp_strlen(s32);
extern void font_set_window_forward(u16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void text_box_draw_scaled(u16 *p, long a, s32 b, s32 c, unsigned long d, s32 e, f32 f, unsigned long g);
extern void font_select(s32);

/* Opens the help box for the current row: plays the help sound if enabled, measures the text to
   size the box for the current screen layout, sets how long it stays up from the text length and
   keeps it on screen. */
void help_box_open_mp(void) {
    u16 box[16];
    s32 text;
    s32 players;
    s32 x, y, w, h, e, f, g;
    s32 display_height;

    help_box_mp.state = 1;
    help_box_mp.timer = 0;
    if (mp_player_settings.flag != 0) {
        level_sound_play_mp(0, 1, 0);
    }
    text = help_messages_mp[help_box_mp.row].unk00;
    players = **(s32 **)0x241120;
    x = 0xF0;
    y = 0x1E0;
    w = 0x2C;
    h = D_001D7364_sda + 0x1D4;
    e = D_001D7360_sda + 0x100;
    f = 0x168;
    g = 0x10;
    if (players == 2) {
        x = D_001D7368_sda;
        y = D_001D736C_sda;
        w = D_001D7370_sda;
        h = D_001D7374_sda;
        e = D_001D7378_sda;
        f = D_001D737C_sda;
        g = D_001D7380_sda;
    } else if (players == 4) {
        x = D_001D7384_sda;
        y = D_001D7388_sda;
        w = D_001D738C_sda;
        h = D_001D7390_sda;
        e = D_001D7394_sda;
        f = D_001D7398_sda;
        g = D_001D739C_sda;
    }
    font_set_window_forward(box, x, y, w, h, e, f, g, 7);
    box[9] |= 0x20;
    box[12] = 2;
    box[13] = 2;
    font_select(1);
    text_box_draw_scaled(box, 0x8066CCFFL, text, -1, texture_tex0_get(1), *(s32 *)0x24144C, 1.0f, 0x80000000UL);
    help_box_mp.half_width = ((s16)box[6] >> 1) + 10;
    help_box_mp.half_height = ((s16)box[7] >> 1) + 5;
    help_box_mp.center_x = e;
    help_box_mp.center_y = D_001D73A0_sda[mp_player_settings.index];
    help_box_mp.current_half_width = 8;
    help_box_mp.current_half_height = 8;
    help_box_mp.display_time = 0;
    if (text != 0) {
        help_box_mp.display_time = mp_strlen(text) * 7;
    }
    display_height = *(s32 *)0x240304;
    help_box_mp.center_y = display_height - 0x3C;
    if (display_height - 0xC < help_box_mp.center_y + help_box_mp.half_height) {
        s32 bottom = help_box_mp.half_height + 0xC;
        help_box_mp.center_y = display_height - bottom;
    }
}
/* localdecomp:end func_L39_0059AA38 */

/* localdecomp:start func_L39_0059AC60 */
typedef struct {
    s32 state;      /* 00 */
    s32 timer;      /* 04 */
    u8 pad08[0x18];
    s32 row;        /* 20 */
    s32 pending_id; /* 24 */
    s32 slot;       /* 28 */
    s32 pad2C;
    s32 ready;      /* 30 */
    s32 wait;       /* 34 */
    s16 h38;
    s16 h3A;
    u8 sub3C[0xC];
    s32 f48;
} MpHelpBox;
typedef struct { u16 times_shown; u16 pad2; u32 last_shown; u32 level_mask; } HelpMessageRecord;
typedef struct { u8 pad0[0x1A0]; u32 f1A0; u32 f1A4; } Pad_0059AC60;
typedef struct { s32 w0; s32 w4; s32 w8; s16 hC; s16 pad; } HelpMessageMp;
typedef struct { u8 pad0[0x70]; s16 h70; u8 pad72[4]; u16 u76; u8 pad78[0x20]; s16 h98; u8 pad9A[4]; s16 h9E; } VoiceStreamState;

extern MpHelpBox help_box_mp_0059AC60;
extern HelpMessageRecord help_message_records_mp[];
extern VoiceStreamState mp_stream_state;
extern Pad_0059AC60 *mp_active_pad;
extern HelpMessageMp *help_messages_mp_0059AC60;
extern s32 level_frame_counter_mp;
extern s32 current_level_mp;
extern s32 mp_current_mode;

extern s32 *help_voice_table_mp(void);
extern s32 timer_tick(void *);
extern void help_box_open_mp(void);
extern s32 text_find(s32);
extern void help_log_add_mp(u16);
extern void mp_request_slot_claim(s32, s32, s32, s32, s32, s32, s32);

/* Per-frame update of the help message state machine: starts a pending message, waits for its
   voice line, opens, holds and closes the box, and records how often, when and on which levels
   each message was shown. Triangle dismisses it early. */
void help_update_mp(void) {
    s32 *voice_table;
    s32 v1, v2, v3, v4, v5, v6;

    if (help_box_mp_0059AC60.ready == 0) {
        if (current_level_mp >= 0) {
            help_box_mp_0059AC60.ready = 1;
            help_box_mp_0059AC60.wait = 100;
        } else {
            if (help_box_mp_0059AC60.wait == 0) {
                if (mp_active_pad->f1A0 & 0xF000) {
                    help_box_mp_0059AC60.wait = 1;
                }
            }
            if (help_box_mp_0059AC60.wait != 0) {
                help_box_mp_0059AC60.wait++;
                if (help_box_mp_0059AC60.wait >= 100) {
                    help_box_mp_0059AC60.ready = 1;
                }
            }
        }
    }
    if ((mp_current_mode != 0 && mp_current_mode != 7) || help_box_mp_0059AC60.ready == 0) {
        help_box_mp_0059AC60.pending_id = -1;
        help_box_mp_0059AC60.state = 0;
        help_box_mp_0059AC60.timer = 0;
    } else {
        help_box_mp_0059AC60.timer++;
        voice_table = help_voice_table_mp();
        switch (help_box_mp_0059AC60.state) {
        /* States: 0 idle, 1-2 waiting for the voice, 3-6 box on screen, 7 closing, 8 waiting to
           show it again. */
        case 8:
            if (help_box_mp_0059AC60.h38 != 0) {
                return;
            }
            if (help_box_mp_0059AC60.row >= 0) {
                if (help_box_mp_0059AC60.h3A == 0) {
                    if (timer_tick(&help_box_mp_0059AC60.sub3C) == 0) {
                        return;
                    }
                    help_box_open_mp();
                    help_box_mp_0059AC60.h3A++;
                    break;
                }
                if (help_message_records_mp[help_box_mp_0059AC60.slot].times_shown < 0xFFFF) {
                    help_message_records_mp[help_box_mp_0059AC60.slot].times_shown++;
                }
            }
            v1 = (level_frame_counter_mp * 5 + 2) / 6;
            if (help_message_records_mp[help_box_mp_0059AC60.slot].last_shown < v1) {
                help_message_records_mp[help_box_mp_0059AC60.slot].last_shown = v1;
            }
            help_box_mp_0059AC60.row = -1;
            help_box_mp_0059AC60.state = 0;
            help_box_mp_0059AC60.h3A = 0;
            help_message_records_mp[help_box_mp_0059AC60.slot].level_mask = help_message_records_mp[help_box_mp_0059AC60.slot].level_mask | (1 << current_level_mp) | 0x80000000;
            break;
        case 0:
            if (help_box_mp_0059AC60.pending_id < 0) {
                return;
            }
            help_box_mp_0059AC60.row = text_find(help_box_mp_0059AC60.pending_id);
            if (help_messages_mp_0059AC60[help_box_mp_0059AC60.row].hC >= 0 && help_message_records_mp[help_box_mp_0059AC60.slot].times_shown != 0) {
                help_box_mp_0059AC60.row = text_find(help_messages_mp_0059AC60[help_box_mp_0059AC60.row].hC);
            }
            ((void (*)(s32))help_log_add_mp)(help_box_mp_0059AC60.pending_id);
            help_box_mp_0059AC60.pending_id = -1;
            if (help_box_mp_0059AC60.row < 0) {
                break;
            }
            help_box_open_mp();
            return;
        case 1:
        case 2:
            if (mp_active_pad->f1A4 & 0x10) {
                goto confirm;
            }
            if (help_box_mp_0059AC60.timer <= 0) {
                break;
            }
            if (!(mp_stream_state.h9E == 3 && mp_stream_state.h98 >= 0x1B58)) {
                v2 = help_messages_mp_0059AC60[help_box_mp_0059AC60.row].w8;
                if (v2 != -1 && voice_table[v2] != 0) {
                    if (v2 == mp_stream_state.h98 - 0x1B58) {
                        return;
                    }
                    if (v2 == mp_stream_state.h70 - 0x1B58) {
                        return;
                    }
                }
            }
            help_box_mp_0059AC60.state = 3;
            help_box_mp_0059AC60.timer = 0;
            break;
        case 3:
            mp_request_slot_claim(0, 0x10, 0, 1, 0, 0, 0);
            if (mp_active_pad->f1A4 & 0x10) {
            confirm:
            if (help_message_records_mp[help_box_mp_0059AC60.slot].times_shown < 0xFFFF) {
                help_message_records_mp[help_box_mp_0059AC60.slot].times_shown++;
            }
            v3 = (level_frame_counter_mp * 5 + 2) / 6;
            if (help_message_records_mp[help_box_mp_0059AC60.slot].last_shown < v3) {
                help_message_records_mp[help_box_mp_0059AC60.slot].last_shown = v3;
            }
            help_box_mp_0059AC60.state = 7;
            help_box_mp_0059AC60.timer = 0;
            help_message_records_mp[help_box_mp_0059AC60.slot].level_mask = help_message_records_mp[help_box_mp_0059AC60.slot].level_mask | (1 << current_level_mp) | 0x80000000;
                break;
            }
            if (help_box_mp_0059AC60.timer < 8) {
                return;
            }
            help_box_mp_0059AC60.state = 4;
            help_box_mp_0059AC60.timer = 0;
            break;
        case 4:
            mp_request_slot_claim(0, 0x10, 0, 1, 0, 0, 0);
            if (mp_active_pad->f1A4 & 0x10) {
            if (help_message_records_mp[help_box_mp_0059AC60.slot].times_shown < 0xFFFF) {
                help_message_records_mp[help_box_mp_0059AC60.slot].times_shown++;
            }
            v4 = (level_frame_counter_mp * 5 + 2) / 6;
            if (help_message_records_mp[help_box_mp_0059AC60.slot].last_shown < v4) {
                help_message_records_mp[help_box_mp_0059AC60.slot].last_shown = v4;
            }
            help_box_mp_0059AC60.state = 6;
            help_box_mp_0059AC60.timer = 4 - help_box_mp_0059AC60.timer;
            help_message_records_mp[help_box_mp_0059AC60.slot].level_mask = help_message_records_mp[help_box_mp_0059AC60.slot].level_mask | (1 << current_level_mp) | 0x80000000;
                break;
            }
            if (help_box_mp_0059AC60.timer < 4) {
                return;
            }
            help_box_mp_0059AC60.state = 5;
            help_box_mp_0059AC60.timer = 0;
            break;
        case 5:
            mp_request_slot_claim(0, 0x10, 0, 1, 0, 0, 0);
            if (help_box_mp_0059AC60.timer < (help_box_mp_0059AC60.f48 * 5 + 2) / 6 && !(mp_active_pad->f1A4 & 0x10)) {
                return;
            }
            if (help_message_records_mp[help_box_mp_0059AC60.slot].times_shown < 0xFFFF) {
                help_message_records_mp[help_box_mp_0059AC60.slot].times_shown++;
            }
            v5 = (level_frame_counter_mp * 5 + 2) / 6;
            if (help_message_records_mp[help_box_mp_0059AC60.slot].last_shown < v5) {
                help_message_records_mp[help_box_mp_0059AC60.slot].last_shown = v5;
            }
            help_box_mp_0059AC60.state = 6;
            help_box_mp_0059AC60.timer = 0;
            help_message_records_mp[help_box_mp_0059AC60.slot].level_mask = help_message_records_mp[help_box_mp_0059AC60.slot].level_mask | (1 << current_level_mp) | 0x80000000;
            break;
        case 6:
            if (mp_player_settings.flag != 0 && help_box_mp_0059AC60.timer < 4 && !(mp_active_pad->f1A4 & 0x10)) {
                return;
            }
            help_box_mp_0059AC60.state = 7;
            help_box_mp_0059AC60.timer = 0;
            break;
        case 7:
            mp_request_slot_claim(0, 0x10, 0, 1, 0, 0, 0);
            v6 = help_messages_mp_0059AC60[help_box_mp_0059AC60.row].w8;
            if (v6 == mp_stream_state.h98 - 0x1B58 || v6 == mp_stream_state.h70 - 0x1B58) {
                if ((u16)(mp_stream_state.u76 - 6) >= 2) {
                    mp_stream_state.u76 = 5;
                }
                if ((u16)(mp_stream_state.h9E - 6) >= 2) {
                    mp_stream_state.h9E = 5;
                }
            }
            if (help_box_mp_0059AC60.timer < 8) {
                return;
            }
            if (help_box_mp_0059AC60.h38 != 0) {
                help_box_mp_0059AC60.state = 8;
            } else {
                help_box_mp_0059AC60.state = 0;
                help_box_mp_0059AC60.row = -1;
            }
            help_box_mp_0059AC60.timer = 0;
            break;
        }
    }
}
/* localdecomp:end func_L39_0059AC60 */
