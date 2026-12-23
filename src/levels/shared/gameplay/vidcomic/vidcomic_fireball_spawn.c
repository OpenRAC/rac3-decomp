#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
typedef int Q_00347348 __attribute__((mode(TI)));

/* localdecomp:start func_L30_00347348 */
#include "vu0.h"
__asm__(".extern D_L30_001DCF48, 4");
extern f32 vidcomic_fireball_speed;
extern Q_00347348 crawler_coll_hit_point;
extern u8 *moby_spawn(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vidcomic_fireball_init(u8 *);
extern s32 vidcomic_moby_behind_wall(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Spawns a vid-comic fireball (class 0x15C6) at a position, flying at the given angle in the x-z
   plane. If a wall lies between it and the hero's side it starts at the hit point, already
   exploding. */
void vidcomic_fireball_spawn(Q_00347348 *pos, f32 angle) {
    u8 *moby = moby_spawn(0x15C6, 0xB0);
    u8 *pvars;
    if (moby == 0) {
        return;
    }
    *(Q_00347348 *)(moby + 0x10) = *pos;
    pvars = *(u8 **)(moby + 0x68);
    moby[0x30] = 0xFF;
    qzero(pvars + 0x80);
    qzero(pvars + 0x90);
    *(f32 *)(pvars + 0x90) = fast_cos(angle) * vidcomic_fireball_speed;
    *(f32 *)(pvars + 0x98) = fast_sin(angle) * vidcomic_fireball_speed;
    *(f32 *)(pvars + 0xA0) = angle;
    vidcomic_fireball_init(moby);
    if (vidcomic_moby_behind_wall(moby)) {
        *(Q_00347348 *)(moby + 0x10) = crawler_coll_hit_point;
        moby_set_state(moby, 2, -1);
    } else {
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L30_00347348 */

/* localdecomp:start func_L30_00347428 */
__asm__(".extern D_L30_001DF2C0, 4");
extern s32 frame_counter;
extern u8 sound_slots_base[];
extern void vidcomic_crawler_init(u8 *);
extern void vidcomic_crawler_push_out(u8 *);
extern s32 vidcomic_crawler_find_surface(u8 *);
extern void vidcomic_crawler_crawl(u8 *);
extern s32 vidcomic_point_in_view(u8 *, f32);
extern void vidcomic_crawler_effects(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_is_triggered(void *);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);

/* Update of a hazard that crawls along walls. After init it searches for a surface, crawls along
   it with a looping sound, or waits to be triggered or to come into view, depending on its
   flags. State 0x42 stops the sound. Every state ends with the effects and damage step. */
void vidcomic_crawler_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *sound_slot;
    s32 slot;

    switch (moby[0x20]) {
    case 0x42:
        slot = *(s32 *)(pvars + 0x64);
        if (slot != -1 && *(u8 **)((sound_slot = sound_slots_base + (slot << 7)) + 0xDC) == moby && sound_slot[0xD0] != 0) {
            sound_stop(slot);
        }
        *(s32 *)(pvars + 0x64) = -1;
        break;
    case 0:
        vidcomic_crawler_init(moby);
        if (*(s32 *)(pvars + 0x6C) != 0) {
            moby_set_state(moby, 3, -1);
        } else if (*(s32 *)(pvars + 0x68) & 1) {
            moby_set_state(moby, 4, -1);
        } else {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 1:
        vidcomic_crawler_push_out(moby);
        if (vidcomic_crawler_find_surface(moby)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        vidcomic_crawler_crawl(moby);
        vidcomic_crawler_push_out(moby);
        vidcomic_crawler_find_surface(moby);
        if (*(s32 *)(pvars + 0x64) == -1 || *(u8 **)((sound_slot = sound_slots_base + (*(s32 *)(pvars + 0x64) << 7)) + 0xDC) != moby || sound_slot[0xD0] == 0) {
            *(s32 *)(pvars + 0x64) = moby_play_sound(0, 4, moby);
        }
        break;
    case 3:
        if (moby_is_triggered(moby)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (vidcomic_point_in_view(moby + 0x10, 1.0f) && frame_counter >= 6) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    vidcomic_crawler_effects(moby);
}
/* localdecomp:end func_L30_00347428 */

/* localdecomp:start func_L30_00347600 */
#include "vu0.h"
extern Q_00347348 crawler_coll_hit_point;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
__asm__(".extern D_L30_001DD000, 4");
extern f32 crawler_free_speed;
__asm__(".extern D_L30_001DD010, 4");
extern f32 crawler_probe_angle_step;
extern f32 angle_wrap_front(f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);

/* Keeps the crawler stuck to a surface: probes around its heading in widening steps up to 90
   degrees, and on a hit adopts that angle, pulls itself back to its radius and returns 1. With
   no surface it steps along its heading and returns 0. */
s32 vidcomic_crawler_find_surface(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 sweep = 0.0f;
    f32 angle;
    vu0_v4 probe;
    u8 *pos = moby + 0x10;

    do {
        angle = angle_wrap_front(*(f32 *)(pvars + 0x48) + sweep);
        probe.x = fast_cos(angle) * (*(f32 *)(pvars + 0x40) + *(f32 *)(pvars + 0x44));
        probe.z = fast_sin(angle) * (*(f32 *)(pvars + 0x40) + *(f32 *)(pvars + 0x44));
        probe.y = 0.0f;
        vec_add_ba(&probe, &probe, moby + 0x10);
        if (coll_line(pos, &probe, 0x12, moby, 0)) {
            *(f32 *)(pvars + 0x48) = angle;
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(probe) : "m"(*(vu0_v4 *)&crawler_coll_hit_point), "m"(*(vu0_v4 *)(moby + 0x10)) : "vf1", "vf2");
            if (*(f32 *)(pvars + 0x40) < vec_length(&probe)) {
                vec_set_length(&probe, &probe, vec_length(&probe) - *(f32 *)(pvars + 0x40));
                __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(*(vu0_v4 *)(moby + 0x10)) : "m"(*(vu0_v4 *)(moby + 0x10)), "m"(probe) : "vf1", "vf2");
            }
            return 1;
        }
        sweep = sweep <= 0.0f ? crawler_probe_angle_step - sweep : -sweep;
    } while (sweep < 1.5707964f);
    probe.x = fast_cos(*(f32 *)(pvars + 0x48)) * crawler_free_speed;
    probe.z = fast_sin(*(f32 *)(pvars + 0x48)) * crawler_free_speed;
    probe.y = 0.0f;
    vec_add_ab(moby + 0x10, moby + 0x10, &probe);
    return 0;
}
/* localdecomp:end func_L30_00347600 */
