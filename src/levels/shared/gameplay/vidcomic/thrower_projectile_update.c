#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_00351A38 */
#include "vu0.h"
typedef int Q_00351A38 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00351A38;
extern u8 sound_slots_base[], hero[];
extern V_00351A38 zero_vector __attribute__((section(".sdata")));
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
/* points the trail (p) at its target moby p+0x20: the hero's point at +0xD0, or the moby's position plus
   the value at +0x10 of what `moby_damage_record` returns for it. Inlined at both arms of the 0x920 test (retail
   has the code twice, its tails cross-jumped). */
static __inline__ void retarget_00351A38(u8 *p) {
    u8 *ratchet=hero;
    if (*(s32 *)(p+0x20)==*(s32 *)(ratchet+0x25C0)) {
        *(Q_00351A38 *)(p+0x30)=*(Q_00351A38 *)(ratchet+0xD0);
    } else {
        u8 *q=moby_damage_record(*(void **)(p+0x20));
        *(Q_00351A38 *)(p+0x30)=*(Q_00351A38 *)(*(u8 **)(p+0x20)+0x10);
        if (q) *(f32 *)(p+0x38)+=*(f32 *)(q+0x10);
    }
}
/* Update function of a thrown projectile that homes on its target and then flies back to its
   owner. It damages what it touches, keeps a flight sound and two after-image mobys going,
   records a trail, and removes the effects when it arrives back. */
void thrower_projectile_update(u8 *moby) {
    u8 *pos;
    f32 damage;
    u8 *pvars=*(u8 **)(moby+0x68), *owner_pvars=*(u8 **)(*(u8 **)(moby+0xB8)+0x68);
    union { V_00351A38 mtx[4]; struct { V_00351A38 seg[2]; u8 hit[0x20]; } ray; } u;
    V_00351A38 va, vb, vc, vd;
    *(u16 *)(moby+0x34)|=0x100;
    if (moby[0x20]==1 && vec_distance_xy(moby+0x10,pvars+0x30)<1.5f && *(u16 *)(moby+0x96)>=3) {
        moby_joint_matrix(*(void **)(moby+0xB8),0,u.mtx);
        va=*(V_00351A38 *)(moby+0xE0); vb=u.mtx[2];
        math_lerp_vec4(moby+0xE0,&va,&vb,0.25f);
        vec_set_length(moby+0xE0,moby+0xE0,1.0f);
        vec_rotate_axis(moby+0xC0,moby+0xC0,moby+0xE0,1.1170108f);
        vec_rotate_axis(moby+0xD0,moby+0xD0,moby+0xE0,1.1170108f);
    } else {
        u.mtx[0]=zero_vector;
        u.mtx[0].z=1.0f;
        u.mtx[1]=*(V_00351A38 *)(moby+0xE0);
        math_lerp_vec4(moby+0xE0,&u.mtx[1],&u.mtx[0],0.041f);
        vec_set_length(moby+0xE0,moby+0xE0,1.0f);
        vec_rotate_axis(moby+0xC0,moby+0xC0,moby+0xE0,1.1170108f);
        vec_rotate_axis(moby+0xD0,moby+0xD0,moby+0xE0,1.1170108f);
    }
    {
        s32 i=*(s32 *)(pvars+0x24);
        u8 *t;
        if (i==-1 || (t=sound_slots_base+(i<<7), *(void **)(t+0xDC)!=moby) || t[0xD0]==0) *(s32 *)(pvars+0x24)=moby_play_sound(0,4,moby);
    }
    pos=moby+0x10;
    u.ray.seg[0]=*(V_00351A38 *)(moby+0x10);
    vec_set_length(&u.ray.seg[1],pvars,0.5f);
    vec_scale(&u.ray.seg[1],&u.ray.seg[1],2.0f);
    u.ray.seg[1].w=5627.925f;
    damage=moby_damage_record(*(void **)(moby+0xB8))[0x15];
    damage_info_fill(u.ray.hit,moby,0x10001,damage,&u.ray.seg[1]);
    u.ray.hit[0x19]=1;
    *(u16 *)(u.ray.hit+0x1A)=*(u16 *)(moby+0xAA);
    u.ray.hit[0x18]=0;
    ball_damage(u.ray.seg,0,*(void **)(moby+0xB8),u.ray.hit,0.35f);
    /* State 0 flies out to the target; state 1 flies back. */
    if (moby[0x20]==0) {
        ++*(u16 *)(moby+0x96);
        approach_float(pvars+0x14,0.25f,0.0075f);
        *(f32 *)(pvars+8)=ballistic_launch_vz(pos,pvars+0x30,0,vec_length(pvars),0.0f);
        vec_set_length(pvars,pvars,vec_length(pvars));
        vec_add_ba(pos,pos,pvars);
        vec_sub_ba(&vb,pvars+0x30,pos); vb.z=0.0f;
        vec_set_length(&vc,pvars,1.0f);
        dir_turn_towards(pvars,pvars,&vb,0,*(f32 *)(pvars+0x14));
        if (vec_distance_xy(pos,pvars+0x30)<1.5f || *(u16 *)(moby+0x96)>=126 || vec_distance_xy(pos,*(u8 **)(moby+0xB8)+0x10)>50.0f) {
            *(u16 *)(moby+0x96)=0;
            moby[0x20]=1;
            *(Q_00351A38 *)(pvars+0x30)=*(Q_00351A38 *)(*(u8 **)(moby+0xB8)+0x10);
            *(f32 *)(pvars+0x14)=0.0025f;
        }
        if (*(s32 *)(owner_pvars+0x920)==0) {
            if (vec_distance_xy(pos,pvars+0x30)>4.0f) retarget_00351A38(pvars);
        } else {
            if (vec_distance_xy(pos,pvars+0x30)>3.25f) retarget_00351A38(pvars);
        }
    } else if (moby[0x20]==1) {
        ++*(u16 *)(moby+0x96);
        approach_float(pvars+0x14,0.5f,0.0075f);
        moby_point_position(*(void **)(moby+0xB8),0,&vb);
        *(Q_00351A38 *)(pvars+0x30)=*(Q_00351A38 *)&vb;
        vec_set_length(pvars,pvars,vec_length(pvars));
        vec_add_ba(pos,pos,pvars);
        vec_sub_ba(&vc,pvars+0x30,pos); vc.z=0;
        vec_set_length(&vd,pvars,1.0f);
        dir_turn_towards(pvars,pvars,&vc,0,*(f32 *)(pvars+0x14));
        *(f32 *)(pvars+8)=ballistic_launch_vz(pos,pvars+0x30,0,vec_length(pvars),0.0f);
        if (vec_distance_xy(pos,pvars+0x30)<0.5f) {
            moby[0x20]=0; *(u16 *)(moby+0x96)=0;
            moby_remove(*(void **)(pvars+0x18)); *(s32 *)(pvars+0x18)=0;
            moby_remove(*(void **)(pvars+0x1C)); *(s32 *)(pvars+0x1C)=0;
            (*(u8 **)(moby+0xB8))[0xBC]=0;
            {
                s32 i=*(s32 *)(pvars+0x24);
                u8 *t;
                if (i!=-1 && (t=sound_slots_base+(i<<7), *(void **)(t+0xDC)==moby) && t[0xD0]!=0) sound_stop(i);
            }
            *(s32 *)(pvars+0x24)=-1;
            *(u16 *)(moby+0x34)|=2;
            return;
        }
    }
    if (!*(void **)(pvars+0x18)) {
        *(void **)(pvars+0x18)=moby_spawn(0x1743,0x80);
        moby_follow_parent(*(void **)(pvars+0x18),moby);
        *(u16 *)(*(u8 **)(pvars+0x18)+0x34)|=2;
        *(u16 *)(*(u8 **)(pvars+0x18)+0x34)|=4;
        *(u16 *)(*(u8 **)(pvars+0x18)+0x34)|=0x100;
        (*(u8 **)(pvars+0x18))[0x23]=0x20;
        *(void **)(pvars+0x1C)=moby_spawn(0x1743,0x80);
        moby_follow_parent(*(void **)(pvars+0x1C),moby);
        *(u16 *)(*(u8 **)(pvars+0x1C)+0x34)|=2;
        *(u16 *)(*(u8 **)(pvars+0x1C)+0x34)|=4;
        *(u16 *)(*(u8 **)(pvars+0x1C)+0x34)|=0x100;
        (*(u8 **)(pvars+0x1C))[0x23]=0x10;
    } else {
        *(Q_00351A38 *)(*(u8 **)(pvars+0x18)+0xC0)=*(Q_00351A38 *)(moby+0xC0);
        *(Q_00351A38 *)(*(u8 **)(pvars+0x18)+0xD0)=*(Q_00351A38 *)(moby+0xD0);
        *(Q_00351A38 *)(*(u8 **)(pvars+0x18)+0xE0)=*(Q_00351A38 *)(moby+0xE0);
        *(Q_00351A38 *)(*(u8 **)(pvars+0x18)+0x10)=*(Q_00351A38 *)(moby+0x10);
        vec_set_length(&vb,pvars,-0.5f);
        vec_add_ba(*(u8 **)(pvars+0x18)+0x10,*(u8 **)(pvars+0x18)+0x10,&vb);
        moby_update_bounds(*(void **)(pvars+0x18));
        *(Q_00351A38 *)(*(u8 **)(pvars+0x1C)+0xC0)=*(Q_00351A38 *)(moby+0xC0);
        *(Q_00351A38 *)(*(u8 **)(pvars+0x1C)+0xD0)=*(Q_00351A38 *)(moby+0xD0);
        *(Q_00351A38 *)(*(u8 **)(pvars+0x1C)+0xE0)=*(Q_00351A38 *)(moby+0xE0);
        vec_add_ba(*(u8 **)(pvars+0x1C)+0x10,*(u8 **)(pvars+0x18)+0x10,&vb);
        moby_update_bounds(*(void **)(pvars+0x1C));
    }
    if (!(level_frame_count&1)) thrower_projectile_trail_record(moby);
    draw_callback2_add(thrower_projectile_trail_draw,moby);
}
/* localdecomp:end func_L02_00351A38 */
