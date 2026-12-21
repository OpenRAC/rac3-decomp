#include "common.h"

/* localdecomp:start func_L39_006C5B30 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_006C5B30(void *);

extern s32 func_L39_0067F168();
/* mp_stats_close: (screen) Pop the GUI slot and close the Stats widgets. */
void func_L39_006C5B30(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006C5B30 */

/* localdecomp:start func_L39_006C5B60 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 pad[2];
} S_006C5B60;

typedef struct {
    u8 pad[0xB8];
    void (*setEditText)(void *, void *);
} StatsWidgetMethods;

typedef struct {
    u8 pad[0x60];
    StatsWidgetMethods *methods;
} StatsWidget;

extern S_006C5B60 D_L39_004B1768[][25];
extern u8 D_L39_00249780[];
extern u8 D_L39_00249788[];
extern u8 D_L39_00249758[];
extern char D_L39_0024D3E0[256] __attribute__((section(".sdata")));
extern void *func_00381FF0(s32);
extern s32 func_00120048(char *, char *, ...);

/* mp_stats_set_heading: (screen) Read the stat id and title for the current tab and choice.
 * Label the rank range and clear the local score and rank. */
void func_L39_006C5B60(u8 *screen) {
    *(u8 *)(screen + 0xBB0) = *(s32 *)(screen + 0xD4C) == 1;
    (*(StatsWidget **)(screen + 0x130))->methods->setEditText(*(StatsWidget **)(screen + 0x130), func_00381FF0(D_L39_004B1768[*(s32 *)(screen + 0xD4C)][*(s32 *)(screen + 0xB64)].f4));
    if (*(s32 *)(screen + 0xBA8) == 1) {
        func_00120048(D_L39_0024D3E0, (char *)D_L39_00249780, func_00381FF0(0x190A));
    } else {
        func_00120048(D_L39_0024D3E0, (char *)D_L39_00249788, func_00381FF0(0x190B),
                      *(s32 *)(screen + 0xBA8), *(s32 *)(screen + 0xBA8) + *(s32 *)(screen + 0x2B8) - 1);
    }
    (*(StatsWidget **)(screen + 0x140))->methods->setEditText(*(StatsWidget **)(screen + 0x140), D_L39_0024D3E0);
    (*(StatsWidget **)(screen + 0x148))->methods->setEditText(*(StatsWidget **)(screen + 0x148), D_L39_00249758);
    (*(StatsWidget **)(screen + 0x144))->methods->setEditText(*(StatsWidget **)(screen + 0x144), D_L39_00249758);
    *(s32 *)(screen + 0xBA4) = D_L39_004B1768[*(s32 *)(screen + 0xD4C)][*(s32 *)(screen + 0xB64)].f0;
}
/* localdecomp:end func_L39_006C5B60 */
