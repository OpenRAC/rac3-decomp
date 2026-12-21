#include "common.h"

/* localdecomp:start func_L39_004DB0D8 */
extern s32 D_L39_0046A354 __attribute__((section(".data")));
extern char D_L39_004761B8[];
s32 func_L39_004FE6B0(void *);

/* ssl_register_method_ranges_once: Register the table of method factories, size ranges and flags
 * on the first SSL startup. Return zero. */
s32 func_L39_004DB0D8(void) {
    if (D_L39_0046A354 != 0) {
        D_L39_0046A354 = 0;
        func_L39_004FE6B0(D_L39_004761B8);
    }
    return 0;
}
/* localdecomp:end func_L39_004DB0D8 */

/* localdecomp:start func_L39_004DB110 */
extern s32 func_L39_004BC6C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void *func_L39_004BEED8(s32 arg0);
typedef struct {
    s32 length;
    s32 data;
    s32 capacity;
} Buffer_004DB110;

/* from rac4-decomp's func_L00_00516F10, renamed */
/* buf_mem_new: Return an empty growable SSL buffer or null with an allocation error. */
void *func_L39_004DB110(void) {
    Buffer_004DB110 *buffer = (Buffer_004DB110 *)func_L39_004BEED8(0xC);
    if (buffer != 0) {
        buffer->length = 0;
        buffer->capacity = 0;
        buffer->data = 0;
        return buffer;
    }
    func_L39_004BC6C8(7, 0x65, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004DB110 */
