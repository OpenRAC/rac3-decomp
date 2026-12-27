#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_22.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "names/variants/levels/22_mylon/weapons/mylon_help_trigger_update.h"
#include "pvars/mylon.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L22_00318A60 */
extern u8 hero_position[];
extern u8 help_slots[];
extern s32 mylon_help_trigger_shown;
__asm__(".extern D_L22_001DC64C, 4");
extern s32 level_frame_count;
extern s32 level_change_source_level;
__asm__(".extern D_001D4CF0, 4");
extern s32 level_current;
__asm__(".extern D_001D545C_00318A60, 16");
extern s32 point_in_cuboid(void *, s32, s32);
extern void help_show(s32, s32);
extern s32 moby_is_triggered(void *);
extern void progress_flag_set(s32);
extern void moby_set_triggered(void *, s32);
extern void ship_sequence_skip(void);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x9C30];
    /* 0x9C30 */ u16 unk_9C30;
} MylonHelpTriggerUpdateHelp;

/* Update of a trigger moby: the first time the hero is inside its cuboid it shows help message
   0xD04 (once per level). It also turns a pending trigger into its progress flag. */
void mylon_help_trigger_update(struct Moby *moby) {
    struct MylonHelpTriggerVars *pvars = moby->pvar;
    struct HelpSlot *help;
    s32 frame, level_bit;
    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        moby->state = 1;
    }
    if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0 && mylon_help_trigger_shown == 0) {
        help = help_slots;
        mylon_help_trigger_shown = 1;
        level_bit = 1 << level_current;
        if ((help->unk_80C & level_bit) == 0) {
            help_show(0xD04, 0xAB);
        }
        if (((MylonHelpTriggerUpdateHelp *)help)->unk_9C30 == 0) {
            ((MylonHelpTriggerUpdateHelp *)help)->unk_9C30 = 1;
        }
    }
    if (moby_is_triggered(moby) != 0) {
        progress_flag_set(moby->mission);
        moby_set_triggered(moby, 0);
    }
    frame = level_frame_count;
    if (frame < 0x1E) {
        if (level_change_source_level == 0x14) {
            ship_sequence_skip();
        }
    }
}
/* localdecomp:end func_L22_00318A60 */
