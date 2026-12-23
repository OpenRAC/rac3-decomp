#include "common.h"

/* localdecomp:start func_L39_005E9FA0 */
typedef struct { s32 value; s32 min; s32 max; } Ent_005E9FA0;
typedef struct {
    u8 pad0[0x14];
    s32 invert_y[3][4];
    s32 invert_x[3][4];
    s32 speed[3][4];
    u8 pada4[0xAE - 0xA4];
    u8 xae[16];
} Sel_005E9FA0;
extern s32 func_L01_00517688(void);
extern s32 *func_003B9BD0(s32);
extern s32 func_003B9C58(s32 *);
extern s32 func_L39_005F3548(s32, s32, s32);
extern void func_L39_005EAD50(void);
extern u8 *func_L39_0061BF38(s32);
extern Ent_005E9FA0 D_L39_0049A498[][4];
extern s32 D_L39_0024C890[] __attribute__((section(".sdata")));
extern Sel_005E9FA0 D_001A5810;
extern s32 D_001A58D0[][8];
extern s32 D_001A5930[][8];
extern s32 D_001A5990[][8];
extern s32 D_001D8584_sda;
__asm__(".extern D_001D8584_sda, 4");

/* Cross, Left or Right on a row: steps that row's value (except the slider row 3), then copies
   all the camera choices into the player settings and the per-slot camera arrays. Changing row
   0, the camera mode, reloads the other rows first. */
void func_L39_005E9FA0(s32 screen) {
    s32 row = 0;
    s32 context = 0;
    s32 player_slot;

    switch (func_L01_00517688()) {
    case 0: row = 0; break;
    case 1: row = 1; break;
    case 2: row = 2; break;
    case 3: row = 3; break;
    default: break;
    }
    context = func_L01_00517688();
    row = func_003B9C58(func_003B9BD0(row));
    func_L39_005F3548(3, 0, 0);
    if (row != 3) {
        D_L39_0049A498[row][context].value++;
        if (D_L39_0049A498[row][context].max < D_L39_0049A498[row][context].value) {
            D_L39_0049A498[row][context].value = D_L39_0049A498[row][context].min;
        }
    }
    switch (D_L39_0049A498[0][context].value) {
    case 0: D_L39_0024C890[context] = 0; break;
    case 1: D_L39_0024C890[context] = 2; break;
    case 2: D_L39_0024C890[context] = 1; break;
    }
    if (row == 0) {
        func_L39_005EAD50();
    }
    D_001A5810.invert_y[D_L39_0024C890[context]][context] = D_L39_0049A498[1][context].value;
    D_001A5810.invert_x[D_L39_0024C890[context]][context] = D_L39_0049A498[2][context].value;
    D_001A5810.xae[D_001D8584_sda] = *(u8 *)&D_L39_0049A498[4][context];
    D_001A5810.xae[8] = *(u8 *)&D_L39_0049A498[5][context];
    player_slot = *(s32 *)(func_L39_0061BF38(context) + 0x2544);
    D_001A58D0[D_L39_0024C890[context]][player_slot] = D_001A5810.invert_y[D_L39_0024C890[context]][context];
    D_001A5930[D_L39_0024C890[context]][player_slot] = D_001A5810.invert_x[D_L39_0024C890[context]][context];
    D_001A5990[D_L39_0024C890[context]][player_slot] = D_001A5810.speed[D_L39_0024C890[context]][context];
}
/* localdecomp:end func_L39_005E9FA0 */
