#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L30_00359648 */
extern u8 hero_position[];
extern s32 D_L30_001DDAE0;

extern int point_in_cuboid(void *, int, int);
extern void vidcomic_help_show_once(int, int);

/* Level 33 events: while the hero is in one of four cuboids, copies that cuboid's value to
   D_L30_001DDAE0; shows a help message in another cuboid. */
void vidcomic_level33_update(struct Moby *controller) {
    struct VidcomicLevel33Vars *vars = controller->pvar;
    int i;
    int *zone_value = (int *)(vars->unk_A0);
    for (i = 0; i < 4; i++, zone_value++) {
        int cuboid = zone_value[-24];
        if (cuboid != -1 && point_in_cuboid(hero_position, cuboid, 0)) {
            D_L30_001DDAE0 = *zone_value;
        }
    }
    if (point_in_cuboid(hero_position, vars->cuboid_index, 0)) {
        vidcomic_help_show_once(3173, 80);
    }
}
/* localdecomp:end func_L30_00359648 */

/* localdecomp:start func_L30_003596E8 */
extern s32 scene_seen_bits[];
extern s32 D_L30_001DDAE4;
extern u8 popup_queue[];
extern void popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
/* Level 33 start-up: clears two level values, then plays the level's opening scene unless its
   seen bit is already set, and marks the controller as waiting for it. */
void vidcomic_level33_init(struct Moby *controller) {
    struct VidcomicLevel33Vars *vars = controller->pvar;
    unsigned long seen_bits;
    D_L30_001DDAE0 = 0;
    D_L30_001DDAE4 = 0;
    seen_bits = scene_seen_bits[0];
    if (!((seen_bits >> 3) & 1)) {
        popup_queue_push(popup_queue, 35);
        popup_queue_show_next(popup_queue);
        vars->unk_D4 = 1;
    }
}
/* localdecomp:end func_L30_003596E8 */
