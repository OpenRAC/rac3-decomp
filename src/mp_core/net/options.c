#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s8 first;
    s8 remaining[21];
} GameOptions __attribute__((aligned(8)));

/* The option symbols name the first signed byte of each aligned block.
 * The menu reads D_00241648 directly in `mp_create_restore`. */
extern s8 net_game_options;
extern s8 net_default_game_options;

/* localdecomp:start net_reset_game_options */
/* Copy the 22 default option bytes to the active game settings before editing a room. */
void net_reset_game_options(void)
{
    GameOptions *active = (GameOptions *)&net_game_options;
    const GameOptions *defaults = (const GameOptions *)&net_default_game_options;

    *active = *defaults;
}
/* localdecomp:end net_reset_game_options */

/* localdecomp:start net_set_mode_defaults */
/*
 * Declared without a size, so -G8 leaves them out of the small data. The order of the stores is
 * the one that schedules like retail: the last store of 1 moves first.
 */
extern s8 net_game_option_4[];
extern s8 net_game_option_5[];
extern s8 net_game_option_6[];
extern s8 net_game_option_7[];
extern s8 net_game_option_8[];
extern s8 net_game_option_9[];
extern s8 net_game_option_10[];
extern s8 net_game_option_11[];
extern s8 net_game_option_12[];
extern void net_reset_game_options(void);

/*
 * Restore the default options and apply the switches for game mode 0, 1 or 2. Other values trigger
 * a breakpoint.
 */
void net_set_mode_defaults(s32 mode) {
    net_reset_game_options();
    switch (mode) {
    case 0:
        net_game_option_8[0] = 1;
        net_game_option_7[0] = 1;
        net_game_option_11[0] = 1;
        net_game_option_12[0] = 1;
        net_game_option_6[0] = 0;
        break;
    case 1:
        net_game_option_8[0] = 1;
        net_game_option_12[0] = 0;
        net_game_option_6[0] = 0;
        break;
    case 2:
        net_game_option_8[0] = 0;
        net_game_option_7[0] = 0;
        net_game_option_11[0] = 0;
        net_game_option_12[0] = 0;
        net_game_option_6[0] = 0;
        net_game_option_9[0] = 1;
        net_game_option_4[0] = 0;
        net_game_option_5[0] = 0;
        net_game_option_10[0] = 1;
        break;
    default:
        __asm__ __volatile__(".set push\n\t.set noreorder\n\tbreak 0\n\tnop\n\t.set pop");
    }
}
/* localdecomp:end net_set_mode_defaults */
