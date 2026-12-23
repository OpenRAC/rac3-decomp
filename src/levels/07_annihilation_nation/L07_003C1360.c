#include "common.h"

typedef struct { u8 pad0[0x68]; struct { u8 pad[4]; s32 idx; } *p68; } O_B;

/* declared by functions of L07_003C0710.c, which this file was cut from */
extern u8 D_001426E0[];
typedef struct { u8 pad0[4]; s16 h4; u8 pad6[0x1E]; } E_003C0ED8;
extern E_003C0ED8 D_L07_002BC920[];
extern s32 func_L07_003C1360(s32);

/* localdecomp:start func_L07_003C1360 */
typedef struct {
    u8 pad0[8];
    s32 i8;
    u8 padC[0x18];
} E_003C1360;

extern u8 D_001426E0[];
extern s32 func_L01_0041A4F0(void);

/* Returns the bolt prize for a challenge: the base prize, cut to 33% after one win and 10% after
   more, ten times that in challenge mode, rounded to the nearest 50. */
s32 func_L07_003C1360(s32 challenge) {
    f32 prize;
    s32 times_won;

    prize = (f32)((E_003C1360 *)D_L07_002BC920)[challenge].i8;
    times_won = D_001426E0[challenge + 0x8E];
    if (times_won >= 2) {
        prize *= 0.1f;
    } else if (times_won == 1) {
        prize *= 0.33f;
    }
    if (func_L01_0041A4F0()) {
        prize *= 10.0f;
    }
    return (s32)(prize * 0.02f + 0.5f) * 50;
}
/* localdecomp:end func_L07_003C1360 */
