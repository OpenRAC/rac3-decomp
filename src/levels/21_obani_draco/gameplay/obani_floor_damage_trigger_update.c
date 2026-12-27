#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_003B0E90 */
extern struct Hero hero;
extern u8 zero_vector_phoenix_attack;
void damage_queue_add(s32, s32, s32, s32, s32, f32);

/* Update of an invisible hazard: hides itself on the first frame, and while the hero's +0x35C
   points at it and the hero's +0x360 is set (probably standing on it) queues damage to the hero. */
void obani_floor_damage_trigger_update(struct Moby *moby) {
    struct Hero *ratchet;
    s32 damage_flag = 1;

    if (moby->state == 0) {
        moby->mode_flags = (u16) ((moby->mode_flags) | 0x41);
        moby->state = 1;
    }
    ratchet = &hero;
    if (ratchet->ground_moby == moby) {
        if (ratchet->ground_frames != 0) {
            damage_queue_add((s32)ratchet->body_moby, (s32) moby, damage_flag, (s32) (&ratchet->pos), (s32) &zero_vector_phoenix_attack, 1.0f);
        }
    }
}
/* localdecomp:end func_L21_003B0E90 */
