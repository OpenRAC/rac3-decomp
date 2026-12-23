#include "common.h"

/* localdecomp:start func_L39_0066C7D8 */
extern s32 D_L39_002462E8[2];
extern void func_00381FF0(s32);

/* Looks up, with text_get, the i-th entry of the text number table at D_L39_002462E8, probably
   the team color names. */
void func_L39_0066C7D8(s32 team) {
    func_00381FF0(D_L39_002462E8[team]);
}
/* localdecomp:end func_L39_0066C7D8 */
