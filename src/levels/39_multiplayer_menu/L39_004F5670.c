#include "common.h"

/* localdecomp:start func_L39_004F5670 */
/* des_method_schedule_size_a: Stores 0x80 (the size of one DES key schedule) in *out and returns 0. */
s32 func_L39_004F5670(s32 *size_out) {
    *size_out = 0x80;
    return 0;
}
/* localdecomp:end func_L39_004F5670 */

/* localdecomp:start func_L39_004F5680 */
extern void func_L39_004F63B8(void);

/* des_method_init_a: Calls func_L39_004F63B8 and returns 0. */
s32 func_L39_004F5680(void) {
    func_L39_004F63B8();
    return 0;
}
/* localdecomp:end func_L39_004F5680 */

/* localdecomp:start func_L39_004F56A0 */
extern void func_L39_004F66E8();
/* des_method_init_b: Calls func_L39_004F66E8 and returns 0. */
s32 func_L39_004F56A0(void) {
    func_L39_004F66E8();
    return 0;
}
/* localdecomp:end func_L39_004F56A0 */

/* localdecomp:start func_L39_004F56C0 */
/* des_method_const_9_a: Returns the constant 9. */
s32 func_L39_004F56C0(void) {
    return 9;
}
/* localdecomp:end func_L39_004F56C0 */

/* localdecomp:start func_L39_004F56C8 */
/* des_method_block_size_a: Stores 8 (the DES block size in bytes) in *a1 and returns 0. The first argument is unused. */
s32 func_L39_004F56C8(s32 a0, s32 *size_out) {
    *size_out = 8;
    return 0;
}
/* localdecomp:end func_L39_004F56C8 */

/* localdecomp:start func_L39_004F56D8 */
/* des_method_schedule_size_b: Stores 0x80 (one DES key schedule) in *p and returns 0. */
s32 func_L39_004F56D8(s32 *size_out) {
    *size_out = 0x80;
    return 0;
}
/* localdecomp:end func_L39_004F56D8 */

/* localdecomp:start func_L39_004F56E8 */
/* func_L39_004F6420 is the DES key-schedule setup (destination schedule, 8-byte key) */
extern void func_L39_004F6420(void *schedule, void *key);

/* des_method_set_key: Builds a DES key schedule: calls func_L39_004F6420 with the schedule buffer and the 8-byte key, and returns 0. */
s32 func_L39_004F56E8(void *schedule, void *key) {
    func_L39_004F6420(schedule, key);
    return 0;
}
/* localdecomp:end func_L39_004F56E8 */

/* localdecomp:start func_L39_004F5708 */
extern void func_L39_004F66E8();
/* des_method_init_c: Calls func_L39_004F66E8 and returns 0. */
s32 func_L39_004F5708(void) {
    func_L39_004F66E8();
    return 0;
}
/* localdecomp:end func_L39_004F5708 */

/* localdecomp:start func_L39_004F5728 */
/* des_method_const_9_b: Returns the constant 9. */
s32 func_L39_004F5728(void) {
    return 9;
}
/* localdecomp:end func_L39_004F5728 */

/* localdecomp:start func_L39_004F5730 */
/* des_method_block_size_b: Stores 8 (the block size in bytes) in *arg1 and returns 0. The first argument is unused. */
s32 func_L39_004F5730(void *arg0, s32 *size_out) {
    *size_out = 8;
    return 0;
}
/* localdecomp:end func_L39_004F5730 */

/* localdecomp:start func_L39_004F5740 */
/* des3_method_schedule_size: Stores 0x180 (three DES key schedules) in *out and returns 0. */
s32 func_L39_004F5740(s32 *size_out) {
    *size_out = 0x180;
    return 0;
}
/* localdecomp:end func_L39_004F5740 */
