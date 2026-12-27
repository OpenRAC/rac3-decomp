#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_network_records.h"

/* localdecomp:start func_L40_005406C0 */
extern s32 moby_get_guber(void *);
extern s32 uid_matches_local_target(s32 *a);
extern s32 net_local_uid __attribute__((section(".sdata")));

/*
 * Tells whether this console owns a moby's guber. A type-7 guber with the election flag is owned
 * when its owner word (+4) equals `net_local_uid`; any other guber is asked through
 * uid_matches_local_target. Returns 1 when owned here, 0 otherwise or when the moby has no guber.
 */
long guber_type7_owned_here(struct Moby *moby) {
    struct GuberType7OwnedRecord *guber = moby_get_guber(moby);
    u8 *other_guber;
    long result;
    s32 owned;

    if (guber != 0 && (guber->unk_03 & 0xF) == 7 && guber->unk_2C != 0) {
        return guber->unk_04 == net_local_uid;
    }
    other_guber = moby_get_guber(moby);
    result = 0;
    if (other_guber != 0) {
        owned = uid_matches_local_target((s32 *)other_guber) != 0;
        result = owned;
    }
    return result;
}
/* localdecomp:end func_L40_005406C0 */
