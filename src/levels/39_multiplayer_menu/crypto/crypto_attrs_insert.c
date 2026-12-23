#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_004DF158.c, which this file was cut from */
extern s32 crypto_attrs_insert(s32, s32 *, s32);

/* localdecomp:start func_L39_004E4970 */
typedef struct CryptoAttrList { s32 f0; s32 count; s32 cap; s32 *items; } CryptoAttrList;
extern s32 crypto_attrs_remove(s32, s32, s32, s32);
extern s32 crypto_attrs_reserve(CryptoAttrList *, s32);
extern s32 *func_L39_00505780(void);
extern s32 crypto_attr_copy_with_flags(s32 *, s32 *, s32);

/* crypto_attrs_insert: Append record to attrs. Flags select replacement and whether to copy the
 * record. Return zero on success or an allocation or copy error. */
s32 crypto_attrs_insert(s32 attrs, s32 *record, s32 flags) {
    CryptoAttrList *list = (CryptoAttrList *)attrs;
    s32 *copy;
    s32 status;
    /* Replacement removes the old entry before appending. */
    if (flags & 0x10) {
        crypto_attrs_remove(attrs, record[0], record[1], 0);
    }
    if (list->cap <= list->count) {
        status = crypto_attrs_reserve(list, list->count + 4);
        if (status != 0) {
            return status;
        }
    }
    /* Bit 3 transfers the existing record directly. */
    if ((flags & 8) == 0) {
        copy = func_L39_00505780();
        if (copy == 0) {
            return 1;
        }
        status = crypto_attr_copy_with_flags(copy, record, flags);
        if (status != 0) {
            return status;
        }
        record = copy;
    }
    list->items[list->count++] = (s32)record;
    return 0;
}
/* localdecomp:end func_L39_004E4970 */

/* localdecomp:start func_L39_004E4A50 */
typedef struct { s32 f0; s32 count; s32 cap; s32 *items; } CryptoAttrsRemoveView_004E4A50;
struct Record;
struct Container;
extern s32 crypto_attrs_find(struct Container *container, u32 category, u32 key,
                             s32 *cursor, struct Record **output, u32 flags);
extern void crypto_attr_free(struct Record *);

/* crypto_attrs_remove: Release the first matching group and id in attrs and close the gap.
 * Return zero on success or lookup status. */
s32 crypto_attrs_remove(s32 attrs, s32 group, s32 id, s32 unused) {
    CryptoAttrsRemoveView_004E4A50 *list = (CryptoAttrsRemoveView_004E4A50 *)attrs;
    s32 cursor = 0;
    struct Record *item;
    s32 i;
    s32 last;

    i = crypto_attrs_find((struct Container *)attrs, group, id, &cursor, &item, 0);
    if (i != 0) {
        return i;
    }
    crypto_attr_free(item);
    last = list->count - 1;
    for (i = cursor - 1; i < last; i++) {
        list->items[i] = list->items[i + 1];
    }
    list->count--;
    return 0;
}
/* localdecomp:end func_L39_004E4A50 */

/* localdecomp:start func_L39_004E4AE8 */
struct Record {
    s32 group;
    s32 id;
};
struct Container {
    u8 pad0[4];
    s32 count;
    u8 pad8[4];
    struct Record **items;
};

/* crypto_attrs_find: Find group and id in list from the optional cursor. Flag 4 permits
 * wraparound. Return zero with the entry in out and advance cursor, or 1 with a null result. */
s32 crypto_attrs_find(struct Container *list, u32 group, u32 id, s32 *cursor, struct Record **out, u32 flags)
{
    s32 index;
    s32 start;
    s32 group_match;
    s32 id_match;
    struct Record *entry;

    if (list == 0 || list->count == 0) {
        *out = 0;
        return 1;
    }
    start = 0;
    if (cursor != 0) {
        start = *cursor;
    }
    if (list->count < start) {
        start = list->count - 1;
    }
    group_match = group == 0;
    id_match = id == 0;
    index = start;
    while (!group_match && !id_match) {
        if (index >= list->count) {
            if (!(flags & 4)) {
                break;
            }
            index = 0;
            flags = (s32)flags & ~4;
        }
        entry = list->items[index];
        if (group == entry->group && id == entry->id) {
            id_match = 1;
            group_match = 1;
            break;
        }
        index++;
        if (index == start) {
            break;
        }
    }
    if (group_match && id_match) {
        *out = list->items[index];
        if (cursor != 0) {
            *cursor = index + 1;
        }
        return 0;
    }
    *out = 0;
    return 1;
}
/* localdecomp:end func_L39_004E4AE8 */

/* localdecomp:start func_L39_004E4BE0 */
/* Near miss, ported from rac4-decomp's func_L00_005209E0 (cross-game near pair). NEAR: 16-byte save slots (frame 0x60, s0-s3/ra at 0x10..0x50) vs our 0x30 packed frame; logic/regs otherwise same (s1=&record hoisted) */
typedef struct Record Record;
typedef struct Container Container;
extern s32 crypto_attrs_find(Container *container, u32 category, u32 key,
                             s32 *cursor, Record **output, u32 flags);

/* crypto_attrs_require: Check that container holds every ID in the zero-terminated keys list for
 * category. Return the first lookup error or zero. */
s32 crypto_attrs_require(Container *container, u32 category, const u32 *keys)
{
    s32 cursor = 0;
    Record *record;
    s32 status;
    while (*keys != 0) {
        status = crypto_attrs_find(container, category, *keys,
                                   &cursor, &record, 4);
        if (status != 0)
            return status;
        ++keys;
    }
    return 0;
}
/* localdecomp:end func_L39_004E4BE0 */

/* localdecomp:start func_L39_004E4C68 */
extern s32 (*ssl_clock_callback)(void *) __attribute__((section(".data")));

/* ssl_time_now: Invoke the registered clock callback on out and return its result or zero if
 * unavailable. */
s32 ssl_time_now(void *out) {
    s32 result;

    if (ssl_clock_callback != 0) {
        result = ssl_clock_callback(out);
    } else {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L39_004E4C68 */

LINKER_REMNANT("asm/levels", func_L39_004E4CA0);

/* localdecomp:start func_L39_004E4CA8 */
/* sets the callback that `ssl_time_now` calls (L39_004CC440.c passes it as an s32) */
/* ssl_set_clock_callback: Install the callback used to read the current SSL time. */
void ssl_set_clock_callback(s32 callback) {
    ssl_clock_callback = (s32 (*)(void *))callback;
}
/* localdecomp:end func_L39_004E4CA8 */

/* localdecomp:start func_L39_004E4CB8 */
typedef struct SslTimeValue {
    s32 hi;
    u32 lo;
    u32 ns;
} SslTimeValue;

typedef struct SslTimestamp {
    s32 f0;
    s32 f4;
    SslTimeValue value;
} SslTimestamp;

extern s32 crypto_time_now(SslTimestamp *);

/* ssl_time_read: Read the current timestamp into out. Return out on success or null on failure. */
SslTimeValue *ssl_time_read(SslTimeValue *out) {
    SslTimestamp timestamp;

    if (out != 0) {
        if (crypto_time_now(&timestamp) != 0) {
            return 0;
        }
        *out = timestamp.value;
        return out;
    }
    return 0;
}
/* localdecomp:end func_L39_004E4CB8 */

LINKER_REMNANT("asm/levels", func_L39_004E4D10);

/* localdecomp:start func_L39_004E4D18 */
typedef struct TimeValue_004E4D18 {
    s32 hi;
    u32 lo;
    u32 ns;
} TimeValue_004E4D18;

typedef struct Timestamp_004E4D18 {
    s32 f0;
    s32 f4;
    TimeValue_004E4D18 value;
} Timestamp_004E4D18;

extern void mp_memset(void *, s32, s32);
extern s32 crypto_time_add(Timestamp_004E4D18 *, Timestamp_004E4D18 *, s32, s32);

/* ssl_time_offset: Add seconds and nanoseconds to in, using zero for absent input. Return out
 * with the new timestamp or null on failure. */
TimeValue_004E4D18 *ssl_time_offset(TimeValue_004E4D18 *out, TimeValue_004E4D18 *in, s32 seconds, s32 nanoseconds) {
    Timestamp_004E4D18 timestamp;

    mp_memset(&timestamp, 0, 0x14);
    if (out != 0) {
        if (in != 0) {
            timestamp.value = *in;
        }
        if (crypto_time_add(&timestamp, &timestamp, nanoseconds, seconds) != 0) {
            return 0;
        }
        *out = timestamp.value;
        return out;
    }
    return 0;
}
/* localdecomp:end func_L39_004E4D18 */

/* localdecomp:start func_L39_004E4DC8 */
typedef struct TimeValue_004E4DC8 {
    s32 hi;
    u32 lo;
    u32 ns;
} TimeValue_004E4DC8;

typedef struct Timestamp_004E4DC8 {
    s32 f0;
    s32 f4;
    TimeValue_004E4DC8 value;
} Timestamp_004E4DC8;

extern void mp_memset(void *, s32, s32);
extern s32 crypto_time_compare(Timestamp_004E4DC8 *, Timestamp_004E4DC8 *, s32 *);

/* ssl_time_compare: Compare left and right as timestamps with omitted values set to zero. Return
 * the signed difference indicator. */
s32 ssl_time_compare(TimeValue_004E4DC8 *left, TimeValue_004E4DC8 *right) {
    Timestamp_004E4DC8 first;
    Timestamp_004E4DC8 second;
    s32 order;

    mp_memset(&first, 0, 0x14);
    mp_memset(&second, 0, 0x14);
    if (left != 0) {
        first.value = *left;
    }
    if (right != 0) {
        second.value = *right;
    }
    crypto_time_compare(&first, &second, &order);
    return order;
}
/* localdecomp:end func_L39_004E4DC8 */

/* localdecomp:start func_L39_004E4E78 */
typedef struct TimeValue_004E4E78 {
    s32 hi;
    u32 lo;
    u32 ns;
} TimeValue_004E4E78;

typedef struct Timestamp_004E4E78 {
    s32 f0;
    s32 f4;
    TimeValue_004E4E78 value;
} Timestamp_004E4E78;

extern s32 crypto_time_parse(Timestamp_004E4E78 *out, s32 type, u8 *data, u32 len);

/* ssl_time_decode: Decode len bytes at data in the specified time format into out. Return zero
 * or a format or argument error. */
s32 ssl_time_decode(u8 *data, u32 len, s32 type, TimeValue_004E4E78 *out) {
    Timestamp_004E4E78 timestamp;
    s32 status;

    if (out == 0) {
        return 0x2721;
    }
    status = crypto_time_parse(&timestamp, type, data, len);
    *out = timestamp.value;
    return status;
}
/* localdecomp:end func_L39_004E4E78 */

/* localdecomp:start func_L39_004E4ED8 */
typedef struct TimeValue_004E4ED8 {
    s32 hi;
    u32 lo;
    u32 ns;
} TimeValue_004E4ED8;

typedef struct Timestamp_004E4ED8 {
    s32 f0;
    s32 f4;
    TimeValue_004E4ED8 value;
} Timestamp_004E4ED8;

extern s32 crypto_time_format(Timestamp_004E4ED8 *out, s32 type, u8 *buf, s32 *plen, s32 buflen);

/* ssl_time_encode: Encode the supplied time value in format type into buf of size buflen. Return
 * the conversion status or an argument error. */
s32 ssl_time_encode(TimeValue_004E4ED8 *value, s32 type, u8 *buf, s32 buflen) {
    Timestamp_004E4ED8 timestamp;
    s32 length;

    if (value == 0) {
        return 0x2721;
    }
    timestamp.value = *value;
    return crypto_time_format(&timestamp, type, buf, &length, buflen);
}
/* localdecomp:end func_L39_004E4ED8 */

/* localdecomp:start func_L39_004E4F28 */
typedef struct CryptoRandomMethod {
    s32 generate;
    s32 mix;
    s32 control;
    s32 state;
    s32 flags;
} CryptoRandomMethod;

extern CryptoRandomMethod *crypto_get_random_method(void);
extern void crypto_random_cleanup(CryptoRandomMethod *);

/* crypto_set_random_method: Release the previous generator and copy method into the shared slot.
 * Return zero. */
s32 crypto_set_random_method(CryptoRandomMethod *method) {
    CryptoRandomMethod *current = crypto_get_random_method();

    crypto_random_cleanup(current);
    *current = *method;
    return 0;
}
/* localdecomp:end func_L39_004E4F28 */
