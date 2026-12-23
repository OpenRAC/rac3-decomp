#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/gameplay/game_mode_push_mp.h"

/* localdecomp:start func_L39_005BF798 */
extern s32 mp_pending_game_mode;
__asm__(".extern D_L39_00242910, 16");
extern u8 game_mode_barred_table_mp[] __attribute__((section(".sdata")));
extern s32 game_mode_stack_mp[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C130, 32");
extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern s32 game_mode_request_arg_mp;
extern s32 game_mode_request_arg_b_mp;
extern s32 D_001D7D18_sda;
extern s32 game_mode_done_flag_mp;

/* Asks for a change of game mode. Returns 0 if accepted, -1 while another change is pending, -2
   when pushing onto a full stack of 8 and -3 for a barred mode. With push set, the current mode
   is stacked for `game_mode_pop_mp`. */
s32 game_mode_push_mp(s32 mode, s32 push, s32 arg, s32 arg2, s8 *done_flag) {
    s32 result;
    s32 barred;

    if (done_flag != 0) {
        *done_flag = 0;
    }
    result = (mp_pending_game_mode == -2) ? 0 : -1;
    if (push == 1 && D_001D7D18_sda >= 8) {
        result = -2;
    }
    barred = (mode >= 0) ? game_mode_barred_table_mp[mode] : 0;
    if (barred != 0) {
        result = -3;
    }
    if (result == 0) {
        mp_pending_game_mode = mode;
        game_mode_request_arg_mp = arg;
        game_mode_request_arg_b_mp = arg2;
        game_mode_done_flag_mp = (s32)done_flag;
        if (push == 1) {
            game_mode_stack_mp[D_001D7D18_sda++] = mp_current_mode;
        }
    }
    return result;
}
/* localdecomp:end func_L39_005BF798 */

/* localdecomp:start func_L39_005BF840 */
extern s32 mp_pending_game_mode;
__asm__(".extern D_L39_00242910, 16");
extern s32 game_mode_stack_mp[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C130, 32");
extern s32 game_mode_request_arg_mp;
extern s32 game_mode_request_arg_b_mp;
extern s32 D_001D7D18_sda;
extern s32 game_mode_done_flag_mp;

/* Asks to return to the mode on top of the stack, passing two arguments. Returns 1 if a change
   is already pending or the stack is empty, otherwise 0. */
s32 game_mode_pop_mp(s32 arg, s32 arg2) {
    s32 failed;

    if (mp_pending_game_mode != -2) {
        failed = 1;
    } else {
        failed = 0;
    }
    if (D_001D7D18_sda == 0) {
        failed = 1;
    }
    if (failed == 0) {
        game_mode_request_arg_mp = arg;
        game_mode_request_arg_b_mp = arg2;
        mp_pending_game_mode = game_mode_stack_mp[--D_001D7D18_sda];
        game_mode_done_flag_mp = 0;
    }
    return failed;
}
/* localdecomp:end func_L39_005BF840 */
