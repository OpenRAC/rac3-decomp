#include "common.h"

/* localdecomp:start func_L39_006CBC28 */
extern s32 D_L39_00249160 __attribute__((section(".data")));
extern s32 func_L39_0067F168(void *);
extern void func_L39_0068ADC8(void *);

/* mp_team_skin_close: (screen) Close the picker, clear its preview and detach the caller's
 * output pointers. */
void func_L39_006CBC28(void *screen)
{
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
    D_L39_00249160 = -1;
    *(s32 *)((u8 *)screen + 0x2B0) = 0;
    *(s32 *)((u8 *)screen + 0x2A8) = 0;
    *(s32 *)((u8 *)screen + 0x2AC) = 0;
}
/* localdecomp:end func_L39_006CBC28 */
