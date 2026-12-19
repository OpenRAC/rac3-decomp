#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00162D70();
/* --- end of declarations from other files --- */

extern ClientApi *D_001A1DE0;
extern void func_00165CF8(void *);
extern s32 func_001521C0(void *);

/* localdecomp:start func_00162D70 */
void func_00162D70(DmeService *ctx) {
    if (ctx == 0) {
        return;
    }

    if (D_001A1DE0 != 0) {
        D_001A1DE0->stopFirst(-1);
        D_001A1DE0->stopSecond(-1);
    }

    func_00165CF8(ctx->context);
    func_001521C0(&ctx->second);
    func_001521C0(&ctx->entries);
    func_001521C0(&ctx);
}
/* localdecomp:end func_00162D70 */
