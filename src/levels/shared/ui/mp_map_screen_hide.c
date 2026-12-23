#include "common.h"

/* localdecomp:start func_L39_005DBF90 */
extern u8 D_001D81DC_sda;
extern s32 func_L01_00517688(void);
extern void func_003E82F8(s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* Hides the multiplayer map screen's six containers (0x50000 to 0x50005) in the given GUI
   context, -1 meaning the current one. Does nothing until the screen has been built. */
void func_L39_005DBF90(s32 context) {
    s32 previous_context;

    if (D_001D81DC_sda != 0) {
        previous_context = func_L01_00517688();
        if (context != -1) {
            func_003E82F8(context);
        }
        func_L01_00516AA0(0x50000, 1, 0);
        func_L01_00516AA0(0x50001, 1, 0);
        func_L01_00516AA0(0x50002, 1, 0);
        func_L01_00516AA0(0x50003, 1, 0);
        func_L01_00516AA0(0x50004, 1, 0);
        func_L01_00516AA0(0x50005, 1, 0);
        if (context != -1) {
            func_003E82F8(previous_context);
        }
    }
}
/* localdecomp:end func_L39_005DBF90 */

/* localdecomp:start func_L39_005DC068 */
extern u8 D_001D81DC_sda;
extern s32 func_L01_00517688(void);
extern void func_003E82F8(s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* Shows the multiplayer map screen's six containers (0x50000 to 0x50005) in the given GUI
   context, -1 meaning the current one. Does nothing until the screen has been built. */
void func_L39_005DC068(s32 context) {
    s32 previous_context;

    if (D_001D81DC_sda != 0) {
        previous_context = func_L01_00517688();
        if (context != -1) {
            func_003E82F8(context);
        }
        func_L01_00516AA0(0x50000, 1, 1);
        func_L01_00516AA0(0x50001, 1, 1);
        func_L01_00516AA0(0x50002, 1, 1);
        func_L01_00516AA0(0x50003, 1, 1);
        func_L01_00516AA0(0x50004, 1, 1);
        func_L01_00516AA0(0x50005, 1, 1);
        if (context != -1) {
            func_003E82F8(previous_context);
        }
    }
}
/* localdecomp:end func_L39_005DC068 */

/* localdecomp:start func_L39_005DC140 */
extern u8 D_L39_0024C410[];
extern u8 D_L39_0024C418[];

/* Returns 1 if either of the player's two map screen flags is set, else 0. */
s32 func_L39_005DC140(s32 player) {
    s32 any_set = 0;
    if (D_L39_0024C410[player] != 0 || D_L39_0024C418[player] != 0) {
        any_set = 1;
    }
    return any_set;
}
/* localdecomp:end func_L39_005DC140 */

/* localdecomp:start func_L39_005DC180 */
typedef struct S_005DC180 {
    u8 pad[0x18F];
    s8 f18F;
} S_005DC180;
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_001D81DC_sda, 1");
__asm__(".extern D_L39_0024C3F8, 16");
__asm__(".extern D_L39_0024C400, 16");
extern u8 D_001D81DC_sda;
extern u8 D_L39_0024C3F8[8];
extern s32 D_L39_0024C400[2];
extern s32 *D_L39_00241120;
extern S_005DC180 *D_001D5F30_sda;
extern s32 func_L01_00516AA0(s32, s32, s32);

/* Sets whether the player may choose a destination on the map, starting a 25 frame input delay
   when it turns on. With one local player it also shows or hides the two message texts to match. */
void func_L39_005DC180(s32 player, s32 choosing)
{
    if (D_001D81DC_sda != 0) {
        if (choosing != 0 && D_L39_0024C3F8[player] == 0) {
            D_L39_0024C400[player] = 0x19;
        }
        D_L39_0024C3F8[player] = choosing;
        if (*D_L39_00241120 == 1) {
            if (choosing != 0 && D_001D5F30_sda->f18F != 0) {
                func_L01_00516AA0(0x50024, 1, 1);
            } else {
                func_L01_00516AA0(0x50024, 1, 0);
            }
            func_L01_00516AA0(0x50023, 1, 0);
        }
    }
}
/* localdecomp:end func_L39_005DC180 */

/* localdecomp:start func_L39_005DC248 */
extern u8 D_L39_0024C410[];
/* Sets the player's first map screen flag. */
void func_L39_005DC248(s32 player, u8 value) {
    D_L39_0024C410[player] = value;
}
/* localdecomp:end func_L39_005DC248 */

/* localdecomp:start func_L39_005DC260 */
extern u8 D_L39_0024C418[];
/* Returns the player's second map screen flag. */
u8 func_L39_005DC260(s32 player) {
    return D_L39_0024C418[player];
}
/* localdecomp:end func_L39_005DC260 */

/* localdecomp:start func_L39_005DC278 */
extern u8 D_L39_0024C418[];
/* Sets the player's second map screen flag. */
void func_L39_005DC278(s32 player, u8 value) {
    D_L39_0024C418[player] = value;
}
/* localdecomp:end func_L39_005DC278 */

/* localdecomp:start func_L39_005DC290 */
extern u8 D_L39_0024C410_005DC290[] __attribute__((section(".sdata")));
extern u8 D_L39_0024C418_005DC290[] __attribute__((section(".sdata")));
extern s32 D_001D81C8_sda[2];
extern u8 D_001D81D8_sda[8];
extern s32 func_L01_0047C368(s32);
extern s32 func_L39_00610490(s32);

/* Keeps the player's map screen up for the given number of frames if one of its two flags is
   set, and hides it otherwise. Only acts while the player's weapon HUD screen is in state 1. */
void func_L39_005DC290(s32 player, s32 frames) {
    if (func_L39_00610490(func_L01_0047C368(player)) == 1) {
        if (D_L39_0024C418_005DC290[player] != 0 || D_L39_0024C410_005DC290[player] != 0) {
            D_001D81C8_sda[player] = frames;
            D_001D81D8_sda[player] = 0;
            func_L39_005DC068(-1);
        } else {
            func_L39_005DBF90(-1);
        }
    }
}
/* localdecomp:end func_L39_005DC290 */
