#include "common.h"

/* localdecomp:start func_L39_00695328 */
/*
 * Returns 1 and asks for screen 8 (CLAN) when the clan record is idle and the player has no
 * clan; otherwise returns 0.
 */
extern void *D_0024D760[];
extern void *D_001DC204_sda;

/* Returns 1 and asks for screen 8 (CLAN) when the player has no clan (id -1) and is not flagged
   as leader (+0x34, probably); otherwise returns 0. */
s32 func_L39_00695328(void)
{
    u8 *clan;
    s32 redirected;

    clan = (u8 *)D_0024D760[0];
    clan = *(u8 **)(clan + 0x38);
    redirected = 0;
    if (clan[0x34] == 0) {
        if (*(s32 *)clan == -1) {
            *(s32 *)((u8 *)D_001DC204_sda + 0x284) = 8;
            redirected = 1;
        }
    }
    return redirected;
}
/* localdecomp:end func_L39_00695328 */
