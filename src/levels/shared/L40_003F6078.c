#include "common.h"

/* localdecomp:start func_L40_003F6078 */
extern int *D_L40_0035746C[];
/* unit_team_slot_word: Reads word 0x22 of a table row chosen by the unit's pVar (+0x1C) from the table at D_L40_0035746C[0]. The meaning of the value is not known.
 * @param obj the unit moby.
 */
int func_L40_003F6078(int *unit)
{
    int *pvar = (int *)unit[0x68/4];
    int *table = D_L40_0035746C[0];
    int *row = table + pvar[0x1C/4];
    return row[0x22];
}
/* localdecomp:end func_L40_003F6078 */
