#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BCDE0.c, which this file was cut from */
typedef struct LhashRetrieveView {
    u8 _00[0x88];
    long f88;
    long f90;
    u8 _98[8];
    s32 fA0;
} LhashRetrieveView;
extern s32 **lh_find_slot(LhashRetrieveView *, s32, s32 *);

/* localdecomp:start func_L39_004BEC38 */
typedef struct {
    s32 num;
    char **data;
} CryptoLockNameStack;

extern char crypto_unknown_lock_name[];
extern char *crypto_lock_names[];
extern CryptoLockNameStack *crypto_extra_locks __attribute__((section(".data")));

/* crypto_lock_name: Return the built-in or application lock name at index, using a fallback for
 * unknown locks. */
char *crypto_lock_name(s32 index) {
    char *name;

    if (index < 0)
        name = crypto_unknown_lock_name;
    else if (index < 27)
        name = crypto_lock_names[index];
    else if (crypto_extra_locks == 0)
        name = crypto_unknown_lock_name;
    else if (index - 27 >= crypto_extra_locks->num)
        name = crypto_unknown_lock_name;
    else
        name = crypto_extra_locks->data[index - 27];
    return name;
}
/* localdecomp:end func_L39_004BEC38 */

LINKER_REMNANT("asm/levels", func_L39_004BECA0);
