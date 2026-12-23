#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B0140(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B0140 */
// Declare the external game function target matching address 0x0011ECD0
extern void func_0011ECD0(s32 parameter);

/* Calls func_0011ECD0(1), probably rotating the ready queue of priority 1 so that other threads
   of the movie player get to run. */
void func_003B0140(void) {
    // Calling this function with 1 triggers the 'li $a0, 1' optimization pass, 
    // which naturally slides directly into the jal branch delay slot at offset c:
    func_0011ECD0(1);
}
/* localdecomp:end func_003B0140 */

/* localdecomp:start func_003B0160 */
extern s32 func_003B0760();
extern s32 D_001DA0B8[];

/* Passes the global audio decoder to func_003B0760, which tells whether enough sound has been
   sent to start playback; the result is left as the return value. */
void func_003B0160(void) {
    func_003B0760(D_001DA0B8[0]);
}
/* localdecomp:end func_003B0160 */
