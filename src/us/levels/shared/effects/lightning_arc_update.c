#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0039A320 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad[112];
    f32 f112;
    u8 pad2[124];
} WeaponStatsRow;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
#include "vu0.h"
extern f32 func_00388A28(f32 a, f32 b);
extern f32 func_00388A28(f32 a, f32 b);
#include "vu0.h"
extern WeaponStatsRow weapon_table_l01_us[];
extern u8 zero_vector_us_l01[8];
extern void func_003BFC18(void *, void *, s32);
extern f32 func_00388770(void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_003BD360(void *);
extern WeaponStatsRow weapon_table_l01_us[];


/* localdecomp:start func_L01_00398E58 */
#include "vu0.h"
typedef struct {
    vu0_v4 push;
    u8 *owner;
    s32 flags;
    u8 active, kind;
    u16 class_id;
    f32 damage;
    s32 enabled;
} BoltDamage;
typedef struct {
    vu0_v4 initial, starting, direction, previous, axis;
    BoltDamage query;
    vu0_v4 temporary;
} BoltScratch;
typedef struct { u8 pad[0x25c0]; u8 *moby; } BoltHeroView;
extern BoltHeroView hero_us;
typedef struct { u8 pad[0x6c]; f32 damage; } BoltWeaponStats;
extern f32 lightning_bolt_control_drop_us;
extern s32 lightning_bolt_duration_us;
__asm__(".extern D_L01_001DE124, 4");
__asm__(".extern D_L01_001DE120, 4");
extern u8 lightning_bolt_weapon_row_us[];
extern vu0_v4 coll_hit_point_us_l01;
typedef struct { u8 pad0[0x64]; u8 *first; u8 pad68[0x1a0-0x68]; u8 *second; } BoltTextureView;
extern BoltTextureView particle_type_textures_us;
extern u8 zero_vector_us_l01[8];
void lightning_bolt_bent_update_us(u8 *self)
{
    extern void func_003BDA38(void *,s32,void *);
    extern void func_003BFC18(void *,void *,s32);
    extern void func_00388830(void *,void *,f32);
    extern f32 func_00388A28(f32,f32);
    extern f32 func_0037E250(f32,f32);
    extern void func_00389158(void *,void *,void *,f32);
    extern s32 func_003CE740(Vec4 *,s32 *,s32,s32,s32);
    extern void lightning_bolt_hit_effects_us(void *,s32,s32);
    extern f32 func_00388770(void *);
    extern s32 light_add_floats(void *,f32,f32,f32,f32,f32);
    extern s32 func_00388398(void *);
    extern void light_remove(s32);
    extern void func_003BD360(void *);
    extern u8 *particle_spawn_flame(void *,void *,s32,s32,s32,s32,s32,f32,f32,f32,s32);
    extern void lightning_bolt_strands_update_us(u8 *);
    extern void lightning_bolt_draw_callback_us(u8 *);
    extern void draw_callback_add(void *,void *);
    BoltScratch scratch;
    u8 *vars=*(u8 **)(self+0x68);
    f32 angle;
    func_003BDA38(*(void **)(self+0xb8),0,&scratch.initial);
    *(vu0_v4 *)(self+0x10)=scratch.initial;
    scratch.starting=scratch.initial;
    func_003BFC18(self+0x10,&scratch.direction,1);
    scratch.previous=*(vu0_v4 *)(self+0x10);
    vec_sub_ba(&scratch.axis,vars+0x30,self+0x10);
    func_00388830((void *)&scratch.axis,(void *)&scratch.axis,1.0f);
    angle=func_00388A28(*(f32 *)(vars+0x30)-*(f32 *)(hero_us.moby+0x10),
                       *(f32 *)(vars+0x34)-*(f32 *)(hero_us.moby+0x14));
    if(angle<1.5707964f) angle=func_0037E250(0.0f,-0.7853982f);
    else angle=func_0037E250(0.0f,0.7853982f);
    *(vu0_q *)(vars+0x40)=*(vu0_q *)(self+0x10);
    *(f32 *)(vars+0x48)-=lightning_bolt_control_drop_us;
    vec_sub_ba(vars+0x40,vars+0x40,self+0x10);
    func_00389158((void *)(vars+0x40),(void *)(vars+0x40),(void *)&scratch.axis,angle);
    vec_add_ab(vars+0x40,self+0x10,vars+0x40);
    switch(self[0x20]) {
    case 0: {
        scratch.query.owner=self;
        scratch.query.flags=0x410000;
        scratch.query.enabled=1;
        scratch.query.damage=((BoltWeaponStats *)((s32)weapon_table_l01_us+lightning_bolt_weapon_row_us[0]*sizeof(WeaponStatsRow)))->damage*0.5f;
        vec_sub_ba(&scratch.query.push,vars+0x30,self+0x10);
        func_00388830((void *)&scratch.query.push,(void *)&scratch.query.push,0.7f);
        scratch.query.push.w=5627.9248046875f;
        scratch.query.class_id=*(u16 *)(self+0xaa);
        scratch.query.active=1;
        scratch.query.kind=1;
        if(func_003CE740((Vec4 *)(self+0x10),(s32 *)(vars+0x30),0,(s32)hero_us.moby,(s32)&scratch.query)) {
            u8 *hit;
            scratch.temporary=coll_hit_point_us_l01;
            hit=*(u8 **)((u8 *)&coll_hit_point_us_l01-8);
            if(hit==0) lightning_bolt_hit_effects_us(&scratch.temporary,15,0);
            else if(*(s32 *)(hit+0x98)!=0) lightning_bolt_hit_effects_us(&scratch.temporary,10,0);
            self[0x20]=1;
            *(s32 *)(vars+0x10)=(lightning_bolt_duration_us);
        } else {
            self[0x20]=1;
            *(s32 *)(vars+0x10)=(lightning_bolt_duration_us);
        }
        vec_sub_ba(&scratch.temporary,vars+0x30,self+0x10);
        func_00388830((void *)&scratch.temporary,(void *)&scratch.temporary,func_00388770(&scratch.temporary)*0.5f);
        vec_add_ba(&scratch.temporary,self+0x10,&scratch.temporary);
        *(s32 *)(vars+0x18)=light_add_floats(&scratch.temporary,10.0f,0.0f,0.1f,0.1f,1.0f);
        break;
    }
    case 1: {
        s32 i;
        if(func_00388398(vars+0x10)) {
            *(s32 *)(vars+0xc)=0;
            if(*(s32 *)(vars+0x18)!=-1) light_remove(*(s32 *)(vars+0x18));
            func_003BD360(self);
            return;
        }
        for(i=9;i>=0;i--) {
            f32 size=func_0037E250(0.15f,0.25f)*210000.0f;
            u8 *p=particle_spawn_flame(self+0x10,zero_vector_us_l01,2,0x804020,2,127,16,size,size,0.0f,0);
            if(p) p[2]=particle_type_textures_us.first[0];
            p=particle_spawn_flame(self+0x10,zero_vector_us_l01,2,0x804020,-1,127,16,size,size,0.0f,0);
            if(p) p[2]=particle_type_textures_us.second[0];
        }
        if(*(s32 *)(vars+0x10)>=6) lightning_bolt_strands_update_us(self);
        draw_callback_add(lightning_bolt_draw_callback_us,self);
        break;
    }
    }
    if(*(f32 *)(self+0x10)<2.0f || *(f32 *)(self+0x10)>1021.0f ||
       *(f32 *)(self+0x14)<2.0f || *(f32 *)(self+0x14)>1021.0f ||
       *(f32 *)(self+0x18)<2.0f || *(f32 *)(self+0x18)>1021.0f) func_003BD360(self);
}
/* localdecomp:end func_L01_00398E58 */
