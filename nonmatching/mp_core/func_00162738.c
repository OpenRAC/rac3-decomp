/* PAL mp_core draft for src/mp_core/162738.c. With Sony 2.96 and @newas,
 * the wrap check emits beql at 0016279C instead of the original beqz.
 * The file currently uses SN. Keep the production flags unchanged. */
#include "structs/mp_dme_item.h"

typedef struct {
    u32 write;
    u32 read;
    u32 capacity;
} RingPosition;

extern s32 func_00162660(s32 *, s32 *);
extern s32 func_00162690(RingPosition *, u32 *);
extern s32 func_001626E0(RingPosition *, u32 *);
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
