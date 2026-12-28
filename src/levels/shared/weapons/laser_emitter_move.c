#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "names/variants/levels/shared/weapons/laser_emitter_move.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/cuboid.h"


/* declared by functions of L19_003ADE70.c, which this file was cut from */
extern Cuboid *cuboids_003AC268;
extern void laser_emitter_move(void *);
extern void laser_emitter_beam(void *);
extern int moby_state_entered(void *);
extern void sound_stop(int);

/* localdecomp:start func_L19_003AE108 */
#include "vu0.h"
extern s32 frame_counter;
extern vu0_v4 coll_hit_point_thran;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 dist2_xy(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* the path points: `cuboids_003AC268` (the file's Cuboid view, reached through lui) and here
 * the same table through $gp, as retail reads it once */
__asm__(".extern D_L19_001DF800, 4");
extern Cuboid *cuboids;

typedef struct {
    s32 mode;
    s32 period;
    s32 sound_slot;
    s32 unk_0C;
    s32 center;
    s32 sound_cooldown;
    s32 flags;
    s32 phase;
    s32 pos_from;
    s32 pos_to;
    s32 aim_from;
    s32 aim_to;
    u8 pad30[0x10];
    vu0_v4 target;
} PathLaserVars;


/* bit 0 of the flags clear: the moby's own position follows the path */
static __inline__ s32 movespos_003AE108(PathLaserVars *p) {
    return !(*(u8 *)&p->flags & 1);
}

/* Moves the emitter and its aim point for this frame: mode 0 swings them between two path points
   each on a sine, mode 1 turns them about a center point, modes 2 and 3 snap them on state
   entry. Flag bit 0 holds the emitter still, bit 1 the aim point, and bit 2 leaves the rotation
   alone. */
void laser_emitter_move(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    PathLaserVars *pvars = moby->pvar;
    vu0_v4 points[4];
    f32 t;
    s32 mode;

    t = (f32)((frame_counter + pvars->phase) % pvars->period) / (f32)pvars->period;
    mode = pvars->mode;
    if (mode == 0) {
        t = fast_cos((t - 0.5f) * 2.0f * 3.1415927f) * 0.5f + 0.5f;
        if (movespos_003AE108(pvars)) {
            vec_sub_ba(&points[0], &*(vu0_q *)&cuboids_003AC268[pvars->pos_to].position, &*(vu0_q *)&cuboids_003AC268[pvars->pos_from].position);
            vec_scale(&points[0], &points[0], t);
            vec_add_ab(&moby->position, &points[0], &*(vu0_q *)&cuboids_003AC268[pvars->pos_from].position);
        }
        if (!(pvars->flags & 2)) {
            vec_sub_ba(&points[0], &*(vu0_q *)&cuboids_003AC268[pvars->aim_to].position, &*(vu0_q *)&cuboids_003AC268[pvars->aim_from].position);
            vec_scale(&points[0], &points[0], t);
            vec_add_ab(&pvars->target, &points[0], &*(vu0_q *)&cuboids_003AC268[pvars->aim_from].position);
        }
        if (movespos_003AE108(pvars)) {
            vec_sub_ba(&points[0], &pvars->target, &moby->position);
            vec_sub_ab(&points[0], &moby->position, &points[0]);
            if (coll_line(&moby->position, &points[0], 2, moby, 0)) {
                moby->position = coll_hit_point_thran;
            }
        }
    } else if (mode == 1) {
        f32 angle = (t + t - 1.0f) * 3.1415927f;
        f32 wave_a = fast_cos(angle);
        f32 wave_b = fast_sin(angle);
        points[0] = cuboids_003AC268[pvars->center].position;
        points[1] = cuboids_003AC268[pvars->pos_from].position;
        points[2] = cuboids_003AC268[pvars->aim_from].position;
        if (movespos_003AE108(pvars)) {
            vec_sub_ab(&points[3], &points[1], &points[0]);
            moby->position.x = points[0].x + (points[3].x * wave_a - points[3].y * wave_b);
            moby->position.y = points[0].y + (points[3].y * wave_a + points[3].x * wave_b);
        }
        if (!(pvars->flags & 2)) {
            vec_sub_ab(&points[3], &points[2], &points[0]);
            pvars->target.x = points[0].x + (points[3].x * wave_a - points[3].y * wave_b);
            pvars->target.y = points[0].y + (points[3].y * wave_a + points[3].x * wave_b);
        }
    } else if (mode == 2 || mode == 3) {
        if (moby_state_entered(moby)) {
            vu0_v4 *pos = &moby->position;
            *(vu0_q *)pos = *(vu0_q *)&cuboids_003AC268[pvars->pos_from].position;
            pvars->target = cuboids_003AC268[pvars->aim_from].position;
            if (movespos_003AE108(pvars)) {
                vec_sub_ba(&points[0], &pvars->target, pos);
                vec_sub_ab(&points[0], pos, &points[0]);
                if (coll_line(pos, &points[0], 2, moby, 0)) {
                    *pos = coll_hit_point_thran;
                }
            }
        }
    }
    if (!(pvars->flags & 4)) {
        moby->rotation.x = -DEG_TO_RAD(180.0f);
        moby->rotation.y = -fast_atan2(vec_distance_xy(&moby->position, &pvars->target), pvars->target.z - moby->position.z);
        if (dist2_xy(&*(vu0_q *)&cuboids_003AC268[pvars->pos_to].position, &*(vu0_q *)&cuboids_003AC268[pvars->pos_from].position) > 0.0f) {
            Cuboid *r = cuboids;
            moby->rotation.z = fast_atan2(r[pvars->pos_from].position.x - r[pvars->pos_to].position.x, r[pvars->pos_from].position.y - r[pvars->pos_to].position.y);
        } else {
            moby->rotation.z = fast_atan2(pvars->target.x - moby->position.x, pvars->target.y - moby->position.y);
        }
    }
}
/* localdecomp:end func_L19_003AE108 */

/* localdecomp:start func_L19_003AE5A8 */
#include "vu0.h"
__asm__(".extern D_L19_001DE5A8, 4");
extern f32 path_laser_spark_speed_scale;
__asm__(".extern D_L19_001DE5AC, 4");
extern f32 path_laser_spark_jitter;
__asm__(".extern D_L19_001DE5B0, 4");
extern f32 path_laser_spark_size_min;
__asm__(".extern D_L19_001DE5B8, 4");
extern s32 path_laser_spark_start_colours;
extern f32 path_laser_spark_size_max;
__asm__(".extern D_L19_001DE5B4, 16");
extern s32 path_laser_spark_start_colours_003AE5A8[2];
__asm__(".extern D_L19_001DE5B8_003AE5A8, 16");
extern s32 path_laser_spark_end_colours;
__asm__(".extern D_L19_001DE5C0, 16");
extern s32 path_laser_spark_end_colours_003AE5A8[2];
__asm__(".extern D_L19_001DE5C0_003AE5A8, 16");
extern u8 game_camera[];
extern s32 hero_moby[];
extern u8 sound_slot_positions[];
extern u8 sound_slots_base[];
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern u8 *moby_damage_record(s32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
extern s32 timer_tick(void *);
extern void draw_callback2_add(void *, void *);
extern void laser_l19_beam_draw(void);


/* the hero */
static __inline__ u8 *hero_003AE5A8(void) {
    return game_camera;
}

static __inline__ u8 *slotrec_003AE5A8(s32 i) {
    return sound_slots_base + (i << 7);
}

/* Runs the emitter's beam: traces from the emitter to the aim point, damaging what it hits, and
   near the camera adds impact sparks and particles, moves a looping sound to the beam end and
   plays a hit sound at most every 25 frames. While stopping (state 3) it instead sprays sparks
   along the beam after a random delay. */
void laser_emitter_beam(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct LaserEmitterVars *pvars = moby->pvar;
    vu0_v4 spark_velocity;
    vu0_v4 velocity;
    vu0_v4 work[3];
    s32 hit_something;
    s32 slot;
    struct SoundSlot *sound;
    f32 camera_dist_sq;

    if (moby->state == 3 && rand_int(0, 0x19) < moby->state_time) {
        vec_sub_ba(&spark_velocity, &pvars->position, &moby->position);
        vec_set_length(&spark_velocity, &spark_velocity, path_laser_spark_speed_scale);
        spark_velocity.x += rand_range(-path_laser_spark_jitter, path_laser_spark_jitter);
        spark_velocity.y += rand_range(-path_laser_spark_jitter, path_laser_spark_jitter);
        spark_velocity.z += rand_range(-path_laser_spark_jitter, path_laser_spark_jitter);
        spark_velocity.w = rand_range(path_laser_spark_size_min, path_laser_spark_size_max);
        vec_scale(&velocity, &spark_velocity, 0.5f);
        velocity.z -= 0.12133334f;
        particle_spawn_three_phase(&moby->position, &spark_velocity, &velocity,
                          colour_lerp(path_laser_spark_start_colours, path_laser_spark_start_colours_003AE5A8[1], rand_range(0.0f, 1.0f)),
                          colour_lerp(path_laser_spark_end_colours, path_laser_spark_end_colours_003AE5A8[1], rand_range(0.0f, 1.0f)),
                          8, 0x11, 5, 0x1003C);
        slot = pvars->receiver_8;
        if (slot != -1) {
            sound = sound_slots_base + (slot << 7);
            if (sound->owner == moby && sound->state != 0) {
                sound_stop(slot);
            }
        }
        pvars->receiver_8 = -1;
        return;
    }
    hit_something = 0;
    camera_dist_sq = dist2_xy(&pvars->handle, game_camera + 0x140);
    if (camera_dist_sq < 256.0f) {
        damage_info_fill_unpushed(work, moby, 0x110001, 10.0f);
        ((struct FireballDamage *)work)->oclass = moby->oclass;
        pvars->items = pvars->position;
        if (coll_line(&moby->position, &pvars->handle, 0, moby, moby->state != 3 ? (s32)work : 0) != 0) {
            pvars->position = coll_hit_point_thran;
            if (*(s32 *)((u8 *)&coll_hit_point_thran - 8) == hero_moby[0] ||
                moby_damage_record(*(s32 *)((u8 *)&coll_hit_point_thran - 8)) != 0) {
                hit_something = 1;
            }
        } else {
            pvars->position = pvars->handle;
        }
    } else {
        pvars->position = pvars->handle;
    }
    vec_sub_ba(&spark_velocity, &pvars->position, game_camera + 0x140);
    if (pvars->pvars_ptr != 3 && camera_dist_sq < 256.0f &&
        0.0f < ((struct Hero *)hero_003AE5A8())->momentum.x * spark_velocity.x + ((struct Hero *)hero_003AE5A8())->momentum.y * spark_velocity.y) {
        if (pvars->pvars_ptr != 2) {
            qzero(&velocity);
            particle_spawn_spark(&pvars->position, &velocity, 0, -1.0f, 0.0f);
            if (camera_dist_sq < 128.0f) {
                vec_add_ab(&work[0], &pvars->position, &pvars->items);
                vec_scale(&work[0], &work[0], 0.5f);
                particle_spawn_spark(&work[0], &velocity, 0, -1.0f, 0.0f);
            }
        }
        if (camera_dist_sq < 128.0f) {
            if (frame_counter & 1) {
                qzero(&velocity);
                velocity.x = rand_range(-0.005f, 0.005f);
                velocity.y = rand_range(-0.005f, 0.005f);
                qzero(&work[0]);
                velocity.z = 0.03f;
                velocity.w = 0.1f;
                work[0].x = velocity.x * 0.5f;
                work[0].y = velocity.y * 0.5f;
                work[0].z = 0.01f;
                work[0].w = 0.4f;
                particle_spawn_three_phase(&pvars->position, &velocity, &work[0], 0x75000000, 0x60404040, 4, 8, 8, -1);
            } else {
                qzero(&velocity);
                velocity.x = rand_range(-0.01f, 0.01f);
                velocity.y = rand_range(-0.01f, 0.01f);
                qzero(&work[0]);
                velocity.z = 0.03f;
                velocity.w = 0.1f;
                work[0].x = velocity.x * 0.5f;
                work[0].y = velocity.y * 0.5f;
                work[0].z = 0.0f;
                work[0].w = 0.2f;
                particle_spawn_three_phase(&pvars->position, &velocity, &work[0], 0x7F0040FF, 0x40204060, 2, 5, 3, -1);
            }
        }
    }
    if (pvars->receiver_8 < 0 || ((struct SoundSlot *)slotrec_003AE5A8(pvars->receiver_8))->owner != moby) {
        pvars->receiver_8 = moby_play_sound(0, 0xC, moby);
    }
    if (pvars->receiver_8 >= 0) {
        ((SoundSlotPositionEntry *)sound_slot_positions)[pvars->receiver_8].unk_00 = *(vu0_q *)&pvars->position;
    }
    if (timer_tick(&pvars->timer) != 0 && hit_something != 0) {
        moby_play_sound(1, 0, moby);
        pvars->timer = 0x19;
    }
    draw_callback2_add(laser_l19_beam_draw, moby);
}
/* localdecomp:end func_L19_003AE5A8 */
