#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0060BE00 (src/levels/shared/L39_0060B948.c) */
/* localdecomp:start func_L39_00609700 */
__asm__(".extern D_L39_0024BAC8, 16");
__asm__(".extern D_L39_0024BAC8_b, 4");
__asm__(".extern D_L39_0024BC40, 16");
__asm__(".extern D_L39_00244000, 16");
__asm__(".extern D_L39_00240408_00609700, 16");
extern s32 mp_menu_frame_count_us;
extern s32 D_L39_0024BAC8_b;
extern s32 requested_level_mp_us;
extern s32 pending_cutscene_id_mp_us;
extern s32 D_L39_00240408_00609700;
extern u8 D_001DA120_sda_00609700;
extern u8 D_001DA121_sda_00609700;
extern u8 D_001DA144_sda_00609700;
extern f32 D_001DA140_sda_00609700;
extern s32 level_occlusion_mode_mp_us;

extern s32 func_00195AE8(void);
extern void level_transition_shutdown_mp(void);
extern void level_transition_begin_mp(void);
extern void func_00383848(void);
extern void pads_update_all(void);
extern s32 transition_update_mp(s32);
extern void func_00382F40(void);
extern void transition_draw_frame_mp(void);
extern void memcard_l39_update(void);
extern void save_l39_screen_update(void);
extern void func_003A3DA0(s32);
extern s32 func_00139E08(s32);
extern s32 func_L39_005A23F0(void);
extern void display_list_send(void);
extern void func_003A3C00(void);
extern void func_0038DB98(void);
extern void func_003B8D08(void);
extern void func_0038DF10(s32);
extern void gfx_put_draw_env_mp(void);
extern void func_0038DB18(s32);
extern void fade_to_black_mp(s32);
extern void level_transition_end_mp(void);

/* Runs a level loop: each pass draws with PutDrawBufferSmall and `gfx_put_draw_env_mp` (probably
 * PutDrawBufferLarge) and updates the game until `transition_update_mp` says done, or returns 1 at once
 * when `requested_level_mp_us` is negative. */
s32 level_transition_run_mp(void) {
    s32 done;

    func_00195AE8();
    if (requested_level_mp_us < 0) {
        level_transition_shutdown_mp();
        return 1;
    }
    done = 0;
    func_00195AE8();
    level_transition_begin_mp();
    func_00195AE8();
    D_001DA120_sda_00609700 = 0;
    D_001DA121_sda_00609700 = 0;
    while (1) {
        display_list_send();
        func_003A3C00();
        func_0038DB98();
        if (D_001DA144_sda_00609700 != 0) {
            func_003B8D08();
        } else {
            func_0038DF10(1);
        }
        gfx_put_draw_env_mp();
        func_0038DB18(0);
        if (done != 0) {
            break;
        }
        func_00383848();
        pads_update_all();
        func_00195AE8();
        done = transition_update_mp(D_001DA120_sda_00609700);
        level_occlusion_mode_mp_us = 0;
        func_00382F40();
        transition_draw_frame_mp();
        memcard_l39_update();
        save_l39_screen_update();
        func_003A3DA0(1);
        func_00139E08(0);
        D_L39_0024BAC8_b = mp_menu_frame_count_us + 1;
        if (pending_cutscene_id_mp_us == 0) {
            D_001DA121_sda_00609700 = func_L39_005A23F0() != 0;
        }
        D_001DA120_sda_00609700 = D_L39_00240408_00609700 >= 2;
    }
    func_003A3DA0(1);
    func_00139E08(0);
    if (D_001DA140_sda_00609700 > 0.0f) {
        fade_to_black_mp(2);
    }
    level_transition_end_mp();
    return 1;
}
/* localdecomp:end func_L39_00609700 */
