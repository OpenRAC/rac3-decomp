/* PAL mp_core draft for src/mp_core/175B60.c. The caller supplies capacity.
 * The last guard emits blezl at 00175BA4 instead of the original blez.
 * Six more differences surround the dispatch when the timer's actual u32
 * return type is visible. A void declaration hides them but conflicts with
 * the definition in 175AD0.c. Keep the real signature.
 * The branch-likely form annuls the delay slot on fall-through. */
#include "common.h"

typedef struct Request Request;
typedef s32 (*CheckProc)(Request *, s32, s32, s32);
struct Request {
    u8 pad00[0x38];
    u32 count;
    u8 pad3C[4];
    u32 total;
    u8 pad44[0x0C];
    CheckProc check;
    u8 pad54[0x44];
    s32 available;
    s32 args[5];
};

typedef struct {
    s32 (*dispatch)(s32, s32, s32, s32, s32, void *);
} DispatchTable;

extern DispatchTable *D_001A1B88;
extern u32 func_00175AD0(void);
extern u32 func_00175AF8(void);

s32 func_00175B60(void *peer, u8 *data, s32 capacity) {
    Request *req = peer;
    s32 result = 0;
    CheckProc check = req->check;
    u32 elapsed;

    if (check == 0) {
        goto done;
    }
    if (check(req, req->args[2], req->args[3], req->args[4]) <= 0) {
        goto done;
    }
    if (req->available <= 0) {
        goto done;
    }

    func_00175AD0();
    result = D_001A1B88->dispatch(req->args[0], req->args[1], req->args[2],
                                      req->args[3], req->args[4], data);
    elapsed = func_00175AF8();
    req->total = req->total + elapsed;
    req->count = req->count + 1;

done:
    return result;
}
