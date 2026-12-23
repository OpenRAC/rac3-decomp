#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004DF158.c, which this file was cut from */
extern void *CRYPTO_malloc(s32);

/* localdecomp:start func_L39_004E5090 */
/* from rac4-decomp's func_L00_00520E90 */
typedef struct RandMethod {
    s32 generate;
    s32 mix;
    s32 control;
    s32 state;
    s32 flags;
} RandMethod;

extern RandMethod crypto_shared_generator;
extern s32 crypto_generator_needs_init[];
extern RandMethod *crypto_random_default(s32);

/* crypto_get_random_method: Install the default generator on first use and return the shared
 * generator. */
RandMethod *crypto_get_random_method(void) {
    if (crypto_generator_needs_init[0] != 0) {
        crypto_shared_generator = *crypto_random_default(0);
        crypto_generator_needs_init[0] = 0;
    }
    return &crypto_shared_generator;
}
/* localdecomp:end func_L39_004E5090 */

/* localdecomp:start func_L39_004E5108 */
/* from rac4-decomp's func_L00_00520F08 */
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern s32 ssl_time_now(void *);

/* ssl_time_new: Allocate a timestamp initialized to the current time. Return null on allocation
 * or clock failure. */
s32 ssl_time_new(void) {
    void *storage = CRYPTO_malloc(0xC);
    s32 timestamp = 0;

    if (storage != 0) {
        timestamp = ssl_time_now(storage);
        if (timestamp == 0) {
            CRYPTO_free(storage);
        }
    }
    return timestamp;
}
/* localdecomp:end func_L39_004E5108 */

/* localdecomp:start func_L39_004E5168 */
/* ssl_time_free: Release a timestamp allocated for a session or handshake. */
void ssl_time_free(s32 timestamp) {
    CRYPTO_free((void *)timestamp);
}
/* localdecomp:end func_L39_004E5168 */

/* localdecomp:start func_L39_004E5170 */
extern s32 ssl_time_add_callback[];

/* ssl_time_add: Pass base and the offset in seconds and nanoseconds to the time callback. Return
 * its output pointer or zero. */
s32 ssl_time_add(s32 out, s32 base, s32 seconds, s32 nanoseconds) {
    if (ssl_time_add_callback[0] != 0) {
        return ((s32 (*)(s32, s32, s32, s32))ssl_time_add_callback[0])(out, base, seconds, nanoseconds);
    }
    return 0;
}
/* localdecomp:end func_L39_004E5170 */

LINKER_REMNANT("asm/levels", func_L39_004E51A8);
