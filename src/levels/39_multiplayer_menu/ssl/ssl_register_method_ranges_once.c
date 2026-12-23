#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004DB0D8 */
extern s32 ssl_method_ranges_pending __attribute__((section(".data")));
extern char ssl_method_ranges[];
s32 range_table_register_all(void *);

/* ssl_register_method_ranges_once: Register the table of method factories, size ranges and flags
 * on the first SSL startup. Return zero. */
s32 ssl_register_method_ranges_once(void) {
    if (ssl_method_ranges_pending != 0) {
        ssl_method_ranges_pending = 0;
        range_table_register_all(ssl_method_ranges);
    }
    return 0;
}
/* localdecomp:end func_L39_004DB0D8 */

/* localdecomp:start func_L39_004DB110 */
extern s32 ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void *CRYPTO_malloc(s32 arg0);
typedef struct {
    s32 length;
    s32 data;
    s32 capacity;
} BufMem;

/* from rac4-decomp's func_L00_00516F10, renamed */
/* buf_mem_new: Return an empty growable SSL buffer or null with an allocation error. */
void *buf_mem_new(void) {
    BufMem *buffer = (BufMem *)CRYPTO_malloc(0xC);
    if (buffer != 0) {
        buffer->length = 0;
        buffer->capacity = 0;
        buffer->data = 0;
        return buffer;
    }
    ERR_put_error(7, 0x65, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004DB110 */
