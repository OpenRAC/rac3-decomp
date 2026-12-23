#include "common.h"

typedef struct {
    u8 pad0[0x20];
    void (*f20)(void *, s32, s32);
    u8 pad24[0x4C - 0x24];
    void (*f4C)(void *, s32, s32);
} VT_006AEF20;
typedef struct {
    u8 pad0[0x60];
    VT_006AEF20 *vt;
} OBJ_006AEF20;

/* localdecomp:start func_L39_006AF070 */
extern u8 D_1A5CD0[];
extern s32 *D_00241120;
__asm__(".extern D_00241120, 16");
extern s32 D_002404C0;
__asm__(".extern D_002404C0, 16");
typedef struct LocalPlayersHostStateData {
    u8 pad0[0xF0];
    s16 hostState;
    u8 pad1[0x174 - 0xF2];
    s32 startTime;
    s32 players;
    s16 level;
} LocalPlayersHostStateData;
extern LocalPlayersHostStateData *D_00241640;
__asm__(".extern D_00241640, 16");
typedef struct LocalPlayersWidgetMethods {
    u8 pad0[0xF0];
    void (*close)(void *);
} LocalPlayersWidgetMethods;
typedef struct LocalPlayersWidget {
    u8 pad0[0x60];
    LocalPlayersWidgetMethods *methods;
} LocalPlayersWidget;
extern s32 func_L39_006CC238(s32, s32);
extern void func_L39_006CC2A8(s32, void *, s32);
extern void func_199A20(void);
extern void func_L39_00689A70(void);
extern void func_L39_0059A578(s32, s32);
extern int func_19D510(void);

/* mp_local_players_start: (screen) Set host state 7, schedule the start 600 clock units ahead
 * and hand off to the map loader. */
void func_L39_006AF070(LocalPlayersWidget *screen)
{
    u8 *network = D_1A5CD0;
    s32 option;
    s32 level;

    option = func_L39_006CC238(3, *(s32 *)(network + 0x5F4));
    if (option < 8) {
        func_L39_006CC2A8(3, network + 0x5F4, option + 8);
    }
    D_00241640->hostState = 7;
    D_00241640->startTime = *(s32 *)(network + 0x128) + 600;
    func_199A20();
    screen->methods->close(screen);
    func_L39_00689A70();
    *(s32 *)(network + 0x130) = *D_00241120;
    D_00241640->players = *D_00241120;
    level = D_00241640->level;
    if (*D_00241120 >= 2 && level <= 45) {
        level += 10;
    }
    func_L39_0059A578(level, 0);
    D_002404C0 = func_19D510();
}
/* localdecomp:end func_L39_006AF070 */

LINKER_REMNANT("asm/levels", func_L39_006AF160);
