/* Near miss of func_00160A48 (src/mp_core/160740.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 2 diff (tools/check.py --target mp_core).
   What differs: in the tail (*pos += 5, then 0x11 or 0) retail schedules
   `addiu $v1, $v1, 5` before `addiu $v0, $zero, 0x11`; this C gives the reverse order. The
   loop is exact. Same 2 with a result variable, a local for the new position, `*pos > length`,
   and (draft notes) a ternary, `*pos = *pos + 5`, a shared fail label; the tail inside the loop
   with a ternary gives 31, a while (1) loop 36, `*pos += size + 1; *pos += 4` 15. */
#include "structs/mp_dme_item.h"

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

s32 func_00160A48(PendingQuery *query, u8 *buf, u32 length, u32 *pos)
{
    u8 size = 0;

    do {
        func_001523F0(buf + *pos, &size);
        if (size == 0) {
            goto end;
        }
        *pos += size + 1;
    } while (length >= *pos);
    return 0x11;
end:
    *pos += 5;
    if (length < *pos) {
        return 0x11;
    }
    return 0;
}
