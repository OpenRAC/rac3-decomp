#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L24_0034C788 */
#include "vu0.h"


extern u8 sound_slots_base_us[];
extern s32 D_L24_001E8F58_0034C788 __attribute__((section(".data")));
__asm__(".extern D_L24_001DD408, 4");
extern f32 fireball_projectile_hit_radius_us __attribute__((section(".sdata")));

extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void vec_jitter_us(void *, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern s32 func_L01_0032FE90_0034C788(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update function of a fiery projectile: moves it by its velocity with a looping sound, leaves a
   trail of flame particles and sparks, and explodes it when it hits something. It is removed when
   its timer runs out or it leaves the positive side of the world. */
void fireball_projectile_update_us(struct Moby *moby) {
    f32 old[4] __attribute__((aligned(16)));
    f32 a[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    struct FireballProjectileVars *pv;
    struct SoundSlot *e;
    s32 i;
    s32 col;
    f32 sz;
    f32 t;
    f32 g;

    moby->mode_flags &= 0xFFBE;
    pv = moby->pvar;
    *(vu0_q *)old = *(vu0_q *)&moby->position;
    vec_add_ab(&moby->position, &moby->position, ((FireballProjectileUpdateFireballProjectileVars *)pv)->vel);
    if (pv->sound == -1 || (e = sound_slots_base_us + (pv->sound << 7), e->owner != moby) ||
        e->state == 0) {
        pv->sound = moby_play_sound_us(0, 4, moby);
    }
    *(vu0_q *)a = *(vu0_q *)old;
    vec_sub_ab(step, &moby->position, old);
    vec_scale_us(step, step, 0.25f);
    g = -0.0018f;
    t = 1.0f;
    for (i = 3; i >= 0; i--) {
        sz = rand_range_us(0.3f, 0.5f) * 210000.0f;
        col = rand_below_us(8);
        if (rand_below_us(2) != 0) {
            col = -col;
        }
        *(vu0_q *)c = *(vu0_q *)a;
        vec_jitter_us(c, 0.075f);
        vec_scale_us(d, ((FireballProjectileUpdateFireballProjectileVars *)pv)->vel, rand_range_us(0.05f, 0.1f));
        d[2] += rand_range_us(-0.02f, 0.02f) - g * t;
        particle_spawn_flame(c, d, 15, 0x808080, col, 0x18, 0, sz, sz * 0.4f, -0.0018f, 0);
        vec_add_ab(a, a, step);
        if (rand_below_us(4) == 0) {
            d[2] -= g * rand_range_us(1.5f, 2.5f);
            particle_spawn_trailing_spark(c, d, 0x4F007FFF, 0x1FFFFFFF, rand_int_us(5, 12), 1, 30000.0f);
        }
        t -= 0.25f;
    }
    if (moby->position.x < 0.0f || moby->position.y < 0.0f || moby->position.z < 0.0f) {
        moby_remove_us(moby);
        return;
    }
    if (moby->class_byte == 0 &&
        (coll_line_us(old, &moby->position, 0x10, moby, 0) != 0 ||
         coll_sphere_push(&moby->position, 0x10, moby, fireball_projectile_hit_radius_us) != 0)) {
        if (D_L24_001E8F58_0034C788 == 0 || D_L24_001E8F58_0034C788 != (s32)moby->parent) {
            moby->class_byte = 1;
        }
    } else if (timer_tick_us(&pv->unk_00[20]) != 0) {
        moby_remove_us(moby);
        return;
    }
    if (moby->class_byte != 0) {
        if (pv->sound != -1) {
            e = sound_slots_base_us + (pv->sound << 7);
            if (e->owner == moby && e->state != 0) {
                sound_stop_us(pv->sound);
            }
        }
        pv->sound = -1;
        moby_play_sound_us(1, 0, moby);
        func_L01_0032FE90_0034C788(&moby->position, 1, 25, 20, 20, 20, 45, 0, 0.5f, 0.0f, 20.0f, 1.0f,
                          1, 1, 0, 0, 0, 1, 0x30001, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(moby);
    }
}
/* localdecomp:end func_L24_0034C788 */
