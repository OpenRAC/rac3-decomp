#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/nav_zone_add.h"

typedef int u128_48EF48 __attribute__((mode(TI)));
typedef struct {
    u128_48EF48 pos;
    f32 x10;
    f32 x14;
    f32 x18;
    s32 x1C;
} NavZone;

/* localdecomp:start func_L40_00490E98 */


extern void options_menu_open_stub(void *);
extern s32 nav_zone_count;
extern u8 nav_zone_full_message[];
extern NavZone nav_zone_table[];

/* nav_zone_add: adds a circular zone to the list `nav_zone_table` (128 entries; `options_menu_open_stub`
   is called when it is full): a position and three floats. The callers pass a fifth of the size
   as the radius. Returns the entry's id word. */
s32 nav_zone_add(u128_48EF48 *pos, f32 radius, f32 size, f32 f14) {
    NavZone *zone;
    if (nav_zone_count >= 128) {
        options_menu_open_stub(nav_zone_full_message);
    }
    zone = &nav_zone_table[nav_zone_count++];
    zone->pos = *pos;
    zone->x10 = radius;
    zone->x14 = size;
    zone->x18 = f14;
    return zone->x1C;
}
/* localdecomp:end func_L40_00490E98 */
