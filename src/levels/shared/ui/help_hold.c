#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/variants/levels/shared/ui/help_hold.h"

/* localdecomp:start func_L01_0041A910 */
extern s32 text_get(s32);
extern s32 text_id_resolve_alternate();
/* Returns the level text (text_get) for the number that `text_id_resolve_alternate` gives. */
void func_L01_0041A910(void) {
    text_get(text_id_resolve_alternate());
}
/* localdecomp:end func_L01_0041A910 */

/* localdecomp:start func_L01_0041A938 */
typedef struct {
    s32 state;
    u8 pad4[0x34];
    s16 hold;
    u8 pad3A[2];
    s32 w3C;
} HelpHoldState;
extern HelpHoldState help_state_0041A938;
extern void dismiss_help(void);
/* Puts the help system on hold: dismisses the current message and, if none is up, moves to the
   waiting state (8). Does nothing if already on hold. */
void help_hold(void) {
    if (help_state_0041A938.hold == 0) {
        help_state_0041A938.hold = 1;
        help_state_0041A938.w3C = 50;
        dismiss_help();
        if (help_state_0041A938.state == 0) {
            help_state_0041A938.state = 8;
        }
    }
}
/* localdecomp:end func_L01_0041A938 */

/* localdecomp:start func_L01_0041A990 */
extern s16 help_hold_flag[];

/* Releases the help system's hold set by `help_hold`. */
void help_release(void) {
    help_hold_flag[0] = 0;
}
/* localdecomp:end func_L01_0041A990 */

/* localdecomp:start func_L01_0041A9A0 */
typedef struct {
    s32 state;        /* 0x00: 1 while open */
    s32 timer;        /* 0x04 */
    s32 half_width;   /* 0x08 */
    s32 half_height;  /* 0x0C */
    s32 x10;          /* 0x10 */
    s32 top;          /* 0x14 */
    s32 open_frames;  /* 0x18 */
    s32 close_frames; /* 0x1C */
    s32 index;        /* 0x20: row in the help table */
    s32 request;      /* 0x24: text asked for, or -1 */
    s32 slot;         /* 0x28: its `help_slots` record */
    u8 pad2C[4];
    s32 ready;        /* 0x30 */
    s32 wait;         /* 0x34 */
    s16 hold;         /* 0x38 */
    s16 opened;       /* 0x3A */
    u8 cue[0xC];      /* 0x3C */
    s32 shown;        /* 0x48: frames the text shows */
} Help_0041A9A0;
typedef struct {
    s16 f0;
    u16 f2;
    s16 f4, f6, f8, fA;
    u16 width;        /* 0x0C */
    u16 height;       /* 0x0E */
    s16 f10;
    u16 flags;        /* 0x12 */
    s16 f14, f16, f18, f1A;
} HelpTextBox;
typedef struct {
    char *text;
    s32 id;
    s32 voice;
    s16 next;
    u8 padE[2];
} HelpRow_0041A9A0;
extern Help_0041A9A0 help_state;
extern HelpRow_0041A9A0 *help_table;
extern s32 display_is_50hz[];
extern s32 font_current_glyphs;
extern s32 screen_height;
__asm__(".extern D_L01_001D67E0, 8");
extern s32 help_box_top_by_language[2];
extern void level_sound_play(s32, s32, s32);
extern void font_set_window_forward(HelpTextBox *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font_select(s32);
extern long fx_tex0(s32);
extern void text_box_draw_scaled(HelpTextBox *, unsigned long, char *, s32, long, s32, unsigned long, f32);
extern s32 libc_strlen(char *);

/* help_open: opens a help message: its box 60 lines above the screen's bottom, drawn in
   (255, 204, 102). */
void help_open(void) {
    Help_0041A9A0 *help = &help_state;
    HelpTextBox box;
    char *text;
    s32 bottom;
    s32 depth;
    s32 top;
    s32 reach;
    u8 *settings = (u8 *)display_is_50hz; /* +0: language, +4: help sound on */

    help->state = 1;
    help->timer = 0;
    if (*(u16 *)(settings + 4) != 0) {
        /* the help sound */
        level_sound_play(0, 1, 0);
    }
    text = help_table[help->index].text;
    depth = 0x100;
    font_set_window_forward(&box, 0xF0, 0x1E0, 0x2C, 0x1D4, depth, 0x168, 0x10, 7);
    box.flags |= 0x20;
    box.f18 = 2;
    box.f1A = 2;
    font_select(1);
    /* RGBA (255, 204, 102, 0x80) */
    text_box_draw_scaled(&box, 0x8066CCFF, text, -1, fx_tex0(1), font_current_glyphs, 0x80000000, 1.0f);
    help->half_width = ((s16)box.width >> 1) + 10;
    help->half_height = ((s16)box.height >> 1) + 5;
    help->x10 = depth;
    help->top = help_box_top_by_language[display_is_50hz[0]]; /* per language */
    help->open_frames = 8;
    help->close_frames = 8;
    help->shown = 0;
    /* shown for 7 frames a character */
    if (text != 0) {
        help->shown = libc_strlen(text) * 7;
    }
    /* 60 lines above the screen's bottom, and at least 12 from it */
    bottom = screen_height;
    top = bottom - 60;
    help->top = top;
    if (top + help->half_height > bottom - 12) {
        reach = help->half_height + 12;
        help->top = bottom - reach;
    }
}
/* localdecomp:end func_L01_0041A9A0 */

/* localdecomp:start func_L01_0041AB50 */
extern void help_open(void);
extern void help_history_add(u16 id);

typedef struct {
    u16 count;        /* times shown */
    u8 p2[2];
    u32 time;         /* when last closed */
    u32 flags;        /* 0x80000000 | a bit per `level_current` */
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
extern HelpShownRecord help_slots[];
extern HelpVoiceStream sound_stream_state;
extern HelpPad *hero_pad;
extern s32 level_current;
extern s32 play_time_ticks;
extern s32 game_mode_current;
extern s32 *help_seen_table(void);
extern s32 text_find(s32);
extern s32 timer_tick(void *);
extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);

/* help_update: runs the help message: shown for its length x 7 frames after opening over 8,
   then closed over 8; Triangle skips to its closing. Voiced ones wait for their line. */
void help_update(void)
{
    s32 *loaded;
    s32 voice;

    if (help_state.ready == 0) {
        if (level_current >= 0) {
            help_state.ready = 1;
            help_state.wait = 100;
        } else {
            if (help_state.wait == 0 && (hero_pad->held & 0xF000)) {
                help_state.wait = 1;
            }
            if (help_state.wait != 0) {
                if (++help_state.wait >= 100) {
                    help_state.ready = 1;
                }
            }
        }
    }
    if ((game_mode_current != 0 && game_mode_current != 7) || help_state.ready == 0) {
        help_state.request = -1;
        help_state.state = 0;
        help_state.timer = 0;
        return;
    }
    help_state.timer++;
    loaded = help_seen_table();
    if (((Settings_0041AB50 *)display_is_50hz)->help.b == 0) {
        /* voice off: stop its line */
        if (help_table[help_state.index].voice == sound_stream_state.voice1 - 7000
            || help_table[help_state.index].voice == sound_stream_state.voice0 - 7000) {
            if ((u16)sound_stream_state.state0 != 6 && (u16)sound_stream_state.state0 != 7) {
                sound_stream_state.state0 = 5;
            }
            if ((u16)sound_stream_state.state1 != 6 && (u16)sound_stream_state.state1 != 7) {
                sound_stream_state.state1 = 5;
            }
        }
    }
    switch (help_state.state) {
    case 8:
        if (help_state.hold != 0) {
            break;
        }
        if (help_state.index >= 0) {
            if (help_state.opened == 0) {
                if (timer_tick(help_state.cue) == 0) {
                    break;
                }
                help_open();
                help_state.opened++;
                break;
            }
            if (help_slots[help_state.slot].count <= 0xFFFE) {
                help_slots[help_state.slot].count++;
            }
        }
        {
            s32 t = (play_time_ticks * 5 + 2) / 6;
            if (help_slots[help_state.slot].time < t) {
                help_slots[help_state.slot].time = t;
            }
        }
        help_slots[help_state.slot].flags = help_slots[help_state.slot].flags | (1 << level_current) | 0x80000000;
        help_state.index = -1;
        help_state.state = 0;
        help_state.opened = 0;
        break;
    case 0:
        /* a text was asked for: open it (or its follow-up once it has been seen) */
        if (help_state.request < 0) {
            break;
        }
        help_state.index = text_find(help_state.request);
        if (help_table[help_state.index].next >= 0 && help_slots[help_state.slot].count != 0) {
            help_state.index = text_find(help_table[help_state.index].next);
        }
        /* `help_history_add` takes a u16; retail passes the word unconverted */
        ((void (*)(s32))help_history_add)(help_state.request);
        help_state.request = -1;
        if (help_state.index >= 0) {
            help_open();
        }
        break;
    case 1:
    case 2:
        /* opening: start its line */
        if (((Settings_0041AB50 *)display_is_50hz)->help.b != 0) {
            s32 v = help_table[help_state.index].voice;
            if (v != -1 && loaded[v] != 0 && sound_stream_state.w6C == 0 && sound_stream_state.w24 == -1
                && sound_stream_state.w94 == 0) {
                stream_voice_request(v + 7000, 0);
            }
        }
        if (hero_pad->pressed & 0x10) {
            if (help_slots[help_state.slot].count <= 0xFFFE) {
                help_slots[help_state.slot].count++;
            }
            {
                s32 t = (play_time_ticks * 5 + 2) / 6;
                if (help_slots[help_state.slot].time < t) {
                    help_slots[help_state.slot].time = t;
                }
            }
            help_slots[help_state.slot].flags = help_slots[help_state.slot].flags | (1 << level_current) | 0x80000000;
            help_state.state = 7;
            help_state.timer = 0;
        } else if (help_state.timer > 0) {
            if ((sound_stream_state.state1 == 3 && sound_stream_state.voice1 >= 7000)
                || (voice = help_table[help_state.index].voice) == -1 || loaded[voice] == 0
                || (voice != sound_stream_state.voice1 - 7000 && voice != sound_stream_state.voice0 - 7000)) {
                help_state.state = 3;
                help_state.timer = 0;
            }
        }
        break;
    case 3:
        message_slot_show(0, 16, 0, 1, 0, 0, 0);
        if (hero_pad->pressed & 0x10) {
            if (help_slots[help_state.slot].count <= 0xFFFE) {
                help_slots[help_state.slot].count++;
            }
            {
                s32 t = (play_time_ticks * 5 + 2) / 6;
                if (help_slots[help_state.slot].time < t) {
                    help_slots[help_state.slot].time = t;
                }
            }
            help_slots[help_state.slot].flags = help_slots[help_state.slot].flags | (1 << level_current) | 0x80000000;
            help_state.state = 7;
            help_state.timer = 0;
        } else if (help_state.timer >= 8) {
            help_state.timer = 0;
            help_state.state = 4;
        }
        break;
    case 4:
        message_slot_show(0, 16, 0, 1, 0, 0, 0);
        if (hero_pad->pressed & 0x10) {
            if (help_slots[help_state.slot].count <= 0xFFFE) {
                help_slots[help_state.slot].count++;
            }
            {
                s32 t = (play_time_ticks * 5 + 2) / 6;
                if (help_slots[help_state.slot].time < t) {
                    help_slots[help_state.slot].time = t;
                }
            }
            help_slots[help_state.slot].flags = help_slots[help_state.slot].flags | (1 << level_current) | 0x80000000;
            help_state.state = 6;
            help_state.timer = 4 - help_state.timer;
        } else if (help_state.timer >= 4) {
            voice = help_table[help_state.index].voice;
            if (voice == -1) {
                goto no_wait;
            }
            if (loaded[voice] == 0 || voice == sound_stream_state.voice1 - 7000 || voice == sound_stream_state.voice0 - 7000
                || ((Settings_0041AB50 *)display_is_50hz)->help.b == 0) {
                /* its line is still playing */
                if (help_table[help_state.index].voice != -1
                    && loaded[help_table[help_state.index].voice] != 0
                    && !(sound_stream_state.state1 == 3 && sound_stream_state.voice1 >= 7000)
                    && ((Settings_0041AB50 *)display_is_50hz)->help.b != 0) {
                    break;
                }
            no_wait:
                if (((Settings_0041AB50 *)display_is_50hz)->help.b != 0) {
                    voice = help_table[help_state.index].voice;
                    if (voice == sound_stream_state.voice1 - 7000 || voice == sound_stream_state.voice0 - 7000) {
                        stream_voice_play_preloaded();
                    }
                }
                help_state.state = 5;
                help_state.timer = 0;
            } else {
                help_state.timer = 0;
                help_state.state = 5;
            }
        }
        break;
    case 5:
        /* shown: close after its time (or its line), or on Triangle */
        message_slot_show(0, 16, 0, 1, 0, 0, 0);
        if ((help_state.timer >= (help_state.shown * 5 + 2) / 6
             && !(help_table[help_state.index].voice != -1
                  && loaded[help_table[help_state.index].voice] != 0
                  && ((Settings_0041AB50 *)display_is_50hz)->help.b != 0))
            || (((Settings_0041AB50 *)display_is_50hz)->help.b != 0
                && (voice = help_table[help_state.index].voice) != -1 && loaded[voice] != 0
                && voice != sound_stream_state.voice1 - 7000 && voice != sound_stream_state.voice0 - 7000)
            || (hero_pad->pressed & 0x10)) {
            if (help_slots[help_state.slot].count <= 0xFFFE) {
                help_slots[help_state.slot].count++;
            }
            {
                s32 t = (play_time_ticks * 5 + 2) / 6;
                if (help_slots[help_state.slot].time < t) {
                    help_slots[help_state.slot].time = t;
                }
            }
            help_slots[help_state.slot].flags = help_slots[help_state.slot].flags | (1 << level_current) | 0x80000000;
            help_state.state = 6;
            help_state.timer = 0;
        }
        break;
    case 6:
        if (((Settings_0041AB50 *)display_is_50hz)->help.h == 0 || help_state.timer >= 4
            || (hero_pad->pressed & 0x10)) {
            help_state.state = 7;
            help_state.timer = 0;
        }
        break;
    case 7:
        /* closing: stop its line */
        message_slot_show(0, 16, 0, 1, 0, 0, 0);
        if (help_table[help_state.index].voice == sound_stream_state.voice1 - 7000
            || help_table[help_state.index].voice == sound_stream_state.voice0 - 7000) {
            if ((u16)sound_stream_state.state0 != 6 && (u16)sound_stream_state.state0 != 7) {
                sound_stream_state.state0 = 5;
            }
            if ((u16)sound_stream_state.state1 != 6 && (u16)sound_stream_state.state1 != 7) {
                sound_stream_state.state1 = 5;
            }
        }
        if (help_state.timer >= 8) {
            if (help_state.hold != 0) {
                help_state.state = 8;
            } else {
                help_state.state = 0;
                help_state.index = -1;
            }
            help_state.timer = 0;
        }
        break;
    }
}
/* localdecomp:end func_L01_0041AB50 */

/* localdecomp:start func_L01_0041B600 */
/* Empty; help_draw calls it where the help box is not drawn. */
void help_draw_box_hidden(void) {

}
/* localdecomp:end func_L01_0041B600 */

/* localdecomp:start func_L01_0041B608 */
typedef struct {
    u8 p0[4];
    u16 h4;
} SettingsH_0041B608;
typedef struct {
    u8 p0[5];
    u8 b5;
} SettingsB_0041B608;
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
    s32 request;      /* 0x24 */
    s32 slot;         /* 0x28 */
    u8 pad2C[4];
    s32 ready;        /* 0x30 */
    s32 wait;         /* 0x34 */
    s16 hold;         /* 0x38 */
    s16 opened;       /* 0x3A */
    s32 w3C;          /* 0x3C */
    s32 yoff;         /* 0x40 */
    s32 yoff_timer;   /* 0x44 */
    s32 shown;        /* 0x48 */
} HelpState;
typedef struct {
    char *text;
    s32 id;
    s32 voice;
    s16 next;
    s16 icon;
} HelpTableRow;

extern s32 D_L01_001D6520;
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void text_box_draw(HelpTextBox *, unsigned long, char *, s32, unsigned long, f32, f32);
extern void help_draw_box_hidden(void);

/* Draws the help message box for the current state: it grows while opening, shows the wrapped
   text (with an icon for a few texts) and shrinks while closing. Also counts down the box's
   temporary vertical offset. */
void func_L01_0041B608(void) {
    HelpTextBox box;

    ((HelpState *)&help_state)->yoff_timer--;
    if (((HelpState *)&help_state)->yoff_timer < 0) {
        ((HelpState *)&help_state)->yoff_timer = 0;
    }
    if (((HelpState *)&help_state)->yoff_timer == 0) {
        ((HelpState *)&help_state)->yoff = 0;
    }
    if (help_state.state == 0) {
        return;
    }
    if (help_state.ready == 0) {
        return;
    }
    if (((SettingsH_0041B608 *)display_is_50hz)->h4 == 0) {
        return;
    }
    switch (help_state.state) {
    case 1:
        if (((SettingsB_0041B608 *)display_is_50hz)->b5 != 0) {
            help_state.open_frames = 8;
            help_state.close_frames = 8;
            draw_rounded_box(help_state.top - help_state.close_frames + ((HelpState *)&help_state)->yoff,
                          help_state.top + help_state.close_frames + ((HelpState *)&help_state)->yoff,
                          help_state.x10 - help_state.open_frames,
                          help_state.x10 + help_state.open_frames, 0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_state.top - help_state.close_frames + ((HelpState *)&help_state)->yoff),
                              (f32)(help_state.top + help_state.close_frames + ((HelpState *)&help_state)->yoff),
                              (f32)(help_state.x10 - help_state.open_frames),
                              (f32)(help_state.x10 + help_state.open_frames));
        } else {
            help_draw_box_hidden();
        }
        break;
    case 2:
        help_draw_box_hidden();
        break;
    case 3:
        if (((SettingsB_0041B608 *)display_is_50hz)->b5 != 0) {
            s32 t = help_state.timer;
            if (t > 8) {
                t = 8;
            }
            if (t < 0) {
                t = 0;
            }
            help_state.open_frames = ((help_state.half_width - 0x20) * t) / 8 + 0x20;
            help_state.close_frames = ((help_state.half_height - 0x20) * t) / 8 + 0x20;
            draw_rounded_box(help_state.top - help_state.close_frames + ((HelpState *)&help_state)->yoff,
                          help_state.top + help_state.close_frames + ((HelpState *)&help_state)->yoff,
                          help_state.x10 - help_state.open_frames,
                          help_state.x10 + help_state.open_frames, 0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_state.top - help_state.close_frames + ((HelpState *)&help_state)->yoff),
                              (f32)(help_state.top + help_state.close_frames + ((HelpState *)&help_state)->yoff),
                              (f32)(help_state.x10 - help_state.open_frames),
                              (f32)(help_state.x10 + help_state.open_frames));
        } else {
            help_draw_box_hidden();
        }
        break;
    case 4:
    case 5:
    case 6:
        if (((SettingsB_0041B608 *)display_is_50hz)->b5 != 0) {
            s32 extra_height = 0;
            s32 has_icon = 0;
            s32 icon_height = 0x3D;
            char *text;
            switch (((HelpTableRow *)help_table)[help_state.index].icon) {
            case 0x1DC:
            case 0xB0E:
            case 0x150E:
            case 0x166A:
            case 0x1736:
                has_icon = 1;
                break;
            }
            if (has_icon != 0) {
                s32 border = 2;
                extra_height = 0xA;
                if (help_state.half_height + 0xA < border + 0x20) {
                    extra_height = (border + 0x20) - help_state.half_height;
                }
                help_state.half_width = 0xD4;
            }
            help_state.open_frames = help_state.half_width;
            help_state.close_frames = help_state.half_height;
            draw_rounded_box(help_state.top - help_state.half_height + ((HelpState *)&help_state)->yoff - extra_height,
                          help_state.top + help_state.half_height + ((HelpState *)&help_state)->yoff + extra_height,
                          help_state.x10 - help_state.half_width,
                          help_state.x10 + help_state.half_width,
                          0x60, 0x600E5092);
            hud_box_frame_draw(0x33, 0x332299DE,
                              (f32)(help_state.top - help_state.close_frames + ((HelpState *)&help_state)->yoff - extra_height),
                              (f32)(help_state.top + help_state.close_frames + ((HelpState *)&help_state)->yoff + extra_height),
                              (f32)(help_state.x10 - help_state.open_frames),
                              (f32)(help_state.x10 + help_state.open_frames));
            /* In multiplayer (`help_box_draw_mp`) the player count adjusts the text box
               coordinates for 2- and 4-player splitscreen; in single-player it is constant 1. */
            {
                s32 num_players = 1;
                s32 y0 = 0xF0;
                s32 y1 = 0x1E0;
                s32 x0 = 0x2C;
                s32 x1 = 0x1D4;
                s32 cx = 0x100;
                if (num_players == 2) {
                    y0 = 0;
                } else if (num_players == 4) {
                    y0 = 1;
                }
                text = help_table[help_state.index].text;
                if (((HelpTableRow *)help_table)[help_state.index].icon > 0) {
                    font_set_window_forward(&box, ((HelpState *)&help_state)->yoff + y0, ((HelpState *)&help_state)->yoff + y1,
                                  0x70, x1, 0x70, help_state.top + ((HelpState *)&help_state)->yoff, 0x10, 2);
                } else {
                    font_set_window_forward(&box, ((HelpState *)&help_state)->yoff + y0, ((HelpState *)&help_state)->yoff + y1,
                                  x0, x1, cx, help_state.top + ((HelpState *)&help_state)->yoff, 0x10, 3);
                }
            }
            box.f18 = 2;
            box.f1A = 2;
            box.flags |= 0x20;
            if (((HelpTableRow *)help_table)[help_state.index].icon > 0) {
                switch (((HelpTableRow *)help_table)[help_state.index].icon) {
                case 0x1DC:
                    fx_screen_rect_textured(0x32, help_state.top - (icon_height / 2) + ((HelpState *)&help_state)->yoff,
                                  0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, fx_tex0(0x5C));
                    break;
                case 0xB0E:
                    fx_screen_rect_textured(0x32, help_state.top - (icon_height / 2) + ((HelpState *)&help_state)->yoff,
                                  0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, fx_tex0(0x61));
                    break;
                case 0x150E:
                    fx_screen_rect_textured(0x32, help_state.top - (icon_height / 2) + ((HelpState *)&help_state)->yoff,
                                  0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, fx_tex0(0x5D));
                    break;
                case 0x166A:
                    fx_screen_rect_textured(0x32, help_state.top - (icon_height / 2) + ((HelpState *)&help_state)->yoff,
                                  0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, fx_tex0(0x62));
                    break;
                case 0x1736:
                    fx_screen_rect_textured(0x32, help_state.top - (icon_height / 2) + ((HelpState *)&help_state)->yoff,
                                  0x38, icon_height, 0, 0, 0x40, 0x40, (long)(s32)0x80808080, fx_tex0(0x5E));
                    break;
                default:
                    font_set_window_forward(&box, ((HelpState *)&help_state)->yoff + 0xF0, ((HelpState *)&help_state)->yoff + 0x1E0,
                                  0x2C, 0x1D4, 0x100, help_state.top + ((HelpState *)&help_state)->yoff, 0x10, 3);
                    box.f18 = 2;
                    box.f1A = 2;
                    box.flags |= 0x20;
                    break;
                }
            }
            if (help_state.state == 4) {
                D_L01_001D6520 = 1;
            } else {
                D_L01_001D6520 = 2;
            }
            font_select(1);
            text_box_draw(&box, 0x8066CCFFUL, text, -1, 0x80000000UL, 1.0f, 1.0f);
        } else {
            help_draw_box_hidden();
        }
        break;
    case 7:
        if (((SettingsB_0041B608 *)display_is_50hz)->b5 != 0) {
            s32 t = help_state.timer;
            s32 c, w, h;
            if (t > 8) {
                t = 8;
            }
            if (t < 0) {
                t = 0;
            }
            c = (8 - t) * 12;
            w = help_state.open_frames - ((help_state.open_frames - 8) * t) / 8;
            h = help_state.close_frames - ((help_state.close_frames - 8) * t) / 8;
            draw_rounded_box(help_state.top - h + ((HelpState *)&help_state)->yoff,
                          help_state.top + h + ((HelpState *)&help_state)->yoff,
                          help_state.x10 - w, help_state.x10 + w, c, 0x600E5092);
            hud_box_frame_draw(c, 0x332299DE,
                              (f32)(help_state.top - h + ((HelpState *)&help_state)->yoff),
                              (f32)(help_state.top + h + ((HelpState *)&help_state)->yoff),
                              (f32)(help_state.x10 - w),
                              (f32)(help_state.x10 + w));
        } else {
            help_draw_box_hidden();
        }
        break;
    }
}
/* localdecomp:end func_L01_0041B608 */

LINKER_REMNANT("asm/levels", func_L01_0041BD40);

/* localdecomp:start func_L01_0041BD48 */
extern s32 help_history_count;
extern u16 help_history[];

/* Moves a help text number to the end of the list of recent messages (`help_history`), removing its
   earlier entry if there is one. */
void help_history_add(u16 text) {
    s32 i;

    for (i = 0; help_history[i] != text && i < help_history_count; i++) {
    }
    if (i < help_history_count) {
        for (; i < help_history_count - 1; i++) {
            help_history[i] = help_history[i + 1];
        }
        help_history[i] = 0;
        help_history_count--;
    }
    help_history[help_history_count++] = text;
}
/* localdecomp:end func_L01_0041BD48 */

LINKER_REMNANT("asm/levels", func_L01_0041BE18);

/* localdecomp:start func_L01_0041BE20 */
/* Does nothing. */
void func_L01_0041BE20(void) {

}
/* localdecomp:end func_L01_0041BE20 */

/* localdecomp:start func_L01_0041BE28 */
extern u8 help_queue_count;
extern u8 help_queue_start;
extern s16 help_queue_texts;
extern s16 help_queue_slots;
/* Queues a help message (text and help slot) in a 9-entry ring to show later; ignored if the
   ring is full or already holds the text. */
void help_queue_add(s32 text,s32 slot)
{
 s32 i;
 if(help_queue_count<9){
  for(i=help_queue_count-1;i>=0;i--){
   if((&help_queue_texts)[(help_queue_start+i)%9]==text)return;
  }
  (&help_queue_texts)[(help_queue_start+help_queue_count)%9]=text;
  (&help_queue_slots)[(help_queue_start+help_queue_count)%9]=slot;
  help_queue_count++;
 }
}
/* localdecomp:end func_L01_0041BE28 */

/* localdecomp:start func_L01_0041BF08 */
extern u8 help_queue_count;
extern u8 help_queue_start;
extern s16 help_queue_slots;
extern s16 help_queue_texts;
extern s32 help_show(s32 a0, s32 a1);
/* Tries to show the oldest queued help message and removes it from the ring once help_show
   accepts it. */
void help_queue_update(void) {
    if (help_queue_count != 0) {
        if (help_show((&help_queue_texts)[help_queue_start], (&help_queue_slots)[help_queue_start]) != 0) {
            help_queue_count = help_queue_count - 1;
            help_queue_start = (help_queue_start + 1) % 9;
        }
    }
}
/* localdecomp:end func_L01_0041BF08 */
