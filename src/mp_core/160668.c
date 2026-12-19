#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00160668(void *);
/* --- end of declarations from other files --- */

typedef struct { u8 data[0x44]; s32 status; } QueryResponse;
typedef struct {
    DmeItem *handle;
    DmeTime timer;
    u32 destination;
    u8 payload[0x200];
    u32 length;
    u32 reserved;
    u32 attempts;
    void (*callback)(QueryResponse *);
} PendingQuery;
extern QueryResponse D_001D36E0;
extern s32 func_001532E0(DmeTime *, u32 *);
extern s32 func_001532B0(DmeTime *);
extern s32 func_0015FD48(DmeItem *, u32, s32, const void *, u32, u32 *);
extern void func_0015FC18(DmeItem *);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00160668 */
s32 func_00160668(void *state) {
    PendingQuery *request = state;
    u32 elapsed;
    u32 result;

    result = 0;
    if (request->callback) {
        func_001532E0(&request->timer, &elapsed);
        if (elapsed > 500U) {
            func_0015FD48(request->handle, request->destination, 0x35, request->payload, request->length, &result);
            func_001532B0(&request->timer);
            request->attempts = request->attempts + 1U;
        }
        if (request->attempts == 0x3CU) {
            QueryResponse *response;
            response = &D_001D36E0;
            func_0011D534(response, 0, sizeof(*response));
            response->status = 0xF;
            request->callback(response);
            func_0015FC18(request->handle);
            func_0011D534(request, 0, sizeof(*request));
        }
    }
    return 0;
}
/* localdecomp:end func_00160668 */
