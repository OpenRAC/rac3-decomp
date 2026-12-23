#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} Local_51FC18;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* declared by functions of L39_0051F740.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* declared by functions of L39_00521FE0.c, which this file was cut from */
extern f32 rand_range_mp(f32, f32);

/* localdecomp:start func_L39_00522EE8 */
extern s32 mp_rand();
extern void lava_stream_spawn_drip(char *object, char *entry);
extern void particle_spawn_spark(char *a, char *b, s32 c, f32 d, f32 e);

/* Picks a stream point near the old end of the stream and, at random, spawns a particle there (1
   in 7) and a spark (1 in 22). */
void lava_stream_tail_drips(char *moby)
{
    char *data = *(char **)(moby + 0x68);
    int newest = *(int *)(data + 0x38);
    int count = *(int *)(data + 0x34);
    int end;
    int index;
    int random;

    end = newest + 2;
    index = end - count;
    if (index <= -1)
        index += 0x23;

    random = mp_rand();
    if (random % 7 == 0)
        lava_stream_spawn_drip(moby, *(char **)(data + 0x5C) + (index << 6));

    random = mp_rand();
    if (random % 0x16 == 0) {
        char *entry = *(char **)(data + 0x5C) + (index << 6);
        particle_spawn_spark(entry, entry + 0x10, 0, -1.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_00522EE8 */

/* localdecomp:start func_L39_00522FA8 */
#include "vu0.h"

typedef struct {
    vu0_v4 force;
    u8 pad10[8];
    u8 type;
    u8 active;
    u16 oclass;
    s32 reserved1C;
    s32 mask;
    u8 pad24[0xC];
} LavaStreamDamage;

typedef struct {
    vu0_v4 position;
    vu0_v4 step;
    vu0_v4 normal;
    u8 pad30[4];
    s32 hit;
    s32 handle;
    s32 fresh;
} LavaStreamShot;

typedef struct {
    u8 pad0[0x28];
    s32 cooldown;
    u8 *ratchet;
    u8 pad30[4];
    s32 count;
    s32 index;
    u8 pad3C[0x20];
    LavaStreamShot *shots;
} LavaStreamVars;

typedef struct {
    u8 pad0[0x18];
    u8 *object;
    u8 pad1C[4];
    vu0_v4 position;
    vu0_v4 normal;
} LavaStreamCollResult;

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0xE];
    f32 f30;
    f32 f34;
    u8 pad38[0x48];
} LavaWeaponEntry;

extern LavaStreamCollResult coll_result[];
extern vu0_v4 coll_hit_point_mp[];
extern LavaWeaponEntry mp_weapon_table[];
extern u8 *coll_query_moby_list[];

extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern void func_L19_003B1A70(s32, void *, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 rand_below_mp(s32);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void damage_info_fill(void *, void *, s32, void *, f32);
extern void damage_queue(void *, void *);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void func_L39_00524380(void *, void *, void *, void *);
extern void gravity_apply_mp(void *, void *, void *, f32);
extern void projectile_curve_release(s32);
extern void *lava_stream_spawn_particle(char *, void *, u128_t *);

/* Returns the weapon table entry for weapon_id, or its upgraded entry (index at +0x21) when the
   player has that weapon upgraded. */
static __inline__ LavaWeaponEntry *ent_00522FA8(u8 *player, s32 weapon_id) {
    if (hero_weapon_upgraded_mp(player, weapon_id)) {
        return &mp_weapon_table[mp_weapon_table[weapon_id].b21];
    }
    return &mp_weapon_table[weapon_id];
}

/* Moves the weapon's stream shots for one frame, newest first. A shot that meets something
   sticks there; it damages a damageable moby and others around it, or else sometimes leaves a
   splat. Particles and sparks are spawned along the stream, less often the higher detail (0 to
   4) is. */
void lava_l39_stream_update(u8 *moby, s32 detail) {
    vu0_v4 start, end, scaled, normal, angles;
    vu0_v4 matrix[4];
    vu0_v4 direction;
    LavaStreamDamage damage;
    s32 n;
    LavaStreamVars *data = *(LavaStreamVars **)(moby + 0x68);
    u8 *ratchet = data->ratchet;
    s32 index = data->index;

    player_moby_lists_coll_on(*(s32 *)(ratchet + 0x2548));
    for (n = 0; n < data->count; n++) {
        LavaStreamShot *shot = &data->shots[index];
        s32 previous;
        s32 particle_odds, spark_odds;

        if (shot->handle >= 0) {
            func_L19_003B1A70(shot->handle, &shot->step, shot);
        }
        vec_add_ab(&end, &shot->position, &shot->step);
        if (!shot->hit) {
            if (shot->fresh) {
                vec_scale(&scaled, &shot->step, -0.5f);
                vec_add_ab(&start, &shot->position, &scaled);
                shot->fresh = 0;
            } else {
                start = shot->position;
            }
            if (coll_line(&start, &end, 0x10, moby, 0)) {
                s32 chance;
                u8 *hit;

                shot->position = coll_hit_point_mp[0];
                qzero(&shot->step);
                vec_set_length(&scaled, &coll_hit_point_mp[2], 0.1f);
                vec_add_ba(&shot->position, &shot->position, &scaled);
                shot->hit = 1;
                projectile_curve_release(shot->handle);
                shot->handle = -1;
                shot->normal = scaled;
                vec_set_length(&normal, &scaled, 0.01f);
                angles.x = rand_range_mp(-0.7853981852531433f, 0.7853981852531433f);
                angles.y = rand_range_mp(-0.7853981852531433f, 0.7853981852531433f);
                angles.z = rand_range_mp(-0.7853981852531433f, 0.7853981852531433f);
                matrix_from_angles(matrix, &angles);
                matrix[3].x = 0.0f;
                matrix[3].y = 0.0f;
                matrix[3].z = 0.0f;
                vec4_transform(&normal, &normal, matrix);
                chance = 1;
                switch (detail) {
                case 1:
                    chance = 8;
                    break;
                case 2:
                    chance = 0x10;
                    break;
                case 3:
                    chance = 0x20;
                    break;
                case 4:
                    chance = 0x100;
                    break;
                }
                if (!rand_below_mp(chance)) {
                    particle_spawn_spark((char *)shot, (char *)&normal, 0, -1.0f, 0.0f);
                }
                qzero(&angles);
                hit = coll_result->object;
                if (hit && hit != *(u8 **)(ratchet + 0x2524) &&
                    ((*(u16 *)(hit + 0x34) & 0x1000) ||
                     *(u8 *)(*(u8 **)(hit + 0x24) + 0x46) == 5 ||
                     *(s16 *)(hit + 0xAA) == 0x1099)) {
                    LavaWeaponEntry *weapon;
                    s32 count;
                    s32 i;

                    vec_sub_ba(&direction, coll_result->object + 0x10, moby + 0x10);
                    vec_set_length(&direction, &direction, 1.0f);
                    vec_set_length(&damage, &damage, 1.0f);
                    weapon = ent_00522FA8(ratchet, 7);
                    damage_info_fill(&damage, moby, 0x1110001, &direction, weapon->f30);
                    damage.force = direction;
                    damage.mask = 1;
                    damage.force.w = 5627.9248046875f;
                    damage.type = 9;
                    damage.active = 1;
                    damage.oclass = *(u16 *)(coll_result->object + 0xAA);
                    damage_queue(coll_result->object, &damage);
                    if (data->cooldown <= 0) {
                        moby_play_sound_mp(1, 0, moby);
                        data->cooldown = 5;
                    }
                    count = ball_damage(coll_result->object + 0x10, 0x10, moby, 0, 1.5f);
                    previous = index - 1;
                    for (i = 0; i < count; i++) {
                        if (coll_query_moby_list[i] == *(u8 **)(ratchet + 0x2524)) {
                            continue;
                        }
                        vec_sub_ab(&direction, coll_query_moby_list[i] + 0x10, moby + 0x10);
                        vec_set_length(&direction, &direction, 1.0f);
                        vec_set_length(&damage, &damage, 1.0f);
                        weapon = ent_00522FA8(ratchet, 7);
                        damage_info_fill(&damage, moby, 0x1110001, &direction, weapon->f34);
                        damage.force = direction;
                        damage.mask = 1;
                        damage.force.w = 5627.9248046875f;
                        damage.type = 9;
                        damage.active = 1;
                        damage.oclass = *(u16 *)(coll_query_moby_list[i] + 0xAA);
                        damage_queue(coll_query_moby_list[i], &damage);
                        if (data->cooldown <= 0) {
                            moby_play_sound_mp(1, 0, moby);
                            data->cooldown = 5;
                        }
                    }
                } else {
                    previous = index - 1;
                    if (mp_rand() % 11 == 0) {
                        func_L39_00524380(moby, coll_hit_point_mp, &scaled, &angles);
                    }
                }
            } else {
                previous = index - 1;
                gravity_apply_mp(ratchet, shot, &shot->step, 0.006000000052154064f);
            }
        } else {
        previous = index - 1;
        }
        vec_add_ab(&shot->position, &shot->position, &shot->step);
        particle_odds = 7;
        spark_odds = 0x16;
        switch (detail) {
        case 1:
            particle_odds = 0xA;
            spark_odds = 0x1B;
            break;
        case 2:
            particle_odds = 0xF;
            spark_odds = 0x20;
            break;
        case 3:
            particle_odds = 0x19;
            spark_odds = 0x28;
            break;
        case 4:
            particle_odds = 0x80;
            spark_odds = 0x80;
            break;
        }
        index = previous;
        if (index < 0) {
            index = 0x22;
        }
        if (mp_rand() % particle_odds == 0) {
            vec_set_length(&scaled, &shot->step, 0.05f);
            lava_stream_spawn_particle((char *)moby, shot, (u128_t *)&shot->step);
        }
        if (mp_rand() % spark_odds == 0) {
            vec_set_length(&scaled, &shot->step, 0.05f);
            particle_spawn_spark((char *)shot, (char *)&scaled, 0, -1.0f, 0.0f);
        }
    }
    player_moby_lists_coll_off();
}
/* localdecomp:end func_L39_00522FA8 */

/* localdecomp:start func_L39_005236F0 */
extern void projectile_curve_release(s32);
extern s32 gravity_slot_alloc(void *, void *, f32, f32, f32);
/* Writes a new shot into the weapon's ring of 35 stream points with the given position and
   velocity and the value arg at +0x30, replacing the oldest one and giving it a new curve slot. */
void lava_stream_add_point(void *moby, u128_t *position, u128_t *velocity, s32 arg) {
    u8 *data = *(u8 **)((u8 *)moby + 0x68);
    u8 *shot = *(u8 **)(data + 0x5C) + (*(s32 *)(data + 0x24) << 6);
    *(u128_t *)shot = *position;
    *(u128_t *)(shot + 0x10) = *velocity;
    if (*(s32 *)(shot + 0x38) >= 0) {
        projectile_curve_release(*(s32 *)(shot + 0x38));
    }
    *(s32 *)(shot + 0x38) = gravity_slot_alloc(moby, shot, 1.0f, 1.0f, 1.0f);
    *(s32 *)(shot + 0x30) = arg;
    *(s32 *)(shot + 0x3C) = 1;
    *(s32 *)(shot + 0x34) = 0;
    *(s32 *)(data + 0x38) = *(s32 *)(data + 0x24);
    *(s32 *)(data + 0x24) = *(s32 *)(data + 0x24) + 1;
    if (*(s32 *)(data + 0x24) >= 0x23) {
        *(s32 *)(data + 0x30) = 1;
        *(s32 *)(data + 0x24) = 0;
    } else if (*(s32 *)(data + 0x30) != 1) {
        *(s32 *)(data + 0x34) = *(s32 *)(data + 0x34) + 1;
    }
}
/* localdecomp:end func_L39_005236F0 */

/* localdecomp:start func_L39_005237D0 */
#include "vu0.h"

/* from this file's `lava_stream_spawn_particle` */
extern Pair lava_spray_particle_types_mp[];
extern s32 lava_drip_spawn_count_mp;
__asm__(".extern D_L39_0024A9E8, 4");
extern void *particle_spawn_ember_mp(void *, void *, s32, f32);

/* Spawns a motionless particle at a stream point, alternating between two types, sized by the
   spray strength. */
void lava_stream_spawn_drip(char *moby, char *position)
{
    struct { u128_t local; Pair choices; } args;
    char *data = *(char **)(moby + 0x68);
    f32 size;
    s32 *selected;

    qzero(&args.local);
    args.choices = lava_spray_particle_types_mp[0];
    size = *(f32 *)(data + 0x40) * 0.25f;
    selected = args.choices.values;
    selected += lava_drip_spawn_count_mp % 2;
    particle_spawn_ember_mp(position, &args.local, *selected, size * 0.1f);
    lava_drip_spawn_count_mp += 1;
}
/* localdecomp:end func_L39_005237D0 */

/* localdecomp:start func_L39_00523860 */
extern Pair lava_spray_particle_types_mp[];
extern s32 lava_particle_spawn_count_mp;
__asm__(".extern D_L39_0024A9EC, 4");
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_mp(f32, f32);
extern void *particle_spawn_ember_mp(void *, void *, s32, f32);

/* Spawns a particle at position moving at 0.05 of the given velocity, alternating between two
   types, with a random size scaled by the spray strength. Returns the particle. */
void *lava_stream_spawn_particle(char *moby, void *position, u128_t *velocity)
{
    struct { u128_t local; Pair choices; } args;
    char *data = *(char **)(moby + 0x68);
    f32 size;
    void *particle;
    s32 *selected;

    args.local = *velocity;
    vec_set_length(&args.local, &args.local, 0.05f);
    args.choices = lava_spray_particle_types_mp[0];
    selected = args.choices.values;
    size = rand_range_mp(0.05f, 0.1f);
    selected += lava_particle_spawn_count_mp % 2;
    particle = particle_spawn_ember_mp(position, &args.local, *selected, size * *(f32 *)(data + 0x40) * 0.1f);
    lava_particle_spawn_count_mp += 1;
    return particle;
}
/* localdecomp:end func_L39_00523860 */

/* localdecomp:start func_L39_00523948 */
extern s32 *D_001D5A10_sda;
extern s32 sphere_frustum_classify(f32 *, f32);
extern void packet_set_gs_register(s32, unsigned long);
extern void lava_l39_stream_draw(void *, s32, s32, f32);
extern void lava_gun_glow_draw(void *, void *, s32, f32);
extern void func_L39_005247C0(void *);

/* Draw callback for a live moby of class 0x10A4: draws the stream ribbon, two camera-facing
   glows at the point at pvar +0x10 while the spray strength is not zero, and the splats. With
   two or more views it first skips a moby that is out of view. */
void lava_gun_draw(char *moby)
{
    char *data;
    u128_t sphere;
    u8 moby_state;

    if (moby == 0)
        return;
    if (*(s16 *)(moby + 0xAA) != 0x10A4)
        return;
    moby_state = *(u8 *)(moby + 0x20);
    if (moby_state == 0xFE)
        return;
    if (moby_state == 0xFD)
        return;
    data = *(char **)(moby + 0x68);
    if (data == 0)
        return;
    if (*D_001D5A10_sda >= 2) {
        sphere = *(u128_t *)(moby + 0x10);
        *(f32 *)((char *)&sphere + 12) = 25.0f;
        if (sphere_frustum_classify((f32 *)&sphere, 96.0f) < 0)
            return;
    }
    packet_set_gs_register(0x47, 0x53001);
    lava_l39_stream_draw(moby, 0x7F7F7F7F, 0x4B, 0.05f);
    if (*(f32 *)(data + 0x40) != 0.0f) {
        lava_gun_glow_draw(moby, data + 0x10, 0x7F10307F, 0.25f);
        lava_gun_glow_draw(moby, data + 0x10, 0x3F08183F, 0.5f);
    }
    func_L39_005247C0(moby);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L39_00523948 */
