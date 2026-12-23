#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/option_toggle_widescreen.h"

typedef struct {
    s32 pad[3];
    s32 val;
} S_48DA70;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6EC0 - 0x4958];
    u8 fX[1];
} PauseImageToc;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} E_002EB338;
typedef struct {
    s32 w0;
    u8 b4;
    u8 pad5[3];
    void (*fn)(void);
    s32 wC;
} PauseMenuRow;
typedef struct {
    u8 pad0[0x1C4];
    s32 w1C4;
} MenuPadButtons;
typedef struct O_490778 O_490778;
typedef struct {
    u8 pad0[12];
    void (*fn)(O_490778 *);
} V_490778;
struct O_490778 {
    u8 pad0[4];
    V_490778 *vt;
};

/* localdecomp:start func_L01_00491290 */
extern u8 display_is_50hz[];
extern s32 level_sound_play(s32, s32, s32);
extern s32 snd_queue_command_0b(s32);
/* Options row handler: on left, right or Cross toggles the setting at +8 and sends its new value
   to the sound server (probably stereo or mono). */
void option_toggle_sound_mode(s32 buttons) {
    if (buttons & 0xA040) {
        s32 *settings;
        level_sound_play(4, 0, 0);
        settings = (s32 *)display_is_50hz;
        settings[2] = settings[2] == 0;
        snd_queue_command_0b(settings[2] ^ 1);
    }
}
/* localdecomp:end func_L01_00491290 */

/* localdecomp:start func_L01_004912D8 */
extern u8 display_is_50hz[];
extern s32 level_sound_play(s32, s32, s32);
/* Options row handler: on left, right or Cross flips the settings byte at +6. */
void func_L01_004912D8(s32 buttons) {
    if (buttons & 0xA040) {
        u8 *settings = display_is_50hz;
        settings[6] = settings[6] == 0;
        level_sound_play(4, 0, 0);
    }
}
/* localdecomp:end func_L01_004912D8 */

/* localdecomp:start func_L01_00491318 */
extern u8 display_is_50hz[];
extern s32 level_sound_play(s32 a0, s32 a1, s32 a2);
/* Options slider handler: left and right lower or raise the setting at +0xC by 30, held within 0
   to 1024 (probably a volume). */
void func_L01_00491318(s32 buttons) {
    s32 level;
    if (buttons & 0x8000) {
        S_48DA70 *settings = &(*(S_48DA70 *)&display_is_50hz);
        level = settings->val - 30;
        settings->val = (level < 0) ? 0 : level;
    } else if (buttons & 0x2000) {
        S_48DA70 *settings = &(*(S_48DA70 *)&display_is_50hz);
        level = settings->val + 30;
        settings->val = (level > 1024) ? 1024 : level;
    }
    level_sound_play(3, 0, 0);
}
/* localdecomp:end func_L01_00491318 */

/* localdecomp:start func_L01_00491390 */
typedef struct {
    s32 pad[4];
    s32 val;
} S_491390;
extern u8 display_is_50hz[];
extern s32 level_sound_play(s32 a0, s32 a1, s32 a2);
/* Options slider handler: left and right lower or raise the setting at +0x10 by 30, held within
   0 to 1024 (probably a volume). */
void func_L01_00491390(s32 buttons) {
    s32 level;
    if (buttons & 0x8000) {
        S_491390 *settings = &(*(S_491390 *)&display_is_50hz);
        level = settings->val - 30;
        settings->val = (level < 0) ? 0 : level;
    } else if (buttons & 0x2000) {
        S_491390 *settings = &(*(S_491390 *)&display_is_50hz);
        level = settings->val + 30;
        settings->val = (level > 1024) ? 1024 : level;
    }
    level_sound_play(3, 0, 0);
}
/* localdecomp:end func_L01_00491390 */

/* localdecomp:start func_L01_00491408 */
extern u8 display_is_50hz[];
extern s32 level_sound_play(s32, s32, s32);
/* Options row handler: on left, right or Cross flips the settings byte at +5. */
void func_L01_00491408(s32 buttons) {
    if (buttons & 0xA040) {
        u8 *settings;
        level_sound_play(4, 0, 0);
        settings = display_is_50hz;
        settings[5] = settings[5] == 0;
    }
}
/* localdecomp:end func_L01_00491408 */

/* localdecomp:start func_L01_00491448 */
extern u8 display_is_50hz[];
extern s32 level_sound_play(s32, s32, s32);
/* Options row handler: on left, right or Cross flips the settings byte at +4. */
void func_L01_00491448(s32 buttons) {
    if (buttons & 0xA040) {
        u8 *settings;
        level_sound_play(4, 0, 0);
        settings = display_is_50hz;
        settings[4] = settings[4] == 0;
    }
}
/* localdecomp:end func_L01_00491448 */

/* localdecomp:start func_L01_00491488 */
extern u8 display_is_50hz[];
extern s32 level_sound_play(s32, s32, s32);
extern void view_projection_setup(void);
/* Options row handler: on left, right or Cross toggles the widescreen setting and recomputes the
   view projection. */
void option_toggle_widescreen(s32 buttons) {
    if (buttons & 0xA040) {
        u8 *settings;
        level_sound_play(3, 0, 0);
        settings = display_is_50hz;
        settings[173] = settings[173] == 0;
        view_projection_setup();
    }
}
/* localdecomp:end func_L01_00491488 */

/* localdecomp:start func_L01_004914D0 */
extern void pause_options_start(void);
extern void pause_options_stop(void);
extern void pause_options_update(s32);
extern void pause_options_pre_draw(void);
extern void pause_options_post_draw(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 pause_options_screen_ready_0;
extern s32 pause_options_screen_ready_1;
extern s32 pause_options_screen_ready_2;
extern s32 pause_options_screen_ready_3;
extern s32 pause_options_screen_context_0[2];
extern s32 pause_options_screen_context_1[2];
extern s32 pause_options_screen_context_2[2];
extern s32 pause_options_screen_context_3[2];
extern PauseOptionsScreenTable pause_options_screens[];
/* Returns the pause options menu's screen record for a GUI context (0 to 3), constructing all
   four on first use. */
s32 pause_options_menu_get(s32 context) {
    PauseOptionsScreenTable screens;
    if (pause_options_screen_ready_0 == 0) {
        gui_screen_init(pause_options_screen_context_0, (s32)pause_options_start, (s32)pause_options_stop, (s32)pause_options_update, (s32)pause_options_pre_draw, (s32)pause_options_post_draw);
        pause_options_screen_ready_0 = 1;
    }
    if (pause_options_screen_ready_1 == 0) {
        gui_screen_init(pause_options_screen_context_1, (s32)pause_options_start, (s32)pause_options_stop, (s32)pause_options_update, (s32)pause_options_pre_draw, (s32)pause_options_post_draw);
        pause_options_screen_ready_1 = 1;
    }
    if (pause_options_screen_ready_2 == 0) {
        gui_screen_init(pause_options_screen_context_2, (s32)pause_options_start, (s32)pause_options_stop, (s32)pause_options_update, (s32)pause_options_pre_draw, (s32)pause_options_post_draw);
        pause_options_screen_ready_2 = 1;
    }
    if (pause_options_screen_ready_3 == 0) {
        gui_screen_init(pause_options_screen_context_3, (s32)pause_options_start, (s32)pause_options_stop, (s32)pause_options_update, (s32)pause_options_pre_draw, (s32)pause_options_post_draw);
        pause_options_screen_ready_3 = 1;
    }
    screens = pause_options_screens[0];
    return *(s32 *)(screens.b + (context << 2));
}
/* localdecomp:end func_L01_004914D0 */
