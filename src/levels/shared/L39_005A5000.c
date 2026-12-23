#include "common.h"

ASM_FUNC("asm/levels", func_L39_005A5000);

/* localdecomp:start func_L39_005A5010 */
__asm__(".extern D_L39_0024BE78, 16");
__asm__(".extern D_L39_0024BE74, 16");
__asm__(".extern D_L39_002403FC, 16");
__asm__(".extern D_L39_002403F8, 16");
typedef struct {
    char pad00[8];
    int card_type;
    char pad0c[4];
    int info_result;
    char pad14[0x10];
    int load_errors;
    char pad28[0x144];
    int error_code;
} S_5A5010;
extern S_5A5010 D_001A43E0;
extern char D_L39_0024BE78;
extern int D_L39_0024BE74;
extern int D_L39_002403FC;
extern int D_L39_002403F8;
extern int D_001D4CE8_sda __attribute__((section(".sdata")));
extern void (*D_L39_004992B8[])(void);

/* Runs the level's save screen once per frame: notes card trouble, moves to the failure states
   when a save or load has failed, calls the current state's handler and counts the frames spent
   in that state. */
void func_L39_005A5010(void) {
    int previous_state;
    if (D_001A43E0.error_code != 0 || (D_001A43E0.card_type == 2 && D_001A43E0.info_result != 0) || D_001A43E0.load_errors > 0)
        D_L39_0024BE78 = 1;
    previous_state = D_001D4CE8_sda;
    if (D_L39_002403FC & 0x80) {
        D_L39_002403F8 = 24;
        D_L39_002403FC = (D_L39_002403FC & ~0x80) | 0x40;
    }
    if (D_L39_002403FC & 0x100) {
        D_L39_002403F8 = 22;
        D_L39_002403FC = (D_L39_002403FC & ~0x100) | 0x40;
    }
    D_L39_004992B8[D_L39_002403F8]();
    D_L39_0024BE74++;
    if (D_L39_002403F8 != previous_state)
        D_L39_0024BE74 = 0;
}
/* localdecomp:end func_L39_005A5010 */
