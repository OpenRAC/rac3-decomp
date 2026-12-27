#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vidcomic_3_records.h"
#include "structs/sound.h"
#include "pvars/vidcomic_3.h"

/*
 * NTSC-U version of `vidcomic_gunship_upkeep` in
 * src/levels/34_vidcomic_3/gameplay/vidcomic/vidcomic_bolt_spawn.c. Constants changed from PAL to
 * NTSC-U: 0.0288 -> 0.02; 0.432 -> 0.3.
 */
/* localdecomp:start func_L34_00350E38 */
extern s32 damage_queue_get(void *, s32, s32);
extern void sound_stop_us(s32);
extern void vidcomic_gunship_explode(void *);
extern void moby_remove_us(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern u8 sound_slots_base_us[];

/* Updates a moby: when `damage_queue_get` reports a hit it stops its sound, calls `vidcomic_gunship_explode`
 * and `moby_remove`; otherwise drives its joint layer with joint_layer_drive. */
void vidcomic_gunship_upkeep_us(struct Moby *a0) {
    struct VidcomicGunshipVars *s1 = a0->pvar;
    s32 idx;

    if (damage_queue_get(a0, 0x10000, 0) != 0) {
        idx = s1->sound_slot;
        if (idx != -1) {
            struct SoundSlot *e = sound_slots_base_us + (idx << 7);
            if (e->owner == a0 && e->state != 0) {
                sound_stop_us(idx);
            }
        }
        s1->sound_slot = -1;
        vidcomic_gunship_explode(a0);
        moby_remove_us(a0);
    } else {
        joint_layer_drive(a0, s1, 3, 0.0199999996f, 0.300000012f);
    }
}
/* localdecomp:end func_L34_00350E38 */
