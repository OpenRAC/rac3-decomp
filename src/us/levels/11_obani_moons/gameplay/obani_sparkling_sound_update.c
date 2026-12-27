#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/obani_moons_records.h"
#include "structs/sound.h"

#include "vu0.h"

/* localdecomp:start func_L11_003A5130 */
__asm__(".extern D_L11_001D66B0_003A5130, 16");
extern u8 D_L11_001D66B0_003A5130;
extern u8 sound_slots_base_us[];
extern u16 D_001A8C40[];
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void rand_direction_us(void *, f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 moby_is_triggered(void *);

/* Keeps a looping sound alive on the moby (restarting it with moby_play_sound if lost) and every 10
 * frames spawns two sparkle particles at a random offset around it; clears D_001A8C40[0] when
 * `moby_is_triggered` is true. */
void obani_sparkling_sound_update_us(struct ObaniSparklingSoundRecord *a0)
{
    s32 *v = a0->pvar;
    vu0_v4 p;
    s32 idx;
    struct SoundSlot *e;
    s32 t;

    if (sound_slot_active_for_moby(a0, v[1]) == 0) {
        idx = v[1];
        if (idx == -1) {
            goto spawn;
        }
        e = sound_slots_base_us + (idx << 7);
        if (e->owner != a0 || e->state == 0) {
spawn:
            v[1] = moby_play_sound_us(0, 4, a0);
        }
    }
    t = a0->state_time + 1;
    a0->state_time = t;
    if ((u16)t >= 10) {
        rand_direction_us(&p, 3.0f, 3.0f);
        vec_add_ba(&p, &a0->unk_10, &p);
        particle_spawn_sparkle(&p, 0x28, 6.0f, 0.0f, 0xFFFF0707, 0, 3, &D_L11_001D66B0_003A5130, 0.0f, 0);
        particle_spawn_sparkle(&p, 0x28, 3.0f, 0.0f, 0x9F7F7F7F, 0, -3, &D_L11_001D66B0_003A5130, 0.0f, 0);
        a0->state_time = 0;
    }
    if (moby_is_triggered(a0) != 0) {
        D_001A8C40[0] = 0xFFFF;
    }
}
/* localdecomp:end func_L11_003A5130 */
