#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *D_001D99A0;
extern s32 func_003823D0(s32);
extern s32 func_00382360(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00382410 */
__asm__(".extern D_001D99A0, 16");
__asm__(".extern D_001D52FC, 16");
extern void *D_001D52FC;
/* Returns the text id to use for a given id: the entry's alternate id (the halfword at +0xC)
   when it has one and the byte at D_001D52FC+0x550 is set, otherwise the id itself. */
s32 func_00382410(id)
s32 id;
{
    s32 index = func_00382360(id);
    register s32 alternate __asm__("$4") = *(s16 *)((u8 *)D_001D99A0 + (index * 0x10) + 0xC);
    register s32 chosen __asm__("$2") = id;
    if (alternate > 0) {
        register u8 flag __asm__("$3");
        chosen = (s32)D_001D52FC;
        flag = *(volatile u8 *)(chosen + 0x550);
        chosen = alternate;
        __asm__ volatile("" : "+r"(chosen));
        if (flag == 0) {
            chosen = id;
        }
    }
    return chosen;
}
/* localdecomp:end func_00382410 */

/* localdecomp:start func_00382468 */
extern s32 func_00382410();
/* Looks up the string for the id func_00382410 chooses; the id is passed through in a0. */
void func_00382468(void) {
    func_003823D0(func_00382410());
}
/* localdecomp:end func_00382468 */

/* localdecomp:start func_00382490 */
extern s32 D_001D5688;
/* Resets the boot screen's idle frame counter. */
void func_00382490(void) { D_001D5688 = 0; }
/* localdecomp:end func_00382490 */

/* US draft of func_00382498 (rac3-uya-decomp func_003824B8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


extern s32 D_001D5680;

/* localdecomp:start func_00382498 */
extern s32 D_001D5680;
/* Sets an 8-frame cooldown before the boot screen reacts to its four-button combination again. */
void func_00382498(void) { D_001D5680 = 8; }
/* localdecomp:end func_00382498 */

/* localdecomp:start func_003824A8 */
extern void func_003980A0();
extern u8 D_001D5790[];
 
/* Calls func_003980A0 with the string or record at D_001D5790 and two zeros. */
void func_003824A8(void) {
    func_003980A0(D_001D5790, 0, 0);
}
/* localdecomp:end func_003824A8 */
