#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L19_003AC958 */
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern s32 frame_counter_thran_us;
extern vu0_v4 coll_hit_point_thran_us;
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 dist2_xy(void *, void *);
__asm__(".extern D_L19_001DE5E8, 4");
extern f32 path_laser_spark_speed_scale_us;
__asm__(".extern D_L19_001DE5EC, 4");
extern f32 path_laser_spark_jitter_us;
__asm__(".extern D_L19_001DE5F0, 4");
extern f32 path_laser_spark_size_min_us;
__asm__(".extern D_L19_001DE5F8, 4");
extern s32 path_laser_spark_start_colours_us;
extern f32 path_laser_spark_size_max_us;
__asm__(".extern D_L19_001DE5F4, 16");
extern s32 D_L19_001DE5F8_003AC958[2];
__asm__(".extern D_L19_001DE5F8_003AC958, 16");
extern s32 path_laser_spark_end_colours_us;
__asm__(".extern D_L19_001DE600, 16");
extern s32 D_L19_001DE600_003AC958[2];
__asm__(".extern D_L19_001DE600_003AC958, 16");
extern u8 game_camera_thran_us[];
extern s32 hero_moby[];
extern u8 sound_slot_positions[];
extern u8 sound_slots_base_us[];
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern u8 *moby_damage_record_us(s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern s32 timer_tick_us(void *);
extern void draw_callback2_add(void *, void *);
extern void laser_l19_beam_draw(void);


/* the hero */
static __inline__ u8 *hero_003AE5A8(void) {
    return game_camera_thran_us;
}

static __inline__ u8 *slotrec_003AE5A8(s32 i) {
    return sound_slots_base_us + (i << 7);
}

/* Runs the emitter's beam: traces from the emitter to the aim point, damaging what it hits, and
   near the camera adds impact sparks and particles, moves a looping sound to the beam end and
   plays a hit sound at most every 30 frames. While stopping (state 3) it instead sprays sparks
   along the beam after a random delay. */
void laser_emitter_beam_us(void *arg) {
    struct Moby *o = arg;
    struct LaserEmitterVars *s = o->pvar;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30[3];
    s32 hit;
    s32 slot;
    struct SoundSlot *rec;
    f32 dist;

    if (o->state == 3 && rand_int_us(0, 0x1E) < o->state_time) {
        vec_sub_ba(&v10, &s->position, &o->position);
        vec_set_length_us(&v10, &v10, path_laser_spark_speed_scale_us);
        v10.x += rand_range_us(-path_laser_spark_jitter_us, path_laser_spark_jitter_us);
        v10.y += rand_range_us(-path_laser_spark_jitter_us, path_laser_spark_jitter_us);
        v10.z += rand_range_us(-path_laser_spark_jitter_us, path_laser_spark_jitter_us);
        v10.w = rand_range_us(path_laser_spark_size_min_us, path_laser_spark_size_max_us);
        vec_scale_us(&v20, &v10, 0.5f);
        v20.z -= 0.1f;
        particle_spawn_three_phase_us(&o->position, &v10, &v20,
                          colour_lerp_us(path_laser_spark_start_colours_us, D_L19_001DE5F8_003AC958[1], rand_range_us(0.0f, 1.0f)),
                          colour_lerp_us(path_laser_spark_end_colours_us, D_L19_001DE600_003AC958[1], rand_range_us(0.0f, 1.0f)),
                          10, 0x14, 6, 0x1003C);
        slot = s->receiver_8;
        if (slot != -1) {
            rec = sound_slots_base_us + (slot << 7);
            if (rec->owner == o && rec->state != 0) {
                sound_stop_us(slot);
            }
        }
        s->receiver_8 = -1;
        return;
    }
    hit = 0;
    dist = dist2_xy(&s->handle, game_camera_thran_us + 0x140);
    if (dist < 256.0f) {
        damage_info_fill_unpushed(v30, o, 0x110001, 10.0f);
        ((struct FireballDamage *)v30)->oclass = o->oclass;
        s->items = s->position;
        if (coll_line_us(&o->position, &s->handle, 0, o, o->state != 3 ? (s32)v30 : 0) != 0) {
            s->position = coll_hit_point_thran_us;
            if (*(s32 *)((u8 *)&coll_hit_point_thran_us - 8) == hero_moby[0] ||
                moby_damage_record_us(*(s32 *)((u8 *)&coll_hit_point_thran_us - 8)) != 0) {
                hit = 1;
            }
        } else {
            s->position = s->handle;
        }
    } else {
        s->position = s->handle;
    }
    vec_sub_ba(&v10, &s->position, game_camera_thran_us + 0x140);
    if (s->pvars_ptr != 3 && dist < 256.0f &&
        0.0f < ((struct Hero *)hero_003AE5A8())->momentum.x * v10.x + ((struct Hero *)hero_003AE5A8())->momentum.y * v10.y) {
        if (s->pvars_ptr != 2) {
            qzero(&v20);
            particle_spawn_spark_us(&s->position, &v20, 0, -1.0f, 0.0f);
            if (dist < 128.0f) {
                vec_add_ab(&v30[0], &s->position, &s->items);
                vec_scale_us(&v30[0], &v30[0], 0.5f);
                particle_spawn_spark_us(&v30[0], &v20, 0, -1.0f, 0.0f);
            }
        }
        if (dist < 128.0f) {
            if (frame_counter_thran_us & 1) {
                qzero(&v20);
                v20.x = rand_range_us(-0.005f, 0.005f);
                v20.y = rand_range_us(-0.005f, 0.005f);
                qzero(&v30[0]);
                v20.z = 0.03f;
                v20.w = 0.1f;
                v30[0].x = v20.x * 0.5f;
                v30[0].y = v20.y * 0.5f;
                v30[0].z = 0.01f;
                v30[0].w = 0.4f;
                particle_spawn_three_phase_us(&s->position, &v20, &v30[0], 0x75000000, 0x60404040, 5, 10, 10, -1);
            } else {
                qzero(&v20);
                v20.x = rand_range_us(-0.01f, 0.01f);
                v20.y = rand_range_us(-0.01f, 0.01f);
                qzero(&v30[0]);
                v20.z = 0.03f;
                v20.w = 0.1f;
                v30[0].x = v20.x * 0.5f;
                v30[0].y = v20.y * 0.5f;
                v30[0].z = 0.0f;
                v30[0].w = 0.2f;
                particle_spawn_three_phase_us(&s->position, &v20, &v30[0], 0x7F0040FF, 0x40204060, 2, 6, 4, -1);
            }
        }
    }
    if (s->receiver_8 < 0 || ((struct SoundSlot *)slotrec_003AE5A8(s->receiver_8))->owner != o) {
        s->receiver_8 = moby_play_sound_us(0, 0xC, o);
    }
    if (s->receiver_8 >= 0) {
        ((SoundSlotPositionEntry *)sound_slot_positions)[s->receiver_8].unk_00 = *(vu0_q *)&s->position;
    }
    if (timer_tick_us(&s->timer) != 0 && hit != 0) {
        moby_play_sound_us(1, 0, o);
        s->timer = 0x1E;
    }
    draw_callback2_add(laser_l19_beam_draw, o);
}
/* localdecomp:end func_L19_003AC958 */
