#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016B5C8(void);
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;

extern AddressState D_001D7E08;

/* localdecomp:start func_0016B5C8 */
s32 func_0016B5C8(void) {
    if (D_001D7E08.active) {
        D_001A1B6C->close(D_001D7E08.handle);
        D_001D7E08.active = 0;
        return 0;
    }
    return 5;
}
/* localdecomp:end func_0016B5C8 */
