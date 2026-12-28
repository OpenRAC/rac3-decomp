#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/globals_gameplay.h"
#include "structs/render_types.h"

extern struct ItemWeaponRows item_weapon_rows_us;

/* localdecomp:start func_L01_0035C2A8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0;
    /* 0x01 */ u8 active;
    /* 0x02 */ u8 pad2[238];
} Row;
extern f32 n60_trail_size_us;
__asm__(".extern D_L01_001DD714, 4");
extern f32 hero_gravity_down_us[];
extern Row D_L01_002C5640_0035C2A8[];
extern N60TrailTextureTable particle_type_textures_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ f32 unk_2C;
} N60BulletSpriteTrailData;

/* Draws an N60 Storm bullet's ordinary trail for one frame: ten sprite particles stepping from
   its previous position to the current one, and a fire puff at the bullet. The colors depend on
   the gun's level. */
void n60_bullet_sprite_trail_us(struct Moby *m, vu0_q *from, vu0_q *to) {
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *,void *,f32);
    extern f32 rand_range_signed_us(f32,f32);
    extern f32 rand_range_us(f32,f32);
    extern void vec_scale_us(void *,void *,f32);
    extern s32 rand_int_us(s32,s32);
    extern s32 random_next_us(void);
    extern u8 *particle_spawn_sprite_us(void *,void *,s32,u32,s32,s32,s32,f32,f32,f32,s32);
    extern s32 rand_below_us(s32);
    extern void vec_jitter_us(void *,f32);
    extern u8 *particle_spawn_fire_puff_us(void *,void *,u32,s32,s32,s32,s32,s32,s32,f32);
    vu0_v4 a,b,vel,pos,step,last;
    struct N60BulletVars *vars;
    f32 size,speed;
    s32 pieces;
    s32 i,tex,life,mode;
    u32 colour;
    u8 *p;
    u8 *q;
    *(vu0_q *)&a=*from;
    vars=m->pvar;
    *(vu0_q *)&b=*to;
    if (!vars) return;
    size=n60_trail_size_us*210000.0f;
    speed=vec_length_us(vars);
    pieces=(s32)(speed/0.1f);
    pos=b;
    vec_sub_ab(&step, &a, &b);
    vec_set_length_us(&step,&step,speed/(f32)pieces);
    for (i=9;i>=0;i--) {
        u32 c;
        tex=(s32)rand_range_signed_us(1.0f,3.0f);
        vec_scale_us(&vel,hero_gravity_down_us,-(rand_range_us(0.1f,0.3f)*NTSC_FRAME_TIME));
        life=rand_int_us(6,12);
        if (random_next_us()&2) {
            c=0x306fff;
            if (!((Row *)(item_weapon_rows_us.player*sizeof(Row)+(s32)D_L01_002C5640_0035C2A8))->active) c=0xffff;
            mode=64;
        } else {
            c=0x2020ff;
            if (!((Row *)(item_weapon_rows_us.player*sizeof(Row)+(s32)D_L01_002C5640_0035C2A8))->active) c=0x207f7f;
            mode=96;
        }
        p=particle_spawn_sprite_us(&pos,&vel,life,c,tex,mode,0,size,size*0.05f,0.0f,0);
        vec_add_ab(&pos, &pos, &step);
        if (p) {
            if (rand_below_us(2)) p[2]=particle_type_textures_us.textures[4]; else p[2]=particle_type_textures_us.textures[5];
            if (mode==64) p[3]=72; else p[3]=68;
        }
    }
    vec_scale_us(&last,vars,-0.0333333351f);
    vec_jitter_us(&last,0.100000009f);
    last.z+=0.0500000045f;
    colour=rand_below_us(2) ? 0x7f407fff : 0x7f80dfff;
    life=rand_int_us(10,20);
    q=particle_spawn_fire_puff_us(&m->position,&last,colour,255,life,0,-1,-1,0,94500.0f);
    if (q) {
        ((N60BulletSpriteTrailData *)q)->unk_2C=0.00166666671f;
        q[2]=particle_type_textures_us.id[0];
    }
}
/* localdecomp:end func_L01_0035C2A8 */
