#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; void *w68; } M_3D5548;
typedef struct {
    void (*fn0)(void *);
} Iface;
typedef struct {
    char pad0[0x30];
    int timer;
    char pad34[0x3E - 0x34];
    unsigned char b62;
    char pad3F[0x40 - 0x3F];
    float f64;
} Vars;
typedef struct {
    char pad0[0x30];
    unsigned char b48;
    char pad31[0x32 - 0x31];
    short h50;
} Obj;

typedef int u128_t __attribute__((mode(TI)));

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
typedef struct {
    u8 pad_0000[0x19E0];
    u8 *target;
} HeroVehicleView;
extern HeroVehicleView hero;
extern u8 camera_transform_rilgar[];
extern u8 *coll_hit_moby[];
extern u8 *sphere_hit_mobys_rilgar[];

extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void homing_rocket_explosion_update(u8 *, u8 *);
extern void homing_rocket_explode(u8 *, u8 *);
extern void homing_rocket_home(u8 *, u8 *);
extern void homing_rocket_trail(u8 *, u8 *, void *);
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
    u8 *hit_moby;

    moby_list_coll_on();
    hit = coll_line(start, end, 0, ignore, 0);
    if (hit != 0) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D) {
            if (hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
    }
    moby_list_coll_off();
    return hit;
}

/* Per-frame update of a homing rocket: adjusts its speed toward the value for its state, steers
   it, and explodes it when it hits the world, is damaged or runs out of time, queuing damage on
   everything within the blast radius. */
void homing_rocket_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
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
    u8 *e;
    u8 *e2;
    u8 *ride;

    if (moby[0x20] == 4) {
        id = *(s32 *)(pvars + 0x3C);
        if (id != -1) {
            e = sound_slots_base + (id << 7);
            if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                sound_stop(id);
            }
        }
        *(s32 *)(pvars + 0x3C) = -1;
        homing_rocket_explosion_update(moby, pvars);
        return;
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform_rilgar, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
    if (damage_queue_get(moby, 0x10000, 0) != 0) {
        moby[0xA8] = 0xFF;
        homing_rocket_explode(moby, pvars);
        return;
    }
    id2 = *(s32 *)(pvars + 0x3C);
    if (id2 == -1 || (e2 = sound_slots_base + (id2 << 7), *(u8 **)(e2 + 0xDC) != moby) || e2[0xD0] == 0) {
        *(s32 *)(pvars + 0x3C) = moby_play_sound(0, 4, moby);
    }
    if (moby[0x20] == 2) {
        speed_goal = homing_rocket_approach_speed;
    } else if (moby[0x20] == 3) {
        speed_goal = homing_rocket_final_speed;
    } else {
        speed_goal = homing_rocket_speed;
    }
    speed = *(f32 *)(pvars + 0x38);
    if (speed < speed_goal) {
        new_speed = speed + homing_rocket_acceleration;
        *(f32 *)(pvars + 0x38) = new_speed;
        if (speed_goal < new_speed) {
            *(f32 *)(pvars + 0x38) = speed_goal;
        }
    } else if (speed_goal < speed) {
        new_speed = speed - homing_rocket_deceleration;
        *(f32 *)(pvars + 0x38) = new_speed;
        if (new_speed < speed_goal) {
            *(f32 *)(pvars + 0x38) = speed_goal;
        }
    }
    if (*(u16 *)(moby + 0xB2) & 1) {
        *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), homing_rocket_roll_rate);
    } else {
        *(f32 *)(moby + 0xF0) = angle_sub(*(f32 *)(moby + 0xF0), homing_rocket_roll_rate);
    }
    homing_rocket_home(moby, pvars);
    vec_add_ba(&next_pos, moby + 0x10, pvars);
    ride = hero.target;
    if (ride != 0 && *(s16 *)(ride + 0xAA) == 0x107E) {
        vec_set_length(&ahead, moby + 0xC0, homing_rocket_probe_length * 0.25f);
    } else {
        vec_set_length(&ahead, moby + 0xC0, homing_rocket_probe_length);
    }
    vec_add_ab(&ahead, &ahead, &next_pos);
    damage_info_fill(damage, *(u8 **)(moby + 0xB8), 1, *(f32 *)(pvars + 0x20), pvars);
    *(u16 *)(damage + 0x1A) = *(u16 *)(moby + 0xAA);
    damage[0x18] = 3;
    *(s32 *)(moby + 0x98) = 0;
    hit = hit_003D4B18(moby + 0x10, &ahead, *(u8 **)(moby + 0xB8));
    if (hit != 0 ||
        ((u32)(moby[0x20] - 2) >= 2 && coll_sphere_push(homing_rocket_probe_length, &ahead, 1, *(u8 **)(moby + 0xB8)) != 0) ||
        timer_tick(pvars + 0x24) != 0) {
        hit_count = ball_damage(&next_pos, 0x11, homing_rocket_blast_radius, *(u8 **)(moby + 0xB8), 0);
        for (i = 0; i < hit_count; i++) {
            ride = hero.target;
            if ((ride != 0 && *(s16 *)(ride + 0xAA) == 0x107E) ||
                !(homing_rocket_blast_height < fabs_asm(*(f32 *)(sphere_hit_mobys_rilgar[i] + 0x18) - next_pos.z + homing_rocket_blast_height_offset))) {
                damage_queue(sphere_hit_mobys_rilgar[i], damage);
            }
        }
        ride = hero.target;
        if (ride != 0 && *(s16 *)(ride + 0xAA) == 0x107E) {
            explosion_spawn(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.625f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
        } else {
            homing_rocket_explode(moby, pvars);
        }
        return;
    }
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    if (*(s32 *)(pvars + 0x2C) == 0) {
        qzero(&trail_offset);
        trail_offset.x = -1.2f;
        *(s32 *)(pvars + 0x2C) = particle_spawn_on_moby(&trail_offset, moby, 0x7F20407F, -1, 1, -1, 0, *(s16 *)(moby + 0x32),
                                               315000.0f, 0.6f, 1.0f, 0, 0);
    }
    homing_rocket_trail(moby, pvars, &next_pos);
    *(vu0_q *)(moby + 0x10) = *(vu0_q *)&next_pos;
}
/* localdecomp:end func_L12_003D4B18 */
