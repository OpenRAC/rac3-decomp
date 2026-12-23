#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038DF80 */
/* Returns the absolute difference between two angles in radians, taking the short way round: a
   difference of pi or more is replaced by 2*pi minus it. */
float angle_between(float angle_a, float angle_b) {
    register float difference __asm__("$f0");
    register float pi __asm__("$f14");
    register float doubled __asm__("$f1");

    difference = angle_a - angle_b;
    pi = 3.1415927f;
    __asm__ volatile(".word 0" : "+f"(pi));
    difference = __builtin_fabsf(difference);
    if (difference < pi) {
        goto done;
    }
    doubled = pi + pi;
    difference = doubled - difference;
done:
    return difference;
}
/* localdecomp:end func_0038DF80 */
