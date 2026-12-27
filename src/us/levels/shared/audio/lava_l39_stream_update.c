#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_weapons.h"
#include "structs/audio_types.h"


/*
 * NTSC-U version of `lava_l39_stream_update` in src/levels/shared/audio/lava_stream_tail_drips.c:
 * the shot's cooldown is 6 frames where PAL's is 5, a tenth of a second on each disc; NTSC-U's
 * random draw is `mp_rand_us` where PAL's is func_0019D510. The sound call (`moby_play_sound_mp`)
 * is declared with its s32 result, as the other level 39 files have it: its set of $v0 is what
 * keeps the cooldown's 6 in $v1.
 */
/* localdecomp:start func_L39_00522B00 */
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 mp_rand_us();
extern void particle_spawn_spark_us(char *a, char *b, s32 c, f32 d, f32 e);
#include "vu0.h"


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


extern LavaStreamCollResult coll_result_mp_us[];
extern vu0_v4 coll_hit_point_mp_us[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern u8 *coll_query_moby_list_us[];

extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern void func_L19_003AFE00(s32, void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_0038D328(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern s32 rand_below_mp_us(s32);
extern s32 hero_weapon_upgraded_mp_us(void *, s32);
extern void damage_info_fill(void *, void *, s32, void *, f32);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void spawn_random_tapered_quad_pair_us(void *, void *, void *, void *);
extern void gravity_apply_mp(void *, void *, void *, f32);
extern void projectile_curve_release(s32);
extern void *lava_stream_spawn_particle(char *, void *, vu0_q *);

/*
 * Returns the weapon table entry for weapon_id, or its upgraded entry (index) when the player has
 * that weapon upgraded.
 */
static __inline__ struct MpWeaponTable *ent_00522FA8(u8 *p, s32 id) {
    if (hero_weapon_upgraded_mp_us(p, id)) {
        return &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2];
    }
    return &mp_weapon_table_us[id];
}

/* Moves the weapon's stream shots for one frame, newest first. A shot that meets something sticks
   there; it damages a damageable moby and others around it, or else sometimes leaves a splat.
   Particles and sparks are spawned along the stream, less often the higher detail (0 to 4) is. */
void lava_l39_stream_update_us(struct Moby *self, s32 kind) {
    vu0_v4 start, end, scaled, normal, angles;
    vu0_v4 matrix[4];
    vu0_v4 direction;
    LavaStreamDamage damage;
    s32 n;
    struct LavaStreamVars *p = self->pvar;
    struct GetStateRecord *hero = p->ratchet;
    s32 index = p->index;

    player_moby_lists_coll_on(hero->unk_2548);
    for (n = 0; n < p->count; n++) {
        LavaStreamShot *shot = &((LavaStreamShot *)p->shots)[index];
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
            if (coll_line_us(&start, &end, 0x10, self, 0)) {
                s32 chance;
                struct Moby *hit;

                shot->position = coll_hit_point_mp_us[0];
                qzero(&shot->step);
                vec_set_length_us(&scaled, &coll_hit_point_mp_us[2], 0.1f);
                vec_add_ba(&shot->position, &shot->position, &scaled);
                shot->hit = 1;
                projectile_curve_release(shot->handle);
                shot->handle = -1;
                shot->normal = scaled;
                vec_set_length_us(&normal, &scaled, 0.01f);
                angles.x = rand_range_mp_us(-0.7853981852531433f, 0.7853981852531433f);
                angles.y = rand_range_mp_us(-0.7853981852531433f, 0.7853981852531433f);
                angles.z = rand_range_mp_us(-0.7853981852531433f, 0.7853981852531433f);
                fe_func_0038D328(matrix, &angles);
                matrix[3].x = 0.0f;
                matrix[3].y = 0.0f;
                matrix[3].z = 0.0f;
                vec4_transform_us(&normal, &normal, matrix);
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
                    particle_spawn_spark_us((char *)shot, &normal, 0, -1.0f, 0.0f);
                }
                qzero(&angles);
                hit = coll_result_mp_us->object;
                if (hit && hit != hero->unk_2524 &&
                    ((hit->mode_flags & 0x1000) ||
                     hit->pclass->kind == 5 ||
                     hit->oclass == 0x1099)) {
                    struct MpWeaponTable *weapon;
                    s32 count;
                    s32 i;

                    vec_sub_ba(&direction, coll_result_mp_us->object + 0x10, &self->position);
                    vec_set_length_us(&direction, &direction, 1.0f);
                    vec_set_length_us(&damage, &damage, 1.0f);
                    weapon = ent_00522FA8(hero, 7);
                    damage_info_fill(&damage, self, 0x1110001, &direction, weapon->damage);
                    damage.force = direction;
                    damage.mask = 1;
                    damage.force.w = 5627.9248046875f;
                    damage.type = 9;
                    damage.active = 1;
                    damage.oclass = ((struct Moby *)coll_result_mp_us->object)->oclass;
                    damage_queue(coll_result_mp_us->object, &damage);
                    if (p->cooldown <= 0) {
                        moby_play_sound_mp(1, 0, self);
                        p->cooldown = 6;
                    }
                    count = ball_damage_us(coll_result_mp_us->object + 0x10, 0x10, self, 0, 1.5f);
                    previous = index - 1;
                    for (i = 0; i < count; i++) {
                        if (coll_query_moby_list_us[i] == hero->unk_2524) {
                            continue;
                        }
                        vec_sub_ab(&direction, coll_query_moby_list_us[i] + 0x10, &self->position);
                        vec_set_length_us(&direction, &direction, 1.0f);
                        vec_set_length_us(&damage, &damage, 1.0f);
                        weapon = ent_00522FA8(hero, 7);
                        damage_info_fill(&damage, self, 0x1110001, &direction, weapon->damage2);
                        damage.force = direction;
                        damage.mask = 1;
                        damage.force.w = 5627.9248046875f;
                        damage.type = 9;
                        damage.active = 1;
                        damage.oclass = ((struct Moby *)coll_query_moby_list_us[i])->oclass;
                        damage_queue(coll_query_moby_list_us[i], &damage);
                        if (p->cooldown <= 0) {
                            moby_play_sound_mp(1, 0, self);
                            p->cooldown = 6;
                        }
                    }
                } else {
                    previous = index - 1;
                    if (mp_rand_us() % 11 == 0) {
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
        if (mp_rand_us() % chance1 == 0) {
            vec_set_length_us(&scaled, &shot->step, 0.05f);
            lava_stream_spawn_particle((char *)self, shot, (vu0_q *)&shot->step);
        }
        if (mp_rand_us() % chance2 == 0) {
            vec_set_length_us(&scaled, &shot->step, 0.05f);
            particle_spawn_spark_us((char *)shot, (char *)&scaled, 0, -1.0f, 0.0f);
        }
    }
    player_moby_lists_coll_off();
}
/* localdecomp:end func_L39_00522B00 */
