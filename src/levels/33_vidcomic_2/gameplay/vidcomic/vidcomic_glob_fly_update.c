#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "names/variants/levels/33_vidcomic_2/gameplay/vidcomic/vidcomic_glob_fly_update.h"
#include "pvars/vidcomic_2.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vidcomic_2_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L33_00350470 */
extern f32 angle_add(f32, f32);
extern void particle_emitter_update(void *, void *);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern f32 vec3_dot(void *, void *);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern void vidcomic_glob_split(void *, void *);
extern void moby_set_state(void *, s32, s32);




extern struct VidcomicGlobTrailEmitter vidcomic_glob_trail_emitter_00350470 __attribute__((section(".sdata")));
extern struct VidcomicSpitterCollResult vidcomic_spitter_coll_result;
extern struct Hero hero;

/* State 1 of a glob, flying: moves under gravity and spins; on running into something other than
   its owner or a splitting blob it damages the hero if that is what it hit, splits and bursts. */
void vidcomic_glob_fly_update(struct Moby *moby) {
    struct VidcomicGlobVars *pvars;
    struct Moby *hit_moby;
    vu0_v4 to_hit;

    pvars = moby->pvar;
    pvars->vector.z += pvars->unk_14;
    vec_add_ba(&moby->position, &moby->position, pvars);
    moby->rotation.y = angle_add(moby->rotation.y, pvars->angle);
    particle_emitter_update(vidcomic_glob_trail_emitter_00350470.obj, moby);
    if (coll_sphere_push(&moby->position, 0x10, pvars->unk_20, pvars->unk_1C) == 0) {
        return;
    }
    vec_sub_ba(&to_hit, &vidcomic_spitter_coll_result.hit_position, &moby->position);
    if (!(0.0f < vec3_dot(&to_hit, pvars))) {
        return;
    }
    hit_moby = vidcomic_spitter_coll_result.hit_moby;
    if (hit_moby != 0) {
        if (hit_moby == pvars->unk_1C) {
            return;
        }
        if (hit_moby->oclass == 0x1761) {
            return;
        }
        if (hit_moby->oclass == 0x1760) {
            return;
        }
        if (hit_moby->oclass == 0x175F) {
            return;
        }
        if (hit_moby != 0 && hit_moby == hero.body_moby) {
            damage_queue_add_unpushed(hit_moby, moby, 0x30001, &vidcomic_spitter_coll_result.hit_position, 20.0f);
        }
    }
    vidcomic_glob_split(moby, &vidcomic_spitter_coll_result.hit_position);
    moby->position = vidcomic_spitter_coll_result.hit_position;
    moby_set_state(moby, 0, -1);
}
/* localdecomp:end func_L33_00350470 */

/* localdecomp:start func_L33_003505D8 */
extern f32 angle_wrap_front(f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void vec_split_along(void *, void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern u8 vidcomic_glob_trail_emitter[] __attribute__((section(".sdata")));
extern u8 sound_slots_base[];
extern u8 *hero_moby[];
extern f32 vidcomic_glob_bounce_gravity;
__asm__(".extern D_L33_001DD84C, 4");
extern f32 vidcomic_glob_wall_slope_ratio;
__asm__(".extern D_L33_001DD850, 4");

/* the target was reached: stop the looping sound if it is still this moby's, then burst */
static __inline__ void explode_003505D8(u8 *self, struct VidcomicGlobVars *p) {
    s32 h = p->handle;
    struct SoundSlot *e;

    if (h != -1) {
        e = sound_slots_base + h * 128;
        if (e->owner == self && e->state != 0) {
            sound_stop(h);
        }
    }
    p->handle = -1;
    vidcomic_glob_split(self, &vidcomic_spitter_coll_result.hit_position);
    moby_set_state(self, 0, -1);
}

/* State 2 of a glob, bouncing: falls with gravity, loops a sound and reflects off floors. It
   splits and bursts on running into a wall, or into a moby of the same class as the one in
   `hero_moby` (probably the hero), stopping the sound first. */
void vidcomic_glob_bounce_update(struct Moby *moby) {
    vu0_v4 gravity;
    vu0_v4 to_hit;
    vu0_v4 reflected;
    vu0_v4 unused_part;
    vu0_v4 push_out;
    struct VidcomicGlobVars *pvars = moby->pvar;
    struct Moby *hit_moby;

    qzero(&gravity);
    gravity.z = vidcomic_glob_bounce_gravity;
    particle_emitter_update(vidcomic_glob_trail_emitter, moby);
    vec_add_ba(&moby->position, &moby->position, pvars);
    moby->rotation.y = angle_add(moby->rotation.y, angle_wrap_front(pvars->vector.x / pvars->unk_20));
    {
        s32 handle = pvars->handle;
        struct SoundSlot *sound_slot;
        if (handle == -1 || (sound_slot = sound_slots_base + handle * 128, sound_slot->owner != moby) || sound_slot->state == 0) {
            pvars->handle = moby_play_sound(1, 4, moby);
        }
    }
    if (coll_sphere_push(&moby->position, 0, pvars->unk_20, moby) != 0) {
        vec_sub_ba(&to_hit, &vidcomic_spitter_coll_result.hit_position, &moby->position);
        to_hit.y = 0.0f;
        hit_moby = vidcomic_spitter_coll_result.hit_moby;
        if (hit_moby != 0) {
            if (hit_moby->oclass == ((struct Moby *)hero_moby[0])->oclass) {
                explode_003505D8(moby, pvars);
            }
        } else if (vidcomic_glob_wall_slope_ratio * fabs_asm(to_hit.z) < fabs_asm(to_hit.x)) {
            explode_003505D8(moby, pvars);
        } else {
            vec_split_along(pvars, &to_hit, &unused_part, &reflected);
            pvars->vector = reflected;
            if (vec_length(&to_hit) < pvars->unk_20) {
                vec_set_length(&push_out, &to_hit, vec_length(&to_hit) - pvars->unk_20);
                vec_add_ab(&moby->position, &moby->position, &push_out);
            }
        }
    } else {
        vec_add_ab(pvars, pvars, &gravity);
    }
}
/* localdecomp:end func_L33_003505D8 */
