#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F5670 */
/* des_method_schedule_size_a: Stores 0x80 (the size of one DES key schedule) in *out and returns 0. */
s32 des_method_schedule_size_a(s32 *size_out) {
    *size_out = 0x80;
    return 0;
}
/* localdecomp:end func_L39_004F5670 */

/* localdecomp:start func_L39_004F5680 */
extern void des_set_key_decrypt(void);

/* des_method_init_a: Calls `des_set_key_decrypt` and returns 0. */
s32 des_method_init_a(void) {
    des_set_key_decrypt();
    return 0;
}
/* localdecomp:end func_L39_004F5680 */

/* localdecomp:start func_L39_004F56A0 */
extern void des_crypt_block();
/* des_method_init_b: Calls `des_crypt_block` and returns 0. */
s32 des_method_init_b(void) {
    des_crypt_block();
    return 0;
}
/* localdecomp:end func_L39_004F56A0 */

/* localdecomp:start func_L39_004F56C0 */
/* des_method_const_9_a: Returns the constant 9. */
s32 des_method_const_9_a(void) {
    return 9;
}
/* localdecomp:end func_L39_004F56C0 */

/* localdecomp:start func_L39_004F56C8 */
/* des_method_block_size_a: Stores 8 (the DES block size in bytes) in *a1 and returns 0. The first argument is unused. */
s32 des_method_block_size_a(s32 a0, s32 *size_out) {
    *size_out = 8;
    return 0;
}
/* localdecomp:end func_L39_004F56C8 */

/* localdecomp:start func_L39_004F56D8 */
/* des_method_schedule_size_b: Stores 0x80 (one DES key schedule) in *p and returns 0. */
s32 des_method_schedule_size_b(s32 *size_out) {
    *size_out = 0x80;
    return 0;
}
/* localdecomp:end func_L39_004F56D8 */

/* localdecomp:start func_L39_004F56E8 */
/* `des_set_key_schedule` is the DES key-schedule setup (destination schedule, 8-byte key) */
extern void des_set_key_schedule(void *schedule, void *key);

/* des_method_set_key: Builds a DES key schedule: calls `des_set_key_schedule` with the schedule buffer and the 8-byte key, and returns 0. */
s32 des_method_set_key(void *schedule, void *key) {
    des_set_key_schedule(schedule, key);
    return 0;
}
/* localdecomp:end func_L39_004F56E8 */

/* localdecomp:start func_L39_004F5708 */
extern void des_crypt_block();
/* des_method_init_c: Calls `des_crypt_block` and returns 0. */
s32 des_method_init_c(void) {
    des_crypt_block();
    return 0;
}
/* localdecomp:end func_L39_004F5708 */

/* localdecomp:start func_L39_004F5728 */
/* des_method_const_9_b: Returns the constant 9. */
s32 des_method_const_9_b(void) {
    return 9;
}
/* localdecomp:end func_L39_004F5728 */

/* localdecomp:start func_L39_004F5730 */
/* des_method_block_size_b: Stores 8 (the block size in bytes) in *arg1 and returns 0. The first argument is unused. */
s32 des_method_block_size_b(void *arg0, s32 *size_out) {
    *size_out = 8;
    return 0;
}
/* localdecomp:end func_L39_004F5730 */

/* localdecomp:start func_L39_004F5740 */
/* des3_method_schedule_size: Stores 0x180 (three DES key schedules) in *out and returns 0. */
s32 des3_method_schedule_size(s32 *size_out) {
    *size_out = 0x180;
    return 0;
}
/* localdecomp:end func_L39_004F5740 */
