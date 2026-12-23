#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BEE98.c's earlier functions */
extern void func_003BC768();
extern void func_003BDF40();

/* localdecomp:start func_003BF030 */
extern void func_003BDF40();
extern void func_003BC768();
 
/* Leaves a front-end screen: resets the state cleared by func_003BDF40 and removes the scene's
   mobys. */
void func_003BF030(void) {
    func_003BDF40();
    func_003BC768();
}
/* localdecomp:end func_003BF030 */
