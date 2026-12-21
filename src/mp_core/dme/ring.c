#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_heap_free(void *);
extern s32 dme_ring_clear(DmeRing *);
extern s32 dme_ring_append(DmeRing *, u8 *, u32);
extern s32 dme_ring_peek(u8 *, DmeRing *, u32);
extern s32 dme_ring_normalize(DmeRing *, s32);
extern s32 dme_ring_repack(DmeRing *, s32, u8 *);
extern s32 dme_ring_used(DmeRing *, u32 *);
extern s32 dme_ring_read_span(DmeRing *, u32 *);
extern s32 dme_ring_free(DmeRing *, u32 *);

/* localdecomp:start dme_ring_init */
/* dme_ring_init: Allocate capacity bytes for ring and retain scratch for compaction. Return
 * zero, 2 for bad input or 3 on allocation failure. */
s32 dme_ring_init(DmeRing *ring, u32 capacity, u8 *scratch) {
    if (!ring) {
        return 2;
    }
    if (!capacity) {
        return 2;
    }
    func_0011D534(ring, 0, sizeof(*ring));
    if (dme_heap_calloc(&ring->data, capacity)) {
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
/* localdecomp:end dme_ring_init */

/* localdecomp:start dme_ring_destroy */
/* dme_ring_destroy: Free ring storage and reset cursors and counts. Return zero or 2 for null. */
s32 dme_ring_destroy(DmeRing *ring) {
    if (!ring) {
        return 2;
    }
    if (ring->data) {
        dme_heap_free(&ring->data);
    }
    ring->readIndex = 0;
    ring->writeIndex = 0;
    ring->capacity = 0;
    ring->used = 0;
    return 0;
}
/* localdecomp:end dme_ring_destroy */

/* localdecomp:start dme_ring_clear */
/* dme_ring_clear: Empty ring while retaining its storage. Return zero or 2 for null. */
s32 dme_ring_clear(DmeRing *ring) {
    if (!ring) {
        return 2;
    }
    ring->readIndex = 0;
    ring->writeIndex = 0;
    ring->used = 0;
    return 0;
}
/* localdecomp:end dme_ring_clear */

/* localdecomp:start dme_ring_consume */
/* dme_ring_consume: Advance the ring read cursor by length bytes. Return 1 for insufficient
 * data, 2 for null or the normalization status. */
s32 dme_ring_consume(DmeRing *ring, u32 length) {
    u32 available = 0;
    u32 remaining;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (length) {
        status = dme_ring_used(ring, &available);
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
        status = dme_ring_normalize(ring, 0);
        if (status) {
            return status;
        }
    }
    return 0;
}
/* localdecomp:end dme_ring_consume */

/* localdecomp:start dme_ring_produce */
/* dme_ring_produce: Commit length bytes at the ring write cursor. Return 1 for insufficient
 * space, 2 for null or the normalization status. */
s32 dme_ring_produce(DmeRing *ring, u32 length) {
    u32 available = 0;
    u32 remaining;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (length) {
        status = dme_ring_free(ring, &available);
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
        status = dme_ring_normalize(ring, 0);
        if (status) {
            return status;
        }
    }
    return 0;
}
/* localdecomp:end dme_ring_produce */

/* localdecomp:start dme_ring_append */
/* dme_ring_append: Copy length bytes from src to ring across a possible wrap. Return zero, 1 if
 * full or 2 for invalid input. */
s32 dme_ring_append(DmeRing *ring, u8 *src, u32 length) {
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
    status = dme_ring_free(ring, &available);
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
/* localdecomp:end dme_ring_append */

/* localdecomp:start dme_ring_peek */
/* dme_ring_peek: Copy length bytes from ring to dst without consuming them. Return zero, 1 for
 * insufficient data or 2 for invalid input. */
s32 dme_ring_peek(u8 *dst, DmeRing *ring, u32 length) {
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
    status = dme_ring_used(ring, &available);
    if (status) {
        return status;
    }
    if (length <= available) {
        status = dme_ring_read_span(ring, &contiguous);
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
/* localdecomp:end dme_ring_peek */

/* localdecomp:start dme_ring_normalize */
/* dme_ring_normalize: Reset empty ring cursors and use stored scratch if compact is set. Return
 * 4 for missing scratch or the operation status. */
s32 dme_ring_normalize(DmeRing *ring, s32 compact) {
    if (!ring) {
        return 2;
    }
    if (compact && !ring->scratch) {
        return 4;
    }
    return dme_ring_repack(ring, compact, ring->scratch);
}
/* localdecomp:end dme_ring_normalize */

/* localdecomp:start dme_ring_repack */
/* dme_ring_repack: Reset an empty ring. When compact is 1, move unread bytes to the start via
 * scratch. Return zero or an argument or copy error. */
s32 dme_ring_repack(DmeRing *ring, s32 compact, u8 *scratch) {
    u32 available = 0;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (compact && !scratch) {
        return 2;
    }
    if (ring->readIndex) {
        status = dme_ring_used(ring, &available);
        if (status) {
            return status;
        }
        if (!available) {
            ring->readIndex = 0;
            ring->writeIndex = 0;
        } else if (compact == 1) {
            status = dme_ring_peek(scratch, ring, available);
            if (status) {
                return status;
            }
            status = dme_ring_clear(ring);
            if (status) {
                return status;
            }
            status = dme_ring_append(ring, scratch, available);
            if (status) {
                return status;
            }
        }
    }
    return 0;
}
/* localdecomp:end dme_ring_repack */

/* localdecomp:start dme_ring_used */
/* dme_ring_used: Store the ring's readable byte count in out. Return zero or 2 for invalid
 * input. */
s32 dme_ring_used(DmeRing *ring, u32 *out) {
    if (!ring) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    *out = ring->used;
    return 0;
}
/* localdecomp:end dme_ring_used */

/* localdecomp:start dme_ring_read_span */
/* dme_ring_read_span: Store the ring's readable bytes before wrap in out. Return zero or 2 for
 * invalid input. */
s32 dme_ring_read_span(DmeRing *ring, u32 *out) {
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
/* localdecomp:end dme_ring_read_span */

/* localdecomp:start dme_ring_free */
/* dme_ring_free: Store the ring's free byte count in out. Return zero or 2 for invalid input. */
s32 dme_ring_free(DmeRing *ring, u32 *out) {
    if (!ring) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    *out = ring->capacity - ring->used;
    return 0;
}
/* localdecomp:end dme_ring_free */

/* localdecomp:start dme_ring_write_span */
/* dme_ring_write_span: Store the ring's writable bytes before wrap in out. Return zero or 2 for
 * invalid input. */
s32 dme_ring_write_span(DmeRing *ring, u32 *out) {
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
/* localdecomp:end dme_ring_write_span */

/* localdecomp:start dme_ring_read_pointer */
/* dme_ring_read_pointer: Set out to the first readable byte in ring. Return zero, 1 when empty
 * or 2 for invalid input. */
s32 dme_ring_read_pointer(DmeRing *ring, u8 **out) {
    u32 available = 0;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    status = dme_ring_used(ring, &available);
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
/* localdecomp:end dme_ring_read_pointer */

/* localdecomp:start dme_ring_write_pointer */
/* dme_ring_write_pointer: Set out to the next writable byte in ring. Return zero, 1 when full
 * or 2 for invalid input. */
s32 dme_ring_write_pointer(DmeRing *ring, u8 **out) {
    u32 available = 0;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    status = dme_ring_free(ring, &available);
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
/* localdecomp:end dme_ring_write_pointer */

/* localdecomp:start dme_ring_is_wrapped */
/* dme_ring_is_wrapped: Set wrapped if the ring has data and its nonzero read index reaches or
 * exceeds the write index. Return zero or 2 for invalid input. */
s32 dme_ring_is_wrapped(DmeRing *ring, s32 *wrapped) {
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
/* localdecomp:end dme_ring_is_wrapped */
TEXT_FILL(1);
