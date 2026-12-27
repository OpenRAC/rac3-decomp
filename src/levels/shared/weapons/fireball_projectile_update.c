#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/fireball_projectile_update.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L24_0034D5D8 */
#include "vu0.h"


extern u8 sound_slots_base[];
extern s32 coll_hit_moby __attribute__((section(".data")));
__asm__(".extern D_L24_001DD3C8, 4");
extern f32 fireball_projectile_hit_radius __attribute__((section(".sdata")));

extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void vec_jitter(void *, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update function of a fiery projectile: moves it by its velocity with a looping sound, leaves a
   trail of flame particles and sparks, and explodes it when it hits something. It is removed
   when its timer runs out or it leaves the positive side of the world. */
void fireball_projectile_update(struct Moby *moby) {
    f32 previous_pos[4] __attribute__((aligned(16)));
    f32 a[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    struct FireballProjectileVars *pvars;
    struct SoundSlot *e;
    s32 i;
    s32 rotation;
    f32 size;
    f32 t;
    f32 gravity;

    moby->mode_flags &= 0xFFBE;
    pvars = moby->pvar;
    *(vu0_q *)previous_pos = *(vu0_q *)&moby->position;
    vec_add_ab(&moby->position, &moby->position, ((FireballProjectileUpdateFireballProjectileVars *)pvars)->vel);
    if (pvars->sound == -1 || (e = sound_slots_base + (pvars->sound << 7), e->owner != moby) ||
        e->state == 0) {
        pvars->sound = moby_play_sound(0, 4, moby);
    }
    *(vu0_q *)a = *(vu0_q *)previous_pos;
    vec_sub_ab(step, &moby->position, previous_pos);
    vec_scale(step, step, 0.25f);
    gravity = -0.0018f;
    t = 1.0f;
    for (i = 3; i >= 0; i--) {
        size = rand_range(0.3f, 0.5f) * 210000.0f;
        rotation = rand_below(8);
        if (rand_below(2) != 0) {
            rotation = -rotation;
        }
        *(vu0_q *)c = *(vu0_q *)a;
        vec_jitter(c, 0.075f);
        vec_scale(d, ((FireballProjectileUpdateFireballProjectileVars *)pvars)->vel, rand_range(0.05f, 0.1f));
        d[2] += rand_range(-0.02f, 0.02f) - gravity * t;
        particle_spawn_flame(c, d, 12, 0x808080, rotation, 0x18, 0, size, size * 0.4f, -0.0018f, 0);
        vec_add_ab(a, a, step);
        if (rand_below(4) == 0) {
            d[2] -= gravity * rand_range(1.5f, 2.5f);
            particle_spawn_trailing_spark(c, d, 0x4F007FFF, 0x1FFFFFFF, rand_int(4, 10), 1, 30000.0f);
        }
        t -= 0.25f;
    }
    if (moby->position.x < 0.0f || moby->position.y < 0.0f || moby->position.z < 0.0f) {
        moby_remove(moby);
        return;
    }
    if (moby->class_byte == 0 &&
        (coll_line(previous_pos, &moby->position, 0x10, moby, 0) != 0 ||
         coll_sphere_push(&moby->position, 0x10, moby, fireball_projectile_hit_radius) != 0)) {
        if (coll_hit_moby == 0 || coll_hit_moby != (s32)moby->parent) {
            moby->class_byte = 1;
        }
    } else if (timer_tick(&pvars->unk_00[20]) != 0) {
        moby_remove(moby);
        return;
    }
    if (moby->class_byte != 0) {
        if (pvars->sound != -1) {
            e = sound_slots_base + (pvars->sound << 7);
            if (e->owner == moby && e->state != 0) {
                sound_stop(pvars->sound);
            }
        }
        pvars->sound = -1;
        moby_play_sound(1, 0, moby);
        explosion_spawn(&moby->position, 1, 25, 20, 20, 20, 45, 0, 0.5f, 0.0f, 20.0f, 1.0f,
                          1, 1, 0, 0, 0, 1, 0x30001, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L24_0034D5D8 */
