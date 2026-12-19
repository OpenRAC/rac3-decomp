#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern LobbyNode *func_001773A0(void **, u32);
extern u32 func_0017C370(void);

/* localdecomp:start func_00178E30 */
void func_00178E30(PeerState *session, LobbyRequest *request, u32 flags, u32 id) {
    request->flags = flags;
    request->id = id;
    request->entry = func_001773A0((void **)session, id);
    request->time = func_0017C370();
    request->status = 0;
}
/* localdecomp:end func_00178E30 */
