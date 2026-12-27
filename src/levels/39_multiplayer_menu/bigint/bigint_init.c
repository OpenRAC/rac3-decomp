#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_005128E8 */
/* from rac4-decomp's func_00410468, renamed */
/*
 * Initialises a big number record to empty: capacity 0, length 0, no data. Parameter arg0 is the
 * record.
 */
void bigint_init(struct BigintNum *num) {
    num->unk_00 = 0;
    num->unk_04 = 0;
    num->unk_08 = 0;
}
/* localdecomp:end func_L39_005128E8 */
