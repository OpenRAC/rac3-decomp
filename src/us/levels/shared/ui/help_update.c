#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/stream.h"

typedef struct {
    char *text;
    s32 id;
    s32 voice;
    s16 next;
    u8 padE[2];
} HelpRow;
extern struct HelpState help_state_us;
extern HelpRow *D_L01_001DFD40_00418478;
extern s32 display_is_50hz_us[];

/* localdecomp:start func_L01_00418478 */
extern s32 *help_voice_list_get(void); /* Asia only: the list in the disc directory */
extern void help_open(void);
extern void help_history_add(u16 id);

extern struct HelpSlots help_slots_us[];
extern StreamState sound_stream_state_us;
extern struct Pad *hero_pad_us;
extern s32 level_current_us;
extern s32 play_time_ticks_us;
extern s32 D_L01_001D6694_00418478;
extern struct DiscToc disc_toc_us;
extern s32 text_find_us(s32);
extern s32 timer_tick_us(void *);
extern void stream_voice_request_us(s32, s32);
extern void stream_voice_play_preloaded_us(void);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);

/*
 * Runs the help message: shown for its length x 7 frames after opening over 8, then closed over 8;
 * Triangle skips to its closing. Voiced ones wait for their line.
 */
void help_update_us(void)
{
#ifdef VERSION_ASIA
    s32 *voices;
#endif
    s32 voice;

    if (help_state_us.ready == 0) {
        if (level_current_us >= 0) {
            help_state_us.ready = 1;
            help_state_us.wait = 120;
        } else {
            if (help_state_us.wait == 0 && (hero_pad_us->held & 0xF000)) {
                help_state_us.wait = 1;
            }
            if (help_state_us.wait != 0) {
                if (++help_state_us.wait >= 120) {
                    help_state_us.ready = 1;
                }
            }
        }
    }
    if ((D_L01_001D6694_00418478 != 0 && D_L01_001D6694_00418478 != 7) || help_state_us.ready == 0) {
        help_state_us.request = -1;
        help_state_us.state = 0;
        help_state_us.timer = 0;
        return;
    }
    help_state_us.timer++;
#ifdef VERSION_ASIA
    voices = help_voice_list_get();
#define HELP_VOICES voices
#else
#define HELP_VOICES disc_toc_us.unk_2648
#endif
    if (((Settings *)display_is_50hz_us)->help.b == 0) {
        /* voice off: stop its line */
        if (D_L01_001DFD40_00418478[help_state_us.index].voice == sound_stream_state_us.channels[2].track - 7000
            || D_L01_001DFD40_00418478[help_state_us.index].voice == sound_stream_state_us.channels[1].track - 7000) {
            if (sound_stream_state_us.channels[1].state != 6 && sound_stream_state_us.channels[1].state != 7) {
                sound_stream_state_us.channels[1].state = 5;
            }
            if (sound_stream_state_us.channels[2].state != 6 && sound_stream_state_us.channels[2].state != 7) {
                sound_stream_state_us.channels[2].state = 5;
            }
        }
    }
    switch (help_state_us.state) {
    case 8:
        if (help_state_us.hold != 0) {
            break;
        }
        if (help_state_us.index >= 0) {
            if (help_state_us.opened == 0) {
                if (timer_tick_us((u8 *)&help_state_us.timer3_c) == 0) {
                    break;
                }
                help_open();
                help_state_us.opened++;
                break;
            }
            if (help_slots_us[help_state_us.slot].count <= 0xFFFE) {
                help_slots_us[help_state_us.slot].count++;
            }
        }
        {
            s32 t = play_time_ticks_us;
            if (help_slots_us[help_state_us.slot].time < t) {
                help_slots_us[help_state_us.slot].time = t;
            }
        }
        help_slots_us[help_state_us.slot].mask = help_slots_us[help_state_us.slot].mask | (1 << level_current_us) | 0x80000000;
        help_state_us.index = -1;
        help_state_us.state = 0;
        help_state_us.opened = 0;
#ifdef VERSION_ASIA
        help_state_us.unk_48 = 0;
        help_state_us.unk_44 = 0;
#endif
        break;
    case 0:
        /* a text was asked for: open it (or its follow-up once it has been seen) */
        if (help_state_us.request < 0) {
            break;
        }
        help_state_us.index = text_find_us(help_state_us.request);
        if (D_L01_001DFD40_00418478[help_state_us.index].next >= 0 && help_slots_us[help_state_us.slot].count != 0) {
            help_state_us.index = text_find_us(D_L01_001DFD40_00418478[help_state_us.index].next);
        }
        /* `help_history_add` takes a u16; retail passes the word unconverted */
        ((void (*)(s32))help_history_add)(help_state_us.request);
        help_state_us.request = -1;
        if (help_state_us.index >= 0) {
            help_open();
        }
        break;
    case 1:
    case 2:
        /* opening: start its line */
        if (((Settings *)display_is_50hz_us)->help.b != 0) {
            s32 v = D_L01_001DFD40_00418478[help_state_us.index].voice;
            if (v != -1 && HELP_VOICES[v] != 0 && sound_stream_state_us.channels[1].handle == 0 && sound_stream_state_us.voice_request == -1
                && sound_stream_state_us.channels[2].handle == 0) {
                stream_voice_request_us(v + 7000, 0);
            }
        }
        if (hero_pad_us->pressed & 0x10) {
            if (help_slots_us[help_state_us.slot].count <= 0xFFFE) {
                help_slots_us[help_state_us.slot].count++;
            }
            {
                s32 t = play_time_ticks_us;
                if (help_slots_us[help_state_us.slot].time < t) {
                    help_slots_us[help_state_us.slot].time = t;
                }
            }
            help_slots_us[help_state_us.slot].mask = help_slots_us[help_state_us.slot].mask | (1 << level_current_us) | 0x80000000;
            help_state_us.state = 7;
            help_state_us.timer = 0;
        } else if (help_state_us.timer > 0) {
            if ((sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track >= 7000)
                || (voice = D_L01_001DFD40_00418478[help_state_us.index].voice) == -1 || HELP_VOICES[voice] == 0
                || (voice != sound_stream_state_us.channels[2].track - 7000 && voice != sound_stream_state_us.channels[1].track - 7000)) {
                help_state_us.state = 3;
                help_state_us.timer = 0;
            }
        }
        break;
    case 3:
        message_slot_show(0, 16, 0, 1, 0, 0, 0);
        if (hero_pad_us->pressed & 0x10) {
            if (help_slots_us[help_state_us.slot].count <= 0xFFFE) {
                help_slots_us[help_state_us.slot].count++;
            }
            {
                s32 t = play_time_ticks_us;
                if (help_slots_us[help_state_us.slot].time < t) {
                    help_slots_us[help_state_us.slot].time = t;
                }
            }
            help_slots_us[help_state_us.slot].mask = help_slots_us[help_state_us.slot].mask | (1 << level_current_us) | 0x80000000;
            help_state_us.state = 7;
            help_state_us.timer = 0;
        } else if (help_state_us.timer >= 8) {
            help_state_us.timer = 0;
            help_state_us.state = 4;
        }
        break;
    case 4:
        message_slot_show(0, 16, 0, 1, 0, 0, 0);
        if (hero_pad_us->pressed & 0x10) {
            if (help_slots_us[help_state_us.slot].count <= 0xFFFE) {
                help_slots_us[help_state_us.slot].count++;
            }
            {
                s32 t = play_time_ticks_us;
                if (help_slots_us[help_state_us.slot].time < t) {
                    help_slots_us[help_state_us.slot].time = t;
                }
            }
            help_slots_us[help_state_us.slot].mask = help_slots_us[help_state_us.slot].mask | (1 << level_current_us) | 0x80000000;
            help_state_us.state = 6;
            help_state_us.timer = 4 - help_state_us.timer;
        } else if (help_state_us.timer >= 4) {
            voice = D_L01_001DFD40_00418478[help_state_us.index].voice;
            if (voice == -1) {
                goto no_wait;
            }
            if (HELP_VOICES[voice] == 0 || voice == sound_stream_state_us.channels[2].track - 7000 || voice == sound_stream_state_us.channels[1].track - 7000
                || ((Settings *)display_is_50hz_us)->help.b == 0) {
                /* its line is still playing */
                if (D_L01_001DFD40_00418478[help_state_us.index].voice != -1
                    && HELP_VOICES[D_L01_001DFD40_00418478[help_state_us.index].voice] != 0
                    && !(sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track >= 7000)
                    && ((Settings *)display_is_50hz_us)->help.b != 0) {
                    break;
                }
            no_wait:
                if (((Settings *)display_is_50hz_us)->help.b != 0) {
                    voice = D_L01_001DFD40_00418478[help_state_us.index].voice;
                    if (voice == sound_stream_state_us.channels[2].track - 7000 || voice == sound_stream_state_us.channels[1].track - 7000) {
                        stream_voice_play_preloaded_us();
                    }
                }
                help_state_us.state = 5;
                help_state_us.timer = 0;
            } else {
                help_state_us.timer = 0;
                help_state_us.state = 5;
            }
        }
        break;
    case 5:
        /* shown: close after its time (or its line), or on Triangle */
        message_slot_show(0, 16, 0, 1, 0, 0, 0);
        if ((help_state_us.timer >= help_state_us.shown
             && !(D_L01_001DFD40_00418478[help_state_us.index].voice != -1
                  && HELP_VOICES[D_L01_001DFD40_00418478[help_state_us.index].voice] != 0
                  && ((Settings *)display_is_50hz_us)->help.b != 0))
            || (((Settings *)display_is_50hz_us)->help.b != 0
                && (voice = D_L01_001DFD40_00418478[help_state_us.index].voice) != -1 && HELP_VOICES[voice] != 0
                && voice != sound_stream_state_us.channels[2].track - 7000 && voice != sound_stream_state_us.channels[1].track - 7000)
            || (hero_pad_us->pressed & 0x10)) {
            if (help_slots_us[help_state_us.slot].count <= 0xFFFE) {
                help_slots_us[help_state_us.slot].count++;
            }
            {
                s32 t = play_time_ticks_us;
                if (help_slots_us[help_state_us.slot].time < t) {
                    help_slots_us[help_state_us.slot].time = t;
                }
            }
            help_slots_us[help_state_us.slot].mask = help_slots_us[help_state_us.slot].mask | (1 << level_current_us) | 0x80000000;
            help_state_us.state = 6;
            help_state_us.timer = 0;
        }
        break;
    case 6:
        if (((Settings *)display_is_50hz_us)->help.h == 0 || help_state_us.timer >= 4
            || (hero_pad_us->pressed & 0x10)) {
            help_state_us.state = 7;
            help_state_us.timer = 0;
        }
        break;
    case 7:
        /* closing: stop its line */
        message_slot_show(0, 16, 0, 1, 0, 0, 0);
        if (D_L01_001DFD40_00418478[help_state_us.index].voice == sound_stream_state_us.channels[2].track - 7000
            || D_L01_001DFD40_00418478[help_state_us.index].voice == sound_stream_state_us.channels[1].track - 7000) {
            if (sound_stream_state_us.channels[1].state != 6 && sound_stream_state_us.channels[1].state != 7) {
                sound_stream_state_us.channels[1].state = 5;
            }
            if (sound_stream_state_us.channels[2].state != 6 && sound_stream_state_us.channels[2].state != 7) {
                sound_stream_state_us.channels[2].state = 5;
            }
        }
        if (help_state_us.timer >= 8) {
            if (help_state_us.hold != 0) {
                help_state_us.state = 8;
            } else {
                help_state_us.state = 0;
#ifdef VERSION_ASIA
                help_state_us.unk_44 = 0;
                help_state_us.unk_48 = 0;
#endif
                help_state_us.index = -1;
            }
            help_state_us.timer = 0;
        }
        break;
    }
}
/* localdecomp:end func_L01_00418478 */
