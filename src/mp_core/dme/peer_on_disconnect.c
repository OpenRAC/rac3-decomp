#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void dme_peer_on_disconnect(DmeService *service, DmeRemote *remote, s32 value);
/* --- end of declarations from other files --- */

/* localdecomp:start dme_peer_on_disconnect */
extern s32 dme_peer_remove(DmeService *, DmeRemote *, s32);
/* dme_peer_on_disconnect: Forward transport event 9 with the service, remote and reason to the
 * peer departure handler. */
void dme_peer_on_disconnect(DmeService *service, DmeRemote *remote, s32 reason) {
    dme_peer_remove(service, remote, reason);
}
/* localdecomp:end dme_peer_on_disconnect */
