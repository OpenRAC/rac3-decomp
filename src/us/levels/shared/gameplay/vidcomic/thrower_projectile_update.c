#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `thrower_projectile_update`: 60 Hz turn rate 0.93084234f for 1.1170108f,
 * timeout 151 frames for 126.
 */
/* localdecomp:start func_L02_00350928 */
#include "vu0.h"
extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern vu0_v4 zero_vector_florana_us __attribute__((section(".sdata")));
extern s32 level_frame_count_florana_us;
extern void thrower_projectile_trail_draw(void *);
extern f32 vec_distance_xy_us(void *,void *);
extern void moby_joint_matrix_us(void *,s32,void *);
extern void moby_point_position_us(void *,s32,void *);
extern void math_lerp_vec4_us(void *,void *,void *,f32);
extern void vec_set_length_us(void *,void *,f32);
extern void vec_rotate_axis_us(void *,void *,void *,f32);
extern s32 moby_play_sound_us(s32,s32,void *);
extern void vec_scale_us(void *,void *,f32);
extern u8 *moby_damage_record_us(void *);
extern void damage_info_fill(void *,void *,s32,f32,void *);
extern void ball_damage_us(void *,s32,void *,void *,f32);
extern void approach_float_us(void *,f32,f32);
extern f32 vec_length_us(void *);
extern f32 ballistic_launch_vz(void *,void *,s32,f32,f32);
extern void dir_turn_towards(void *,void *,void *,s32,f32);
extern void moby_remove_us(void *);
extern void sound_stop_us(s32);
extern u8 *moby_spawn_us(s32,s32);
extern void moby_follow_parent(void *,void *);
extern void moby_update_bounds_us(void *);
extern void thrower_projectile_trail_record(void *);
extern void draw_callback2_add(void *,void *);


/*
 * Points the trail (p) at its target moby p+0x20: the hero's point, or the moby's position plus
 * the value of what `moby_damage_record_us` returns for it. Inlined at both arms of the 0x920 test
 * (retail has the code twice, its tails cross-jumped).
 */
static __inline__ void retarget_00350928(struct ThrowerProjectileVars *p) {
    struct Hero *hero=&hero_us;
    if (p->moby==(s32)hero->body_moby) {
        p->position=hero->body_center;
    } else {
        ThrowerProjectileUpdateData *q=moby_damage_record_us((void *)p->moby);
        *(vu0_q *)&p->position=((ThrowerProjectileVarsMoby *)p->moby)->unk_10;
        if (q) p->position.z+=q->unk_10;
    }
}
/* Update function of a thrown projectile that homes on its target and then flies back to its
   owner. It damages what it touches, keeps a flight sound and two after-image mobys going,
   records a trail, and removes the effects when it arrives back. */
void thrower_projectile_update_us(struct Moby *m) {
    u8 *pos;
    f32 dmg;
    struct ThrowerProjectileVars *p=m->pvar;
    ThrowerProjectileUpdateOwnerPvars *ownerp=m->parent->pvar;
    union { vu0_v4 mtx[4]; struct { vu0_v4 seg[2]; u8 hit[0x20]; } ray; } u;
    vu0_v4 va, vb, vc, vd;
    m->mode_flags|=0x100;
    if (m->state==1 && vec_distance_xy_us(&m->position,&p->position)<1.5f && m->state_time>=3) {
        moby_joint_matrix_us(m->parent,0,u.mtx);
        va=*(vu0_v4 *)&m->matrix[2]; vb=u.mtx[2];
        math_lerp_vec4_us(&m->matrix[2],&va,&vb,0.25f);
        vec_set_length_us(&m->matrix[2],&m->matrix[2],1.0f);
        vec_rotate_axis_us(m->matrix,m->matrix,&m->matrix[2],DEG_TO_RAD(3200.0f) * NTSC_FRAME_TIME);
        vec_rotate_axis_us(&m->matrix[1],&m->matrix[1],&m->matrix[2],DEG_TO_RAD(3200.0f) * NTSC_FRAME_TIME);
    } else {
        u.mtx[0]=zero_vector_florana_us;
        u.mtx[0].z=1.0f;
        u.mtx[1]=*(vu0_v4 *)&m->matrix[2];
        math_lerp_vec4_us(&m->matrix[2],&u.mtx[1],&u.mtx[0],0.041f);
        vec_set_length_us(&m->matrix[2],&m->matrix[2],1.0f);
        vec_rotate_axis_us(m->matrix,m->matrix,&m->matrix[2],DEG_TO_RAD(3200.0f) * NTSC_FRAME_TIME);
        vec_rotate_axis_us(&m->matrix[1],&m->matrix[1],&m->matrix[2],DEG_TO_RAD(3200.0f) * NTSC_FRAME_TIME);
    }
    {
        s32 i=p->sound;
        struct SoundSlot *t;
        if (i==-1 || (t=(struct SoundSlot *)(sound_slots_base_us+(i<<7)), t->owner!=m) || t->state==0) p->sound=moby_play_sound_us(0,4,m);
    }
    pos=&m->position;
    u.ray.seg[0]=*(vu0_v4 *)&m->position;
    vec_set_length_us(&u.ray.seg[1],p,0.5f);
    vec_scale_us(&u.ray.seg[1],&u.ray.seg[1],2.0f);
    u.ray.seg[1].w=5627.925f;
    dmg=moby_damage_record_us(m->parent)[0x15];
    damage_info_fill(u.ray.hit,m,0x10001,dmg,&u.ray.seg[1]);
    u.ray.hit[0x19]=1;
    ((ThrowerProjectileUpdateHit *)u.ray.hit)->oclass=m->oclass;
    u.ray.hit[0x18]=0;
    ball_damage_us(u.ray.seg,0,m->parent,u.ray.hit,0.35f);
    if (m->state==0) {
        ++m->state_time;
        approach_float_us(&p->unk_14,0.25f,0.0075f);
        p->from.z=ballistic_launch_vz(pos,&p->position,0,vec_length_us(p),0.0f);
        vec_set_length_us(p,p,vec_length_us(p));
        vec_add_ba(pos,pos,p);
        vec_sub_ba(&vb,&p->position,pos); vb.z=0.0f;
        vec_set_length_us(&vc,p,1.0f);
        dir_turn_towards(p,p,&vb,0,p->unk_14);
        if (vec_distance_xy_us(pos,&p->position)<1.5f || m->state_time>=151 || vec_distance_xy_us(pos,&m->parent->position)>50.0f) {
            m->state_time=0;
            m->state=1;
            p->position=m->parent->position;
            p->unk_14=0.0025f;
        }
        if (ownerp->unk_920==0) {
            if (vec_distance_xy_us(pos,&p->position)>4.0f) retarget_00350928(p);
        } else {
            if (vec_distance_xy_us(pos,&p->position)>3.25f) retarget_00350928(p);
        }
    } else if (m->state==1) {
        ++m->state_time;
        approach_float_us(&p->unk_14,0.5f,0.0075f);
        moby_point_position_us(m->parent,0,&vb);
        p->position=vb;
        vec_set_length_us(p,p,vec_length_us(p));
        vec_add_ba(pos,pos,p);
        vec_sub_ba(&vc,&p->position,pos); vc.z=0;
        vec_set_length_us(&vd,p,1.0f);
        dir_turn_towards(p,p,&vc,0,p->unk_14);
        p->from.z=ballistic_launch_vz(pos,&p->position,0,vec_length_us(p),0.0f);
        if (vec_distance_xy_us(pos,&p->position)<0.5f) {
            m->state=0; m->state_time=0;
            moby_remove_us(&p->child_18->bsphere); p->child_18=0;
            moby_remove_us(&p->child_1C->bsphere); p->child_1C=0;
            m->parent->class_byte=0;
            {
                s32 i=p->sound;
                struct SoundSlot *t;
                if (i!=-1 && (t=(struct SoundSlot *)(sound_slots_base_us+(i<<7)), t->owner==m) && t->state!=0) sound_stop_us(i);
            }
            p->sound=-1;
            m->mode_flags|=2;
            return;
        }
    }
    if (!&p->child_18->bsphere) {
        p->child_18=moby_spawn_us(0x1743,0x80);
        moby_follow_parent(&p->child_18->bsphere,m);
        p->child_18->mode_flags|=2;
        p->child_18->mode_flags|=4;
        p->child_18->mode_flags|=0x100;
        p->child_18->opacity=0x20;
        p->child_1C=moby_spawn_us(0x1743,0x80);
        moby_follow_parent(&p->child_1C->bsphere,m);
        p->child_1C->mode_flags|=2;
        p->child_1C->mode_flags|=4;
        p->child_1C->mode_flags|=0x100;
        p->child_1C->opacity=0x10;
    } else {
        p->child_18->matrix[0]=m->matrix[0];
        p->child_18->matrix[1]=m->matrix[1];
        p->child_18->matrix[2]=m->matrix[2];
        p->child_18->position=m->position;
        vec_set_length_us(&vb,p,-0.5f);
        vec_add_ba(&p->child_18->position,&p->child_18->position,&vb);
        moby_update_bounds_us(&p->child_18->bsphere);
        p->child_1C->matrix[0]=m->matrix[0];
        p->child_1C->matrix[1]=m->matrix[1];
        p->child_1C->matrix[2]=m->matrix[2];
        vec_add_ba(&p->child_1C->position,&p->child_18->position,&vb);
        moby_update_bounds_us(&p->child_1C->bsphere);
    }
    if (!(level_frame_count_florana_us&1)) thrower_projectile_trail_record(m);
    draw_callback2_add(thrower_projectile_trail_draw,m);
}
/* localdecomp:end func_L02_00350928 */
