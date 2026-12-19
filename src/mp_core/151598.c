#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001521C0(void *);
extern s32 func_00151688(DmeRing *);
extern s32 func_001517F8(DmeRing *, u8 *, u32);
extern s32 func_00151908(u8 *, DmeRing *, u32);
extern s32 func_001519E8(DmeRing *, s32);
extern s32 func_00151A30(DmeRing *, s32, u8 *);
extern s32 func_00151B00(DmeRing *, u32 *);
extern s32 func_00151B28(DmeRing *, u32 *);
extern s32 func_00151B80(DmeRing *, u32 *);

/* localdecomp:start func_00151598 */
s32 func_00151598(DmeRing *ring, u32 capacity, u8 *scratch) {
    if (!ring) {
        return 2;
    }
    if (!capacity) {
        return 2;
    }
    func_0011D534(ring, 0, sizeof(*ring));
    if (func_00152150(&ring->data, capacity)) {
        return 3;
    }
    if (!ring->data) {
        return 3;
    }
    ring->scratch = scratch;
    ring->capacity = capacity;
    ring->writeIndex = 0;
    ring->used = 0;
    ring->readIndex = 0;
    return 0;
}
/* localdecomp:end func_00151598 */

/* localdecomp:start func_00151638 */
s32 func_00151638(DmeRing *ring) {
    if (!ring) {
        return 2;
    }
    if (ring->data) {
        func_001521C0(&ring->data);
    }
    ring->readIndex = 0;
    ring->writeIndex = 0;
    ring->capacity = 0;
    ring->used = 0;
    return 0;
}
/* localdecomp:end func_00151638 */

/* localdecomp:start func_00151688 */
s32 func_00151688(DmeRing *ring) {
    if (!ring) {
        return 2;
    }
    ring->readIndex = 0;
    ring->writeIndex = 0;
    ring->used = 0;
    return 0;
}
/* localdecomp:end func_00151688 */

/* localdecomp:start func_001516A8 */
s32 func_001516A8(DmeRing *ring, u32 length) {
    u32 available = 0;
    u32 remaining;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (length) {
        status = func_00151B00(ring, &available);
        if (status) {
            return status;
        }
        if (length <= available) {
            remaining = ring->capacity - ring->readIndex;
            if (length < remaining) {
                ring->readIndex += length;
            } else {
                ring->readIndex = length - remaining;
            }
            ring->used -= length;
        } else {
            return 1;
        }
        status = func_001519E8(ring, 0);
        if (status) {
            return status;
        }
    }
    return 0;
}
/* localdecomp:end func_001516A8 */

/* localdecomp:start func_00151750 */
s32 func_00151750(DmeRing *ring, u32 length) {
    u32 available = 0;
    u32 remaining;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (length) {
        status = func_00151B80(ring, &available);
        if (status) {
            return status;
        }
        if (length <= available) {
            remaining = ring->capacity - ring->writeIndex;
            if (length < remaining) {
                ring->writeIndex += length;
            } else {
                ring->writeIndex = length - remaining;
            }
            ring->used += length;
        } else {
            return 1;
        }
        status = func_001519E8(ring, 0);
        if (status) {
            return status;
        }
    }
    return 0;
}
/* localdecomp:end func_00151750 */

/* localdecomp:start func_001517F8 */
s32 func_001517F8(DmeRing *ring, u8 *src, u32 length) {
    u32 available = 0;
    u32 remaining;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (!src) {
        return 2;
    }
    if (!length) {
        return 2;
    }
    status = func_00151B80(ring, &available);
    if (status) {
        return status;
    }
    if (length <= available) {
        remaining = ring->capacity - ring->writeIndex;
        if (length <= remaining) {
            func_0011D380(ring->data + ring->writeIndex, src, length);
            ring->used += length;
            ring->writeIndex += length;
            if (ring->writeIndex == ring->capacity) {
                ring->writeIndex = 0;
            }
        } else {
            func_0011D380(ring->data + ring->writeIndex, src, remaining);
            ring->used += remaining;
            length -= remaining;
            func_0011D380(ring->data, src + remaining, length);
            ring->used += length;
            ring->writeIndex = length;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_001517F8 */

/* localdecomp:start func_00151908 */
s32 func_00151908(u8 *dst, DmeRing *ring, u32 length) {
    u32 available = 0;
    u32 contiguous = 0;
    s32 status;

    if (!dst) {
        return 2;
    }
    if (!ring) {
        return 2;
    }
    if (!length) {
        return 2;
    }
    status = func_00151B00(ring, &available);
    if (status) {
        return status;
    }
    if (length <= available) {
        status = func_00151B28(ring, &contiguous);
        if (status) {
            return status;
        }
        if (length <= contiguous) {
            func_0011D380(dst, ring->data + ring->readIndex, length);
        } else {
            func_0011D380(dst, ring->data + ring->readIndex, contiguous);
            func_0011D380(dst + contiguous, ring->data, length - contiguous);
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_00151908 */

/* localdecomp:start func_001519E8 */
s32 func_001519E8(DmeRing *ring, s32 compact) {
    if (!ring) {
        return 2;
    }
    if (compact && !ring->scratch) {
        return 4;
    }
    return func_00151A30(ring, compact, ring->scratch);
}
/* localdecomp:end func_001519E8 */

/* localdecomp:start func_00151A30 */
s32 func_00151A30(DmeRing *ring, s32 compact, u8 *scratch) {
    u32 available = 0;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (compact && !scratch) {
        return 2;
    }
    if (ring->readIndex) {
        status = func_00151B00(ring, &available);
        if (status) {
            return status;
        }
        if (!available) {
            ring->readIndex = 0;
            ring->writeIndex = 0;
        } else if (compact == 1) {
            status = func_00151908(scratch, ring, available);
            if (status) {
                return status;
            }
            status = func_00151688(ring);
            if (status) {
                return status;
            }
            status = func_001517F8(ring, scratch, available);
            if (status) {
                return status;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00151A30 */

/* localdecomp:start func_00151B00 */
s32 func_00151B00(DmeRing *ring, u32 *out) {
    if (!ring) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    *out = ring->used;
    return 0;
}
/* localdecomp:end func_00151B00 */

/* localdecomp:start func_00151B28 */
s32 func_00151B28(DmeRing *ring, u32 *out) {
    if (!ring) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    if (ring->used) {
        if (ring->readIndex < ring->writeIndex) {
            *out = ring->writeIndex - ring->readIndex;
        } else {
            *out = ring->capacity - ring->readIndex;
        }
    } else {
        *out = 0;
    }
    return 0;
}
/* localdecomp:end func_00151B28 */

/* localdecomp:start func_00151B80 */
s32 func_00151B80(DmeRing *ring, u32 *out) {
    if (!ring) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    *out = ring->capacity - ring->used;
    return 0;
}
/* localdecomp:end func_00151B80 */

/* localdecomp:start func_00151BB0 */
s32 func_00151BB0(DmeRing *ring, u32 *out) {
    if (!ring) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    if (ring->used == ring->capacity) {
        *out = 0;
    } else {
        if (ring->writeIndex >= ring->readIndex) {
            *out = ring->capacity - ring->writeIndex;
        } else {
            *out = ring->readIndex - ring->writeIndex;
        }
    }
    return 0;
}
/* localdecomp:end func_00151BB0 */

/* localdecomp:start func_00151C00 */
s32 func_00151C00(DmeRing *ring, u8 **out) {
    u32 available = 0;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    status = func_00151B00(ring, &available);
    if (status) {
        return status;
    }
    if (available) {
        *out = ring->data + ring->readIndex;
    } else {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_00151C00 */

/* localdecomp:start func_00151C70 */
s32 func_00151C70(DmeRing *ring, u8 **out) {
    u32 available = 0;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    status = func_00151B80(ring, &available);
    if (status) {
        return status;
    }
    if (available) {
        *out = ring->data + ring->writeIndex;
    } else {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_00151C70 */

/* localdecomp:start func_00151CE0 */
s32 func_00151CE0(DmeRing *ring, s32 *wrapped) {
    /* PAL keeps the non-null test as the affirmative value. */
    s32 hasRing = ring != 0;

    if (!ring) {
        return 2;
    }
    if (!wrapped) {
        return 2;
    }
    if (ring->readIndex < ring->writeIndex) {
        *wrapped = 0;
    } else if (!ring->used || !ring->readIndex) {
        *wrapped = 0;
    } else {
        *wrapped = hasRing;
    }
    return 0;
}
/* localdecomp:end func_00151CE0 */
TEXT_FILL(1);
