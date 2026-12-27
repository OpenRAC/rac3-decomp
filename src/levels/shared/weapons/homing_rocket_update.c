#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"


/* localdecomp:start func_L12_003D4B18 */
#include "vu0.h"

extern f32 homing_rocket_speed;
__asm__(".extern D_L12_001DEF50, 4");
extern f32 homing_rocket_acceleration;
__asm__(".extern D_L12_001DEF54, 4");
extern f32 homing_rocket_deceleration;
__asm__(".extern D_L12_001DEF58, 4");
extern f32 homing_rocket_probe_length;
__asm__(".extern D_L12_001DEF5C, 4");
extern f32 homing_rocket_blast_radius;
__asm__(".extern D_L12_001DEF60, 4");
extern f32 homing_rocket_blast_height;
__asm__(".extern D_L12_001DEF64, 4");
extern f32 homing_rocket_blast_height_offset;
__asm__(".extern D_L12_001DEF68, 4");
extern f32 homing_rocket_roll_rate;
__asm__(".extern D_L12_001DEF70, 4");
extern f32 homing_rocket_approach_speed;
__asm__(".extern D_L12_001DEF84, 4");
extern f32 homing_rocket_final_speed;
__asm__(".extern D_L12_001DEF90, 4");
extern u8 sound_slots_base[];
extern struct Hero hero;
extern u8 camera_transform_rilgar[];
extern u8 *coll_hit_moby[];
extern u8 *sphere_hit_mobys_rilgar[];

extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void homing_rocket_explosion_update(u8 *, struct HomingRocketVars *);
extern void homing_rocket_explode(u8 *, struct HomingRocketVars *);
extern void homing_rocket_home(u8 *, struct HomingRocketVars *);
extern void homing_rocket_trail(u8 *, struct HomingRocketVars *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(f32, void *, s32, u8 *);
extern s32 timer_tick(void *);
extern s32 ball_damage(void *, s32, f32, void *, s32);
extern void damage_queue(void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern s32 particle_spawn_on_moby(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);

/* Tests the line from one point to another against the world with the moby lists included; a
   class 0x186D moby that is hit and not in state 2 or 5 is put into state 4. Returns the
   collision result. */
static __inline__ s32 hit_003D4B18(u8 *start, vu0_v4 *end, u8 *ignore) {
    s32 hit;
    struct Moby *hit_moby;

    moby_list_coll_on();
    hit = coll_line(start, end, 0, ignore, 0);
    if (hit != 0) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && hit_moby->oclass == 0x186D) {
            if (hit_moby->state != 2 && hit_moby->state != 5) {
                hit_moby->state = 4;
            }
        }
    }
    moby_list_coll_off();
    return hit;
}

/* Per-frame update of a homing rocket: adjusts its speed toward the value for its state, steers
   it, and explodes it when it hits the world, is damaged or runs out of time, queuing damage on
   everything within the blast radius. */
void homing_rocket_update(struct Moby *moby) {
    struct HomingRocketVars *pvars = moby->pvar;
    vu0_v4 next_pos;
    vu0_v4 ahead;
    u8 damage[0x30];
    vu0_v4 trail_offset;
    f32 speed_goal;
    f32 speed;
    f32 new_speed;
    s32 id;
    s32 id2;
    s32 hit_count;
    s32 i;
    s32 hit;
    struct SoundSlot *e;
    struct SoundSlot *e2;
    struct Moby *ride;

    if (moby->state == 4) {
        id = pvars->sound;
        if (id != -1) {
            e = sound_slots_base + (id << 7);
            if (e->owner == moby && e->state != 0) {
                sound_stop(id);
            }
        }
        pvars->sound = -1;
        homing_rocket_explosion_update(moby, pvars);
        return;
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_rilgar, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    if (damage_queue_get(moby, 0x10000, 0) != 0) {
        moby->hit = 0xFF;
        homing_rocket_explode(moby, pvars);
        return;
    }
    id2 = pvars->sound;
    if (id2 == -1 || (e2 = sound_slots_base + (id2 << 7), e2->owner != moby) || e2->state == 0) {
        pvars->sound = moby_play_sound(0, 4, moby);
    }
    if (moby->state == 2) {
        speed_goal = homing_rocket_approach_speed;
    } else if (moby->state == 3) {
        speed_goal = homing_rocket_final_speed;
    } else {
        speed_goal = homing_rocket_speed;
    }
    speed = pvars->unk_38;
    if (speed < speed_goal) {
        new_speed = speed + homing_rocket_acceleration;
        pvars->unk_38 = new_speed;
        if (speed_goal < new_speed) {
            pvars->unk_38 = speed_goal;
        }
    } else if (speed_goal < speed) {
        new_speed = speed - homing_rocket_deceleration;
        pvars->unk_38 = new_speed;
        if (new_speed < speed_goal) {
            pvars->unk_38 = speed_goal;
        }
    }
    if (moby->uid & 1) {
        moby->rotation.x = angle_add(moby->rotation.x, homing_rocket_roll_rate);
    } else {
        moby->rotation.x = angle_sub(moby->rotation.x, homing_rocket_roll_rate);
    }
    homing_rocket_home(moby, pvars);
    vec_add_ba(&next_pos, &moby->position, pvars);
    ride = hero.vehicle_moby;
    if (ride != 0 && ride->oclass == 0x107E) {
        vec_set_length(&ahead, &moby->matrix[0], homing_rocket_probe_length * 0.25f);
    } else {
        vec_set_length(&ahead, &moby->matrix[0], homing_rocket_probe_length);
    }
    vec_add_ab(&ahead, &ahead, &next_pos);
    damage_info_fill(damage, moby->parent, 1, pvars->damage, pvars);
    ((struct FireballDamage *)damage)->oclass = moby->oclass;
    damage[0x18] = 3;
    moby->collision = 0;
    hit = hit_003D4B18(&moby->position, &ahead, moby->parent);
    if (hit != 0 ||
        ((u32)(moby->state - 2) >= 2 && coll_sphere_push(homing_rocket_probe_length, &ahead, 1, moby->parent) != 0) ||
        timer_tick(&pvars->timer_24) != 0) {
        hit_count = ball_damage(&next_pos, 0x11, homing_rocket_blast_radius, moby->parent, 0);
        for (i = 0; i < hit_count; i++) {
            ride = hero.vehicle_moby;
            if ((ride != 0 && ride->oclass == 0x107E) ||
                !(homing_rocket_blast_height < fabs_asm(((struct Moby *)sphere_hit_mobys_rilgar[i])->position.z - next_pos.z + homing_rocket_blast_height_offset))) {
                damage_queue(sphere_hit_mobys_rilgar[i], damage);
            }
        }
        ride = hero.vehicle_moby;
        if (ride != 0 && ride->oclass == 0x107E) {
            explosion_spawn(&moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.625f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
        } else {
            homing_rocket_explode(moby, pvars);
        }
        return;
    }
    moby->collision = moby->pclass->collision;
    if (pvars->unk_2C == 0) {
        qzero(&trail_offset);
        trail_offset.x = -1.2f;
        pvars->unk_2C = particle_spawn_on_moby(&trail_offset, moby, 0x7F20407F, -1, 1, -1, 0, moby->draw_dist,
                                               315000.0f, 0.6f, 1.0f, 0, 0);
    }
    homing_rocket_trail(moby, pvars, &next_pos);
    moby->position = next_pos;
}
/* localdecomp:end func_L12_003D4B18 */
