#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0040F9E8 */
extern s32 quick_select_rings[];
extern s32 front_quick_select_items_second[];
/* Removes an item from every slot of both quick select rings. */
void quick_select_remove(s32 item) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (quick_select_rings[i] == item) quick_select_rings[i] = 0;
        if (front_quick_select_items_second[i] == item) front_quick_select_items_second[i] = 0;
    }
}
/* localdecomp:end func_L03_0040F9E8 */
