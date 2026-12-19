#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016B298();
/* --- end of declarations from other files --- */

extern AddressOps *D_001A1B6C;
extern s32 func_0016A6F8(void);
extern void func_0016A738(void);

/* localdecomp:start func_0016B298 */
s32 func_0016B298(s32 index, AddressInfo *out) {
    AddressInfo local;
    s32 status;
    s32 result;

    status = func_0016A6F8();
    if (status != 0) {
        return status;
    }

    if (index == 0) {
        result = 0;
        D_001A1B6C->read(&local);
        __builtin_memcpy(&out->header, &local.header, sizeof(AddressHeader));
        out->points[0].id = local.points[0].id;
        out->points[0].x = local.points[0].x;
        out->points[0].y = local.points[0].y;
        out->points[1].id = local.points[1].id;
        out->points[1].x = local.points[1].x;
        out->points[1].y = local.points[1].y;
        out->points[2].id = local.points[2].id;
        out->points[2].x = local.points[2].x;
        out->points[2].y = local.points[2].y;
        out->points[3].id = local.points[3].id;
        out->points[3].x = local.points[3].x;
        out->points[3].y = local.points[3].y;
    } else {
        result = 3;
    }

    func_0016A738();
    return result;
}
/* localdecomp:end func_0016B298 */
