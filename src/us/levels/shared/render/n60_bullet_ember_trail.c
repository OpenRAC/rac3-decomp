#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"

/*
 * NTSC-U version of `n60_bullet_ember_trail`: the 60 Hz values (1/60 for 0.02, life not rescaled
 * to 50 Hz, -1/30 for -0.04, 0.1 for 0.12, 0.05 for 0.06, life 10..20 for 8..17, 0.0016667 for
 * 0.0024).
 */

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} __attribute__((aligned(16))) S_38C110v;
    f32 w;
extern struct ItemWeaponRows item_weapon_rows_us;
typedef struct {
    /* 0x000 */ u8 pad[0xd4];
    /* 0x0D4 */ u8 *id;
    /* 0x0D8 */ u8 pad2[0xac];
    /* 0x184 */ u8 *textures;
} Tex;
extern f32 hero_gravity_down_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern Tex particle_type_textures_us;
/* localdecomp:start func_L01_0035C620 */
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *,void *,f32);
extern f32 rand_range_signed_us(f32,f32);
extern f32 rand_range_us(f32,f32);
extern void vec_scale_us(void *,void *,f32);
extern s32 rand_int_us(s32,s32);
extern s32 random_next_us(void);
extern void vec_copy_unless_flag(void *,void *);
extern u8 *particle_spawn_ember_us(void *,void *,s32,s32,u32,s32,f32,f32,f32,f32,f32);
extern s32 rand_below_us(s32);
extern void vec_jitter_us(void *,f32);
extern u8 *particle_spawn_fire_puff_us(void *,void *,u32,s32,s32,s32,s32,s32,s32,f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ f32 unk_2C;
} N60BulletEmberTrailData;

/* The trail of an N60 Storm tracer bullet for one frame: ember particles every 0.1 u between its
   previous and current positions, and from the gun's V2 a fire puff at the bullet. */
void n60_bullet_ember_trail_us(struct Moby *m, vu0_q *from, vu0_q *to) {
    S_38C110v a,b,vel,pos,step,last;
    struct N60BulletVars *vars;
    f32 speed;
    f32 scale;
    s32 pieces;
    s32 i,life,mode;
    /* FAKEMATCH: tex pinned to $s4 and colour to $s1; without the 50 Hz life rescale, plain C gives tex $s5 and the loop counter $s4 (retail swaps them), and pinning tex alone shifts the tail registers by one */
    register s32 tex __asm__("$20");
    u32 c;
    register u32 colour __asm__("$17");
    s32 type;
    s32 off;
    u8 *p;
    u8 *q;
    S_38C110v *v;
    *(vu0_q *)&a=*from;
    vars=m->pvar;
    *(vu0_q *)&b=*to;
    if (!vars) return;
    speed=vec_length_us(vars);
    pieces=(s32)(speed/0.1f);
    pos=b;
    vec_sub_ab(&step, &a, &b);
    vec_set_length_us(&step,&step,speed/(f32)pieces);
    for (i=0;i<pieces;i++) {
        tex=(s32)rand_range_signed_us(1.0f,3.0f);
        scale=rand_range_us(0.1f,0.3f);
        vec_scale_us(&vel,hero_gravity_down_us,-(scale*NTSC_FRAME_TIME));
        life=rand_int_us(3,6);
        if (random_next_us()&2) {
            mode=64;
            c=0x407fff;
        } else {
            c=0x4040ff;
            mode=96;
        }
        off=item_weapon_rows_us.player*sizeof(struct WeaponRow);
        type=((struct WeaponRow *)(off+(s32)weapon_table_l01_us))->level;
        if (!type) c=0x107f7f;
        switch (type) {
        case 2: c=0x1010af; break;
        case 3: c=0x1010af; break;
        }
        v=&vel;
        vec_copy_unless_flag(v,v);
        p=particle_spawn_ember_us(&pos,v,life,mode,c,tex,42000.0f,1000.0f,1.0f,0.0f,0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (p) {
            if (rand_below_us(2)) p[2]=particle_type_textures_us.textures[4]; else p[2]=particle_type_textures_us.textures[5];
            if (mode==64) p[3]=72; else p[3]=68;
        }
    }
    if (((struct WeaponRow *)(item_weapon_rows_us.player*sizeof(struct WeaponRow)+(s32)weapon_table_l01_us))->level) {
        vec_scale_us(&last,vars,-0.0333333351f);
        colour=0x7f80dfff;
        vec_jitter_us(&last,0.100000009f);
        last.z+=0.0500000045f;
        if (rand_below_us(2)) colour=0x7f407fff;
        switch (((struct WeaponRow *)(item_weapon_rows_us.player*sizeof(struct WeaponRow)+(s32)weapon_table_l01_us))->level) {
        case 2: colour=0x7f1010af; break;
        case 3: colour=0x7f1010af; break;
        }
        vec_copy_unless_flag(&last,&last);
        life=rand_int_us(10,20);
        q=particle_spawn_fire_puff_us(&m->position,&last,colour,255,life,0,-1,-1,0,94500.0f);
        if (q) {
            ((N60BulletEmberTrailData *)q)->unk_2C=0.00166666671f;
            q[2]=particle_type_textures_us.id[0];
        }
    }
}
/* localdecomp:end func_L01_0035D358 */
