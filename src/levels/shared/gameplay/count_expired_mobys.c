#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_00438D40 */
typedef struct {
    unsigned char id;
    unsigned char pad;
} ObjectiveLogEntry;

extern ObjectiveLogEntry objective_log_open_category1[];
extern int objective_slot_empty(ObjectiveLogEntry *p);

/* Returns the first non-empty pair in the 96-entry list `objective_log_open_category1` whose level byte matches
   `id`, or 0. With id -1 returns the start of the list. */
ObjectiveLogEntry *objective_log_find_open_category1(int id)
{
    ObjectiveLogEntry *found = 0;
    int i;

    if (id != -1) {
        for (i = 0; i < 96; i++) {
            if (objective_slot_empty(&objective_log_open_category1[i]) == 0 && objective_log_open_category1[i].id - 1 == id) {
                found = &objective_log_open_category1[i];
                break;
            }
        }
    } else {
        found = &objective_log_open_category1[0];
    }
    return found;
}
/* localdecomp:end func_L01_00438D40 */

/* localdecomp:start func_L01_00438DD8 */
extern ObjectiveLogEntry objective_log_open_other[];

/* Like `objective_log_find_open_category1`, but searches the list at `objective_log_open_other`. */
ObjectiveLogEntry *objective_log_find_open_other(int id)
{
    ObjectiveLogEntry *found = 0;
    ObjectiveLogEntry *entry;
    int i;

    if (id != -1) {
        entry = objective_log_open_other;
        for (i = 0; i < 96; i++) {
            if (objective_slot_empty(entry) == 0 && entry->id - 1 == id) {
                found = entry;
                break;
            }
            entry++;
        }
    } else {
        found = objective_log_open_other;
    }
    return found;
}
/* localdecomp:end func_L01_00438DD8 */

/* localdecomp:start func_L01_00438E70 */
/* Returns 0. */
s32 func_L01_00438E70(void) {
    return 0;
}
/* localdecomp:end func_L01_00438E70 */

/* localdecomp:start func_L01_00438E78 */
/* Returns 0. */
s32 func_L01_00438E78(void) {
    return 0;
}
/* localdecomp:end func_L01_00438E78 */

/* localdecomp:start func_L01_00438E80 */
/* Returns 0. */
s32 func_L01_00438E80(void) {
    return 0;
}
/* localdecomp:end func_L01_00438E80 */

/* localdecomp:start func_L01_00438E88 */
/* Writes 0 through both pointers and returns -1. */
s32 func_L01_00438E88(s32 a, s32 *b, s32 *c) {
    *b = 0;
    *c = 0;
    return -1;
}
/* localdecomp:end func_L01_00438E88 */

/* localdecomp:start func_L01_00438E98 */
/* Returns 0. */
s32 func_L01_00438E98(void) {
    return 0;
}
/* localdecomp:end func_L01_00438E98 */

/* localdecomp:start func_L01_00438EA0 */
extern struct Moby *moby_array_end;
extern unsigned char *moby_list_last;
extern unsigned int frame_counter;
extern unsigned int free_moby_count;
/* from rac2-decomp's func_L00_00310048 */
void count_expired_mobys(void)
{
    struct Moby *moby;
    int past_end = 0;
    free_moby_count = 0;
    for (moby = moby_array_end; (u8 *)moby < moby_list_last; moby++) {
        if ((moby->state >= 254 && moby->free_until <= frame_counter) || past_end) {
            free_moby_count++;
            if (moby->state == 0xff)
                past_end = 1;
        }
    }
}
/* localdecomp:end func_L01_00438EA0 */
