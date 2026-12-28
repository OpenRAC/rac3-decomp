#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/shared_enemies_records.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"
#include "structs/particle.h"

typedef struct {
    u8 pad00[0x10];
    f32 roll;       /* 0x10: grows by 1 degree a frame */
    u8 pad14[0x10];
    s32 tracer;     /* 0x24: draws the tracer */
    f32 flown;      /* 0x28: u */
} VehicleBulletDrawVars;

typedef struct {
    f32 u;
    f32 v;
} VehicleBulletTracerUv;
typedef struct {
    vu0_v4 p[4];
    s32 c[4];
    VehicleBulletTracerUv uv[4];
    unsigned long unk_70;
    unsigned long unk_78;
    unsigned long unk_80;
    unsigned long gif;
} VehicleBulletTracerQuad;


/* localdecomp:start func_L09_003DF890 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_sounds_stop(struct Moby *a0, s32 a1);
extern f32 rand_angle(void);

/* Spawns a vehicle bullet (class 0x1B4E) at pos with the given velocity, damage and damage flags
   on behalf of owner, hidden from normal drawing. Returns it, or 0 if no moby is free. */
struct Moby *vehicle_bullet_spawn(s32 owner, vu0_q *pos, vu0_q *velocity, f32 damage, s32 flags)
{
    struct Moby *bullet = moby_spawn(0x1B4E, 0x80);
    struct VehicleBulletVars *vars;
    if (bullet != 0) {
        s32 opaque = 0xFF;
        bullet->state = 0;
        bullet->draw_dist = opaque;
        bullet->update_dist = opaque;
        vars = bullet->pvar;
        *(vu0_q *)&bullet->position = *pos;
        *(vu0_q *)&vars->velocity = *velocity;
        vars->flags = flags;
        vars->owner = owner;
        vars->phase = rand_angle();
        vars->damage = damage;
        vars->ticks = 0;
        vars->unk_28 = 0;
        bullet->collision = 0;
        bullet->mode_flags = (bullet->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(bullet, 1);
    }
    return bullet;
}
/* localdecomp:end func_L09_003DF890 */

/* localdecomp:start func_L09_003DF968 */
#include "vu0.h"
typedef struct {
    vu0_v4 dir;
    s32 owner;
    u8 pad14[4];
    u8 unk_18, unk_19;
    s16 classid;
    s32 flags;
    u8 pad24[0xC];
} VehicleBulletDamage;
typedef struct {
    vu0_v4 velocity;
    f32 phase;
    s32 ticks;
    u8 *owner;
    f32 damage;
    s32 flags;
    s32 tracer;
    f32 flown;
} VehicleBulletVars;
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern f32 *moby_damage_record(void *);
extern void vehicle_bullet_impact_sparks(f32 *);
extern void moby_remove(void *);
extern s32 sphere_frustum_classify(void *, f32);
extern void draw_callback_add(void *, void *);
extern void vehicle_bullet_draw(struct Moby *);
extern void vehicle_bullet_trail(struct Moby *, vu0_v4 *, vu0_v4 *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 coll_result[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x78E];
    /* 0x78E */ u16 unk_78E;
} VehicleBulletSpawnOwnerVars;


/* a vector assignment: one 16-byte lq/sq copy */
static __inline__ void copy_003DF968(vu0_v4 *d, vu0_v4 *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Update of the vehicle bullet: moves it, removes it outside the level, and on hitting something
   damages the area, throws sparks and removes it, counting a kill for the owning vehicle so its
   gunner can react. */
void vehicle_bullet_update(struct Moby *moby) {
    struct Moby *bullet = (struct Moby *)moby;
    vu0_v4 prev_pos;
    vu0_v4 pos;
    VehicleBulletDamage hit;
    VehicleBulletVars *vars = *(VehicleBulletVars **)&bullet->pvar;
    struct Moby *victim;
    struct Moby *owner;
    struct DamageRecord *record;
    switch (bullet->state) {
    case 0:
        copy_003DF968(&prev_pos, &bullet->position);
        vec_add_ba(&bullet->position, &vars->velocity, &bullet->position);
        if (bullet->position.x < 2.0f || bullet->position.x > 1021.0f ||
            bullet->position.y < 2.0f || bullet->position.y > 1021.0f ||
            bullet->position.z < 2.0f || bullet->position.z > 1021.0f) {
            moby_remove(moby);
            return;
        }
        vars->ticks += 1;
        if (coll_line(&prev_pos, &moby->position, 0, moby, 0)) {
            copy_003DF968(&bullet->position, (vu0_v4 *)(coll_result + 0x20));
            bullet->state = 1;
            copy_003DF968(&pos, &vars->velocity);
            vec_scale(&pos, &pos, 0.5f);
            pos.w = 5627.925f;
            damage_info_fill(&hit, moby, vars->flags, vars->damage, &pos);
            hit.owner = (s32)vars->owner;
            hit.unk_19 = 1;
            hit.classid = *(u16 *)&bullet->oclass;
            hit.unk_18 = 0;
            victim = ((struct CollResult *)coll_result)->moby;
            if (victim != 0) {
                if (victim->oclass == 0x18BE || victim->oclass == 0x1ADE ||
                    victim->oclass == 0 || (u8 *)victim == vars->owner) {
                    vec_add_ab(&bullet->position, &vars->velocity, &bullet->position);
                    bullet->state = 0;
                    break;
                }
            }
            if (victim != 0) {
                owner = vars->owner;
                if (owner != 0 && owner->oclass == 0x1A17) {
                    record = moby_damage_record(victim);
                    if (record != 0 && record->health <= vars->damage) {
                        VehicleBulletSpawnOwnerVars *owner_vars = ((struct Moby *)vars->owner)->pvar;
                        owner_vars->unk_78E += 1;
                    }
                }
                ball_damage(coll_result + 0x20, 0, moby, &hit, 1.0f);
            } else {
                ball_damage(coll_result + 0x20, 0, moby, &hit, 0.6f);
            }
            vehicle_bullet_impact_sparks(&moby->position.x);
            moby_remove(moby);
            return;
        }
        break;
    case 1:
        vec_set_length(vars, vars, -0.1f);
        vec_add_ba(&pos, &moby->position, vars);
        explosion_spawn(&pos, 0, 5, 2, 2, 2, 2, 0, 0.14f, 0.0f, 0.0f, 0.0f,
            0, 1, 0, 0, 1, 0, 0x01010000, 0, 0x399EF7, 0x93F7, 0x409FFF, 0x90FF,
            0x9FFF, 0x3094FF, 0x7F205F7F, 0x28005F7F, 0x30DFFF, 0);
        moby_remove(moby);
        return;
    }
    copy_003DF968(&pos, &bullet->position);
    pos.w = 0.5f;
    if (sphere_frustum_classify(&pos, 96.0f) > 0) {
        draw_callback_add(vehicle_bullet_draw, moby);
        copy_003DF968(&hit.dir, &bullet->position);
        vehicle_bullet_trail(moby, &hit.dir, &prev_pos);
    }
}
/* localdecomp:end func_L09_003DF968 */

/* localdecomp:start func_L09_003DFD68 */
#include "vu0.h"


extern u8 camera_position[];
extern f32 rand_range(f32, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws the bullet's tracer: a textured quad stretched back along its velocity and turned toward
   the camera, with a random width and length each frame. */
void vehicle_bullet_draw_tracer(struct Moby *bullet) {
    vu0_v4 matrix[4];
    VehicleBulletTracerQuad quad;
    vu0_v4 back;
    u8 *velocity = bullet->pvar;
    f32 half_width;
    f32 length;
    s32 i;

    half_width = rand_range(0.45f, 0.7f);
    length = rand_range(4.0f, 4.5f);
    vec_set_length(&matrix[0], velocity, 1.0f);
    vec_sub_ba(&matrix[1], &camera_position[0], &bullet->position);
    vec3_cross(&matrix[2], &matrix[1], &matrix[0]);
    vec_set_length(&matrix[2], &matrix[2], half_width);
    vec_set_length(&matrix[0], &matrix[0], length);
    matrix[0].w = 0.0f;
    matrix[1].w = 0.0f;
    matrix[2].w = 0.0f;
    fx_quad_setup(&quad, 0x3F, 0, 0x80);
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        qzero(&quad.p[i]);
        quad.p[i].x = i < 2 ? 0.0f : 1.0f;
        quad.p[i].y = 0.0f;
        quad.p[i].z = (i & 1) ? 1.0f : -1.0f;
        quad.p[i].w = 1.0f;
        quad.c[i] = 0x7FFFFFFF;
    }
    vec_set_length(&back, velocity, -3.7f);
    vec_add_ba(&matrix[3], &back, &bullet->position);
    matrix[3].w = 1.0f;
    fx_quad_draw(&quad, matrix, 0);
}
/* localdecomp:end func_L09_003DFD68 */

/* localdecomp:start func_L09_003DFF48 */
/* rac3 src/levels/shared/gameplay/n60_bullet_spawn.c: `n60_bullet_draw`, matched on master */


extern f32 angle_add(f32 a, f32 b);
extern void fx_billboard(u8 *pos, s32 texture, u32 colour, s32 blend, f32 half, f32 push, f32 roll);
extern f32 vec_length(void *);
extern void vehicle_bullet_draw_tracer(struct Moby *bullet);

/* n60_bullet_draw: an N60 Storm bullet in flight, additive: three stars (57) rolling at -1.5,
   0.5 and 2.5 times its roll, two yellow flames (49) at +-0.5 times it, a glow (47) at a new
   roll each frame; with the tracer, it starts once the bullet has flown 2 u. */
void vehicle_bullet_draw(struct Moby *bullet)
{
    VehicleBulletDrawVars *vars = bullet->pvar;
    u8 *pos;

    pos = &bullet->position;
    /* 1 degree a frame */
    vars->roll = angle_add(vars->roll, DEG_TO_RAD(1.0f));
    /* grey 0x7F at alpha 0x20 */
    fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, angle_add(-vars->roll * 1.5f, 0.0f));
    fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, vars->roll * 0.5f);
    fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, angle_add(vars->roll * 2.5f, 0.0f));
    /* yellow (0xFF, 0xFF, 0) at alpha 0x10 */
    fx_billboard(pos, 0x31, 0x1000FFFF, 1, 0.5f, 0.08f, vars->roll * 0.5f);
    fx_billboard(pos, 0x31, 0x1000FFFF, 1, 0.5f, 0.08f, vars->roll * -0.5f);
    /* grey at alpha 0x50 */
    fx_billboard(pos, 0x2F, 0x507F7F7F, 1, 0.2f, 0.08f, rand_angle());
    if (vars->tracer != 0) {
        vars->flown += vec_length(vars);
        if (vars->flown > 2.0f) {
            vehicle_bullet_draw_tracer(bullet);
        }
    }
}
/* localdecomp:end func_L09_003DFF48 */

/* localdecomp:start func_L09_003E0140 */
#include "vu0.h"

extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Throws eight sparks from the point, fanned toward the camera's side. */
void vehicle_bullet_impact_sparks(f32 *hit_pos) {
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 camera_yaw;
    f32 r;
    f32 pitch;
    f32 yaw;
    s32 n;
    s32 i;
    f32 size;

    vec_sub_ab(to_camera, camera_position, hit_pos);
    camera_yaw = fast_atan2(to_camera[0], to_camera[1]);
    for (i = 0; i < 8; i++) {
        r = rand_range(0.5f, 1.0f);
        n = rand_range_signed(1.0f, 2.0f);
        size = rand_range(0.05f, 0.2f) * 210000.0f;
        pitch = rand_range(0.0f, 1.3962634f);
        yaw = angle_add(camera_yaw, rand_range_signed(0.0f, 1.3962634f));
        dir_from_angles(vel, 0.1f * 0.2f * r, yaw, pitch);
        pos[0] = hit_pos[0] + rand_range_signed(0.0f, 0.1f);
        pos[1] = hit_pos[1] + rand_range_signed(0.0f, 0.1f);
        pos[2] = hit_pos[2] + rand_range_signed(0.0f, 0.1f);
        particle_spawn_ember(pos, vel, 25, 127, 0x7F7F7F, n, rand_range(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
/* localdecomp:end func_L09_003E0140 */

/* localdecomp:start func_L09_003E0360 */
#include "vu0.h"

extern f32 vehicle_bullet_trail_size;
__asm__(".extern D_L09_001DF074, 4");
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_tyhrranosis[];
extern u8 *particle_texture_lists_tyhrranosis[];
extern u8 *D_L09_002200EC[];
extern u8 hero_gravity_down[];
extern s32 rand_int(s32, s32);
extern s32 random_next(void);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below(s32);
extern void vec_jitter(f32 *, f32);
extern struct Particle *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
/* Leaves a trail behind the bullet: ten glowing sprites spaced along this frame's path, blue or
   orange at random, and one fire puff. */
void vehicle_bullet_trail(struct Moby *bullet, vu0_v4 *head, vu0_v4 *tail) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 drift;
    vu0_v4 trail_pos;
    vu0_v4 step;
    vu0_v4 v60;
    vu0_v4 *vel;
    f32 distance;
    f32 spark_size;
    s32 n;
    s32 i;
    spark_size = vehicle_bullet_trail_size * 210000.0f;
    a = *head;
    vel = bullet->pvar;
    b = *tail;
    distance = vec_length(vel);
    n = (s32)(distance / 0.1f);
    trail_pos = b;
    vec_sub_ab(&step, &a, &b);
    vec_set_length(&step, &step, distance / (f32)n);
    for (i = 0; i < 10; i++) {
        s32 life = (s32)rand_range_signed(1.0f, 3.0f);
        s32 r;
        s32 size;
        s32 color;
        struct Particle *p;
        u8 v;
        struct WeaponRow *e;
        struct WeaponRow *e2;
        f32 s = rand_range(0.1f, 0.3f) * 0.020000001f;
        vec_scale(&drift, hero_gravity_down, -s);
        r = rand_int(6, 0xC);
        if (random_next() & 2) {
            size = 0x40;
            color = 0x306FFF;
            e = &weapon_table_tyhrranosis[item_weapon_rows[0x2F]];
            if (e->level == 0) color = 0xFFFF;
        } else {
            size = 0x60;
            color = 0x2020FF;
            e2 = &weapon_table_tyhrranosis[item_weapon_rows[0x2F]];
            if (e2->level == 0) color = 0x207F7F;
        }
        p = particle_spawn_sprite(&trail_pos, &drift, (r * 5 + 2) / 6, color, life, size, 0, spark_size, spark_size * 0.05f, 0.0f, 0);
        vec_add_ab(&trail_pos, &trail_pos, &step);
        if (p != 0) {
            if (rand_below(2))
                p->texture = particle_texture_lists_tyhrranosis[0x184 / 4][4];
            else
                p->texture = particle_texture_lists_tyhrranosis[0x184 / 4][5];
            p->blend = (size == 0x40) ? 0x48 : 0x44;
        }
    }
    {
        s32 color;
        s32 x;
        struct Particle *p;
        vec_scale(&v60, vel, -0.040000003f);
        color = 0x7F80DFFF;
        vec_jitter(&v60.x, 0.120000005f);
        v60.z += 0.060000002f;
        if (rand_below(2)) color = 0x7F407FFF;
        x = rand_int(8, 0x11);
        p = particle_spawn_fire_puff(&bullet->position, &v60, color, 0xFF, x, 0, -1, -1, 0, 94500.0f);
        if (p != 0) {
            p->data.fire_puff.velocity.w = 0.0024f;
            p->texture = *D_L09_002200EC[0];
        }
    }
}
/* localdecomp:end func_L09_003E0360 */
