#include "common.h"

/* declared by functions of L39_004DF158.c, which this file was cut from */
extern void *func_L39_004BEED8(s32);

/* localdecomp:start func_L39_004E5090 */
/* from rac4-decomp's func_L00_00520E90 */
typedef struct CryptoGetRandomMethodView_004E5090 {
    s32 generate;
    s32 mix;
    s32 control;
    s32 state;
    s32 flags;
} CryptoGetRandomMethodView_004E5090;

extern CryptoGetRandomMethodView_004E5090 D_L39_0046D330;
extern s32 D_L39_0046D344[];
extern CryptoGetRandomMethodView_004E5090 *func_L39_004E9D70(s32);

/* crypto_get_random_method: Install the default generator on first use and return the shared
 * generator. */
CryptoGetRandomMethodView_004E5090 *func_L39_004E5090(void) {
    if (D_L39_0046D344[0] != 0) {
        D_L39_0046D330 = *func_L39_004E9D70(0);
        D_L39_0046D344[0] = 0;
    }
    return &D_L39_0046D330;
}
/* localdecomp:end func_L39_004E5090 */

/* localdecomp:start func_L39_004E5108 */
/* from rac4-decomp's func_L00_00520F08 */
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern s32 func_L39_004E4C68(void *);

/* ssl_time_new: Allocate a timestamp initialized to the current time. Return null on allocation
 * or clock failure. */
s32 func_L39_004E5108(void) {
    void *storage = func_L39_004BEED8(0xC);
    s32 timestamp = 0;

    if (storage != 0) {
        timestamp = func_L39_004E4C68(storage);
        if (timestamp == 0) {
            func_L39_004BEF28(storage);
        }
    }
    return timestamp;
}
/* localdecomp:end func_L39_004E5108 */

/* localdecomp:start func_L39_004E5168 */
/* ssl_time_free: Release a timestamp allocated for a session or handshake. */
void func_L39_004E5168(s32 timestamp) {
    func_L39_004BEF28((void *)timestamp);
}
/* localdecomp:end func_L39_004E5168 */

/* localdecomp:start func_L39_004E5170 */
extern s32 D_L39_0046D348[];

/* ssl_time_add: Pass base and the offset in seconds and nanoseconds to the time callback. Return
 * its output pointer or zero. */
s32 func_L39_004E5170(s32 out, s32 base, s32 seconds, s32 nanoseconds) {
    if (D_L39_0046D348[0] != 0) {
        return ((s32 (*)(s32, s32, s32, s32))D_L39_0046D348[0])(out, base, seconds, nanoseconds);
    }
    return 0;
}
/* localdecomp:end func_L39_004E5170 */

LINKER_REMNANT("asm/levels", func_L39_004E51A8);
