#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050DF38 */
typedef struct {
    u8 *data;
    u32 remaining;
} Cursor;
typedef struct {
    u8 prefix[12];
    Cursor cursor;
} Input;

/* from rac4-decomp's func_0040BAB8, renamed */
/* ber_decode_unsigned_integer: Decodes the content of an unsigned INTEGER: a negative value or an empty one fails with 0x801, and leading zero bytes are skipped.
 * Parameters: input the input record, output receives the data pointer and the remaining count. */
s32 ber_decode_unsigned_integer(const Input *input, Cursor *output)
{
    u32 remaining;
    u8 *nextData;
    *output = input->cursor;
    remaining = output->remaining;
    if (!remaining || (output->data[0] & 0x80))
        return 0x801;
    goto test;
next:
    {
        u32 nextRemaining = remaining - 1;
        output->data = nextData;
        output->remaining = nextRemaining;
        remaining = nextRemaining;
    }
test:
    if (remaining) {
        u8 *data = output->data;
        nextData = data + 1;
        if (!*data)
            goto next;
    }
    return 0;
}
/* localdecomp:end func_L39_0050DF38 */
