#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "names/variants/levels/33_vidcomic_2/gameplay/vidcomic/vidcomic_glob_fly_update.h"
#include "vu0.h"

/* localdecomp:start func_L33_00350470 */
extern f32 angle_add(f32, f32);
extern void particle_emitter_update(void *, void *);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern f32 vec3_dot(void *, void *);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern void vidcomic_glob_split(void *, void *);
extern void moby_set_state(void *, s32, s32);

typedef struct {
    u8 obj[0x10];
    s32 val;
} VidcomicGlobTrailView;

typedef struct {
    u8 pad0[0x18];
    u8 *hit_moby;
    u8 pad1C[4];
    vu0_v4 hit_position;
} VidcomicGlobCollResult;

typedef struct {
    u8 pad[0x25C0];
    u8 *moby;
} VidcomicGlobHeroView;

extern VidcomicGlobTrailView vidcomic_glob_trail_emitter_00350470 __attribute__((section(".sdata")));
extern VidcomicGlobCollResult vidcomic_spitter_coll_result;
extern VidcomicGlobHeroView hero;

/* State 1 of a glob, flying: moves under gravity and spins; on running into something other than
   its owner or a splitting blob it damages the hero if that is what it hit, splits and bursts. */
void vidcomic_glob_fly_update(u8 *moby) {
    u8 *pvars;
    u8 *hit_moby;
    vu0_v4 to_hit;

    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(pvars + 0x8) += *(f32 *)(pvars + 0x14);
    vec_add_ba(moby + 0x10, moby + 0x10, pvars);
    *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x28));
    particle_emitter_update(vidcomic_glob_trail_emitter_00350470.obj, moby);
    if (coll_sphere_push(moby + 0x10, 0x10, *(f32 *)(pvars + 0x20), *(void **)(pvars + 0x1C)) == 0) {
        return;
    }
    vec_sub_ba(&to_hit, &vidcomic_spitter_coll_result.hit_position, moby + 0x10);
    if (!(0.0f < vec3_dot(&to_hit, pvars))) {
        return;
    }
    hit_moby = vidcomic_spitter_coll_result.hit_moby;
    if (hit_moby != 0) {
        if (hit_moby == *(void **)(pvars + 0x1C)) {
            return;
        }
        if (*(s16 *)(hit_moby + 0xAA) == 0x1761) {
            return;
        }
        if (*(s16 *)(hit_moby + 0xAA) == 0x1760) {
            return;
        }
        if (*(s16 *)(hit_moby + 0xAA) == 0x175F) {
            return;
        }
        if (hit_moby != 0 && hit_moby == hero.moby) {
            damage_queue_add_unpushed(hit_moby, moby, 0x30001, &vidcomic_spitter_coll_result.hit_position, 20.0f);
        }
    }
    vidcomic_glob_split(moby, &vidcomic_spitter_coll_result.hit_position);
    *(vu0_q *)(moby + 0x10) = *(vu0_q *)&vidcomic_spitter_coll_result.hit_position;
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
static __inline__ void explode_003505D8(u8 *self, u8 *p) {
    s32 h = *(s32 *)(p + 0x24);
    u8 *e;

    if (h != -1) {
        e = sound_slots_base + h * 128;
        if (*(u8 **)(e + 0xDC) == self && e[0xD0] != 0) {
            sound_stop(h);
        }
    }
    *(s32 *)(p + 0x24) = -1;
    vidcomic_glob_split(self, &vidcomic_spitter_coll_result.hit_position);
    moby_set_state(self, 0, -1);
}

/* State 2 of a glob, bouncing: falls with gravity, loops a sound and reflects off floors. It
   splits and bursts on running into a wall, or into a moby of the same class as the one in
   `hero_moby` (probably the hero), stopping the sound first. */
void vidcomic_glob_bounce_update(u8 *moby) {
    vu0_v4 gravity;
    vu0_v4 to_hit;
    vu0_v4 reflected;
    vu0_v4 unused_part;
    vu0_v4 push_out;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit_moby;

    qzero(&gravity);
    gravity.z = vidcomic_glob_bounce_gravity;
    particle_emitter_update(vidcomic_glob_trail_emitter, moby);
    vec_add_ba(moby + 0x10, moby + 0x10, pvars);
    *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), angle_wrap_front(*(f32 *)pvars / *(f32 *)(pvars + 0x20)));
    {
        s32 handle = *(s32 *)(pvars + 0x24);
        u8 *sound_slot;
        if (handle == -1 || (sound_slot = sound_slots_base + handle * 128, *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
            *(s32 *)(pvars + 0x24) = moby_play_sound(1, 4, moby);
        }
    }
    if (coll_sphere_push(moby + 0x10, 0, *(f32 *)(pvars + 0x20), moby) != 0) {
        vec_sub_ba(&to_hit, &vidcomic_spitter_coll_result.hit_position, moby + 0x10);
        to_hit.y = 0.0f;
        hit_moby = vidcomic_spitter_coll_result.hit_moby;
        if (hit_moby != 0) {
            if (*(s16 *)(hit_moby + 0xAA) == *(s16 *)(hero_moby[0] + 0xAA)) {
                explode_003505D8(moby, pvars);
            }
        } else if (vidcomic_glob_wall_slope_ratio * fabs_asm(to_hit.z) < fabs_asm(to_hit.x)) {
            explode_003505D8(moby, pvars);
        } else {
            vec_split_along(pvars, &to_hit, &unused_part, &reflected);
            *(vu0_q *)pvars = *(vu0_q *)&reflected;
            if (vec_length(&to_hit) < *(f32 *)(pvars + 0x20)) {
                vec_set_length(&push_out, &to_hit, vec_length(&to_hit) - *(f32 *)(pvars + 0x20));
                vec_add_ab(moby + 0x10, moby + 0x10, &push_out);
            }
        }
    } else {
        vec_add_ab(pvars, pvars, &gravity);
    }
}
/* localdecomp:end func_L33_003505D8 */
