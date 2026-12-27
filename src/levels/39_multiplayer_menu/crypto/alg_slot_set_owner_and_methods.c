#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_005076E0 */
extern u8 alg_default_methods[];

/*
 * Stores an owner value at +4 of a record and the default method table (`alg_default_methods`) at
 * +0. Parameters: arg0 the record, arg1 the owner.
 */
void alg_slot_set_owner_and_methods(struct AlgRecord *rec, s32 owner) {
    rec->owner = owner;
    (rec->unk_00) = alg_default_methods;
}
/* localdecomp:end func_L39_005076E0 */
