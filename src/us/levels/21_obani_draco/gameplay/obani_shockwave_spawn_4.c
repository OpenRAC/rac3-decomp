#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"
#include "structs/sound.h"
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L21_003B0AD0 */
extern s32 D_L21_001D6694_003B0AD0;
extern u8 sound_slots_base_us[];
extern s32 class_sound_play(s32, s32, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void sound_stop_us(s32);
extern void moby_remove_us(void *);

typedef struct {
    vu0_v4 dir;
    s32 sound;
    s32 life;
} ObaniFlameShot;


/* Update of a fire projectile: moves it 0.3 units along its direction, keeps its looping sound
   going, leaves three flame puffs and damages what it touches. After its lifetime it stops the
   sound and removes itself. */
void obani_flame_shot_update_us(struct Moby *m) {
    ObaniFlameShot *s;
    struct SoundSlot *e;
    s32 idx;
    vu0_v4 v;
    vu0_v4 w[2];
    vu0_v4 p;

    s = m->pvar;
    if (s->sound == -1) {
        goto spawn;
    }
    e = sound_slots_base_us + (s->sound << 7);
    if (e->owner != m || e->state == 0) {
spawn:
        if (D_L21_001D6694_003B0AD0 != 2) {
            s->sound = class_sound_play(0, 4, m, 0x1A9C);
        }
    }
    vec_set_length_us(&v, s, 0.25f);
    vec_add_ba(&m->position, &m->position, &v);
    vec_scale_us(&w[0], &v, -0.5f);
    qzero(&w[1]);
    particle_spawn_flame(&m->position, w, 5, 0x808080, 3, 0x4F, 0,
                      rand_range_us(0.5f, 0.75f) * 210000.0f, rand_range_us(0.2f, 0.4f) * 210000.0f, 0.0f, 0);
    p = m->position;
    p.x += rand_range_signed_us(0.0f, 0.15f);
    p.y += rand_range_signed_us(0.0f, 0.15f);
    p.z += rand_range_signed_us(0.0f, 0.15f);
    particle_spawn_flame(&p, w, 5, 0x808080, 7, 0x5F, 0,
                      rand_range_us(0.5f, 0.75f) * 210000.0f, rand_range_us(0.1f, 0.3f) * 210000.0f, 0.0f, 0);
    p.x += rand_range_signed_us(0.0f, 0.15f);
    p.y += rand_range_signed_us(0.0f, 0.15f);
    p.z += rand_range_signed_us(0.0f, 0.15f);
    particle_spawn_flame(&p, w, 5, 0x808080, 0xC, 0x7F, 0,
                      rand_range_us(0.5f, 0.75f) * 210000.0f, rand_range_us(0.2f, 0.4f) * 210000.0f, 0.0f, 0);
    ball_damage_pushed(m, &m->position, 1, 0, 1, 0, 0.2f, 20.0f, 0.5f);
    m->state_time++;
    if (s->life < m->state_time) {
        idx = s->sound;
        if (idx != -1) {
            e = sound_slots_base_us + (idx << 7);
            if (e->owner == m && e->state != 0) {
                sound_stop_us(idx);
            }
        }
        s->sound = -1;
        moby_remove_us(m);
    }
}
/* localdecomp:end func_L21_003B0AD0 */
