#include "common.h"

/* localdecomp:start func_L39_005A5B98 */
typedef struct G_005A5B98 {
    u8 pad0[0x24];
    s32 load_errors;
    u8 pad28[0x15C - 0x28];
    s32 state;
    u8 pad160[4];
    s32 queued_state;
    u8 pad168[4];
    s32 error_code;
} G_005A5B98;

extern G_005A5B98 D_001A43E0;
extern s32 D_L39_002403FC;
extern s32 D_L39_002403F8;
__asm__(".extern D_001D7998_sda, 4");
extern void (*D_001D7998_sda)(void);

/* Waits for the save to finish (probably save screen state 25): goes to the save failed message
   (24) on an error, otherwise to state 1, and runs the after-save callback once. */
void func_L39_005A5B98(void) {
    s32 flags = D_L39_002403FC & ~2;

    D_L39_002403FC = flags;
    if (D_001A43E0.state == 2) {
        if (D_001A43E0.queued_state < 0) {
            if (D_001A43E0.error_code != 0 || D_001A43E0.load_errors != 0) {
                D_L39_002403FC = flags | 0x40;
                D_L39_002403F8 = 0x18;
            } else {
                D_L39_002403F8 = 1;
            }
            if (D_001D7998_sda != 0) {
                D_001D7998_sda();
                D_001D7998_sda = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_005A5B98 */
