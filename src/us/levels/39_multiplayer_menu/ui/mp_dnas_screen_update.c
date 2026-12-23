#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0067ABC8 (src/levels/39_multiplayer_menu/L39_0067ABC8.c) */
extern s32 mp_dnas_screen_state_us;
extern s32 mp_dnas_thread_priority_us;
extern int func_00126150(void);
extern int libgcc_divdi3(int arg0, int arg1);
extern void dnas_shutdown(void);

/* localdecomp:start func_L39_00678170 */
typedef struct { s32 type; s32 code; s32 c; s32 d; } MpDnasStatus;
typedef struct { u8 pad[0x1C4]; s32 pad_held; } MpDnasScreenPad;
typedef struct { s32 a; void *b; s32 c; void *d; s32 e; } DnasInitConfig;
typedef struct { s32 a; s32 b; } DnasInitTimeout;
typedef struct { s32 status; void (*func)(void); void *stack; s32 size; void *gp; s32 prio; } MpThreadParams;

extern s32 mp_pending_game_mode_us;
extern u8 mp_menu_transition_pending_us;
extern f32 mp_menu_transition_time_us;
extern s32 mp_menu_fade_colour_us;
extern s32 mp_dnas_next_state_us;
extern MpDnasStatus mp_dnas_status_us __attribute__((section(".sdata")));
extern MpDnasStatus mp_dnas_previous_status_us __attribute__((section(".sdata")));
extern s32 mp_dnas_error_code_us;
extern void *mp_dnas_proxy_host_us;
extern s32 mp_dnas_success_timeout_us;
typedef struct { s32 magic; void *a; void *b; } DnasAuthRequest;
extern DnasAuthRequest mp_dnas_auth_request_us __attribute__((section(".sdata")));
extern u8 D_L39_00240690[0x20] __attribute__((section(".sdata")));
extern s32 D_L39_002406B0[8] __attribute__((section(".sdata")));
extern MpDnasScreenPad *mp_active_pad_us;
extern s32 mp_profiles_start_state_us;
extern u8 mp_dnas_error_text_us[];
extern u8 mp_dnas_success_thread_stack_us[];
extern u8 mp_dnas_success_text_format_us[];
extern u8 mp_dnas_work_area_us[];
extern u8 D_L39_00248140[] __attribute__((section(".sdata")));
extern u8 D_001A5FD2 __attribute__((section(".data")));
extern u16 mp_dnas_proxy_port_us;
__asm__(".extern D_L39_0024D140, 0");
extern u8 mp_dnas_teardown_text_us[] __attribute__((section(".sdata"), aligned(8)));
__asm__(".extern D_L39_0024D180, 0");
extern u8 mp_dnas_success_text_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_002468C8, 4");
__asm__(".extern D_L39_002468D4, 4");
extern s32 D_L39_002468C8;
extern u8 mp_dnas_use_proxy_us;
extern s32 mp_dnas_success_thread_id_us;

extern void func_003BEBF8(f32 *, f32, f32);
extern s32 func_003894A0(s32, s32, f32);
s32 gui_element_set_colour(s32, s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern s32 func_001985B8(void);
extern void *func_0011D534(void *, s32, s32);
extern s32 dnas_init(void *, s32, s32, s32, void *);
extern s32 dnas_proxy(s32, void *, u16);
extern s32 dnas_get_proxy(s32 *, void *, s32, u16 *);
extern s32 dnas_auth(void *);
extern s32 dnas_status(void *);
extern s32 func_0011D2EC(void *, void *, s32);
extern void mp_dnas_error_text(void *, void *);
extern s32 level_sound_play_mp(s32, s32, void *);
extern s32 dnas_abort(void);
extern s32 func_0037DF98(s32);
extern void func_001375B0(void *, void *, s32);
extern void *memcpy(void *, const void *, unsigned int);
extern int mp_net_timer_elapsed(void);
extern s32 func_00126060(void *);
extern s32 func_001271D0(s32, s32);
extern void level_hook_clear(s32);
extern void func_00127108(s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 func_003E29B8(s32, s32);
extern s32 func_L01_00514680(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_text(s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
void gui_sources_update(void);
extern void memcard_l39_update(void);
void mp_dnas_success_thread_us(void);
extern s32 mp_net_timer_start(void);
extern void *func_001206F4(void *, void *);
void func_L39_0067A788_00678170(u8 *);

void mp_dnas_screen_update_us(void) {
    s32 col;
    s32 c;
    s32 i;

    if (mp_pending_game_mode_us == -2) {
        if (mp_menu_transition_pending_us) {
            func_003BEBF8(&mp_menu_transition_time_us, 0.0f, 0.0666666701f);
        } else {
            func_003BEBF8(&mp_menu_transition_time_us, 1.0f, 0.0666666701f);
        }
        c = mp_menu_fade_colour_us;
        col = func_003894A0(c & 0xFFFFFF, c, mp_menu_transition_time_us);
        gui_element_set_colour(0x460001, col);
        gui_element_set_colour(0x460002, col);
        if (mp_menu_transition_pending_us) {
            if (mp_menu_transition_time_us == 0.0f) {
                if (mp_dnas_screen_state_us == 11 || mp_dnas_screen_state_us == 12) {
                    mp_profiles_start_state_us = 0;
                    mp_pending_game_mode_us = -2;
                    game_mode_push_mp(12, 2, 0, 0, 0);
                } else if (mp_dnas_screen_state_us == 13) {
                    func_001985B8();
                    mp_pending_game_mode_us = -2;
                    mp_profiles_start_state_us = 1;
                    game_mode_push_mp(12, 2, 0, 0, 0);
                }
            }
            return;
        }
    }

    switch (mp_dnas_screen_state_us) {
    case 0: {
        DnasInitConfig a;
        DnasInitTimeout b;
        s32 r;
        {
        func_0011D534(&mp_dnas_status_us, 0, 0x10);
        func_0011D534(&mp_dnas_previous_status_us, 0, 0x10);
        func_0011D534(&a, 0, 0x14);
        a.a = 1;
        a.e = 0x10000;
        a.c = 8;
        a.d = mp_dnas_work_area_us;
        a.b = &D_L39_002468C8;
        func_0011D534(&b, 0, 8);
        b.a = 0x3C;
        b.b = 0x20;
        r = dnas_init(&a, 0x30, 0, 0, &b);
        if (r < 0) {
            mp_dnas_screen_state_us = 8;
            mp_dnas_error_code_us = r;
            mp_dnas_next_state_us = 0;
            dnas_shutdown();
        } else if (mp_dnas_use_proxy_us) {
            mp_dnas_screen_state_us = 1;
        } else {
            mp_dnas_screen_state_us = 2;
        }
        }
        break;
    }
    case 1: {
        u8 buf[0x100];
        u16 len;
        s32 mode;
        s32 r;

        r = dnas_proxy(1, mp_dnas_proxy_host_us, mp_dnas_proxy_port_us);
        if (r < 0) {
            mp_dnas_screen_state_us = 8;
            mp_dnas_next_state_us = 1;
            mp_dnas_error_code_us = r;
        } else {
            dnas_get_proxy(&mode, buf, 0x100, &len);
            mp_dnas_screen_state_us = 2;
        }
        break;
    }
    case 2: {
        s32 r;

        mp_dnas_auth_request_us.magic = 0x3C3360AB;
        mp_dnas_auth_request_us.a = D_L39_00240690;
        mp_dnas_auth_request_us.b = D_L39_002406B0;
        D_L39_002406B0[0] = 0;
        r = dnas_auth(&mp_dnas_auth_request_us);
        if (r < 0) {
            mp_dnas_screen_state_us = 8;
            mp_dnas_next_state_us = 2;
            mp_dnas_error_code_us = r;
        } else {
            mp_dnas_screen_state_us = 3;
        }
        break;
    }
    case 3: {
        s32 r;
        s32 t;

        r = dnas_status(&mp_dnas_status_us);
        if (r < 0) {
            mp_dnas_screen_state_us = 8;
            mp_dnas_next_state_us = 2;
            mp_dnas_error_code_us = r;
            break;
        }
        if (func_0011D2EC(&mp_dnas_previous_status_us, &mp_dnas_status_us, 0x10)) {
            t = mp_dnas_status_us.type;
            if (t == 5) {
                mp_dnas_screen_state_us = 9;
                dnas_shutdown();
            } else if (t == 6 || t == 7) {
                mp_dnas_screen_state_us = 4;
                mp_dnas_next_state_us = 2;
                mp_dnas_error_text(&mp_dnas_status_us, mp_dnas_error_text_us);
            }
        }
        mp_dnas_previous_status_us = mp_dnas_status_us;
        if (mp_dnas_screen_state_us == 3 && (mp_active_pad_us->pad_held & 0x10)) {
            level_sound_play_mp(0x17, 0, 0);
            r = dnas_abort();
            if (r < 0) {
                mp_dnas_screen_state_us = 8;
                mp_dnas_next_state_us = 2;
                mp_dnas_error_code_us = r;
            }
            mp_dnas_screen_state_us = 5;
        }
        break;
    }
    case 5: {
        s32 r;
        s32 t;

        r = dnas_status(&mp_dnas_status_us);
        if (r < 0) {
            mp_dnas_screen_state_us = 8;
            mp_dnas_next_state_us = 2;
            mp_dnas_error_code_us = r;
            break;
        }
        if (func_0011D2EC(&mp_dnas_previous_status_us, &mp_dnas_status_us, 0x10)) {
            t = mp_dnas_status_us.type;
            if (t == 5) {
                mp_dnas_screen_state_us = 9;
                dnas_shutdown();
            } else if (t == 6 || t == 7) {
                mp_dnas_screen_state_us = 4;
                mp_dnas_next_state_us = 2;
                mp_dnas_error_text(&mp_dnas_status_us, mp_dnas_error_text_us);
            } else if (t == 2) {
                mp_dnas_screen_state_us = 6;
                mp_dnas_next_state_us = 11;
                dnas_shutdown();
            }
        }
        break;
    }
    case 8: {
        s32 r;

        r = mp_dnas_error_code_us;
        if (r >= -0x194 && r < -0x190) {
            mp_dnas_screen_state_us = 4;
            mp_dnas_next_state_us = 2;
            mp_dnas_status_us.type = 6;
            mp_dnas_status_us.code = r;
            mp_dnas_error_text(&mp_dnas_status_us, mp_dnas_error_text_us);
        } else {
            mp_dnas_screen_state_us = 4;
            mp_dnas_next_state_us = 4;
            func_001206F4(mp_dnas_error_text_us, func_0037DF98(0x11B1));
            func_001206F4(mp_dnas_error_text_us + 0x50, func_0037DF98(0x11B1));
            func_001206F4(mp_dnas_error_text_us + 0xF0, func_0037DF98(0x11B1));
        }
        break;
    }
    case 4: {
        s32 pad;

        pad = mp_active_pad_us->pad_held;
        if (pad & 0x40) {
            level_sound_play_mp(4, 0, 0);
            mp_dnas_screen_state_us = mp_dnas_next_state_us;
        } else if (pad & 0x10) {
            level_sound_play_mp(0x17, 0, 0);
            mp_dnas_screen_state_us = 6;
            mp_dnas_next_state_us = 12;
            dnas_shutdown();
        }
        break;
    }
    case 6:
        mp_net_timer_start();
        mp_dnas_screen_state_us = 7;
        break;
    case 7: {
        s32 info[16];
        {
        func_001375B0(info, mp_dnas_teardown_text_us, 0x40);
        if (info[12] == 5) {
            mp_dnas_screen_state_us = mp_dnas_next_state_us;
        } else if (mp_net_timer_elapsed() > 30000) {
            mp_dnas_screen_state_us = mp_dnas_next_state_us;
        }
        }
        break;
    }
    case 9: {
        MpThreadParams t;

        libgcc_divdi3(func_00126150(), mp_dnas_thread_priority_us);
        t.func = mp_dnas_success_thread_us;
        t.stack = (void *)((s32)mp_dnas_success_thread_stack_us & ~0xF);
        mp_dnas_success_timeout_us = 3600;
        D_001A5FD2 = 0;
        t.size = 0x1FF0;
        t.gp = D_L39_00248140;
        t.prio = 0x28;
        mp_dnas_success_thread_id_us = func_00126060(&t);
        func_001271D0(mp_dnas_success_thread_id_us, 0);
        mp_dnas_screen_state_us = 10;
        break;
    }
    case 10:
        mp_dnas_success_timeout_us = mp_dnas_success_timeout_us - 1;
        if (mp_dnas_success_timeout_us <= 0 || D_001A5FD2) {
            mp_dnas_screen_state_us = 13;
        }
        if (mp_active_pad_us->pad_held & 0x10) {
            level_sound_play_mp(0x17, 0, 0);
            mp_dnas_screen_state_us = 6;
            mp_dnas_next_state_us = 12;
            level_hook_clear(mp_dnas_success_thread_id_us);
        } else {
            func_00127108(1000);
        }
        break;
    case 11:
    case 12:
    case 13:
        break;
    }

    for (i = 0x460004; i <= 0x460007; i++) {
        gui_element_set_flags(i, 1, 0);
        func_003E29B8(i, 2);
        gui_element_set_colour(i, 0x8066CCFF);
    }
    gui_element_set_flags(0x46000F, 1, 0);
    gui_element_set_flags(0x460008, 1, 0);

    switch (mp_dnas_screen_state_us) {
    case 0:
    case 1:
    case 2:
    case 3:
        gui_element_set_flags(0x460008, 1, 1);
        gui_element_set_colour(0x460008, 0xAFAFAFAF);
        gui_element_set_flags(0x460004, 1, 1);
        func_L01_00514680(0x460004, 1, 0);
        gui_element_set_position(0x460004, 0.5f, 0.275f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        gui_element_set_text(0x460004, func_0037DF98(0x11AD));
        gui_element_set_flags(0x460007, 1, 1);
        func_003E29B8(0x460007, 1);
        gui_element_set_position(0x460007, 0.5f, 0.55f);
        gui_element_set_size(0x460007, 0.8f, 0.2f);
        gui_element_set_text(0x460007, func_0037DF98(0x1259));
        gui_element_set_colour(0x460007, func_003894A0(0x8066CCFF, 0, 0.5f));
        func_L01_00514680(0x460007, 1, 0);
        gui_l01_element_set_alignment(0x460007, 3, 1);
        break;
    case 10:
        gui_element_set_flags(0x460004, 1, 1);
        gui_element_set_position(0x460004, 0.5f, 0.275f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        func_00120048(mp_dnas_success_text_us, mp_dnas_success_text_format_us, func_0037DF98(0x1356));
        gui_element_set_text(0x460004, (s32)mp_dnas_success_text_us);
        break;
    case 4:
        gui_element_set_flags(0x460008, 1, 1);
        gui_element_set_colour(0x460008, 0x803040AF);
        gui_element_set_flags(0x460004, 1, 1);
        func_L01_00514680(0x460004, 1, 0);
        gui_element_set_position(0x460004, 0.5f, 0.275f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        gui_element_set_text(0x460004, (s32)mp_dnas_error_text_us);
        gui_element_set_flags(0x460005, 1, 1);
        func_L01_00514680(0x460005, 0, 0);
        func_003E29B8(0x460005, 1);
        gui_element_set_position(0x460005, 0.5f, 0.4f);
        gui_element_set_size(0x460005, 0.8f, 0.3f);
        gui_element_set_text(0x460005, (s32)(mp_dnas_error_text_us + 0x50));
        gui_element_set_flags(0x460006, 1, 1);
        func_L01_00514680(0x460006, 1, 0);
        gui_element_set_position(0x460006, 0.5f, 0.8f);
        gui_element_set_size(0x460006, 0.8f, 0.2f);
        gui_element_set_text(0x460006, (s32)(mp_dnas_error_text_us + 0xF0));
        gui_element_set_flags(0x460007, 1, 1);
        func_003E29B8(0x460007, 1);
        gui_element_set_position(0x460007, 0.5f, 0.55f);
        gui_element_set_size(0x460007, 0.8f, 0.2f);
        gui_element_set_text(0x460007, func_0037DF98(0x1259));
        gui_element_set_colour(0x460007, func_003894A0(0x8066CCFF, 0, 0.5f));
        func_L01_00514680(0x460007, 1, 0);
        gui_l01_element_set_alignment(0x460007, 3, 1);
        gui_element_set_flags(0x46000F, 1, 1);
        break;
    case 5:
        gui_element_set_flags(0x460004, 1, 1);
        func_L01_00514680(0x460004, 1, 0);
        gui_element_set_position(0x460004, 0.5f, 0.25f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        gui_element_set_text(0x460004, func_0037DF98(0x11AF));
        func_L01_00514680(0x460006, 0, 0);
        gui_element_set_flags(0x460010, 1, 0);
        break;
    case 6:
        func_L01_00514680(0x460004, 1, 0);
        gui_element_set_flags(0x460004, 1, 1);
        gui_element_set_position(0x460004, 0.5f, 0.25f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        gui_element_set_text(0x460004, func_0037DF98(0x11B0));
        gui_element_set_flags(0x460010, 1, 0);
        break;
    case 7:
        gui_element_set_flags(0x460004, 1, 1);
        gui_element_set_position(0x460004, 0.15f, 0.2f);
        gui_element_set_size(0x460004, 0.8f, 0.2f);
        gui_l01_element_set_alignment(0x460004, 1, 3);
        func_L01_00514680(0x460004, 0, 1);
        gui_element_set_text(0x460004, func_0037DF98(0x11B0));
        gui_element_set_flags(0x460005, 1, 1);
        func_L01_00514680(0x460005, 1, 1);
        gui_element_set_position(0x460005, 0.5f, 0.3f);
        gui_element_set_size(0x460005, 0.8f, 0.2f);
        func_003E29B8(0x460005, 1);
        gui_element_set_text(0x460005, (s32)mp_dnas_teardown_text_us);
        gui_element_set_colour(0x460005, func_003894A0(0x80000000, 0x8066CCFF, 0.75f));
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
    if (mp_dnas_screen_state_us == 11 || mp_dnas_screen_state_us == 12) {
        mp_menu_transition_pending_us = 1;
    } else if (mp_dnas_screen_state_us == 13) {
        mp_menu_transition_pending_us = 1;
    }
}
/* localdecomp:end func_L39_00678170 */
