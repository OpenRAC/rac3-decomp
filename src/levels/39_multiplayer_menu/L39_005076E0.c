#include "common.h"

/* localdecomp:start func_L39_005076E0 */
extern u8 D_L39_00507B18[];

/* alg_slot_set_owner_and_methods: Stores an owner value at +4 of a record and the default method table (D_L39_00507B18) at +0.
 * Parameters: arg0 the record, arg1 the owner. */
void func_L39_005076E0(void *rec, s32 owner) {
    *(s32 *)((u8 *)rec + 4) = owner;
    (*(void **)rec) = D_L39_00507B18;
}
/* localdecomp:end func_L39_005076E0 */
