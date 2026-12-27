#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_match.h"
#include "structs/hero.h"

extern struct MpMatchSettings *D_001D5F30_sda_006C1C70;

/* localdecomp:start func_L39_006C1C70 */
extern s32 net_client_index_us[];

/* Returns the compacted index of the n-th slot in the 8 slot table whose value matches
 * `net_client_index_us`[0], or -1 if the table is missing or there is no such slot. */
s32 mp_staging_local_row_us(s32 a, s32 n) {
    s32 idx;
    s32 i;
    if (D_001D5F30_sda_006C1C70 == 0) {
        return -1;
    }
    idx = -1;
    for (i = 0; i < 8; i++) {
        if (D_001D5F30_sda_006C1C70->clients[i] != -1) {
            idx++;
        }
        if (D_001D5F30_sda_006C1C70->clients[i] == net_client_index_us[0]) {
            if (n == 0) {
                return idx;
            }
            n--;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_006C1C70 */
