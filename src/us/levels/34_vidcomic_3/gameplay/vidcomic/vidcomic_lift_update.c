#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vidcomic_3_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L34_003545F8 */
#include "vu0.h"

typedef struct {
    f32 position_z;
    f32 rate;
    f32 unk_08;
    s32 sound;
} VidcomicLiftVars;


extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern void *hero_ground_moby_us[];
extern f32 vidcomic_lift_return_speed_us;
extern f32 vidcomic_lift_rise_speed_us;
extern f32 vidcomic_lift_ride_min_x_us;
extern f32 vidcomic_lift_ride_max_x_us;
__asm__(".extern D_L34_001DDA38, 4");
__asm__(".extern D_L34_001DDA3C, 4");
__asm__(".extern D_L34_001DDA40, 4");
__asm__(".extern D_L34_001DDA44, 4");
extern void moby_set_state(void *, s32, s32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 game_spring(f32 *, f32, f32 *, f32, f32, f32);

/* Update of a lift: standing on it sends it up toward height 144.5 (state 2), it moves only while
   the hero's x is between two limits, and returns to its start height (state 3) when the hero
   drops below it. */
void vidcomic_lift_update_us(struct Moby *p) {
    VidcomicLiftVars *q = p->pvar;
    struct SoundSlot *e;

    switch (p->state) {
    case 0:
        q->position_z = p->position.z;
        q->rate = 144.5f;
        q->sound = -1;
        moby_set_state(p, 1, -1);
        break;
    case 1:
        if (q->sound != -1) {
            e = sound_slots_base_us + (q->sound << 7);
            if (e->owner == p && e->state != 0) {
                sound_stop_us(q->sound);
            }
        }
        q->sound = -1;
        if (hero_ground_moby_us[0] == p && p->position.z < q->rate - 1.0f) {
            moby_set_state(p, 2, -1);
        }
        break;
    case 2:
        if (vidcomic_lift_ride_min_x_us < hero_us.pos.x && hero_us.pos.x < vidcomic_lift_ride_max_x_us) {
            if (q->sound == -1) {
                q->sound = moby_play_sound_us(0, 4, p);
            } else {
                e = sound_slots_base_us + (q->sound << 7);
                if (e->owner != p || e->state == 0) {
                    q->sound = moby_play_sound_us(0, 4, p);
                }
            }
            if (game_spring(&p->position.z, q->rate, &q->unk_08, 0.00027777778450399637f, 0.00027777778450399637f, vidcomic_lift_rise_speed_us * 0.01666666753590107f) < 0.01f) {
                moby_set_state(p, 1, -1);
            }
        } else {
            if (q->sound != -1) {
                e = sound_slots_base_us + (q->sound << 7);
                if (e->owner == p && e->state != 0) {
                    sound_stop_us(q->sound);
                }
            }
            q->sound = -1;
        }
        if (hero_us.pos.z < p->position.z) {
            moby_set_state(p, 3, -1);
        }
        break;
    case 3:
        if (q->sound == -1) {
            q->sound = moby_play_sound_us(0, 4, p);
        } else {
            e = sound_slots_base_us + (q->sound << 7);
            if (e->owner != p || e->state == 0) {
                q->sound = moby_play_sound_us(0, 4, p);
            }
        }
        if (hero_ground_moby_us[0] == p) {
            moby_set_state(p, 2, -1);
        }
        if (fabs_asm(game_spring(&p->position.z, q->position_z, &q->unk_08, 0.0055555556900799274f, 0.0027777778450399637f, vidcomic_lift_return_speed_us * 0.01666666753590107f)) < 0.01f) {
            moby_set_state(p, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L34_003545F8 */
