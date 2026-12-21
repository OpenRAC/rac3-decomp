#include "common.h"

/* localdecomp:start func_L39_006B0FA8 */
typedef struct { u8 pad[0x10]; s32 firstPanel; s32 secondPanel; } MainMenuFirstPanelData;
extern s32 D_L39_00241128;
__asm__(".extern D_L39_00241128, 16");
extern s32 D_L39_00242910;
__asm__(".extern D_L39_00242910, 16");
extern s32 D_L39_0024BB44;
__asm__(".extern D_L39_0024BB44, 16");
extern s32 D_001DD730_sda;
extern MainMenuFirstPanelData D_L39_003D2880[];
extern s32 func_L01_00516470(s32, f32, f32);
extern void func_L39_0068B058(void *);

/* mp_main_menu_animate: (screen) Slide the two background elements across the screen in mode 12
 * until a mode change is requested. */
void func_L39_006B0FA8(void *screen) {
    if (D_L39_00241128 == 12) {
        /* A pending game mode change freezes the background scroll. */
        if (D_L39_00242910 == -2) {
            MainMenuFirstPanelData *elements = D_L39_003D2880;
            f32 period = D_001DD730_sda;
            f32 phase = (f32)(D_L39_0024BB44 % D_001DD730_sda) / period;
            phase = phase + phase;
            func_L01_00516470(elements->firstPanel, phase + 0.0f, 0.5f);
            func_L01_00516470(elements->secondPanel, phase + -2.0f, 0.5f);
        }
    }
    func_L39_0068B058(screen);
}
/* localdecomp:end func_L39_006B0FA8 */

LINKER_REMNANT("asm/levels", func_L39_006B1078);
