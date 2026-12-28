#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/pad.h"

extern HelpBoxOpenView mp_player_settings_us;

/* localdecomp:start func_L39_00599908 */
typedef struct {
    s32 state;      /* 00 */
    s32 timer;      /* 04 */
    u8 pad08[0x18];
    s32 sel;        /* 20 */
    s32 pending;    /* 24 */
    s32 player;     /* 28 */
    s32 pad2C;
    s32 ready;      /* 30 */
    s32 wait;       /* 34 */
    s16 unk_38;
    s16 counter;
#ifdef VERSION_ASIA
    u8 unk_3C[0x8];
    s32 unk_44;
    s32 text_scale_timer;
    f32 text_scale;
#else
    u8 unk_3C[0xC];
#endif
    s32 unk_48;
} MpHelpBox;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 pad;
} HelpMessageMp;

extern MpHelpBox D_L39_00498AA0_00599908;
extern struct HelpMessageRecordsMp help_message_records_mp_us[];
extern struct MpStreamStateLevel mp_stream_state_level_us;
extern struct Pad *mp_active_pad_us;
extern HelpMessageMp *D_L39_0024BDC0_00599908;
extern struct MpDiscDirectoryLevel mp_disc_directory_level_us;
extern s32 *help_voice_list_get(void); /* Asia only: the list in the disc directory */
extern s32 D_L39_00240508_00599908;
extern s32 current_level_mp_us;
extern s32 D_L39_002412A8;

extern s32 timer_tick_us(void *);
extern void help_box_open_mp_us(void);
extern s32 text_find_us(s32);
extern void help_log_add_mp(u16);
extern void mp_request_slot_claim(s32, s32, s32, s32, s32, s32, s32);

/* Menu update: waits for a ready delay of 120 frames or a pad press, then runs a state machine over
 * the selection, pending request and player fields of a menu record. */
void help_update_mp_us(void) {
    s32 v1, v2, v3, v4, v5, v6, v7;
#ifdef VERSION_ASIA
    s32 *voices;
#endif

    if (D_L39_00498AA0_00599908.ready == 0) {
        if (current_level_mp_us >= 0) {
            D_L39_00498AA0_00599908.ready = 1;
            D_L39_00498AA0_00599908.wait = 120;
        } else {
            if (D_L39_00498AA0_00599908.wait == 0) {
                if (*(u32 *)&mp_active_pad_us->held & 0xF000) {
                    D_L39_00498AA0_00599908.wait = 1;
                }
            }
            if (D_L39_00498AA0_00599908.wait != 0) {
                D_L39_00498AA0_00599908.wait++;
                if (D_L39_00498AA0_00599908.wait >= 120) {
                    D_L39_00498AA0_00599908.ready = 1;
                }
            }
        }
    }
    if ((D_L39_002412A8 != 0 && D_L39_002412A8 != 7) || D_L39_00498AA0_00599908.ready == 0) {
        D_L39_00498AA0_00599908.pending = -1;
        D_L39_00498AA0_00599908.state = 0;
        D_L39_00498AA0_00599908.timer = 0;
    } else {
        D_L39_00498AA0_00599908.timer++;
#ifdef VERSION_ASIA
        voices = help_voice_list_get();
#endif
        switch (D_L39_00498AA0_00599908.state) {
        case 8:
            if (D_L39_00498AA0_00599908.unk_38 != 0) {
                return;
            }
            if (D_L39_00498AA0_00599908.sel >= 0) {
                if (D_L39_00498AA0_00599908.counter == 0) {
                    if (timer_tick_us(&D_L39_00498AA0_00599908.unk_3C) == 0) {
                        return;
                    }
                    help_box_open_mp_us();
                    D_L39_00498AA0_00599908.counter++;
                    break;
                }
                if (help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown < 0xFFFF) {
                    help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown++;
                }
            }
            v1 = D_L39_00240508_00599908;
            if (help_message_records_mp_us[D_L39_00498AA0_00599908.player].last_shown < v1) {
                help_message_records_mp_us[D_L39_00498AA0_00599908.player].last_shown = v1;
            }
            D_L39_00498AA0_00599908.sel = -1;
            D_L39_00498AA0_00599908.state = 0;
#ifdef VERSION_ASIA
            D_L39_00498AA0_00599908.unk_44 = 0;
#endif
            D_L39_00498AA0_00599908.counter = 0;
#ifdef VERSION_ASIA
            D_L39_00498AA0_00599908.text_scale_timer = 0;
#endif
            help_message_records_mp_us[D_L39_00498AA0_00599908.player].level_mask = help_message_records_mp_us[D_L39_00498AA0_00599908.player].level_mask | (1 << current_level_mp_us) | 0x80000000;
            break;
        case 0:
            if (D_L39_00498AA0_00599908.pending < 0) {
                return;
            }
            D_L39_00498AA0_00599908.sel = text_find_us(D_L39_00498AA0_00599908.pending);
            if (D_L39_0024BDC0_00599908[D_L39_00498AA0_00599908.sel].unk_0C >= 0 && help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown != 0) {
                D_L39_00498AA0_00599908.sel = text_find_us(D_L39_0024BDC0_00599908[D_L39_00498AA0_00599908.sel].unk_0C);
            }
            ((void (*)(s32))help_log_add_mp)(D_L39_00498AA0_00599908.pending);
            D_L39_00498AA0_00599908.pending = -1;
            if (D_L39_00498AA0_00599908.sel < 0) {
                break;
            }
            help_box_open_mp_us();
            return;
        case 1:
        case 2:
            if (*(u32 *)&mp_active_pad_us->pressed & 0x10) {
                if (help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown < 0xFFFF) {
                    help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown++;
                }
                v2 = D_L39_00240508_00599908;
                if (help_message_records_mp_us[D_L39_00498AA0_00599908.player].last_shown < v2) {
                    help_message_records_mp_us[D_L39_00498AA0_00599908.player].last_shown = v2;
                }
                D_L39_00498AA0_00599908.state = 7;
                D_L39_00498AA0_00599908.timer = 0;
                help_message_records_mp_us[D_L39_00498AA0_00599908.player].level_mask = help_message_records_mp_us[D_L39_00498AA0_00599908.player].level_mask | (1 << current_level_mp_us) | 0x80000000;
                break;
            }
            if (D_L39_00498AA0_00599908.timer <= 0) {
                break;
            }
            if (!(mp_stream_state_level_us.unk_9E == 3 && mp_stream_state_level_us.unk_98 >= 0x1B58)) {
                v7 = D_L39_0024BDC0_00599908[D_L39_00498AA0_00599908.sel].unk_08;
                if (v7 != -1 && ASIA_OR(voices[v7], mp_disc_directory_level_us.list[v7]) != 0) {
                    if (v7 == mp_stream_state_level_us.unk_98 - 0x1B58) {
                        return;
                    }
                    if (v7 == mp_stream_state_level_us.unk_70 - 0x1B58) {
                        return;
                    }
                }
            }
            D_L39_00498AA0_00599908.state = 3;
            D_L39_00498AA0_00599908.timer = 0;
            break;
        case 3:
            mp_request_slot_claim(0, 0x10, 0, 1, 0, 0, 0);
            if (*(u32 *)&mp_active_pad_us->pressed & 0x10) {
            if (help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown < 0xFFFF) {
                help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown++;
            }
            v3 = D_L39_00240508_00599908;
            if (help_message_records_mp_us[D_L39_00498AA0_00599908.player].last_shown < v3) {
                help_message_records_mp_us[D_L39_00498AA0_00599908.player].last_shown = v3;
            }
            D_L39_00498AA0_00599908.state = 7;
            D_L39_00498AA0_00599908.timer = 0;
            help_message_records_mp_us[D_L39_00498AA0_00599908.player].level_mask = help_message_records_mp_us[D_L39_00498AA0_00599908.player].level_mask | (1 << current_level_mp_us) | 0x80000000;
                break;
            }
            if (D_L39_00498AA0_00599908.timer < 8) {
                return;
            }
            D_L39_00498AA0_00599908.state = 4;
            D_L39_00498AA0_00599908.timer = 0;
            break;
        case 4:
            mp_request_slot_claim(0, 0x10, 0, 1, 0, 0, 0);
            if (*(u32 *)&mp_active_pad_us->pressed & 0x10) {
            if (help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown < 0xFFFF) {
                help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown++;
            }
            v4 = D_L39_00240508_00599908;
            if (help_message_records_mp_us[D_L39_00498AA0_00599908.player].last_shown < v4) {
                help_message_records_mp_us[D_L39_00498AA0_00599908.player].last_shown = v4;
            }
            D_L39_00498AA0_00599908.state = 6;
            help_message_records_mp_us[D_L39_00498AA0_00599908.player].level_mask = help_message_records_mp_us[D_L39_00498AA0_00599908.player].level_mask | (1 << current_level_mp_us) | 0x80000000;
            D_L39_00498AA0_00599908.timer = 4 - D_L39_00498AA0_00599908.timer;
                break;
            }
            if (D_L39_00498AA0_00599908.timer < 4) {
                return;
            }
            D_L39_00498AA0_00599908.state = 5;
            D_L39_00498AA0_00599908.timer = 0;
            break;
        case 5:
            mp_request_slot_claim(0, 0x10, 0, 1, 0, 0, 0);
            if (D_L39_00498AA0_00599908.timer < D_L39_00498AA0_00599908.unk_48 && !(*(u32 *)&mp_active_pad_us->pressed & 0x10)) {
                return;
            }
            if (help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown < 0xFFFF) {
                help_message_records_mp_us[D_L39_00498AA0_00599908.player].times_shown++;
            }
            v5 = D_L39_00240508_00599908;
            if (help_message_records_mp_us[D_L39_00498AA0_00599908.player].last_shown < v5) {
                help_message_records_mp_us[D_L39_00498AA0_00599908.player].last_shown = v5;
            }
            D_L39_00498AA0_00599908.state = 6;
            D_L39_00498AA0_00599908.timer = 0;
            help_message_records_mp_us[D_L39_00498AA0_00599908.player].level_mask = help_message_records_mp_us[D_L39_00498AA0_00599908.player].level_mask | (1 << current_level_mp_us) | 0x80000000;
            break;
        case 6:
            if (mp_player_settings_us.flag != 0 && D_L39_00498AA0_00599908.timer < 4 && !(*(u32 *)&mp_active_pad_us->pressed & 0x10)) {
                return;
            }
            D_L39_00498AA0_00599908.state = 7;
            D_L39_00498AA0_00599908.timer = 0;
            break;
        case 7:
            mp_request_slot_claim(0, 0x10, 0, 1, 0, 0, 0);
            v6 = D_L39_0024BDC0_00599908[D_L39_00498AA0_00599908.sel].unk_08;
            if (v6 == mp_stream_state_level_us.unk_98 - 0x1B58 || v6 == mp_stream_state_level_us.unk_70 - 0x1B58) {
                if ((u16)(mp_stream_state_level_us.unk_76 - 6) >= 2) {
                    mp_stream_state_level_us.unk_76 = 5;
                }
                if ((u16)(mp_stream_state_level_us.unk_9E - 6) >= 2) {
                    mp_stream_state_level_us.unk_9E = 5;
                }
            }
            if (D_L39_00498AA0_00599908.timer < 8) {
                return;
            }
            if (D_L39_00498AA0_00599908.unk_38 != 0) {
                D_L39_00498AA0_00599908.state = 8;
            } else {
                D_L39_00498AA0_00599908.state = 0;
#ifdef VERSION_ASIA
                D_L39_00498AA0_00599908.unk_44 = 0;
                D_L39_00498AA0_00599908.text_scale_timer = 0;
#endif
                D_L39_00498AA0_00599908.sel = -1;
            }
            D_L39_00498AA0_00599908.timer = 0;
            break;
        }
    }
}
/* localdecomp:end func_L39_00599908 */
