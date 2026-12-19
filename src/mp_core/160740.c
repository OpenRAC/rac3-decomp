#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00160740(void *);
/* --- end of declarations from other files --- */

typedef struct { u8 bytes[4]; } QueryAddress;
typedef struct { QueryAddress addresses[16]; u32 count; s32 status; } QueryResponse;

/* The pending name query at D_001D3A18 (0x220 bytes, see 00160668). */
typedef struct {
    DmeItem *handle;
    DmeTime timer;
    u32 destination;
    u8 payload[0x200];
    u32 length;
    u16 id;
    u8 pad216[2];
    u32 attempts;
    void (*callback)(QueryResponse *);
} PendingQuery;

extern u8 D_001D3728[0x200];
extern QueryResponse D_001D3928;
s32 func_001608E0(PendingQuery *, u8 *, u32, u32 *, u32 *);
s32 func_00160A48(PendingQuery *, u8 *, u32, u32 *);
s32 func_00160AE0(PendingQuery *, u8 *, u32, u32 *, QueryAddress *, u32 *);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_001523F0(u8 *, u8 *);
extern s32 func_00152540(u8 *, u16 *);
extern void func_0015FC18(DmeItem *);
extern s32 func_0015FFA8(DmeItem *, u32 *, s32 *, void *, u32, u32 *);

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00160740);
/* localdecomp:start func_001608E0 */
s32 func_001608E0(PendingQuery *query, u8 *buf, u32 length, u32 *pos, u32 *answers)
{
    u16 count = 0;
    u16 total = 0;
    u32 i;
    s32 result;

    func_00152540(buf + *pos, &count);
    *pos += 2;
    if (count != query->id) {
        return 0x10;
    }
    func_00152540(buf + *pos, &count);
    *pos += 2;
    if (count & 0xF) {
        if ((count & 0xF) == 3) {
            return 0x13;
        }
        return 0x12;
    }
    if (!(count & 0x8000)) {
        return 0x12;
    }
    func_00152540(buf + *pos, &count);
    *pos += 2;
    func_00152540(buf + *pos, &total);
    *pos += 2;
    *answers = total;
    *pos += 4;
    if (length < *pos) {
        return 0x10;
    }
    for (i = 0; i < count; i++) {
        result = func_00160A48(query, buf, length, pos);
        if (result != 0) {
            return result;
        }
    }
    return (length < *pos) << 4;
}
/* localdecomp:end func_001608E0 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00160A48);
/* localdecomp:start func_00160AE0 */
s32 func_00160AE0(PendingQuery *query, u8 *buf, u32 length, u32 *pos, QueryAddress *out, u32 *count)
{
    u16 type = 0;
    u16 class = 0;
    u16 size = 0;
    u8 label = 0;

    if (*count >= 16) {
        return 0;
    }
    for (;;) {
        func_001523F0(buf + *pos, &label);
        *pos += 1;
        if (label & 0xC0) {
            *pos += 1;
            break;
        }
        if (label == 0) {
            break;
        }
        *pos += label;
    }
    if (length < *pos) {
        return 0x11;
    }
    func_00152540(buf + *pos, &type);
    *pos += 2;
    func_00152540(buf + *pos, &class);
    *pos += 6;
    func_00152540(buf + *pos, &size);
    *pos += 2;
    if (type == 1 && class == 1 && size == 4) {
        __builtin_memcpy(out, buf + *pos, 4);
        *count += 1;
    }
    *pos += size;
    if (length < *pos) {
        return 0x11;
    }
    return 0;
}
/* localdecomp:end func_00160AE0 */
