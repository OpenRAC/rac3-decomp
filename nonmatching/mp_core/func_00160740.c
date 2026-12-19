/* Near miss of func_00160740 (src/mp_core/160740.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 63 diff (tools/check.py --target mp_core).
   What differs: query and response are in $s0/$s1 where retail has $s1/$s0 (and the other
   saved registers shift with them), and the answer loop is not rotated: retail tests
   `i < answers` before the loop (against result, known 0) and again at the bottom. The
   rotated form, as gotos, with &D_001D3928.addresses[D_001D3928.count] and
   &D_001D3928.count as the loop's arguments, gets retail's frame (0x50) and loop shape but
   rebuilds the address from its %hi register where retail uses response's $s0, with the
   same register swap: 64 diff. With response-> in that loop, or as a for loop, &response->count
   is hoisted into one more saved register (a 0x60 frame): 102-105 diff. */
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

s32 func_00160740(void *state)
{
    PendingQuery *query = state;
    u32 address;
    s32 port;
    u32 received = 0;
    u32 pos = 0;
    u32 answers = 0;
    QueryResponse *response;
    s32 result;
    u32 i;

    if (query->callback != 0) {
        address = 0;
        port = 0;
        func_0015FFA8(query->handle, &address, &port, D_001D3728, sizeof(D_001D3728), &received);
        if (received != 0) {
            response = &D_001D3928;
            func_0011D534(response, 0, sizeof(*response));
            if (address != query->destination) {
                return 0;
            }
            if (port != 0x35) {
                return 0;
            }
            if (received < 12) {
                return 0;
            }
            result = func_001608E0(query, D_001D3728, received, &pos, &answers);
            if (result != 0) {
            fail:
                response->status = result;
                query->callback(response);
                func_0015FC18(query->handle);
                func_0011D534(query, 0, sizeof(*query));
                return 0;
            }
            i = 0;
        next:
            if (i < answers) {
                result = func_00160AE0(query, D_001D3728, received, &pos,
                                       &response->addresses[response->count], &response->count);
                if (result != 0) {
                    goto fail;
                }
                i++;
                goto next;
            }
            D_001D3928.status = result;
            query->callback(&D_001D3928);
            func_0015FC18(query->handle);
            func_0011D534(query, 0, sizeof(*query));
        }
    }
    return 0;
}
