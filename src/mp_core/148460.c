#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 difference;
    u32 data[3];
} ResultBlock;
typedef struct {
    ResultBlock *source;
    void *destination;
    s32 size;
    s32 flags;
} DmaTransfer;
typedef struct {
    u8 pad00[4];
    u32 remaining;
    u8 pad08[0x14];
    u32 end;
    u8 pad20[8];
    u32 start;
    u8 pad2C[4];
    ResultBlock *output;
    u8 pad34[0xC];
    void *destination;
} Request;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00126620(DmaTransfer *, s32);
extern s32 func_00126600(s32);
extern s32 func_00127108(s32);

/* localdecomp:start func_00148460 */
s32 func_00148460(void *request, void *data, s32 length) {
    Request *req = request;
    DmaTransfer transfer;
    s32 size;
    s32 id;
    u32 delta;

    req->remaining--;
    if (req->remaining == 0) {
        delta = req->end - req->start;
        size = sizeof(ResultBlock);
        req->output->difference = delta;
        func_0011D534(&transfer, 0, sizeof(DmaTransfer));
        transfer.size = size;
        transfer.source = req->output;
        transfer.destination = req->destination;
        id = func_00126620(&transfer, 1);
        while (func_00126600(id) >= 0) {
            func_00127108(1000);
        }
    }
    return 0;
}
/* localdecomp:end func_00148460 */
