#include "common.h"
#include "names/levels/level_39.h"

typedef struct S_00504410 {
    u8 pad[0x20];
    u8 *f20;
    void (*f24)(void);
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} S_00504410;

/* localdecomp:start func_L39_00504DF8 */
/* ctx_salt_pointer: Returns the address 0x2C bytes into a context, the 8-byte salt that EVP_BytesToKey reads.
 * Parameter arg0 is the context. */
s32 ctx_salt_pointer(s32 ctx) {
    return ctx + 0x2C;
}
/* localdecomp:end func_L39_00504DF8 */
