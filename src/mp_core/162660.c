#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00162690();
extern s32 func_00162738(DmeWriteCursor *buffer, DmeBlock **selected, u32 size);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00162660 */
s32 func_00162660(s32 *buffer, s32 *out) {
    s32 remaining;

    if (!out) {
        return 2;
    }
    remaining = buffer[2] - buffer[3];
    *out = remaining < 0 ? 0 : remaining;
    return 0;
}
/* localdecomp:end func_00162660 */

typedef struct {
    u32 write;
    u32 read;
    u32 capacity;
} RingPosition;

/* localdecomp:start func_00162690 */
s32 func_00162690(RingPosition *ring, u32 *size) {
    if (!size) {
        return 2;
    }
    if (ring->write < ring->read) {
        *size = ring->capacity - ring->read;
    } else if (ring->read < ring->write) {
        *size = ring->write - ring->read;
    } else {
        *size = 0;
    }
    return 0;
}
/* localdecomp:end func_00162690 */

/* localdecomp:start func_001626E0 */
s32 func_001626E0(RingPosition *ring, u32 *size) {
    if (!size) {
        return 2;
    }
    if (ring->write < ring->read) {
        *size = ring->capacity - ring->read + ring->write;
    } else if (ring->read < ring->write) {
        *size = ring->write - ring->read;
    } else {
        *size = 0;
    }
    return 0;
}
/* localdecomp:end func_001626E0 */

/* localdecomp:start func_00162738 */
extern s32 func_001623A0(DmeWriteCursor *, DmeBlock **);

s32 func_00162738(DmeWriteCursor *buffer, DmeBlock **selected, u32 size) {
    s32 result;
    u32 remaining = 0;
    u32 available = 0;

    if ((result = func_00162660((s32 *)buffer, (s32 *)&available)) != 0) {
        return result;
    }
    if (size > available) {
        return 3;
    }
    if ((result = func_00162690((RingPosition *)buffer, &remaining)) != 0) {
        return result;
    }

    if (remaining < size) {
        if ((result = func_001626E0((RingPosition *)buffer, &available)) != 0) {
            return result;
        }
        if (size <= available - remaining) {
            buffer->offset = 0;
        } else if ((result = func_001623A0(buffer, selected)) != 0) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end func_00162738 */
