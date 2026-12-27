#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
/* localdecomp:start func_L39_00533EB0 */
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad21[0x47];
    /* 0x68 */ u8 *vars;
} M_533EB0;
typedef struct {
    /* 0x000 */ u8 pad0[0x184];
    /* 0x184 */ u8 *texture;
} G_533EB0;
extern G_533EB0 particle_texture_table_mp_us;
extern u8 *sparkle_textures_mp_us[];
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *,void *,f32);
extern f32 rand_range_signed_mp_us(f32,f32);
extern f32 rand_range_mp_us(f32,f32);
extern void vec_scale_us(void *,void *,f32);
extern s32 rand_int_mp_us(s32,s32);
extern s32 mp_rand_us(void);
extern struct ProjectileSparkTrailRecord *particle_spawn_sprite_us(void *,void *,s32,s32,s32,s32,s32,f32,f32,f32,s32);
extern s32 rand_below_mp_us(s32);
extern void vec_jitter_us(void *,f32);
extern struct ProjectileSparkTrailRecord *particle_spawn_fire_smoke_us(void *,void *,s32,s32,s32,s32,s32,s32,s32,f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ u8 *unk_28;
} ProjectileSparkTrailVel;


/* Spawns a trail of sprite particles along the segment between two points (one per 0.1 length),
 * with random life, blue colours and jitter, and sets a texture byte on each. */
void projectile_spark_trail_us(M_533EB0 *m, vu0_v4 *pa, vu0_v4 *pb) {
    vu0_v4 a,b,v30,c,d,v60;
    ProjectileSparkTrailVel *vel;
    u8 *other;
    void *pos;
    f32 len;
    s32 n,i;
    f32 scale;
    a=*pa;
    b=*pb;
    if (m && m->state!=0xFE && m->state!=0xFD) {
        vel=m->vars;
        other=vel->unk_28;
        scale=63000.004f;
        len=vec_length_us(vel);
        n=(s32)(len/0.1f);
        c=b;
        vec_sub_ab(&d,&a,&b);
        vec_set_length_us(&d,&d,len/(f32)n);
        for(i=9;i>=0;i--) {
            s32 life=(s32)rand_range_signed_mp_us(1.0f,3.0f);
            s32 r,size,color;
            struct ProjectileSparkTrailRecord *p;
            f32 s=rand_range_mp_us(0.1f,0.3f)*0.0166666675f;
            vec_scale_us(&v30,other+0x250,-s);
            r=rand_int_mp_us(6,12);
            if(mp_rand_us()&2) {size=0x40;color=0x306FFF;}
            else {size=0x60;color=0x2020FF;}
            p=particle_spawn_sprite_us(&c,&v30,r,color,life,size,0,63000.004f,scale*0.05f,0.0f,0);
            vec_add_ab(&c,&c,&d);
            if(p) {
                if(rand_below_mp_us(2)) p->unk_02=particle_texture_table_mp_us.texture[4];
                else p->unk_02=particle_texture_table_mp_us.texture[5];
                p->unk_03=(size==0x40)?0x48:0x44;
            }
        }
        vec_scale_us(&v60,vel,-0.0333333351f);
        {
            s32 color=0x7F80DFFF;
            s32 x;
            struct ProjectileSparkTrailRecord *p;
            vec_jitter_us(&v60,0.10000000894f);
            v60.z+=0.05000000447f;
            if(rand_below_mp_us(2))color=0x7F407FFF;
            x=rand_int_mp_us(10,20);
            p=particle_spawn_fire_smoke_us(&m->pos,&v60,color,0xFF,x,0,-1,-1,0,94500.0f);
            if(p) {
                p->unk_2C=0.00166666671f;
                p->unk_02=sparkle_textures_mp_us[0][0];
            }
        }
    }
}
/* localdecomp:end func_L39_00533EB0 */
