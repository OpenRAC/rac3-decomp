#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0041AB50 (src/levels/shared/L01_0041A910.c) */
typedef struct {
    s32 state;        
    s32 timer;        
    s32 half_width;   
    s32 half_height;  
    s32 x10;          
    s32 top;          
    s32 open_frames;  
    s32 close_frames; 
    s32 index;        
    s32 request;      
    s32 slot;         
    u8 pad2C[4];
    s32 ready;        
    s32 wait;         
    s16 hold;         
    s16 opened;       
    u8 cue[0xC];      
    s32 shown;        
} Help_0041A9A0;
typedef struct {
    char *text;
    s32 id;
    s32 voice;
    s16 next;
    u8 padE[2];
} HelpRow_0041A9A0;
extern Help_0041A9A0 help_state_us;
extern HelpRow_0041A9A0 *D_L01_001DFD40_00418478;
extern s32 display_is_50hz_us[];

/* localdecomp:start func_L01_00418478 */
extern void help_open(void);
extern void help_history_add(u16 id);

typedef struct {
    u16 count;        /* times shown */
    u8 p2[2];
    u32 time;         /* when last closed */
    u32 flags;        /* 0x80000000 | a bit per `level_current_us` */
} HelpShownRecord;
typedef struct {
    u8 p0[0x24];
    s32 w24;
    u8 p28[0x44];
    s32 w6C;
    s16 voice0;       /* 0x70: 7000 + the line playing */
    u8 p72[4];
    s16 state0;       /* 0x76 */
    u8 p78[0x1C];
    s32 w94;
    s16 voice1;       /* 0x98 */
    u8 p9A[4];
    s16 state1;       /* 0x9E: 3 once it has played */
} HelpVoiceStream;
typedef struct {
    u8 p0[4];
    union {
        u8 b;
        u16 h;
    } help;           /* 0x04: help voice on */
    u8 p6[0x1A];
} Settings_0041AB50;
typedef struct {
    u8 p0[0x1A0];
    u32 held;
    u32 pressed;      /* 0x1A4: 0x10 Triangle */
} HelpPad;
extern HelpShownRecord help_slots_us[];
extern HelpVoiceStream sound_stream_state_us;
extern HelpPad *hero_pad_us;
extern s32 level_current_us;
extern s32 play_time_ticks_us;
extern s32 D_L01_001D6694_00418478;
typedef struct {
    u8 pad0[0x2648];
    s32 loaded[1];    /* 0x2648: per voice, non-zero once its line is loaded */
} Voices_0041AB50;
extern Voices_0041AB50 disc_toc_us;
extern s32 func_0037DF28(s32);
extern s32 func_00388398(void *);
extern void func_0039DAE0(s32, s32);
extern void func_0039C710(void);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);

/* help_update: runs the help message: shown for its length x 7 frames after opening over 8,
   then closed over 8; Triangle skips to its closing. Voiced ones wait for their line. */
void help_update_us(void)
{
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
    if (((Settings_0041AB50 *)display_is_50hz_us)->help.b == 0) {
        /* voice off: stop its line */
        if (D_L01_001DFD40_00418478[help_state_us.index].voice == sound_stream_state_us.voice1 - 7000
            || D_L01_001DFD40_00418478[help_state_us.index].voice == sound_stream_state_us.voice0 - 7000) {
            if ((u16)sound_stream_state_us.state0 != 6 && (u16)sound_stream_state_us.state0 != 7) {
                sound_stream_state_us.state0 = 5;
            }
            if ((u16)sound_stream_state_us.state1 != 6 && (u16)sound_stream_state_us.state1 != 7) {
                sound_stream_state_us.state1 = 5;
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
                if (func_00388398(help_state_us.cue) == 0) {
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
        help_slots_us[help_state_us.slot].flags = help_slots_us[help_state_us.slot].flags | (1 << level_current_us) | 0x80000000;
        help_state_us.index = -1;
        help_state_us.state = 0;
        help_state_us.opened = 0;
        break;
    case 0:
        /* a text was asked for: open it (or its follow-up once it has been seen) */
        if (help_state_us.request < 0) {
            break;
        }
        help_state_us.index = func_0037DF28(help_state_us.request);
        if (D_L01_001DFD40_00418478[help_state_us.index].next >= 0 && help_slots_us[help_state_us.slot].count != 0) {
            help_state_us.index = func_0037DF28(D_L01_001DFD40_00418478[help_state_us.index].next);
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
        if (((Settings_0041AB50 *)display_is_50hz_us)->help.b != 0) {
            s32 v = D_L01_001DFD40_00418478[help_state_us.index].voice;
            if (v != -1 && disc_toc_us.loaded[v] != 0 && sound_stream_state_us.w6C == 0 && sound_stream_state_us.w24 == -1
                && sound_stream_state_us.w94 == 0) {
                func_0039DAE0(v + 7000, 0);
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
            help_slots_us[help_state_us.slot].flags = help_slots_us[help_state_us.slot].flags | (1 << level_current_us) | 0x80000000;
            help_state_us.state = 7;
            help_state_us.timer = 0;
        } else if (help_state_us.timer > 0) {
            if ((sound_stream_state_us.state1 == 3 && sound_stream_state_us.voice1 >= 7000)
                || (voice = D_L01_001DFD40_00418478[help_state_us.index].voice) == -1 || disc_toc_us.loaded[voice] == 0
                || (voice != sound_stream_state_us.voice1 - 7000 && voice != sound_stream_state_us.voice0 - 7000)) {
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
            help_slots_us[help_state_us.slot].flags = help_slots_us[help_state_us.slot].flags | (1 << level_current_us) | 0x80000000;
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
            help_slots_us[help_state_us.slot].flags = help_slots_us[help_state_us.slot].flags | (1 << level_current_us) | 0x80000000;
            help_state_us.state = 6;
            help_state_us.timer = 4 - help_state_us.timer;
        } else if (help_state_us.timer >= 4) {
            voice = D_L01_001DFD40_00418478[help_state_us.index].voice;
            if (voice == -1) {
                goto no_wait;
            }
            if (disc_toc_us.loaded[voice] == 0 || voice == sound_stream_state_us.voice1 - 7000 || voice == sound_stream_state_us.voice0 - 7000
                || ((Settings_0041AB50 *)display_is_50hz_us)->help.b == 0) {
                /* its line is still playing */
                if (D_L01_001DFD40_00418478[help_state_us.index].voice != -1
                    && disc_toc_us.loaded[D_L01_001DFD40_00418478[help_state_us.index].voice] != 0
                    && !(sound_stream_state_us.state1 == 3 && sound_stream_state_us.voice1 >= 7000)
                    && ((Settings_0041AB50 *)display_is_50hz_us)->help.b != 0) {
                    break;
                }
            no_wait:
                if (((Settings_0041AB50 *)display_is_50hz_us)->help.b != 0) {
                    voice = D_L01_001DFD40_00418478[help_state_us.index].voice;
                    if (voice == sound_stream_state_us.voice1 - 7000 || voice == sound_stream_state_us.voice0 - 7000) {
                        func_0039C710();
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
                  && disc_toc_us.loaded[D_L01_001DFD40_00418478[help_state_us.index].voice] != 0
                  && ((Settings_0041AB50 *)display_is_50hz_us)->help.b != 0))
            || (((Settings_0041AB50 *)display_is_50hz_us)->help.b != 0
                && (voice = D_L01_001DFD40_00418478[help_state_us.index].voice) != -1 && disc_toc_us.loaded[voice] != 0
                && voice != sound_stream_state_us.voice1 - 7000 && voice != sound_stream_state_us.voice0 - 7000)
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
            help_slots_us[help_state_us.slot].flags = help_slots_us[help_state_us.slot].flags | (1 << level_current_us) | 0x80000000;
            help_state_us.state = 6;
            help_state_us.timer = 0;
        }
        break;
    case 6:
        if (((Settings_0041AB50 *)display_is_50hz_us)->help.h == 0 || help_state_us.timer >= 4
            || (hero_pad_us->pressed & 0x10)) {
            help_state_us.state = 7;
            help_state_us.timer = 0;
        }
        break;
    case 7:
        /* closing: stop its line */
        message_slot_show(0, 16, 0, 1, 0, 0, 0);
        if (D_L01_001DFD40_00418478[help_state_us.index].voice == sound_stream_state_us.voice1 - 7000
            || D_L01_001DFD40_00418478[help_state_us.index].voice == sound_stream_state_us.voice0 - 7000) {
            if ((u16)sound_stream_state_us.state0 != 6 && (u16)sound_stream_state_us.state0 != 7) {
                sound_stream_state_us.state0 = 5;
            }
            if ((u16)sound_stream_state_us.state1 != 6 && (u16)sound_stream_state_us.state1 != 7) {
                sound_stream_state_us.state1 = 5;
            }
        }
        if (help_state_us.timer >= 8) {
            if (help_state_us.hold != 0) {
                help_state_us.state = 8;
            } else {
                help_state_us.state = 0;
                help_state_us.index = -1;
            }
            help_state_us.timer = 0;
        }
        break;
    }
}
/* localdecomp:end func_L01_00418478 */
