#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct { int a, b, c; } T;

/* declared by functions of L39_0067A788.c, which this file was cut from */
void font_get_line_metrics_forward_level(s32);

/* declared by functions of L39_0067AB38.c, which this file was cut from */
extern s32 mp_dnas_screen_state;
extern s32 mp_menu_scene_saved_priority;
extern int mp_get_thread_id(void);
extern int mp_change_thread_priority(int arg0, int arg1);
extern void dnas_shutdown(void);

/* localdecomp:start func_L39_0067ABC8 */
typedef struct { s32 type; s32 code; s32 c; s32 d; } MpDnasStatus;
typedef struct { u8 pad[0x1C4]; s32 pad_held; } MpDnasScreenPad;
typedef struct { s32 a; void *b; s32 c; void *d; s32 e; } DnasInitConfig;
typedef struct { s32 a; s32 b; } DnasInitTimeout;
typedef struct { s32 status; void (*func)(void); void *stack; s32 size; void *gp; s32 prio; } MpThreadParams;

extern s32 mp_pending_game_mode;
extern u8 mp_menu_transition_pending;
extern f32 mp_menu_transition_time;
extern s32 mp_menu_fade_colour;
extern s32 mp_dnas_screen_next_state;
extern MpDnasStatus mp_dnas_status __attribute__((section(".sdata")));
extern MpDnasStatus mp_dnas_last_status __attribute__((section(".sdata")));
extern s32 mp_dnas_error_code;
extern void *mp_dnas_proxy_host;
extern s32 mp_dnas_name_wait_frames;
typedef struct { s32 magic; void *a; void *b; } DnasAuthRequest;
extern DnasAuthRequest mp_dnas_auth_request __attribute__((section(".sdata")));
extern u8 D_L39_00240510[0x20] __attribute__((section(".sdata")));
extern s32 D_L39_00240530[8] __attribute__((section(".sdata")));
extern MpDnasScreenPad *mp_active_pad;
extern s32 mp_menu_entry_mode;
extern u8 mp_dnas_error_record[];
extern u8 mp_dnas_name_thread_stack[];
extern u8 mp_net_status_message_language5[] __attribute__((aligned(8)));
extern u8 mp_dnas_wait_format[];
extern u8 mp_dnas_init_data[];
extern u8 mp_clan_join_empty_text[] __attribute__((section(".sdata")));
extern u8 mp_menu_language_index __attribute__((section(".data")));
extern u8 mp_login_name __attribute__((section(".data")));
extern u16 mp_dnas_proxy_port;
__asm__(".extern D_L39_0024D040, 0");
extern u8 mp_net_status_message[] __attribute__((section(".sdata"), aligned(8)));
__asm__(".extern D_L39_0024D080, 0");
extern u8 mp_dnas_wait_message[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00246748, 4");
__asm__(".extern D_L39_00246754, 4");
extern s32 mp_dnas_init_id;
extern u8 mp_dnas_use_proxy;
extern s32 mp_dnas_name_thread_id;

extern void approach_float(f32 *, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
s32 gui_element_set_colour(s32, s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern s32 net_start_session(void);
extern void *mp_memset(void *, s32, s32);
extern s32 dnas_init(void *, s32, s32, s32, void *);
extern s32 dnas_proxy(s32, void *, u16);
extern s32 dnas_get_proxy(s32 *, void *, s32, u16 *);
extern s32 dnas_auth(void *);
extern s32 dnas_status(void *);
extern s32 mp_memcmp(void *, void *, s32);
extern void mp_dnas_error_text(void *, void *);
extern s32 level_sound_play_mp(s32, s32, void *);
extern s32 dnas_abort(void);
extern s32 text_get(s32);
extern void ez_net_ctl_get_status(void *, void *, s32);
extern void *memcpy(void *, const void *, unsigned int);
extern int mp_net_timer_elapsed(void);
extern s32 mp_create_thread(void *);
extern s32 thread_start_clean(s32, s32);
extern void level_hook_clear(s32);
extern void mp_delay_thread_us(s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern s32 func_L01_00518670(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_text(s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
void gui_sources_update(void);
extern void memcard_l39_update(void);
void mp_dnas_resolve_hosts_thread(void);
extern s32 mp_net_timer_start(void);
extern void *mp_strcpy(void *, void *);
void ascii_to_charset_inplace(u8 *);

/* Per-frame update of the DNAS authentication screen (Sony's online sign-on check) in the scene
   built by mp_menu_scene_setup. It first fades the background, then steps a state machine on
   `mp_dnas_screen_state`: 0 starts DNAS, 1 sets the proxy, 2 begins the authentication, 3 waits for it
   (triangle aborts), 4 shows an error until a button is pressed, 5 waits for the abort, 6 and 7
   take the network down and wait, 8 builds the error text, 9 and 10 start a thread
   (`mp_dnas_resolve_hosts_thread`) after success and wait for it for up to 3600 frames, and 11 to 13 leave
   the screen (13 is success). The rest of the function lays out the on-screen text for the
   current state. */
void mp_dnas_screen_update(void) {
    s32 tint;
    s32 base_tint;
    s32 i;

    if (mp_pending_game_mode == -2) {
        if (mp_menu_transition_pending) {
            approach_float(&mp_menu_transition_time, 0.0f, 0.07792208f);
        } else {
            approach_float(&mp_menu_transition_time, 1.0f, 0.07792208f);
        }
        base_tint = mp_menu_fade_colour;
        tint = colour_lerp(base_tint & 0xFFFFFF, base_tint, mp_menu_transition_time);
        gui_element_set_colour(0x460001, tint);
        gui_element_set_colour(0x460002, tint);
        if (mp_menu_transition_pending) {
            if (mp_menu_transition_time == 0.0f) {
                if (mp_dnas_screen_state == 11 || mp_dnas_screen_state == 12) {
                    mp_menu_entry_mode = 0;
                    mp_pending_game_mode = -2;
                    game_mode_push_mp(12, 2, 0, 0, 0);
                } else if (mp_dnas_screen_state == 13) {
                    net_start_session();
                    mp_pending_game_mode = -2;
                    mp_menu_entry_mode = 1;
                    game_mode_push_mp(12, 2, 0, 0, 0);
                }
            }
            return;
        }
    }

    switch (mp_dnas_screen_state) {
    case 0: {
        DnasInitConfig init_params;
        DnasInitTimeout init_options;
        s32 result;
        {
        mp_memset(&mp_dnas_status, 0, 0x10);
        mp_memset(&mp_dnas_last_status, 0, 0x10);
        mp_memset(&init_params, 0, 0x14);
        init_params.a = 1;
        init_params.e = 0x10000;
        init_params.c = 8;
        init_params.d = mp_dnas_init_data;
        init_params.b = &mp_dnas_init_id;
        mp_memset(&init_options, 0, 8);
        init_options.a = 0x3C;
        init_options.b = 0x20;
        result = dnas_init(&init_params, 0x30, 0, 0, &init_options);
        if (result < 0) {
            mp_dnas_screen_state = 8;
            mp_dnas_error_code = result;
            mp_dnas_screen_next_state = 0;
            dnas_shutdown();
        } else if (mp_dnas_use_proxy) {
            mp_dnas_screen_state = 1;
        } else {
            mp_dnas_screen_state = 2;
        }
        }
        break;
    }
    case 1: {
        u8 buf[0x100];
        u16 len;
        s32 mode;
        s32 result;

        result = dnas_proxy(1, mp_dnas_proxy_host, mp_dnas_proxy_port);
        if (result < 0) {
            mp_dnas_screen_state = 8;
            mp_dnas_screen_next_state = 1;
            mp_dnas_error_code = result;
        } else {
            dnas_get_proxy(&mode, buf, 0x100, &len);
            mp_dnas_screen_state = 2;
        }
        break;
    }
    case 2: {
        s32 result;

        mp_dnas_auth_request.magic = 0x3C3360AB;
        mp_dnas_auth_request.a = D_L39_00240510;
        mp_dnas_auth_request.b = D_L39_00240530;
        D_L39_00240530[0] = 0;
        result = dnas_auth(&mp_dnas_auth_request);
        if (result < 0) {
            mp_dnas_screen_state = 8;
            mp_dnas_screen_next_state = 2;
            mp_dnas_error_code = result;
        } else {
            mp_dnas_screen_state = 3;
        }
        break;
    }
    case 3: {
        s32 result;
        s32 t;

        result = dnas_status(&mp_dnas_status);
        if (result < 0) {
            mp_dnas_screen_state = 8;
            mp_dnas_screen_next_state = 2;
            mp_dnas_error_code = result;
            break;
        }
        /* The DNAS status is only acted on when it differs from the last one seen. */
        if (mp_memcmp(&mp_dnas_last_status, &mp_dnas_status, 0x10)) {
            t = mp_dnas_status.type;
            if (t == 5) {
                mp_dnas_screen_state = 9;
                dnas_shutdown();
            } else if (t == 6 || t == 7) {
                mp_dnas_screen_state = 4;
                mp_dnas_screen_next_state = 2;
                mp_dnas_error_text(&mp_dnas_status, mp_dnas_error_record);
            }
        }
        mp_dnas_last_status = mp_dnas_status;
        if (mp_dnas_screen_state == 3 && (mp_active_pad->pad_held & 0x10)) {
            level_sound_play_mp(0x17, 0, 0);
            result = dnas_abort();
            if (result < 0) {
                mp_dnas_screen_state = 8;
                mp_dnas_screen_next_state = 2;
                mp_dnas_error_code = result;
            }
            mp_dnas_screen_state = 5;
        }
        break;
    }
    case 5: {
        s32 result;
        s32 t;

        result = dnas_status(&mp_dnas_status);
        if (result < 0) {
            mp_dnas_screen_state = 8;
            mp_dnas_screen_next_state = 2;
            mp_dnas_error_code = result;
            break;
        }
        if (mp_memcmp(&mp_dnas_last_status, &mp_dnas_status, 0x10)) {
            t = mp_dnas_status.type;
            if (t == 5) {
                mp_dnas_screen_state = 9;
                dnas_shutdown();
            } else if (t == 6 || t == 7) {
                mp_dnas_screen_state = 4;
                mp_dnas_screen_next_state = 2;
                mp_dnas_error_text(&mp_dnas_status, mp_dnas_error_record);
            } else if (t == 2) {
                mp_dnas_screen_state = 6;
                mp_dnas_screen_next_state = 11;
                dnas_shutdown();
            }
        }
        break;
    }
    case 8: {
        s32 result;

        result = mp_dnas_error_code;
        if (result >= -0x194 && result < -0x190) {
            mp_dnas_screen_state = 4;
            mp_dnas_screen_next_state = 2;
            mp_dnas_status.type = 6;
            mp_dnas_status.code = result;
            mp_dnas_error_text(&mp_dnas_status, mp_dnas_error_record);
        } else {
            mp_dnas_screen_state = 4;
            mp_dnas_screen_next_state = 4;
            mp_strcpy(mp_dnas_error_record, text_get(0x11B1));
            mp_strcpy(mp_dnas_error_record + 0x50, text_get(0x11B1));
            mp_strcpy(mp_dnas_error_record + 0xF0, text_get(0x11B1));
        }
        break;
    }
    case 4: {
        s32 pressed;

        pressed = mp_active_pad->pad_held;
        if (pressed & 0x40) {
            level_sound_play_mp(4, 0, 0);
            mp_dnas_screen_state = mp_dnas_screen_next_state;
        } else if (pressed & 0x10) {
            level_sound_play_mp(0x17, 0, 0);
            mp_dnas_screen_state = 6;
            mp_dnas_screen_next_state = 12;
            dnas_shutdown();
        }
        break;
    }
    case 6:
        mp_net_timer_start();
        mp_dnas_screen_state = 7;
        break;
    case 7: {
        s32 net_status[16];
        {
        ez_net_ctl_get_status(net_status, mp_net_status_message, 0x40);
        ascii_to_charset_inplace(mp_net_status_message);
        if (mp_menu_language_index == 5 && net_status[12] == 4) {
            memcpy(mp_net_status_message, mp_net_status_message_language5, 29);
        }
        if (net_status[12] == 5) {
            mp_dnas_screen_state = mp_dnas_screen_next_state;
        } else if (mp_net_timer_elapsed() > 30000) {
            mp_dnas_screen_state = mp_dnas_screen_next_state;
        }
        }
        break;
    }
    case 9: {
        MpThreadParams t;

        mp_change_thread_priority(mp_get_thread_id(), mp_menu_scene_saved_priority);
        t.func = mp_dnas_resolve_hosts_thread;
        t.stack = (void *)((s32)mp_dnas_name_thread_stack & ~0xF);
        mp_dnas_name_wait_frames = 3600;
        mp_login_name = 0;
        t.size = 0x1FF0;
        t.gp = mp_clan_join_empty_text;
        t.prio = 0x28;
        mp_dnas_name_thread_id = mp_create_thread(&t);
        thread_start_clean(mp_dnas_name_thread_id, 0);
        mp_dnas_screen_state = 10;
        break;
    }
    case 10:
        mp_dnas_name_wait_frames = mp_dnas_name_wait_frames - 1;
        if (mp_dnas_name_wait_frames <= 0 || mp_login_name) {
            mp_dnas_screen_state = 13;
        }
        if (mp_active_pad->pad_held & 0x10) {
            level_sound_play_mp(0x17, 0, 0);
            mp_dnas_screen_state = 6;
            mp_dnas_screen_next_state = 12;
            level_hook_clear(mp_dnas_name_thread_id);
        } else {
            mp_delay_thread_us(1000);
        }
        break;
    case 11:
    case 12:
    case 13:
        break;
    }

    for (i = 0x460004; i <= 0x460007; i++) {
        gui_element_set_flags(i, 1, 0);
        gui_element_set_font(i, 2);
        gui_element_set_colour(i, 0x8066CCFF);
    }
    gui_element_set_flags(0x46000F, 1, 0);
    gui_element_set_flags(0x460008, 1, 0);

    switch (mp_dnas_screen_state) {
    case 0:
    case 1:
    case 2:
    case 3:
        gui_element_set_flags(0x460008, 1, 1);
        gui_element_set_colour(0x460008, 0xAFAFAFAF);
        gui_element_set_flags(0x460004, 1, 1);
        func_L01_00518670(0x460004, 1, 0);
        gui_element_set_position(0x460004, 0.5f, 0.275f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        gui_element_set_text(0x460004, text_get(0x11AD));
        gui_element_set_flags(0x460007, 1, 1);
        gui_element_set_font(0x460007, 1);
        gui_element_set_position(0x460007, 0.5f, 0.55f);
        gui_element_set_size(0x460007, 0.8f, 0.2f);
        gui_element_set_text(0x460007, text_get(0x1259));
        gui_element_set_colour(0x460007, colour_lerp(0x8066CCFF, 0, 0.5f));
        func_L01_00518670(0x460007, 1, 0);
        gui_l01_element_set_alignment(0x460007, 3, 1);
        break;
    case 10:
        gui_element_set_flags(0x460004, 1, 1);
        gui_element_set_position(0x460004, 0.5f, 0.275f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        mp_sprintf(mp_dnas_wait_message, mp_dnas_wait_format, text_get(0x1356));
        gui_element_set_text(0x460004, (s32)mp_dnas_wait_message);
        break;
    case 4:
        gui_element_set_flags(0x460008, 1, 1);
        gui_element_set_colour(0x460008, 0x803040AF);
        gui_element_set_flags(0x460004, 1, 1);
        func_L01_00518670(0x460004, 1, 0);
        gui_element_set_position(0x460004, 0.5f, 0.275f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        gui_element_set_text(0x460004, (s32)mp_dnas_error_record);
        gui_element_set_flags(0x460005, 1, 1);
        func_L01_00518670(0x460005, 0, 0);
        gui_element_set_font(0x460005, 1);
        gui_element_set_position(0x460005, 0.5f, 0.4f);
        gui_element_set_size(0x460005, 0.8f, 0.3f);
        gui_element_set_text(0x460005, (s32)(mp_dnas_error_record + 0x50));
        gui_element_set_flags(0x460006, 1, 1);
        func_L01_00518670(0x460006, 1, 0);
        gui_element_set_position(0x460006, 0.5f, 0.8f);
        gui_element_set_size(0x460006, 0.8f, 0.2f);
        gui_element_set_text(0x460006, (s32)(mp_dnas_error_record + 0xF0));
        gui_element_set_flags(0x460007, 1, 1);
        gui_element_set_font(0x460007, 1);
        gui_element_set_position(0x460007, 0.5f, 0.55f);
        gui_element_set_size(0x460007, 0.8f, 0.2f);
        gui_element_set_text(0x460007, text_get(0x1259));
        gui_element_set_colour(0x460007, colour_lerp(0x8066CCFF, 0, 0.5f));
        func_L01_00518670(0x460007, 1, 0);
        gui_l01_element_set_alignment(0x460007, 3, 1);
        gui_element_set_flags(0x46000F, 1, 1);
        break;
    case 5:
        gui_element_set_flags(0x460004, 1, 1);
        func_L01_00518670(0x460004, 1, 0);
        gui_element_set_position(0x460004, 0.5f, 0.25f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        gui_element_set_text(0x460004, text_get(0x11AF));
        func_L01_00518670(0x460006, 0, 0);
        gui_element_set_flags(0x460010, 1, 0);
        break;
    case 6:
        func_L01_00518670(0x460004, 1, 0);
        gui_element_set_flags(0x460004, 1, 1);
        gui_element_set_position(0x460004, 0.5f, 0.25f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        gui_element_set_text(0x460004, text_get(0x11B0));
        gui_element_set_flags(0x460010, 1, 0);
        break;
    case 7:
        gui_element_set_flags(0x460004, 1, 1);
        gui_element_set_position(0x460004, 0.15f, 0.2f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        gui_l01_element_set_alignment(0x460004, 1, 3);
        func_L01_00518670(0x460004, 0, 1);
        gui_element_set_text(0x460004, text_get(0x11B0));
        gui_element_set_flags(0x460005, 1, 1);
        func_L01_00518670(0x460005, 1, 1);
        gui_element_set_position(0x460005, 0.5f, 0.3f);
        gui_element_set_size(0x460005, 0.8f, 0.2f);
        gui_element_set_font(0x460005, 1);
        gui_element_set_text(0x460005, (s32)mp_net_status_message);
        gui_element_set_colour(0x460005, colour_lerp(0x80000000, 0x8066CCFF, 0.75f));
        gui_element_set_flags(0x460010, 1, 0);
        break;
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
        break;
    }
    gui_sources_update();
    memcard_l39_update();
    if (mp_dnas_screen_state == 11 || mp_dnas_screen_state == 12) {
        mp_menu_transition_pending = 1;
    } else if (mp_dnas_screen_state == 13) {
        mp_menu_transition_pending = 1;
    }
}
/* localdecomp:end func_L39_0067ABC8 */
