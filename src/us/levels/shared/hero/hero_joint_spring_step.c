#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_004DC480 */
#include "vu0.h"
extern u8 hero_body_kind_us[];
/* Steps one joint spring: eases its three angles and scale toward their targets, hands the moby
   the resulting joint turn (removing the hook once everything has settled at rest), then zeroes
   the targets. */
void hero_joint_spring_step_us(void *spring)
{
    extern s32 hero_spring_moby(s32);
    extern void moby_remove_joint_layer_us(struct Moby *, JointTurn *);
    extern void joint_layer_hook(struct Moby *, s32, JointTurn *);
    extern void angle_spring(f32 *, f32 *, f32, f32, f32, f32, s32);
    extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
    extern void matrix_from_angles_xyz_us(void *, void *);
    struct HeroJointSpringRecord *s = spring;
    struct Moby *m=(struct Moby *)hero_spring_moby(s->kind);
    if (!m) return;
    if (hero_body_kind_us[0] == 0) {
        s32 type=s->kind;
        if (type==4 || type==2 || type==6 || type==7 || type==3) return;
    } else if (s->kind==0) return;
    if (s->direction.x==0.0f && s->direction.y==0.0f && s->direction.z==0.0f &&
        s->target.x==0.0f && s->target.y==0.0f && s->target.z==0.0f &&
        fabs_asm(s->unk_70.x)<0.003f && fabs_asm(s->unk_70.y)<0.003f && fabs_asm(s->unk_70.z)<0.003f &&
        s->unk_AC==1.0f &&
        fabs_asm(s->angle_x)<0.005f && fabs_asm(s->angle2_x)<0.005f && fabs_asm(s->angle3_x)<0.005f) {
        if (s->unk_01) moby_remove_joint_layer_us(m,spring);
    } else {
        angle_spring(&s->angle_x,(f32 *)s->unk_50,s->direction.x,s->gain,s->damping,0.0f,2);
        angle_spring(&s->angle2_x,(f32 *)s->unk_54,s->direction.y,s->gain,s->damping,0.0f,2);
        angle_spring(&s->angle3_x,(f32 *)s->unk_58,s->direction.z,s->gain,s->damping,0.0f,2);
        game_spring(&s->unk_70.x,(f32 *)s->unk_80,s->target.x,s->gain,s->damping,0.0f);
        game_spring(&s->unk_70.y,(f32 *)s->unk_84,s->target.y,s->gain,s->damping,0.0f);
        game_spring(&s->unk_70.z,(f32 *)s->unk_88,s->target.z,s->gain,s->damping,0.0f);
        if (!s->unk_01) joint_layer_hook(m,s->point,(JointTurn *)spring);
        matrix_from_angles_xyz_us(s->quat,&s->angle_x);
        s->unk_30=s->unk_70;
        s->unk_20=s->unk_AC;
        s->unk_24=s->unk_AC;
        s->unk_28=s->unk_AC;
    }
    qzero(&s->target);
    qzero(&s->direction);
    s->unk_AC=1.0f;
}
/* localdecomp:end func_L01_004DC480 */
