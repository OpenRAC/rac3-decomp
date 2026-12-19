#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00158ED0(XmlParser *);
/* --- end of declarations from other files --- */

extern s32 func_00159188(XmlSession *);
extern s32 func_001521C0(void *);

/* localdecomp:start func_00158ED0 */
s32 func_00158ED0(XmlParser *handle) {
    XmlParser *request = 0;

    if (!handle) {
        return 5;
    }
    request = handle;
    if (request->buffer) {
        func_001521C0(&request->buffer);
    }
    if (request->session) {
        func_00159188(request->session);
    }
    func_001521C0(&request);
    return 0;
}
/* localdecomp:end func_00158ED0 */
