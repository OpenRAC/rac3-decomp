#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_003B0E90 */
extern u8 hero[];
extern u8 zero_vector_phoenix_attack;
void damage_queue_add(s32, s32, s32, s32, s32, f32);

/* Update of an invisible hazard: hides itself on the first frame, and while the hero's +0x35C
   points at it and the hero's +0x360 is set (probably standing on it) queues damage to the hero. */
void obani_floor_damage_trigger_update(void *moby) {
    u8 *ratchet;
    s32 damage_flag = 1;

    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 0x41);
        *(u8 *)((u8 *)moby + 0x20) = 1;
    }
    ratchet = hero;
    if (*(void **)(ratchet + 0x35C) == moby) {
        if (*(s32 *)(ratchet + 0x360) != 0) {
            damage_queue_add(*(s32 *)(ratchet + 0x25C0), (s32) moby, damage_flag, (s32) (ratchet + 0x80), (s32) &zero_vector_phoenix_attack, 1.0f);
        }
    }
}
/* localdecomp:end func_L21_003B0E90 */
