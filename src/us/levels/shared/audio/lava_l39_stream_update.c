#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* NTSC-U counterpart of func_L39_00522FA8 (src/levels/shared/L39_00522EE8.c): the shot's cooldown
 * is 6 frames where PAL's is 5, a tenth of a second on each disc; NTSC-U's random draw is
 * func_0019D650 where PAL's is func_0019D510. The sound call (`moby_play_sound_mp`) is declared with its
 * s32 result, as the other level 39 files have it: its set of $v0 is what keeps the cooldown's 6 in $v1 */
/* localdecomp:start func_L39_00522B00 */
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 func_0019D650();
extern void lava_stream_spawn_drip(char *object, char *entry);
extern void particle_spawn_spark_us(char *a, char *b, s32 c, f32 d, f32 e);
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
    u8 *hero;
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

extern LavaStreamCollResult coll_result_mp_us[];
extern vu0_v4 coll_hit_point_mp_us[];
extern LavaWeaponEntry mp_weapon_table_us[];
extern u8 *coll_query_moby_list_us[];

extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern void func_L19_003AFE00(s32, void *, void *);
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_0038D328(void *, void *);
extern void fe_func_0038D028(void *, void *, void *);
extern s32 rand_below_mp_us(s32);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void damage_info_fill(void *, void *, s32, void *, f32);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 fe_func_003D4D00(void *, s32, void *, s32, f32);
extern void spawn_random_tapered_quad_pair_us(void *, void *, void *, void *);
extern void gravity_apply_mp(void *, void *, void *, f32);
extern void projectile_curve_release(s32);
extern void *lava_stream_spawn_particle(char *, void *, u128_t *);

static __inline__ LavaWeaponEntry *ent_00522FA8(u8 *p, s32 id) {
    if (hero_weapon_upgraded_mp(p, id)) {
        return &mp_weapon_table_us[mp_weapon_table_us[id].b21];
    }
    return &mp_weapon_table_us[id];
}

void lava_l39_stream_update(u8 *self, s32 kind) {
    vu0_v4 start, end, scaled, normal, angles;
    vu0_v4 matrix[4];
    vu0_v4 direction;
    LavaStreamDamage damage;
    s32 n;
    LavaStreamVars *p = *(LavaStreamVars **)(self + 0x68);
    u8 *hero = p->hero;
    s32 index = p->index;

    player_moby_lists_coll_on(*(s32 *)(hero + 0x2548));
    for (n = 0; n < p->count; n++) {
        LavaStreamShot *shot = &p->shots[index];
        s32 previous;
        s32 chance1, chance2;

        if (shot->handle >= 0) {
            func_L19_003AFE00(shot->handle, &shot->step, shot);
        }
        vec_add_ab(&end, &shot->position, &shot->step);
        if (!shot->hit) {
            if (shot->fresh) {
                fe_func_0038CE20(&scaled, &shot->step, -0.5f);
                vec_add_ab(&start, &shot->position, &scaled);
                shot->fresh = 0;
            } else {
                start = shot->position;
            }
            if (fe_func_003D3CB0(&start, &end, 0x10, self, 0)) {
                s32 chance;
                u8 *hit;

                shot->position = coll_hit_point_mp_us[0];
                qzero(&shot->step);
                fe_func_0038CF68(&scaled, &coll_hit_point_mp_us[2], 0.1f);
                vec_add_ba(&shot->position, &shot->position, &scaled);
                shot->hit = 1;
                projectile_curve_release(shot->handle);
                shot->handle = -1;
                shot->normal = scaled;
                fe_func_0038CF68(&normal, &scaled, 0.01f);
                angles.x = rand_range_mp_us(-0.7853981852531433f, 0.7853981852531433f);
                angles.y = rand_range_mp_us(-0.7853981852531433f, 0.7853981852531433f);
                angles.z = rand_range_mp_us(-0.7853981852531433f, 0.7853981852531433f);
                fe_func_0038D328(matrix, &angles);
                matrix[3].x = 0.0f;
                matrix[3].y = 0.0f;
                matrix[3].z = 0.0f;
                fe_func_0038D028(&normal, &normal, matrix);
                chance = 1;
                switch (kind) {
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
                if (!rand_below_mp_us(chance)) {
                    particle_spawn_spark_us((char *)shot, (char *)&normal, 0, -1.0f, 0.0f);
                }
                qzero(&angles);
                hit = coll_result_mp_us->object;
                if (hit && hit != *(u8 **)(hero + 0x2524) &&
                    ((*(u16 *)(hit + 0x34) & 0x1000) ||
                     *(u8 *)(*(u8 **)(hit + 0x24) + 0x46) == 5 ||
                     *(s16 *)(hit + 0xAA) == 0x1099)) {
                    LavaWeaponEntry *weapon;
                    s32 count;
                    s32 i;

                    vec_sub_ba(&direction, coll_result_mp_us->object + 0x10, self + 0x10);
                    fe_func_0038CF68(&direction, &direction, 1.0f);
                    fe_func_0038CF68(&damage, &damage, 1.0f);
                    weapon = ent_00522FA8(hero, 7);
                    damage_info_fill(&damage, self, 0x1110001, &direction, weapon->f30);
                    damage.force = direction;
                    damage.mask = 1;
                    damage.force.w = 5627.9248046875f;
                    damage.type = 9;
                    damage.active = 1;
                    damage.oclass = *(u16 *)(coll_result_mp_us->object + 0xAA);
                    damage_queue(coll_result_mp_us->object, &damage);
                    if (p->cooldown <= 0) {
                        moby_play_sound_mp(1, 0, self);
                        p->cooldown = 6;
                    }
                    count = fe_func_003D4D00(coll_result_mp_us->object + 0x10, 0x10, self, 0, 1.5f);
                    previous = index - 1;
                    for (i = 0; i < count; i++) {
                        if (coll_query_moby_list_us[i] == *(u8 **)(hero + 0x2524)) {
                            continue;
                        }
                        vec_sub_ab(&direction, coll_query_moby_list_us[i] + 0x10, self + 0x10);
                        fe_func_0038CF68(&direction, &direction, 1.0f);
                        fe_func_0038CF68(&damage, &damage, 1.0f);
                        weapon = ent_00522FA8(hero, 7);
                        damage_info_fill(&damage, self, 0x1110001, &direction, weapon->f34);
                        damage.force = direction;
                        damage.mask = 1;
                        damage.force.w = 5627.9248046875f;
                        damage.type = 9;
                        damage.active = 1;
                        damage.oclass = *(u16 *)(coll_query_moby_list_us[i] + 0xAA);
                        damage_queue(coll_query_moby_list_us[i], &damage);
                        if (p->cooldown <= 0) {
                            moby_play_sound_mp(1, 0, self);
                            p->cooldown = 6;
                        }
                    }
                } else {
                    previous = index - 1;
                    if (func_0019D650() % 11 == 0) {
                        spawn_random_tapered_quad_pair_us(self, coll_hit_point_mp_us, &scaled, &angles);
                    }
                }
            } else {
                previous = index - 1;
                gravity_apply_mp(hero, shot, &shot->step, 0.006000000052154064f);
            }
        } else {
        previous = index - 1;
        }
        vec_add_ab(&shot->position, &shot->position, &shot->step);
        chance1 = 7;
        chance2 = 0x16;
        switch (kind) {
        case 1:
            chance1 = 0xA;
            chance2 = 0x1B;
            break;
        case 2:
            chance1 = 0xF;
            chance2 = 0x20;
            break;
        case 3:
            chance1 = 0x19;
            chance2 = 0x28;
            break;
        case 4:
            chance1 = 0x80;
            chance2 = 0x80;
            break;
        }
        index = previous;
        if (index < 0) {
            index = 0x22;
        }
        if (func_0019D650() % chance1 == 0) {
            fe_func_0038CF68(&scaled, &shot->step, 0.05f);
            lava_stream_spawn_particle((char *)self, shot, (u128_t *)&shot->step);
        }
        if (func_0019D650() % chance2 == 0) {
            fe_func_0038CF68(&scaled, &shot->step, 0.05f);
            particle_spawn_spark_us((char *)shot, (char *)&scaled, 0, -1.0f, 0.0f);
        }
    }
    player_moby_lists_coll_off();
}
/* localdecomp:end func_L39_00522B00 */
