#include "common.h"

/* localdecomp:start func_L39_005DED10 */
extern int D_001D8200_sda;
extern void func_L01_00516AA0(int, int, int);
/* Counts down the filler screen's timer and hides its container once it has run out. */
void func_L39_005DED10(void)
{
    if (D_001D8200_sda != 0) {
        D_001D8200_sda--;
    } else {
        func_L01_00516AA0(0x80000, 1, 0);
    }
}
/* localdecomp:end func_L39_005DED10 */

/* localdecomp:start func_L39_005DED48 */
extern u8 D_L39_00243914;
extern s32 func_L39_006121B0();
/* Stop callback of the split-screen filler screen: clears its open flag and releases GUI slot
   25. */
void func_L39_005DED48(void) {
    D_L39_00243914 = 0;
    func_L39_006121B0(25);
}
/* localdecomp:end func_L39_005DED48 */

/* localdecomp:start func_L39_005DED68 */
extern s32 D_L39_0024C440[2];
extern s32 D_L39_0024C458;
extern void func_L39_005DE818(void);
extern void func_L39_005DED48(void);
extern u8 func_L04_0051F390[];
extern s32 func_003E6FA0(void *, void *, void *, void *, s32, s32);
/* Returns the split-screen filler screen record, constructing it with its start, stop and update
   callbacks on first use. */
void *func_L39_005DED68(s32 index) {
    void *screens[1];
    if (D_L39_0024C458 == 0) {
        func_003E6FA0(D_L39_0024C440, func_L39_005DE818, func_L39_005DED48, func_L04_0051F390 + 16, 0, 0);
        D_L39_0024C458 = 1;
    }
    screens[0] = D_L39_0024C440;
    return screens[index];
}
/* localdecomp:end func_L39_005DED68 */

/* localdecomp:start func_L39_005DEDD8 */
extern u8 D_L39_0024392C;
extern void func_L01_00516AA0(s32, s32, s32);

/* Hides the multiplayer scoreboard's five containers (0x60000 to 0x60004) once the screen has
   been built. */
void func_L39_005DEDD8(void) {
    if (D_L39_0024392C != 0) {
        func_L01_00516AA0(0x60000, 1, 0);
        func_L01_00516AA0(0x60001, 1, 0);
        func_L01_00516AA0(0x60002, 1, 0);
        func_L01_00516AA0(0x60003, 1, 0);
        func_L01_00516AA0(0x60004, 1, 0);
    }
}
/* localdecomp:end func_L39_005DEDD8 */

/* localdecomp:start func_L39_005DEE58 */
extern u8 D_L39_0024392C;
extern void func_L01_00516AA0(s32, s32, s32);

/* Shows the multiplayer scoreboard's five containers (0x60000 to 0x60004) once the screen has
   been built. */
void func_L39_005DEE58(void) {
    if (D_L39_0024392C != 0) {
        func_L01_00516AA0(0x60000, 1, 1);
        func_L01_00516AA0(0x60001, 1, 1);
        func_L01_00516AA0(0x60002, 1, 1);
        func_L01_00516AA0(0x60003, 1, 1);
        func_L01_00516AA0(0x60004, 1, 1);
    }
}
/* localdecomp:end func_L39_005DEE58 */

/* localdecomp:start func_L39_005DEED8 */
extern u8 D_L39_0024C4E8[];
extern u8 D_L39_0024C4F0[];

/* Returns 1 if either of the player's two scoreboard flags is set, else 0. */
s32 func_L39_005DEED8(s32 player) {
    s32 any_set = 0;
    if (D_L39_0024C4E8[player] != 0 || D_L39_0024C4F0[player] != 0) {
        any_set = 1;
    }
    return any_set;
}
/* localdecomp:end func_L39_005DEED8 */

/* localdecomp:start func_L39_005DEF18 */
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_0024C4E0, 16");
extern u8 D_001D821C_sda;
extern u8 D_L39_0024C4E0[8];
extern s32 *D_L39_00241120;

/* Sets whether the scoreboard shows the respawn message for a player. With one local player it
   also hides the message text until the next update. */
void func_L39_005DEF18(s32 player, s32 enabled) {
    if (D_001D821C_sda != 0) {
        D_L39_0024C4E0[player] = enabled;
        if (*D_L39_00241120 == 1) {
            func_L01_00516AA0(0x60038, 1, 0);
        }
    }
}
/* localdecomp:end func_L39_005DEF18 */

/* localdecomp:start func_L39_005DEF78 */
extern u8 D_L39_0024C4E8[];
/* Sets the player's first scoreboard flag. */
void func_L39_005DEF78(s32 player, u8 value) {
    D_L39_0024C4E8[player] = value;
}
/* localdecomp:end func_L39_005DEF78 */

/* localdecomp:start func_L39_005DEF90 */
extern u8 D_L39_0024C4F0[];
/* Returns the player's second scoreboard flag. */
u8 func_L39_005DEF90(s32 player) {
    return D_L39_0024C4F0[player];
}
/* localdecomp:end func_L39_005DEF90 */

/* localdecomp:start func_L39_005DEFA8 */
extern u8 D_L39_0024C4F0[];
/* Sets the player's second scoreboard flag. */
void func_L39_005DEFA8(s32 player, u8 value) {
    D_L39_0024C4F0[player] = value;
}
/* localdecomp:end func_L39_005DEFA8 */

/* localdecomp:start func_L39_005DEFC0 */
extern s32 func_L39_005E0310(s32 idx);
extern u8 D_L39_0024C4F0[];
extern u8 D_L39_0024C4E8[];
extern s32 D_L39_00243918[2];
extern u8 D_L39_00243928[8];
extern s32 func_L39_00610490(s32);
extern void func_L39_005DEE58(void);
extern void func_L39_005DEDD8(void);

/* Keeps the player's scoreboard up for the given number of frames if one of its two flags is
   set, and hides it otherwise. Only acts while the player's scoreboard screen is in state 1. */
void func_L39_005DEFC0(s32 player, s32 frames) {
    if (func_L39_00610490(((s32 (*)(void))func_L39_005E0310)()) == 1) {
        if (D_L39_0024C4F0[player] != 0 || D_L39_0024C4E8[player] != 0) {
            D_L39_00243918[player] = frames;
            D_L39_00243928[player] = 0;
            func_L39_005DEE58();
        } else {
            func_L39_005DEDD8();
        }
    }
}
/* localdecomp:end func_L39_005DEFC0 */
