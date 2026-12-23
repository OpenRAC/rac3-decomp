#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A3550 */
extern void (*D_001D7960_sda)(void);
typedef struct {
    u8 reserved[0x16C];
    s32 flag16C;
    u8 reserved170[0xC];
    s32 field17C;
} MpCardLoadDoneView;
extern MpCardLoadDoneView mp_memcard_block_us;

/* Calls the pending callback in global D_001D7960_sda if there is one and clears it, sets a flag
 * when flag16C is 0, and writes 1 to the word at 0x00240578. */
void save_card_state_load_done(void) {
    void (*callback)(void) = D_001D7960_sda;
    if (callback != 0) {
        callback();
        D_001D7960_sda = 0;
    }
    if (mp_memcard_block_us.flag16C == 0) {
        mp_memcard_block_us.field17C = 1;
    }
    *(s32 *)0x00240578 = 1;
}
/* localdecomp:end func_L39_005A3550 */
