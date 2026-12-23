#include "common.h"

/* declared by functions of L39_0066F948.c, which this file was cut from */
extern u8 *D_L39_00241640[];

/* localdecomp:start func_L39_00672248 */
typedef struct { u8 p0[0x1A14]; u8 b1A14; u8 p1A15[0xB33]; s32 w2548; u8 p254C[0xC]; s32 *w2558; } O_00672248;
typedef struct { u8 p0[0x88]; f32 f88[8]; u8 pA8[0x14]; u8 bBC; u8 bBD; } G_00672248;
extern G_00672248 D_001A5CD0;
extern O_00672248 *D_L39_0024CE20[] __attribute__((section(".sdata")));
extern f32 D_001A6A5C[];
extern f32 D_001A6A48[];
extern u8 *D_L39_00241640_00672248[] __attribute__((section(".sdata")));
extern void *func_0011D534(void *, s32, s32);
extern s32 func_00197550(s32);
extern void func_00196208(void);

/* Decides once per match whether it counts for ratings (at least two players and two teams, with
   other conditions) and, if it does, subtracts a penalty from the rating in advance and requests
   a report, so leaving early keeps the loss. */
void func_L39_00672248(void) {
    u8 team_seen[8];
    s32 i;
    s32 j;
    s32 players = 0;
    s32 teams = 0;
    s32 locals = 0;

    func_0011D534(team_seen, 0, 8);
    D_001A5CD0.bBD = 1;
    for (i = 0; i < 8; i++) {
        if (D_L39_0024CE20[i] != 0) {
            s32 account;
            s32 team;
            if (team_seen[D_L39_0024CE20[i]->w2548] == 0) {
                team_seen[D_L39_0024CE20[i]->w2548] = 1;
                teams++;
            }
            players++;
            account = *D_L39_0024CE20[i]->w2558;
            team = D_L39_0024CE20[i]->w2548;
            if (D_L39_0024CE20[i]->b1A14 != 0) locals++;
            j = i + 1;
            while (j < 8) {
                if (D_L39_0024CE20[j] != 0 && *D_L39_0024CE20[j]->w2558 == account) {
                    if (D_L39_0024CE20[j]->w2548 != team) {
                        D_001A5CD0.bBD = 0;
                        break;
                    }
                }
                j++;
            }
        }
    }
    if (locals >= 2 && D_001A6A5C[0] <= 0.0f) D_001A5CD0.bBD = 0;
    if (D_001A5CD0.bBD == 0 || players < 2 || teams < 2) D_001A5CD0.bBD = 0;
    D_001A5CD0.bBC = 1;
    if (D_001A5CD0.bBD != 0) {
        s32 rating_index = func_00197550(*(s32 *)(D_L39_00241640_00672248[0] + 0x180));
        D_001A5CD0.f88[rating_index] -= D_001A6A48[0];
        func_00196208();
    }
}
/* localdecomp:end func_L39_00672248 */
