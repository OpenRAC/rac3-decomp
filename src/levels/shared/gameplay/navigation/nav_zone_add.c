#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/nav_zone_add.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L40_00490E98 */


extern void options_menu_open_stub(void *);
extern s32 nav_zone_count;
extern u8 nav_zone_full_message[];
extern struct NavZoneTable nav_zone_table[];

/*
 * Adds a circular zone to the list `nav_zone_table` (128 entries; ``options_menu_open_stub`` is
 * called when it is full): a position and three floats. The callers pass a fifth of the size as
 * the radius. Returns the entry's id word.
 */
s32 nav_zone_add(vu0_q *pos, f32 radius, f32 size, f32 f14) {
    struct NavZoneTable *zone;
    if (nav_zone_count >= 128) {
        options_menu_open_stub(nav_zone_full_message);
    }
    zone = &nav_zone_table[nav_zone_count++];
    zone->pos = *pos;
    zone->radius = radius;
    zone->size = size;
    zone->unk_18 = f14;
    return zone->unk_1C;
}
/* localdecomp:end func_L40_00490E98 */
