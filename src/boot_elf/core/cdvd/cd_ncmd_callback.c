#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012AA78 */
extern s32 func_0012B098(s32);
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern s32 D_15A140;
extern void *D_15A144;

/* Sets the disc command completion callback, saving the caller's $gp with it, and returns the
   previous one. Returns 0 and changes nothing while a command is in progress. */
s32 func_0012AA78(s32 callback) {
    s32 previous;
    s32 interrupts_were_enabled;

    if (func_0012B098(1) != 0) {
        return 0;
    }
    interrupts_were_enabled = func_00124920();
    previous = D_15A140;
    D_15A140 = callback;
    *(void * volatile *)&D_15A144 = CpuGp();
    if (interrupts_were_enabled != 0) {
        func_00124970();
    }
    return previous;
}
/* localdecomp:end func_0012AA78 */

/* localdecomp:start func_0012AAE0 */
extern volatile int D_0013F914;
extern volatile int D_0013F920;
extern volatile int D_0013F928;
extern volatile int D_0013F934;
extern volatile int D_0013F960;
extern volatile int D_0013F964;
extern int D_15A140;
extern void func_0011EE50(s32);

/* Completion handler for a disc command: records the command number from the reply, releases the
   command semaphore and, if a callback thread and callback exist, wakes the thread. Otherwise
   clears the busy flag. Command 11 only clears the state. */
void func_0012AAE0(s32 *reply) {
    u64 callback_thread;

    D_0013F960 = reply[0];
    D_0013F964 = D_0013F960;
    if (D_0013F960 == 11) {
        D_0013F960 = 0;
        D_0013F934 = 0;
        return;
    }
    func_0011EE50(D_0013F928);
    callback_thread = D_0013F914;
    if (callback_thread != 0 && D_15A140 != 0) {
        func_0011EE50(D_0013F920);
    } else {
        D_0013F934 = 0;
    }
    D_0013F960 = 0;
}
/* localdecomp:end func_0012AAE0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012AB80);
