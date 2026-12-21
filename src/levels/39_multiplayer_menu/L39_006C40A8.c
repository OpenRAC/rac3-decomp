#include "common.h"

/* localdecomp:start func_L39_006C40A8 */
__asm__(".extern D_L39_0024D760, 16");
extern u8 *D_L39_0024D760;
extern s32 func_0038CAD0(void *);
extern void func_L39_006CEA18(void *, s32);
extern s32 func_L39_006D2F18(void *, void *, void *);
extern void func_L39_006C3778(void *, s32, s32, s32);

/* mp_staging_check_clan: (screen) Periodically refresh clan status. Return 1 after leaving an
 * invalid challenge, otherwise 0. */
s32 func_L39_006C40A8(u8 *screen) {
    s32 challenge[2];
    void *clan = *(void **)(D_L39_0024D760 + 0x38);
    func_0038CAD0(screen + 0x2C4);
    if (*(s32 *)(screen + 0x2C4) <= 0) {
        s32 delay;
        func_L39_006CEA18(clan, 0);
        if (*(s32 *)(screen + 0x2CC) == 2) {
            if (func_L39_006D2F18(clan, &challenge[0], &challenge[1]) == 0) {
                func_L39_006C3778(screen, 1, 0, -1);
                return 1;
            }
            delay = 0x2EE;
        } else {
            delay = 0x7530;
        }
        *(s32 *)(screen + 0x2C4) = delay;
    }
    return 0;
}
/* localdecomp:end func_L39_006C40A8 */
