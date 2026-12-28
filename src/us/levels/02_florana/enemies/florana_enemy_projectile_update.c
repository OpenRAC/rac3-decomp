#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/florana.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/florana_records.h"
#include "structs/sound.h"
#include "structs/enemies_types.h"
#include "structs/enemy.h"

extern void vec_set_length_us(void *, void *, f32);
extern s32 zero_vector_florana_us[2];


/* localdecomp:start func_L02_00351308 */
extern void florana_enemy_projectile_trail_draw(u8 *);
extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern u8 *D_L02_001DFAD0;
__asm__(".extern D_L02_001DFAD0, 16");
extern s32 level_frame_count_florana_us;
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern u8 *moby_damage_record_us(void *);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_remove_us(void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void moby_point_position_us(void *, s32, void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern void moby_update_bounds_us(void *);
extern void ball_damage_us(void *, f32, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void draw_callback2_add(void (*)(void *), void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void moby_list_coll_off(void);
extern void moby_follow_parent(u8 *, struct Moby *);


/* Update of a thrown projectile that homes on its target and then flies back to its owner. It
   damages what it touches, keeps a flight sound and two after-image mobys going, records a trail,
   and removes the effects when it arrives back. */
void florana_enemy_projectile_update_us(struct Moby *self) {
    struct FloranaEnemyProjectileVars *m;
    FloranaProjectileTraceScratch st;
    vu0_v4 t40, v50, v60, v70;
    s32 i;
    u8 **tbl;
    f32 len;
    s32 ub;
    u8 **p;
    u8 *tgt, *pos;

    self->mode_flags |= 0x100;
    m = self->pvar;
    if (self->state == 1 && vec_distance_xy_us(&self->position, &m->position) < 1.5f && self->state_time >= 3) {
        moby_joint_matrix_us(self->parent, 0, &st);
        t40 = self->matrix[2];
        v50 = st.v2;
        math_lerp_vec4_us(&self->matrix[2], &t40, &v50, 0.25f);
        vec_set_length_us(&self->matrix[2], &self->matrix[2], 1.0f);
        vec_rotate_axis_us(self->matrix, self->matrix, &self->matrix[2], -(DEG_TO_RAD(2200.0f) * NTSC_FRAME_TIME));
        vec_rotate_axis_us(&self->matrix[1], &self->matrix[1], &self->matrix[2], -(DEG_TO_RAD(2200.0f) * NTSC_FRAME_TIME));
    } else {
        st.unk_00 = *(vu0_v4 *)zero_vector_florana_us;
        st.unk_00.z = 1.0f;
        st.push = self->matrix[2];
        math_lerp_vec4_us(&self->matrix[2], &st.push, &st.unk_00, 0.041f);
        vec_set_length_us(&self->matrix[2], &self->matrix[2], 1.0f);
        vec_rotate_axis_us(self->matrix, self->matrix, &self->matrix[2], -(DEG_TO_RAD(2200.0f) * NTSC_FRAME_TIME));
        vec_rotate_axis_us(&self->matrix[1], &self->matrix[1], &self->matrix[2], -(DEG_TO_RAD(2200.0f) * NTSC_FRAME_TIME));
    }
    {
        s32 id = m->sound;
        struct SoundSlot *e;
        if (id == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (id << 7)), e->owner != self) || e->state == 0) {
            m->sound = moby_play_sound_us(0, 4, self);
        }
    }
    moby_point_position_us(self, 0, &st);
    vec_set_length_us(&st.push, m, 0.5f);
    vec_scale_us(&st.push, &st.push, 2.0f);
    st.push.w = 5627.9248f;
    ub = moby_damage_record_us(self->parent)[0x15];
    damage_info_fill(&st.v2, self, 0x10001, (f32)ub, &st.push);
    st.unk_39 = 1;
    st.oclass = self->oclass;
    st.unk_38 = 0;
    ball_damage_us(&st, 0.35f, 0, self->parent, &st.v2);
    if (self->state == 0) {
        self->state_time += 1;
        approach_float_us(&m->unk_14, 0.1f, 0.0075f);
        len = vec_length_us(m);
        m->from.z = ballistic_launch_vz(&self->position, &m->position, 0, len, 0.0f);
        tbl = &D_L02_001DFAD0;
        vec_set_length_us(m, m, vec_length_us(m));
        vec_add_ba(&self->position, &self->position, m);
        vec_sub_ba(&v50, &m->position, &self->position);
        v50.z = 0.0f;
        vec_set_length_us(&v60, m, 1.0f);
        dir_turn_towards(m, m, &v50, 0, m->unk_14);
        p = tbl;
        for (i = 3; i >= 0; i--) {
            if (*p != 0) {
                ((struct FloranaEnemyProjectileRecord2 *)*p)->unk_98 = ((FloranaEnemyProjectileRecord2Unk24 *)((struct FloranaEnemyProjectileRecord2 *)*p)->unk_24)->unk_10;
                moby_update_bounds_us(*p);
            }
            p++;
        }
        if (vec_distance_xy_us(&self->position, &m->position) < 1.5f || coll_sphere_push(&st, 2, self, 0.25f) != 0) {
            self->state_time = 0;
            self->state = 1;
            m->position = self->parent->position;
            m->unk_14 = 0.0025f;
        }
        p = tbl;
        for (i = 3; i >= 0; i--) {
            if (*p != 0) {
                ((struct FloranaEnemyProjectileRecord2 *)*p)->unk_98 = ((FloranaEnemyProjectileRecord2Unk24 *)((struct FloranaEnemyProjectileRecord2 *)*p)->unk_24)->unk_10;
                moby_update_bounds_us(*p);
            }
            p++;
        }
        if (coll_sphere_push(&st, 2, self, 0.25f) != 0) {
            self->state_time = 0;
            self->state = 1;
            m->position = self->parent->position;
            m->unk_14 = 1.0f;
        }
        moby_list_coll_off();
        if (vec_distance_xy_us(&self->position, &m->position) > 4.0f) {
            if (m->moby == (s32)hero_us.body_moby) {
                m->position = hero_us.body_center;
            } else {
                struct DamageRecord *o = moby_damage_record_us((u8 *)m->moby);
                m->position = ((struct Moby *)m->moby)->position;
                if (o != 0) m->position.z += o->aim_height;
            }
        }
    } else if (self->state == 1) {
        self->state_time += 1;
        tgt = &m->position;
        pos = &self->position;
        approach_float_us(&m->unk_14, 0.35f, 0.0075f);
        moby_point_position_us((u8 *)self->parent, 0, &v50);
        m->position = v50;
        vec_set_length_us(m, m, vec_length_us(m));
        vec_add_ba(&self->position, &self->position, m);
        vec_sub_ba(&v60, &m->position, &self->position);
        v60.z = 0.0f;
        vec_set_length_us(&v70, m, 1.0f);
        dir_turn_towards(m, m, &v60, 0, m->unk_14);
        m->from.z = ballistic_launch_vz(pos, tgt, 0, vec_length_us(m), 0.0f);
        if (vec_distance_xy_us(pos, tgt) < 3.0f || self->state_time >= 0x12D) {
            s32 id;
            struct SoundSlot *e;
            self->state = 0;
            self->state_time = 0;
            if ((u8 *)&m->child_18->bsphere != 0) {
                moby_remove_us(&m->child_18->bsphere);
                m->child_18 = 0;
            }
            if ((u8 *)&m->child_1C->bsphere != 0) {
                moby_remove_us(&m->child_1C->bsphere);
                m->child_1C = 0;
            }
            self->parent->class_byte = 0;
            id = m->sound;
            if (id != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (id << 7));
                if (e->owner == self && e->state != 0) {
                    sound_stop_us(id);
                }
            }
            m->sound = -1;
            self->mode_flags |= 2;
            return;
        }
    }
    if ((u8 *)&m->child_18->bsphere == 0) {
        m->child_18 = moby_spawn_us(0x175C, 0x80);
        moby_follow_parent(&m->child_18->bsphere, self);
        m->child_18->mode_flags |= 2;
        m->child_18->mode_flags |= 4;
        m->child_18->mode_flags |= 0x100;
        m->child_18->opacity = 0x20;
        m->child_1C = moby_spawn_us(0x175C, 0x80);
        moby_follow_parent(&m->child_1C->bsphere, self);
        m->child_1C->mode_flags |= 2;
        m->child_1C->mode_flags |= 4;
        m->child_1C->mode_flags |= 0x100;
        m->child_1C->opacity = 0x10;
    } else {
        m->child_18->matrix[0] = self->matrix[0];
        m->child_18->matrix[1] = self->matrix[1];
        m->child_18->matrix[2] = self->matrix[2];
        m->child_18->position = self->position;
        vec_set_length_us(&v50, m, -0.5f);
        vec_add_ba(&m->child_18->position, &m->child_18->position, &v50);
        moby_update_bounds_us(&m->child_18->bsphere);
        m->child_1C->matrix[0] = self->matrix[0];
        m->child_1C->matrix[1] = self->matrix[1];
        m->child_1C->matrix[2] = self->matrix[2];
        vec_add_ba(&m->child_1C->position, &m->child_18->position, &v50);
        moby_update_bounds_us(&m->child_1C->bsphere);
    }
    if ((level_frame_count_florana_us & 1) == 0) florana_enemy_projectile_trail_record((void *)self);
    draw_callback2_add((void (*)(void *))florana_enemy_projectile_trail_draw, self);
}
/* localdecomp:end func_L02_00351308 */
