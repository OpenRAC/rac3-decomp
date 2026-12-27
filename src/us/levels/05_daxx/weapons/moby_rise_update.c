#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/sound.h"

extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L05_003614F8 */
typedef struct MobyRiseVars {
    f32 goal_z;
    s32 z_speed;
    f32 unk_08;
    s32 sound;
} MobyRiseVars;


struct S_362968;
void moby_rise_init(struct S_362968 *a0);
s32 moby_play_sound_us(void *, s32, void *);
void sound_stop_us(s32);
void approach_eased_us(f32 *, void *, f32, f32, f32, f32);

extern u8 sound_slots_base_us[];
__asm__(".extern D_001A30B0, 16");
extern f32 D_001DDA78_sda;
extern f32 D_001DDA7C_sda;
__asm__(".extern D_001DDA78_sda, 4");
__asm__(".extern D_001DDA7C_sda, 4");

/* Per-frame moby update: runs `moby_rise_init`, then in state 2 plays a looping sound while f18 is
 * below a limit and eases it via approach_eased; when it passes the limit stops the sound and sets
 * state 3. */
void moby_rise_update_us(struct Moby *a0) {
    MobyRiseVars *p;
    struct SoundSlot *e;
    s32 w;
    s32 k;
    f32 t;
    f32 u;

    moby_rise_init(a0);
    p = a0->pvar;
    k = a0->state;
    if (k != 2) {
        if (k < 3) {
            if (k == 1) {
                moby_set_state((s32) a0, 2, -1);
            }
        }
    } else {
        if (a0->position.z < p->goal_z) {
            if (p->sound == -1) {
                p->sound = moby_play_sound_us(0, 4, a0);
            } else {
                e = (struct SoundSlot *)(sound_slots_base_us + (p->sound << 7));
                if (e->owner != a0 || e->state == 0) {
                    p->sound = moby_play_sound_us(0, 4, a0);
                }
            }
            t = D_001DDA78_sda;
            u = D_001DDA7C_sda;
            approach_eased_us(&a0->position.z, &p->z_speed, p->goal_z, t, t, u);
        } else {
            w = p->sound;
            if (w != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (w << 7));
                if (e->owner == a0 && e->state != 0) {
                    sound_stop_us(w);
                }
            }
            p->sound = -1;
            moby_set_state((s32) a0, 3, -1);
        }
    }
}
/* localdecomp:end func_L05_003614F8 */
