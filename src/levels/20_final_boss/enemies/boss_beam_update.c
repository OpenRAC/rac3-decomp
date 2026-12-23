#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/boss_beam_update.h"

/* declared by functions of L20_003E5058.c, which this file was cut from */
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* localdecomp:start func_L20_003E5140 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    u8 x18;
    u8 x19;
    u16 x1A;
    u8 pad1C[0x14];
} __attribute__((aligned(16))) S_003E5140;

typedef struct {
    u8 pad0[0x18];
    u8 *hit_moby;
    u8 pad1C[4];
    vu0_v4 hit_point;
} BossBeamCollResult;

typedef struct {
    u8 pad0[0xD4];
    u8 *xD4;
} BossBeamParticleTextureLists;

extern u8 sound_slots_base[];
extern u8 *final_boss_coll_hit_moby[];
extern BossBeamCollResult final_boss_coll_result;
extern vu0_v4 final_boss_coll_hit_point;
extern BossBeamParticleTextureLists final_boss_particle_texture_lists;
extern f32 final_boss_zero_vector[2];
__asm__(".extern D_L20_001D66B0_003E5140, 16");

extern f32 vec_length(void *);
extern s32 fast_subtract_rotations_cf(void *);
extern void moby_remove(void *);
extern void sound_stop(s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void boss_beam_end_sparks(u8 *);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback2_add(void *, void *);
extern void beam_draw(void *);

/* Update of the boss beam (spawned by `boss_beam_spawn`). The beam runs from a fixed start along
   a direction and grows 1.2 units a frame until its frame counter runs out, then stops its sound
   and is removed. It damages what the line touches, is cut short where it hits nothing but the
   world or a class 0x1868 moby, and sheds particles around its far end. */
void boss_beam_update(u8 *moby) {
    vu0_v4 end_pos;
    S_003E5140 damage_info;
    vu0_v4 push_dir;
    vu0_v4 point;
    vu0_v4 e;
    u8 *pvars;
    u8 *hit_moby;
    void *ignored_moby;
    s32 hit;
    s32 life_min;
    s32 life_max;
    s32 i;
    f32 width;

    pvars = *(u8 **)(moby + 0x68);
    vec_set_length(&end_pos, pvars, *(f32 *)(pvars + 0x30));
    vec_add_ab(&end_pos, pvars + 0x10, &end_pos);
    if (fast_subtract_rotations_cf(pvars + 0x25) == 0) {
        *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) + 1.2f;
        if (pvars[0x25] < 0xD) {
            width = *(f32 *)(pvars + 0x2C) - 0.15f;
            *(f32 *)(pvars + 0x2C) = width;
            if (width < 0.0f) {
                *(f32 *)(pvars + 0x2C) = 0.0f;
            }
        }
    } else {
        s32 sound_slot = *(s32 *)(pvars + 0x38);

        if (sound_slot != -1) {
            u8 *e = sound_slots_base + (sound_slot << 7);

            if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        *(s32 *)(pvars + 0x38) = -1;
        moby_remove(moby);
        return;
    }
    vec_set_length(&push_dir, pvars, 1.0f);
    damage_info_fill(&damage_info, moby, *(s32 *)(pvars + 0x20), (f32)pvars[0x24], &push_dir);
    damage_info.x18 = 1;
    damage_info.x19 = 1;
    damage_info.x1A = *(u16 *)(moby + 0xAA);
    ignored_moby = *(void **)(moby + 0xB8);
    moby_list_coll_on();
    /* pvars: +0x0 direction, +0x10 start, +0x2C width, +0x30 length, +0x34 has hit, +0x38 sound
       slot. A class 0x186D moby touched by the beam is put into state 4. */
    hit = coll_line(pvars + 0x10, &end_pos, 0, ignored_moby, &damage_info);
    if (hit != 0) {
        hit_moby = final_boss_coll_hit_moby[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        u8 *struck_moby = final_boss_coll_result.hit_moby;

        if (struck_moby == 0 || *(s16 *)(struck_moby + 0xAA) == 0x1868) {
            *(s32 *)(pvars + 0x34) = 1;
            *(vu0_q *)&end_pos = *(vu0_q *)&final_boss_coll_result.hit_point;
            vec_sub_ab(&point, &end_pos, pvars + 0x10);
            *(f32 *)(pvars + 0x30) = vec_length(&point);
            boss_beam_end_sparks(moby);
        }
    }
    ignored_moby = *(void **)(moby + 0xB8);
    moby_list_coll_on();
    hit = coll_line(pvars + 0x10, &end_pos, 2, ignored_moby, 0);
    if (hit != 0) {
        hit_moby = final_boss_coll_hit_moby[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        *(s32 *)(pvars + 0x34) = 1;
        *(vu0_q *)&end_pos = *(vu0_q *)&final_boss_coll_hit_point;
        vec_sub_ab(&point, &end_pos, pvars + 0x10);
        *(f32 *)(pvars + 0x30) = vec_length(&point);
        boss_beam_end_sparks(moby);
    }
    life_max = 0x1E;
    life_min = 0x14;
    if (*(s32 *)(pvars + 0x34) != 0) {
        life_max = 5;
        life_min = 3;
    }
    if (pvars[0x25] >= 3) {
        u8 *particle;

        particle = particle_spawn_sparkle(pvars + 0x10, 4, 2.0f, 0.0f, 0xAF000000, 0, 2, final_boss_zero_vector, 0.0f, 0);
        if (particle != 0) {
            particle[3] = 0x44;
        }
    }
    for (i = 0; i < 2; i++) {
        u8 *particle;
        s32 life;

        vec_set_length(&e, pvars, -(rand_range(0.0f, 50.0f) * 0.020000001f));
        vec_add_ab(&point, &end_pos, &e);
        life = (rand_int(life_min, life_max) * 5 + 2) / 6;
        particle = particle_spawn_sprite(&point, final_boss_zero_vector, life, 0x7F000000, rand_int(-5, 5), 0x4F, 0, 210000.0f, 21000.0f,
                              -0.00040000002f, 0);
        if (particle != 0) {
            particle[3] = 0x44;
            particle[2] = final_boss_particle_texture_lists.xD4[0];
        }
    }
    point = end_pos;
    for (i = 0; i < 1; i++) {
        u8 *particle;
        s32 life;

        point.x += rand_range(-0.2f, 0.2f);
        point.y += rand_range(-0.2f, 0.2f);
        point.z += rand_range(-0.2f, 0.2f);
        life = (rand_int(life_min, life_max) * 5 + 2) / 6;
        particle = particle_spawn_sprite(&point, final_boss_zero_vector, life, 0xA0A96, rand_int(-5, 5), 0x4F, 0, 157500.0f, 0.0f, -0.00040000002f,
                              0);
        if (particle != 0) {
            particle[2] = final_boss_particle_texture_lists.xD4[0];
        }
    }
    draw_callback2_add(beam_draw, moby);
}
/* localdecomp:end func_L20_003E5140 */
