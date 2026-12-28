#include "common.h"
#include "version.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/gameplay/game_mode_apply_pending_mp.h"

LINKER_REMNANT("asm/levels", func_L39_005BF3B8);

/* localdecomp:start func_L39_005BF490 */
extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern s32 mp_pending_game_mode;
__asm__(".extern D_L39_00242910, 16");
extern s32 game_mode_change_delay_mp;
__asm__(".extern D_L39_0024341C, 16");
extern s32 game_mode_request_arg_mp;
__asm__(".extern D_L39_00243420, 16");
extern s32 game_mode_request_arg_b_mp;
__asm__(".extern D_L39_00243424, 16");
extern u8 *game_mode_done_flag_mp;
__asm__(".extern D_L39_0024342C, 16");
extern s32 D_L39_00243D80;
__asm__(".extern D_L39_00243D80, 16");
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern s32 mp_last_local_player_index;
__asm__(".extern D_L39_00242914, 16");
extern s32 mp_menu_memory_start;
__asm__(".extern D_L39_0024027C, 16");
extern s32 mp_menu_memory_end;
__asm__(".extern D_L39_00240280, 16");
extern f32 view_half_fov_tangent __attribute__((section(".data")));
extern s32 D_L39_0025F6EC __attribute__((section(".data")));
extern s32 previous_game_mode_mp;
__asm__(".extern D_L39_0024290C, 16");

#ifdef VERSION_ASIA
KOREA_ONLY(__asm__(".extern game_mode_update_count_mp, " GP_IN_KOREA);)
extern s32 game_mode_update_count_mp;
#endif

extern void overlay_close_mp(void);
extern void mp_movie_mode_exit(void);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void view_projection_setup_mp(void);
extern void game_mode_handler_leave(void);
extern void upgrade_particles_free(void);
extern void mp_menu_gui_release(void);
extern void pause_menu_save_prompt_draw(void);
extern void mp_front_end_shutdown(void);
extern void pause_menu_main_predraw(void);
extern void fade_to_black_mp(s32);
extern void instance_draw_state_reset(void);
extern void game_mode_cooldown_start(s32);
extern void overlay_open_mp(s32, s32);
extern void mp_movie_start(s32);
extern void game_mode_handler_enter(s32, s32);
extern void mission_screen_update_stub(void);
extern void mp_text_list_scene_setup(void);
extern void pause_menu_save_prompt_predraw(void);
extern void zero_qwords(void *, s32);
extern void mp_menu_start(void);
extern void card_screen_open();
extern void pause_menu_screen_pre_draw(void);

/* Applies the pending game mode: runs the leaving mode's teardown, then the new mode's setup,
   stores it as current and sets the caller's done flag. Waits while nothing is pending or the
   delay counter is running. */
void game_mode_apply_pending_mp(void) {
    s32 current_mode = mp_current_mode;
    s32 new_mode;
    u8 *done_flag;

#ifdef VERSION_ASIA
    game_mode_update_count_mp++;
#endif
    previous_game_mode_mp = current_mode;
    if (mp_pending_game_mode == -2) {
        return;
    }
    if (game_mode_change_delay_mp > 0) {
        game_mode_change_delay_mp--;
        return;
    }
    switch (current_mode) {
    case 0:
        break;
    case 4:
        overlay_close_mp();
        break;
    case 1:
        mp_movie_mode_exit();
        view_half_fov_tangent = 0.62f;
        camera_fov_set(0, 0, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
        view_projection_setup_mp();
        break;
    case 7:
        game_mode_handler_leave();
        break;
    case 8:
        upgrade_particles_free();
        break;
    case 11:
        mp_menu_gui_release();
        break;
    case 10:
        pause_menu_save_prompt_draw();
        break;
    case 12:
        mp_front_end_shutdown();
        break;
    case 9:
        pause_menu_main_predraw();
        break;
    case 17:
        mp_last_local_player_index = *mp_local_player_count - 1;
        fade_to_black_mp(2);
        instance_draw_state_reset();
        break;
    case 18:
        break;
    }
    game_mode_cooldown_start(10);
    switch (mp_pending_game_mode) {
    case 0:
        break;
    case 4:
        overlay_open_mp(game_mode_request_arg_mp, game_mode_request_arg_b_mp);
        break;
    case 1:
        mp_movie_start(game_mode_request_arg_b_mp);
        break;
    case 7:
        {
            s32 d = D_L39_00243D80;
            game_mode_handler_enter(game_mode_request_arg_mp == 0 ? d : game_mode_request_arg_mp, game_mode_request_arg_b_mp);
        }
        break;
    case 8:
        mission_screen_update_stub();
        break;
    case 11:
        mp_text_list_scene_setup();
        break;
    case 10:
        pause_menu_save_prompt_predraw();
        break;
    case 12:
        mp_menu_memory_end = D_L39_0025F6EC;
        mp_menu_memory_start = D_L39_0025F6EC - 0x300000;
        zero_qwords((void *)(D_L39_0025F6EC - 0x300000), 0x300000);
        mp_menu_start();
        break;
    case 18:
        card_screen_open(game_mode_request_arg_mp);
        break;
    case 9:
        pause_menu_screen_pre_draw();
        break;
    }
    done_flag = game_mode_done_flag_mp;
    if (done_flag != 0) {
        *done_flag = 1;
    }
    new_mode = mp_pending_game_mode;
    mp_pending_game_mode = -2;
    mp_current_mode = new_mode;
    game_mode_done_flag_mp = 0;
#ifdef VERSION_ASIA
    game_mode_update_count_mp = 0;
#endif
}
/* localdecomp:end func_L39_005BF490 */
