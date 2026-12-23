#include "common.h"

/* localdecomp:start func_L39_0061E0A8 */
/* Always returns 0; probably an empty method of a guber vtable. */
s32 func_L39_0061E0A8(void) {
    return 0;
}
/* localdecomp:end func_L39_0061E0A8 */

/* localdecomp:start func_L39_0061E0B0 */
/* Returns whether the word at +0x18 of the object equals `value`. */
s32 func_L39_0061E0B0(u8 *object, s32 value) {
    return *(s32 *)(object + 0x18) == value;
}
/* localdecomp:end func_L39_0061E0B0 */

/* localdecomp:start func_L39_0061E0C0 */
extern void func_L39_0061E3B8(s32);
extern void func_L39_0061E4D0(s32);
extern void func_L39_0061E5E8(s32);
extern void func_L39_0061E700(s32);
extern void func_L39_0061E818(s32);
extern void func_L39_0061E930(s32);
extern void func_L39_0061EA48(s32);
extern void func_L39_0061EB60(s32);

/* Initializes the 8 owned-record pools, one per guber type. */
void func_L39_0061E0C0(void) {
    func_L39_0061E3B8(0);
    func_L39_0061E4D0(1);
    func_L39_0061E5E8(2);
    func_L39_0061E700(3);
    func_L39_0061E818(4);
    func_L39_0061E930(5);
    func_L39_0061EA48(6);
    func_L39_0061EB60(7);
}
/* localdecomp:end func_L39_0061E0C0 */
