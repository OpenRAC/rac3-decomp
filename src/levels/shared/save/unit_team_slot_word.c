#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003F6078 */
extern int *team_code_table[];
/* unit_team_slot_word: Reads word 0x22 of a table row chosen by the unit's pVar (+0x1C) from the table at `team_code_table`[0]. The meaning of the value is not known.
 * @param obj the unit moby.
 */
int unit_team_slot_word(int *unit)
{
    int *pvar = (int *)unit[0x68/4];
    int *table = team_code_table[0];
    int *row = table + pvar[0x1C/4];
    return row[0x22];
}
/* localdecomp:end func_L40_003F6078 */
