#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00359760 */
typedef struct {
    u8 pad[0x10BE4];
    u16 shown_count;
} VidcomicLevel34HelpSlot;
typedef struct {
    u8 pad[64];
    s32 a;
    s32 help_cuboid;
} VidcomicLevel34Vars;
extern u8 hero_position[];
extern VidcomicLevel34HelpSlot help_slots;
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 help_show(s32, s32);
extern void help_queue_add(s32, s32);
/* Level 34 event: when the hero enters the cuboid at pvars +0x44, shows a help message once. */
void vidcomic_level34_update(struct Moby *controller) {
    VidcomicLevel34Vars *vars = controller->pvar;
    point_in_cuboid(hero_position, vars->a, 0);
    if (point_in_cuboid(hero_position, vars->help_cuboid, 0) == 0) return;
    if (help_slots.shown_count != 0) return;
    if (help_show(5715, 315) == 0) help_queue_add(5715, 315);
    if (help_slots.shown_count == 0) help_slots.shown_count = 1;
}
/* localdecomp:end func_L30_00359760 */

/* localdecomp:start func_L30_00359808 */
extern s32 scene_seen_bits[];
extern u8 popup_queue[];
extern void popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xD4];
    /* 0xD4 */ s32 unk_D4;
} VidcomicLevel34UpdateVars;

/* Level 34 start-up: plays the level's opening scene unless its seen bit is already set, and
   marks the controller as waiting for it. */
void vidcomic_level34_init(struct Moby *controller) {
    VidcomicLevel34UpdateVars *vars = controller->pvar;
    unsigned long seen_bits;
    seen_bits = scene_seen_bits[1];
    if (!((seen_bits >> 5) & 1)) {
        popup_queue_push(popup_queue, 37);
        popup_queue_show_next(popup_queue);
        vars->unk_D4 = 1;
    }
}
/* localdecomp:end func_L30_00359808 */
