#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_005416F0 */
extern s32 net_local_uid[];
extern s32 net_unowned_owner_uid;

/* uid_matches_local_target: 1 when the second word of pair is the UID stored in `net_local_uid` (the target this console follows), or is -1 while `net_unowned_owner_uid` holds that UID; 0 when none is set.
 * @return 1 or 0 */
s32 uid_matches_local_target(s32 *pair) {
    s32 r = 0;
    s32 local_uid = net_local_uid[0];
    if (local_uid != -1) {
        s32 uid = pair[1];
        if (uid == local_uid || (uid == -1 && net_unowned_owner_uid == local_uid)) {
            r = 1;
        }
    }
    return r;
}
/* localdecomp:end func_L40_005416F0 */
