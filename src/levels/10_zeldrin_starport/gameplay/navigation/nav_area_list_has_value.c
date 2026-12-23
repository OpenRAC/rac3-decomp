#include "common.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L10_004399A0 */
extern s32 *nav_areas_starport[];
extern u8 *nav_area_records_starport[];
extern void enemy_zone_targets_refresh(s32);

/* Returns 1 if value appears among the non-zero entries of record n's list (8 bytes per entry,
   entry count in byte 4 of the record), after rebuilding the target list of zone n; returns 0 if
   n is out of range or the list is empty. */
s32 nav_area_list_has_value(s32 value, s32 n) {
    s32 i;
    u8 *rec;
    s32 *entry;
    s32 entry_count;
    s32 *q;

    if (n >= 0) {
        q = nav_areas_starport[0];
        if (!(n < q[0])) {
            return 0;
        }
    } else {
        return 0;
    }
    enemy_zone_targets_refresh(n);
    entry = (s32 *)(nav_area_records_starport[0] + n * 0xE0);
    entry_count = ((u8 *)entry)[4];
    if (entry_count == 0) {
        return 0;
    }
    for (i = 0; i < entry_count; i++) {
        if (entry[0] != 0 && entry[0] == value) {
            return 1;
        }
        entry += 2;
    }
    return 0;
}
/* localdecomp:end func_L10_004399A0 */
