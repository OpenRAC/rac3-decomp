#include "common.h"

/* localdecomp:start func_L40_005416F0 */
extern s32 D_L40_002499F4[];
extern s32 D_L40_002499F0;

/* uid_matches_local_target: 1 when the second word of pair is the UID stored in D_L40_002499F4 (the target this console follows), or is -1 while D_L40_002499F0 holds that UID; 0 when none is set.
 * @return 1 or 0 */
s32 func_L40_005416F0(s32 *pair) {
    s32 r = 0;
    s32 local_uid = D_L40_002499F4[0];
    if (local_uid != -1) {
        s32 uid = pair[1];
        if (uid == local_uid || (uid == -1 && D_L40_002499F0 == local_uid)) {
            r = 1;
        }
    }
    return r;
}
/* localdecomp:end func_L40_005416F0 */
