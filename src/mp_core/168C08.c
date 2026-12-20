#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00168C08(DmeEndpointState *context, DmePeerInfo *data, DmeRemote *obj);
/* --- end of declarations from other files --- */

extern s32 func_00169680(DmeRemote *, DmePeerInfo *, s32 *);
extern s32 func_001694D8(DmeEndpointState *, DmeRemote *, DmePeerInfo *);
extern s32 func_001693A8(DmeEndpointState *, DmeRemote *);

/* localdecomp:start func_00168C08 */
s32 func_00168C08(DmeEndpointState *context, DmePeerInfo *data, DmeRemote *obj) {
    s32 flag = 0;

    if (obj == 0) {
        return 3;
    }

    func_00169680(obj, data, &flag);
    if (flag == 0) {
        if (obj->state == 12) {
            obj->state = 3;
            return func_001694D8(context, obj, data);
        }
        if (obj->state == 4 || obj->state == 5) {
            return func_001694D8(context, obj, data);
        }

        obj->state = 1;
        return func_001693A8(context, obj);
    }
    return func_001694D8(context, obj, data);
}
/* localdecomp:end func_00168C08 */
