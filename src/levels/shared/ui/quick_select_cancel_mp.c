#include "common.h"

/* localdecomp:start func_L39_006770F8 */
extern u8 D_L39_00246598[8];
/* Flags that the player's pending quick select should be dropped. */
void func_L39_006770F8(s32 player_index) {
    D_L39_00246598[player_index] = 1;
}
/* localdecomp:end func_L39_006770F8 */

/* localdecomp:start func_L39_00677110 */
extern u8 D_L39_00246598[8];

/* Returns the player's flag that asks to drop the pending quick select. */
u8 func_L39_00677110(s32 player_index) {
    return D_L39_00246598[player_index];
}
/* localdecomp:end func_L39_00677110 */

/* localdecomp:start func_L39_00677120 */
extern u8 D_L39_00246598[8];

/* Clears the player's flag that asks to drop the pending quick select. */
void func_L39_00677120(s32 player_index) {
    D_L39_00246598[player_index] = 0;
}
/* localdecomp:end func_L39_00677120 */

/* localdecomp:start func_L39_00677130 */
extern s32 D_L39_002465A0[2];
/* Returns the player's quick select hold state to idle. */
void func_L39_00677130(s32 player_index) {
    D_L39_002465A0[player_index] = 0;
}
/* localdecomp:end func_L39_00677130 */

/* localdecomp:start func_L39_00677148 */
extern s32 D_L39_002465A0[2];
/* Starts the player's quick select hold delay if it is idle. */
void func_L39_00677148(s32 player_index) {
    if (D_L39_002465A0[player_index] == 0) {
        D_L39_002465A0[player_index] = 1;
    }
}
/* localdecomp:end func_L39_00677148 */

/* localdecomp:start func_L39_00677170 */
extern s32 D_L39_002465A0[2];

/* Returns 1 when the player has held triangle long enough for the quick select ring to show
   (state 3). */
s32 func_L39_00677170(s32 player_index) {
    return D_L39_002465A0[player_index] == 3;
}
/* localdecomp:end func_L39_00677170 */

/* localdecomp:start func_L39_00677190 */
typedef struct {
    u8 pad0[0x1C0];
    u32 w1C0;
} Obj_00677190;
typedef struct {
    u8 pad0[0x2534];
    Obj_00677190 *p2534;
} Pl_00677190;
extern s32 D_L39_002465A0[2];
extern s32 D_L39_002465B0_00677190;
extern s32 D_L39_0024CFA8[] __attribute__((section(".sdata")));
extern u8 *func_L39_0061BF38(s32);
extern u8 func_L39_00677110(s32);
extern void func_L39_00677120(s32);
extern void func_L39_00677130(s32);

/* Per-frame update of the quick select hold delay: state 1 loads the delay, state 2 counts it
   down and moves to state 3 if triangle is still held at the end. Releasing triangle early
   returns to idle, and the cancel flag clears everything. */
void func_L39_00677190(s32 player_index) {
    Pl_00677190 *hero = (Pl_00677190 *)func_L39_0061BF38(player_index);
    s32 *state = &D_L39_002465A0[player_index];
    switch (*state) {
    case 0:
        break;
    case 1:
        D_L39_0024CFA8[player_index] = D_L39_002465B0_00677190;
        *state = 2;
        break;
    case 2:
        D_L39_0024CFA8[player_index]--;
        if (func_L39_00677110(player_index) != 0) {
            func_L39_00677120(player_index);
            func_L39_00677130(player_index);
            return;
        }
        if (D_L39_0024CFA8[player_index] == 0) {
            if (hero->p2534->w1C0 & 0x10) {
                (*state)++;
                return;
            }
        } else if (hero->p2534->w1C0 & 0x10) {
            return;
        }
        D_L39_002465A0[player_index] = 0;
        break;
    }
}
/* localdecomp:end func_L39_00677190 */
