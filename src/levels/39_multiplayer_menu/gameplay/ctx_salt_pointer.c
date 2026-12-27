#include "common.h"
#include "names/levels/level_39.h"


/* localdecomp:start func_L39_00504DF8 */
/*
 * Returns the address 0x2C bytes into a context, the 8-byte salt that EVP_BytesToKey reads.
 * Parameter arg0 is the context.
 */
s32 ctx_salt_pointer(s32 ctx) {
    return ctx + 0x2C;
}
/* localdecomp:end func_L39_00504DF8 */
