#include "structs/mp_dme.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_buffer_free(DmeBuffer *);
extern s32 dme_read_le16(u8 *src, u16 *value);
extern s32 dme_write_le16(u8 *dst, u16 value);
extern s32 dme_heap_calloc(void *out, unsigned long size);
extern s32 dme_heap_set_hooks(DmeAllocate allocate, DmeFree release);
extern s32 dme_random_word(void);
extern s32 dme_heap_calloc(void *, unsigned long);
/* --- end of declarations from other files --- */

extern DmeAllocate dme_allocate_hook;
extern DmeFree dme_release_hook;
extern void *func_0011C7B8(u32);
extern void func_0011C810(void *);
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_heap_alloc(void *, unsigned long);
extern s32 dme_heap_free(void *);
extern s32 dme_buffer_alloc(DmeBuffer *, u32, u16);
extern s32 dme_align_pointer(void **, void *, u16);

/* localdecomp:start dme_heap_alloc */
/* dme_heap_alloc: Allocate size bytes into out using the installed hook or runtime heap. Return
 * zero or 1 for failure. */
s32 dme_heap_alloc(void *out, unsigned long size) {
    void **block = out;

    if (!dme_allocate_hook) {
        *block = func_0011C7B8((u32)size);
        if (!*block) {
            return 1;
        }
    } else {
        *block = dme_allocate_hook((s32)size);
        if (!*block) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end dme_heap_alloc */

/* localdecomp:start dme_heap_calloc */
/* dme_heap_calloc: Allocate size bytes into out and clear them. Return zero or 1 on failure. */
s32 dme_heap_calloc(void *out, unsigned long size) {
    void **block = out;
    s32 status;

    if (!block) {
        return 1;
    }
    *block = 0;
    status = dme_heap_alloc(block, size);
    if (status) {
        return status;
    }
    if (*block) {
        func_0011D534(*block, 0, (u32)size);
        return 0;
    }
    return 1;
}
/* localdecomp:end dme_heap_calloc */

/* localdecomp:start dme_heap_free */
/* dme_heap_free: Release the allocation in out through the hook or runtime heap and clear the
 * pointer. Return zero. */
s32 dme_heap_free(void *out) {
    void **block = out;

    if (*block) {
        if (!dme_release_hook) {
            func_0011C810(*block);
        } else {
            dme_release_hook(*block);
        }
        *block = 0;
    }
    return 0;
}
/* localdecomp:end dme_heap_free */

/* localdecomp:start dme_buffer_alloc */
/* dme_buffer_alloc: Allocate size bytes plus alignment allowance, keeping the base and aligned
 * addresses in buffer. Return zero or an error. */
s32 dme_buffer_alloc(DmeBuffer *buffer, u32 size, u16 alignment) {
    s32 status;

    if (!buffer || !size) {
        return 1;
    }
    buffer->base = 0;
    buffer->data = 0;
    if (alignment > 1) {
        size += alignment - 1;
        size += alignment - size % alignment;
    }
    status = dme_heap_alloc(&buffer->base, size);
    if (status) {
        return status;
    }
    status = dme_align_pointer(&buffer->data, buffer->base, alignment);
    if (status) {
        return status;
    }
    return 0;
}
/* localdecomp:end dme_buffer_alloc */

/* localdecomp:start dme_buffer_calloc */
/* dme_buffer_calloc: Allocate buffer with the requested alignment and zero size bytes of data.
 * Return zero or 1 on failure. */
s32 dme_buffer_calloc(DmeBuffer *buffer, u32 size, u16 alignment) {
    s32 status;

    if (!buffer || !size) {
        return 1;
    }
    buffer->base = 0;
    buffer->data = 0;
    status = dme_buffer_alloc(buffer, size, alignment);
    if (status) {
        return status;
    }
    if (buffer->data) {
        func_0011D534(buffer->data, 0, size);
        return 0;
    }
    return 1;
}
/* localdecomp:end dme_buffer_calloc */

/* localdecomp:start dme_buffer_free */
/* dme_buffer_free: Release the original base of buffer and clear its aligned pointer. Return
 * zero or 1 for null. */
s32 dme_buffer_free(DmeBuffer *buffer) {
    s32 status;

    if (!buffer) {
        return 1;
    }
    if (buffer->base) {
        status = dme_heap_free(&buffer->base);
        if (status) {
            return status;
        }
        buffer->base = 0;
    }
    buffer->data = 0;
    return 0;
}
/* localdecomp:end dme_buffer_free */

/* localdecomp:start dme_heap_set_hooks */
/* dme_heap_set_hooks: Set alloc and release overrides for runtime memory calls. Return zero. */
s32 dme_heap_set_hooks(DmeAllocate alloc, DmeFree release) {
    dme_allocate_hook = alloc;
    dme_release_hook = release;
    return 0;
}
/* localdecomp:end dme_heap_set_hooks */

/* localdecomp:start dme_align_pointer */
/* dme_align_pointer: Store base rounded up to alignment in out. Return zero or 1 for missing
 * pointers. */
s32 dme_align_pointer(void **out, void *base, u16 alignment) {
    u32 remainder;

    if (!out || !base) {
        return 1;
    }
    *out = base;
    if (alignment > 1) {
        remainder = (u32)(unsigned long)base % alignment;
        if (remainder) {
            *out = (u8 *)base + (alignment - remainder);
        }
    }
    return 0;
}
/* localdecomp:end dme_align_pointer */
TEXT_PADDING(2);

/* localdecomp:start dme_write_u8 */
/* dme_write_u8: Write value to out as one byte. Return zero or 2 for null. */
s32 dme_write_u8(u8 *out, u8 value) {
    if (!out) {
        return 2;
    }
    *out = value;
    return 0;
}
/* localdecomp:end dme_write_u8 */

/* localdecomp:start dme_read_u8 */
/* dme_read_u8: Read one byte from src into value. Return zero or 2 for null. */
s32 dme_read_u8(u8 *src, u8 *value) {
    if (!src) {
        return 2;
    }
    if (!value) {
        return 2;
    }
    *value = *src;
    return 0;
}
/* localdecomp:end dme_read_u8 */

/* localdecomp:start dme_write_le16 */
/* dme_write_le16: Write value to dst as two low-byte-first bytes. Return zero or 2 for null. */
s32 dme_write_le16(u8 *dst, u16 value) {
    if (!dst) {
        return 2;
    }
    *dst++ = value;
    *dst = value >> 8;
    return 0;
}
/* localdecomp:end dme_write_le16 */

/* localdecomp:start dme_read_le16 */
/* dme_read_le16: Read a little-endian halfword from src into value. Return zero or 2 for null. */
s32 dme_read_le16(u8 *src, u16 *value) {
    if (!src) {
        return 2;
    }
    if (!value) {
        return 2;
    }
    *value = *src++;
    *value |= *src << 8;
    return 0;
}
/* localdecomp:end dme_read_le16 */

/* localdecomp:start dme_write_le32 */
/* dme_write_le32: Write value to dst as four low-byte-first bytes. Return zero or 2 for null. */
s32 dme_write_le32(u8 *dst, u32 value) {
    if (!dst) {
        return 2;
    }
    *dst++ = value;
    *dst++ = value >> 8;
    *dst++ = value >> 16;
    *dst = value >> 24;
    return 0;
}
/* localdecomp:end dme_write_le32 */

/* localdecomp:start dme_read_le32 */
/* dme_read_le32: Read a little-endian word from src into value. Return zero or 2 for null. */
s32 dme_read_le32(u8 *src, u32 *value) {
    if (!src) {
        return 2;
    }
    if (!value) {
        return 2;
    }
    *value = *src++;
    *value |= (u32)*src++ << 8;
    *value |= (u32)*src++ << 16;
    *value |= (u32)*src << 24;
    return 0;
}
/* localdecomp:end dme_read_le32 */
TEXT_PADDING(2);

/* localdecomp:start dme_write_be16 */
/* dme_write_be16: Write value to dst as two high-byte-first bytes. Return zero or 2 for null. */
s32 dme_write_be16(u8 *dst, u16 value) {
    if (!dst) {
        return 2;
    }
    *dst++ = value >> 8;
    *dst = value;
    return 0;
}
/* localdecomp:end dme_write_be16 */

/* localdecomp:start dme_read_be16 */
/* dme_read_be16: Read a big-endian halfword from src into value. Return zero or 2 for null. */
s32 dme_read_be16(u8 *src, u16 *value) {
    if (!src) {
        return 2;
    }
    if (!value) {
        return 2;
    }
    *value = *src++ << 8;
    *value |= *src;
    return 0;
}
/* localdecomp:end dme_read_be16 */
TEXT_PADDING(2);

typedef struct {
    u32 words[625];
    s32 index;
} RandomState;

extern RandomState dme_random_state;
extern u32 dme_random_right;
extern u32 dme_random_left;
extern u32 dme_random_output;
extern void dme_seed_random(u32 seed);

/* localdecomp:start dme_seed_random_words */
/* dme_seed_random_words: Initialize the random state from up to 623 of the count seed words
 * using rotation and multiplication by 69069. */
void dme_seed_random_words(const u32 *seed, u32 count) {
    u32 *dst = dme_random_state.words;
    u32 value = 0xFFFFFFFF;
    s32 i;

    dme_random_state.index = 623;
    if (count >= 624) {
        count = 623;
    }
    *dst++ = value;
    for (i = 624; i; i--) {
        if (count) {
            value ^= *seed++;
            count--;
        }
        value = (value << 5) | (value >> 27);
        value *= 69069;
        *dst++ = value;
    }
}
/* localdecomp:end dme_seed_random_words */

/* localdecomp:start dme_twist_random_state */
/* dme_twist_random_state: Refresh the 624-word generator using the Mersenne Twister recurrence
 * with a 397-word tap. */
void dme_twist_random_state(void) {
    u32 *dst = dme_random_state.words;
    u32 *tap = dst + 397;
    u32 *src = dst + 2;
    u32 first;
    u32 second;
    u32 value;
    s32 i;

    if (dme_random_state.index > 624) {
        dme_seed_random(0x3579ABCD);
    }
    dme_random_state.index = 0;
    first = dst[0];
    second = dst[1];
    /* The tap wraps after 624 - 397 words. The last pair crosses the end. */
    for (i = 227; i; i--) {
        value = *tap++ ^ (((first & 0x80000000) | (second & 0x7FFFFFFF)) >> 1);
        *dst++ = (second & 1) ? value ^ 0x9908B0DF : value;
        first = second;
        second = *src++;
    }
    tap = dme_random_state.words;
    for (i = 396; i; i--) {
        value = *tap++ ^ (((first & 0x80000000) | (second & 0x7FFFFFFF)) >> 1);
        *dst++ = (second & 1) ? value ^ 0x9908B0DF : value;
        first = second;
        second = *src++;
    }
    second = dme_random_state.words[0];
    value = *tap ^ (((first & 0x80000000) | (second & 0x7FFFFFFF)) >> 1);
    *dst = (second & 1) ? value ^ 0x9908B0DF : value;
}
/* localdecomp:end dme_twist_random_state */

/* localdecomp:start dme_random_word */
/* dme_random_word: Advance the random state and return a word mixed with three saved values.
 * Used for fragment tags and port selection. */
s32 dme_random_word(void) {
    u32 value;
    u32 first;
    u32 second;

    if (++dme_random_state.index >= 624) {
        dme_twist_random_state();
    }
    value = dme_random_output ^ dme_random_state.words[dme_random_state.index];
    second = ((dme_random_right >> 7) | (dme_random_right << 25)) ^ value;
    first = ((value << 7) | (value >> 25)) ^ dme_random_left;
    dme_random_right = second;
    dme_random_left = first;
    dme_random_output = (second & value) | (first & ~value);
    return dme_random_output;
}
/* localdecomp:end dme_random_word */

extern void dme_seed_from_timers(unsigned long);

/* localdecomp:start dme_seed_random */
/* dme_seed_random: Supply seed to the platform initializer before drawing transport IDs. */
void dme_seed_random(u32 seed) {
    dme_seed_from_timers(seed);
}
/* localdecomp:end dme_seed_random */
TEXT_FILL(1);
