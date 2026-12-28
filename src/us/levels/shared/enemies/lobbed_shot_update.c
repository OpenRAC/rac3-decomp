#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"
/* localdecomp:start func_L01_003B64B8 */
#include "vu0.h"
/*
 * NTSC-U version of `lobbed_shot_update` in
 * src/levels/shared/enemies/enemy_spawner_tracked_value.c: the trail and impact record is shared
 * with `projectile_update_trail_impact_us`.
 */


extern f32 frame_load_ratio_l01_us;
extern f32 frame_load_veldin_us;
extern s32 D_L01_001DFBC0_003B64B8;
__asm__(".extern D_L01_001DFBC0_003B64B8, 4");
extern u8 *coll_hit_moby_us[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));

/* Update of a lobbed shot in state 1: spins it, moves it by the velocity in its pvars and trails
   embers and sparks. When it hits something or its timer runs out it applies damage, throws blast
   pieces and removes itself. */
void lobbed_shot_update_us(struct Moby *self)
{
    extern f32 angle_add_us(f32, f32);
    extern f32 vec_length_us(void *);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern s32 random_next_us(void);
    extern s32 timer_tick_us(void *);
    extern void moby_remove_us(void *);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern void ball_damage_us(void *, s32, void *, void *, f32);
    extern s32 coll_sphere_push(f32, void *, s32, void *);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32,
                                f32, f32, f32, f32, f32);
    extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void blast_pieces_spawn_us(struct Moby *, void *, f32 *, f32, f32,
                                s32, s32, s32, f32, f32, f32, f32,
                                s32, f32, s32, s32, s32, u8, s32);
    struct {
        vu0_v4 predicted;
        EnemySpawnerTrackedValueView hit;
    } frame;
    struct Moby *moby;
    struct LobbedShot2Vars *vars;
    f32 rotation;
    f32 distance;
    f32 len;
    s32 flag;
    s32 hit;

    vars = self->pvar;
    if (self->state != 1) {
        return;
    }

    moby = self;
    rotation = angle_add_us(moby->rotation.x, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    distance = frame_load_ratio_l01_us;
    moby->rotation.x = rotation;
    vec_add_ba(&frame.predicted, &self->position, vars);
    flag = distance > 0.9f || frame_load_veldin_us > 0.9f;
    if (flag == 0 || (D_L01_001DFBC0_003B64B8 & 1) == 0) {
        len = vec_length_us(vars);
        *(vu0_q *)&frame.hit.unk_20.v = 0;
        frame.hit.unk_20.v.x = rand_range_us(-1.0f, 1.0f);
        frame.hit.unk_20.v.y = rand_range_us(-1.0f, 1.0f);
        frame.hit.unk_20.v.z = rand_range_us(-1.0f, 1.0f);
        frame.hit.unk_10.v = frame.hit.unk_20.v;
        vec_set_length_us(&frame.hit.unk_10.v, &frame.hit.unk_10.v,
                      rand_range_us(0.04f, 0.08f) * NTSC_FRAME_TIME);
        vec_scale_us(&frame.hit.pos, vars, rand_range_us(0.2f, 0.99f));
        vec_add_ba(&frame.hit.unk_10.v, &frame.hit.unk_10.v, &frame.hit.pos);
        vec_set_length_us(&frame.hit.pos, vars, rand_range_us(0.0f, 1.0f) * len);
        vec_add_ab(&frame.hit.pos, &frame.hit.pos, &self->position);
        particle_spawn_ember_us(&self->position, &frame.hit.unk_10.v, 7, 0x7F,
                         0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
        *(vu0_q *)&frame.hit.unk_20.v = 0;
        frame.hit.unk_20.v.z = 0.01f;
        vec_rotate_by_matrix_us(&frame.hit.unk_20.v, &frame.hit.unk_20.v, self->matrix);
        vec_rotate_axis_us(&frame.hit.unk_20.v, &frame.hit.unk_20.v, self->matrix,
                      rand_angle_us());
        if (random_next_us() & 1) {
            particle_spawn_trailing_spark(&frame.hit.pos, &frame.hit.unk_20.v,
                             0x4F007FFF, 0x1FFFFFFF, 0xD, 1, 25000.0f);
        }
    }

    damage_info_fill(&frame.hit.pos, self->parent, 0x10001,
                     vars->damage, vars);
    frame.hit.unk_10.record.class_id = self->oclass;
    vec_sub_ab(&frame.hit.pos, &self->position, &self->parent->position);
    frame.hit.pos.z = 0.0f;
    vec_set_length_us(&frame.hit.pos, &frame.hit.pos, 1.66666675f);
    frame.hit.pos.w = 5627.9248f;
    frame.hit.unk_10.record.type = 4;
    frame.hit.unk_20.record.flags |= 1;

    hit = coll_line_us(&self->position, &frame.predicted, 0,
                       self->parent, &frame.hit);
    if (hit != 0
        || coll_sphere_push(0.3f, &self->position, 1, self->parent) != 0
        || timer_tick_us(vars->unk_10) != 0) {
        struct Moby *target = coll_hit_moby_us[0];

        if (target != 0) {
            if (target == self->parent) {
                self->position = frame.predicted;
                return;
            }
            if (target->oclass != 0x4E) {
                ball_damage_us(&self->position, 0, self->parent, &frame.hit, 0.5f);
            }
            blast_pieces_spawn_us(self, zero_vector_us_l01, 0, 0.0f, 0.0f,
                             0, 2, 10, 0.0f, 0.0f, 9.0f, 0.666f,
                             -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            moby_remove_us(self);
        } else {
            blast_pieces_spawn_us(self, zero_vector_us_l01, 0, 0.0f, 0.0f,
                             0, 2, 8, 0.0f, 0.0f, 9.0f, 0.5f,
                             -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            moby_remove_us(self);
        }
    } else {
        self->position = frame.predicted;
    }
}
/* localdecomp:end func_L01_003B64B8 */
