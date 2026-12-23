#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0059BC28 */
extern s32 help_history_count_mp;
extern u16 help_history_mp[];

/* Moves id to the end of the list `help_history_mp` (`help_history_count_mp` entries), adding it if it is not there.
   The caller does this for each help message it starts. */
void help_log_add_mp(u16 id) {
    s32 i;

    for (i = 0; help_history_mp[i] != id && i < help_history_count_mp; i++) {
    }
    if (i < help_history_count_mp) {
        for (; i < help_history_count_mp - 1; i++) {
            help_history_mp[i] = help_history_mp[i + 1];
        }
        help_history_mp[i] = 0;
        help_history_count_mp--;
    }
    help_history_mp[help_history_count_mp++] = id;
}
/* localdecomp:end func_L39_0059BC28 */
