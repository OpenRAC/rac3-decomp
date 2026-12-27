#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_00351A38 */
#include "vu0.h"
extern u8 sound_slots_base[];
extern struct Hero hero;
extern vu0_v4 zero_vector __attribute__((section(".sdata")));
extern s32 level_frame_count;
extern void thrower_projectile_trail_draw(void *);
extern f32 vec_distance_xy(void *,void *);
extern void moby_joint_matrix(void *,s32,void *);
extern void moby_point_position(void *,s32,void *);
extern void math_lerp_vec4(void *,void *,void *,f32);
extern void vec_set_length(void *,void *,f32);
extern void vec_rotate_axis(void *,void *,void *,f32);
extern s32 moby_play_sound(s32,s32,void *);
extern void vec_scale(void *,void *,f32);
extern u8 *moby_damage_record(void *);
extern void damage_info_fill(void *,void *,s32,f32,void *);
extern void ball_damage(void *,s32,void *,void *,f32);
extern void approach_float(void *,f32,f32);
extern f32 vec_length(void *);
extern f32 ballistic_launch_vz(void *,void *,s32,f32,f32);
extern void dir_turn_towards(void *,void *,void *,s32,f32);
extern void moby_remove(void *);
extern void sound_stop(s32);
extern u8 *moby_spawn(s32,s32);
extern void moby_follow_parent(void *,void *);
extern void moby_update_bounds(void *);
extern void thrower_projectile_trail_record(void *);
extern void draw_callback2_add(void *,void *);


/*
 * Points the trail (p) at its target moby p+0x20: the hero's point, or the moby's position plus
 * the value of what `moby_damage_record` returns for it. Inlined at both arms of the 0x920 test
 * (retail has the code twice, its tails cross-jumped).
 */
static __inline__ void retarget_00351A38(struct ThrowerProjectileVars *p) {
    struct Hero *ratchet=&hero;
    if (p->moby==(s32)ratchet->body_moby) {
        p->position=ratchet->body_center;
    } else {
        ThrowerProjectileUpdateData *q=moby_damage_record((void *)p->moby);
        *(vu0_q *)&p->position=((ThrowerProjectileVarsMoby *)p->moby)->unk_10;
        if (q) p->position.z+=q->unk_10;
    }
}
/* Update function of a thrown projectile that homes on its target and then flies back to its
   owner. It damages what it touches, keeps a flight sound and two after-image mobys going,
   records a trail, and removes the effects when it arrives back. */
void thrower_projectile_update(struct Moby *moby) {
    u8 *pos;
    f32 damage;
    struct ThrowerProjectileVars *pvars=moby->pvar;
    ThrowerProjectileUpdateOwnerPvars *owner_pvars=moby->parent->pvar;
    union { vu0_v4 mtx[4]; struct { vu0_v4 seg[2]; u8 hit[0x20]; } ray; } u;
    vu0_v4 va, vb, vc, vd;
    moby->mode_flags|=0x100;
    if (moby->state==1 && vec_distance_xy(&moby->position,&pvars->position)<1.5f && moby->state_time>=3) {
        moby_joint_matrix(moby->parent,0,u.mtx);
        va=*(vu0_v4 *)&moby->matrix[2]; vb=u.mtx[2];
        math_lerp_vec4(&moby->matrix[2],&va,&vb,0.25f);
        vec_set_length(&moby->matrix[2],&moby->matrix[2],1.0f);
        vec_rotate_axis(moby->matrix,moby->matrix,&moby->matrix[2],1.1170108f);
        vec_rotate_axis(&moby->matrix[1],&moby->matrix[1],&moby->matrix[2],1.1170108f);
    } else {
        u.mtx[0]=zero_vector;
        u.mtx[0].z=1.0f;
        u.mtx[1]=*(vu0_v4 *)&moby->matrix[2];
        math_lerp_vec4(&moby->matrix[2],&u.mtx[1],&u.mtx[0],0.041f);
        vec_set_length(&moby->matrix[2],&moby->matrix[2],1.0f);
        vec_rotate_axis(moby->matrix,moby->matrix,&moby->matrix[2],1.1170108f);
        vec_rotate_axis(&moby->matrix[1],&moby->matrix[1],&moby->matrix[2],1.1170108f);
    }
    {
        s32 i=pvars->sound;
        struct SoundSlot *t;
        if (i==-1 || (t=(struct SoundSlot *)(sound_slots_base+(i<<7)), t->owner!=moby) || t->state==0) pvars->sound=moby_play_sound(0,4,moby);
    }
    pos=&moby->position;
    u.ray.seg[0]=*(vu0_v4 *)&moby->position;
    vec_set_length(&u.ray.seg[1],pvars,0.5f);
    vec_scale(&u.ray.seg[1],&u.ray.seg[1],2.0f);
    u.ray.seg[1].w=5627.925f;
    damage=moby_damage_record(moby->parent)[0x15];
    damage_info_fill(u.ray.hit,moby,0x10001,damage,&u.ray.seg[1]);
    u.ray.hit[0x19]=1;
    ((ThrowerProjectileUpdateHit *)u.ray.hit)->oclass=moby->oclass;
    u.ray.hit[0x18]=0;
    ball_damage(u.ray.seg,0,moby->parent,u.ray.hit,0.35f);
    /* State 0 flies out to the target; state 1 flies back. */
    if (moby->state==0) {
        ++moby->state_time;
        approach_float(&pvars->unk_14,0.25f,0.0075f);
        pvars->from.z=ballistic_launch_vz(pos,&pvars->position,0,vec_length(pvars),0.0f);
        vec_set_length(pvars,pvars,vec_length(pvars));
        vec_add_ba(pos,pos,pvars);
        vec_sub_ba(&vb,&pvars->position,pos); vb.z=0.0f;
        vec_set_length(&vc,pvars,1.0f);
        dir_turn_towards(pvars,pvars,&vb,0,pvars->unk_14);
        if (vec_distance_xy(pos,&pvars->position)<1.5f || moby->state_time>=126 || vec_distance_xy(pos,&moby->parent->position)>50.0f) {
            moby->state_time=0;
            moby->state=1;
            pvars->position=moby->parent->position;
            pvars->unk_14=0.0025f;
        }
        if (owner_pvars->unk_920==0) {
            if (vec_distance_xy(pos,&pvars->position)>4.0f) retarget_00351A38(pvars);
        } else {
            if (vec_distance_xy(pos,&pvars->position)>3.25f) retarget_00351A38(pvars);
        }
    } else if (moby->state==1) {
        ++moby->state_time;
        approach_float(&pvars->unk_14,0.5f,0.0075f);
        moby_point_position(moby->parent,0,&vb);
        pvars->position=vb;
        vec_set_length(pvars,pvars,vec_length(pvars));
        vec_add_ba(pos,pos,pvars);
        vec_sub_ba(&vc,&pvars->position,pos); vc.z=0;
        vec_set_length(&vd,pvars,1.0f);
        dir_turn_towards(pvars,pvars,&vc,0,pvars->unk_14);
        pvars->from.z=ballistic_launch_vz(pos,&pvars->position,0,vec_length(pvars),0.0f);
        if (vec_distance_xy(pos,&pvars->position)<0.5f) {
            moby->state=0; moby->state_time=0;
            moby_remove(&pvars->child_18->bsphere); pvars->child_18=0;
            moby_remove(&pvars->child_1C->bsphere); pvars->child_1C=0;
            moby->parent->class_byte=0;
            {
                s32 i=pvars->sound;
                struct SoundSlot *t;
                if (i!=-1 && (t=(struct SoundSlot *)(sound_slots_base+(i<<7)), t->owner==moby) && t->state!=0) sound_stop(i);
            }
            pvars->sound=-1;
            moby->mode_flags|=2;
            return;
        }
    }
    if (!&pvars->child_18->bsphere) {
        pvars->child_18=moby_spawn(0x1743,0x80);
        moby_follow_parent(&pvars->child_18->bsphere,moby);
        pvars->child_18->mode_flags|=2;
        pvars->child_18->mode_flags|=4;
        pvars->child_18->mode_flags|=0x100;
        pvars->child_18->opacity=0x20;
        pvars->child_1C=moby_spawn(0x1743,0x80);
        moby_follow_parent(&pvars->child_1C->bsphere,moby);
        pvars->child_1C->mode_flags|=2;
        pvars->child_1C->mode_flags|=4;
        pvars->child_1C->mode_flags|=0x100;
        pvars->child_1C->opacity=0x10;
    } else {
        pvars->child_18->matrix[0]=moby->matrix[0];
        pvars->child_18->matrix[1]=moby->matrix[1];
        pvars->child_18->matrix[2]=moby->matrix[2];
        pvars->child_18->position=moby->position;
        vec_set_length(&vb,pvars,-0.5f);
        vec_add_ba(&pvars->child_18->position,&pvars->child_18->position,&vb);
        moby_update_bounds(&pvars->child_18->bsphere);
        pvars->child_1C->matrix[0]=moby->matrix[0];
        pvars->child_1C->matrix[1]=moby->matrix[1];
        pvars->child_1C->matrix[2]=moby->matrix[2];
        vec_add_ba(&pvars->child_1C->position,&pvars->child_18->position,&vb);
        moby_update_bounds(&pvars->child_1C->bsphere);
    }
    if (!(level_frame_count&1)) thrower_projectile_trail_record(moby);
    draw_callback2_add(thrower_projectile_trail_draw,moby);
}
/* localdecomp:end func_L02_00351A38 */
