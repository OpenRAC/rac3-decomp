/* w5a (2026-11-30, nobetter): 224 stays. Retail keeps armOffset (side << 7) in s0 across the calls and recomputes armOffset + p for the 0x430 matrix argument, with arm = p + armOffset in s3; this C lets cse/gcse merge the two, so it is one saved GPR short. Tried: the matrix argument as p + side * 0x80 + 0x430, as &((Arm *)(p + armOffset))->rotation, and arm = p + side * 0x80 with arm2 = p + armOffset: all 224 (still merged). */
/* PAL near miss (Codex wave 8): near miss: 224 words differ with the file's flags.
 * Worker's note: 224 diff: try2.log; repeated same register allocation with one fewer saved GPR and local scheduling differences; three forms unchanged; full real VU/math draft retained.
 */
#include "common.h"
/* localdecomp:start func_L07_003B3DB0 */
typedef union { vu0_q q; vu0_v4 v; } Q_003B3DB0;
typedef struct { u8 pad[0x430]; f32 rotation[3]; u8 pad43c[0x534-0x43c]; f32 pitch,yaw; } Arm_003B3DB0;
void func_L07_003B3DB0(u8 *obj,s32 side,f32 scale) {
    extern f32 func_0038DAB8(f32,f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_003C2F58(void *,s32,void *);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32,f32);
    extern f32 func_0038DB48(f32);
    extern f32 func_0038DB00(f32,f32);
    extern void func_00382760(void *,f32,f32,f32);
    extern f32 func_0038CEA8(void *);
    extern f32 func_0038CF38(void *,void *);
    extern f32 func_L07_003B48E8(f32,f32,f32);
    extern void func_0038D308(void *,void *);
    extern void func_0038D5F0(void *,void *,void *);
    extern void func_L01_0040EE50(void *,void *);
    extern void func_0038D000(void *,void *,void *);
    Q_003B3DB0 offset, target, joint, delta, aim, point, local;
    vu0_v4 m1[3],m2[3];
    Q_003B3DB0 angles;
    u8 *p=*(u8 **)(obj+0x68);
    s32 armOffset;
    Arm_003B3DB0 *arm;
    f32 sign=-1.0f;
    f32 yaw,pitch,length,difference,blend,weight,denom,bend;
    if(!side)sign=1.0f;
    yaw=func_0038DAB8(*(f32 *)(obj+0xF8),*(f32 *)(p+0x618));
    target.q=0;
    target.v.x=scale*func_0038D0B0(yaw);
    target.v.y=-scale*func_0038D098(yaw);
    offset=target;
    vec_sub_ba(&target,p+0x80,obj+0x10);
    target.v.z=0;
    func_0038CF68(&target,&target,5.0f);
    vec_add_ba(&target,obj+0x10,&target);
    vec_add_ba(&target,&target,&offset);
    func_003C2F58(obj,side*3+6,&joint);
    vec_sub_ab(&delta,&target,&joint);
    pitch=func_0038DB48(func_0038D160(func_0038CED8(&delta),delta.v.z)+(-0.16f));
    if(pitch < -0.5235987901687622f)pitch=-0.5235987901687622f;
    func_00382760(&aim,1.5f,func_0038DB00(yaw,sign*-1.65f),pitch);
    length=func_0038CEA8(&aim);
    vec_add_ab(&aim,&joint,&aim);
    length=length*1.3089967966079712f;
    difference=func_0038DB00(func_0038D160(target.v.x-aim.v.x,target.v.y-aim.v.y),yaw);
    blend=(4.0f-func_0038CF38(&aim,&target))/length;
    if(blend>1.0f)blend=1.0f;
    else if(blend < -1.0f)blend=-1.0f;
    if(blend>0.0f)blend=blend*0.5235987901687622f;
    else blend=-blend*-0.785398006439209f;
    weight=difference/(difference>0.0f ? 0.5235987901687622f : -0.785398006439209f);
    if(weight>1.0f)weight=1.0f;
    else if(weight < -1.0f)weight=-1.0f;
    armOffset=side*0x80;
    arm=(Arm_003B3DB0 *)(p+armOffset);
    bend=func_0038DB48(sign*difference*weight+blend*(1.0f-weight));
    bend=func_L07_003B48E8(bend,-0.785398006439209f,0.5235987901687622f);
    arm->rotation[2]=sign*bend;
    arm->rotation[0]=sign*pitch;
    func_00382760(&point,1.5f,func_0038DB48(yaw+sign*(bend-(-1.65f))),pitch);
    vec_add_ba(&point,&joint,&point);
    vec_sub_ab(&local,&target,&point);
    angles.q=0;
    angles.v.z=yaw;
    func_0038D308(m2,&angles);
    { u8 *arm2=armOffset+p;
    func_0038D308(m1,arm2+0x430);
    }
    func_0038D5F0(m1,m2,m1);
    func_L01_0040EE50(m1,m1);
    func_0038D000(&local,&local,m1);
    arm->pitch=-func_0038D160(func_0038CED8(&local),local.v.z);
    arm->yaw=sign*func_0038D160(local.v.x,local.v.y);
    if(arm->yaw>0.785398006439209f)arm->yaw=0.785398006439209f;
    else if(arm->yaw<-0.5235987901687622f)arm->yaw=-0.5235987901687622f;
}
/* localdecomp:end func_L07_003B3DB0 */
