#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 pad[0x15C]; s32 manager_state; u8 pad2[4]; s32 job; u8 pad3[4]; s32 error; } S_396BC0;
extern S_396BC0 D_142430_0039BD90;
extern s32 D_001D4CEC_0039BD90;
extern s32 D_001D4CE8_0039BD90;
/* localdecomp:start func_0039BD90 */
extern S_396BC0 D_142430_0039BD90;
extern s32 D_001D4CEC_0039BD90;
extern s32 D_001D4CE8_0039BD90;
/* Save screen state 23: clears the load request and, once the card is free, shows the load
   failure message if the load hit an error. */
void func_0039BD90(void) {
    S_396BC0 *card = &D_142430_0039BD90;
    D_001D4CEC_0039BD90 &= ~4;
    if (card->manager_state == 2 && card->job < 0) {
        if (card->error != 0) {
            D_001D4CEC_0039BD90 |= 0x40;
            D_001D4CE8_0039BD90 = 0x16;
        } else {
            D_001D4CE8_0039BD90 = card->manager_state;
        }
    }
}
/* localdecomp:end func_0039BD90 */
