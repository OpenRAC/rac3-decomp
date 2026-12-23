#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of `n60_bullet_ember_trail`: the 60 Hz values (1/60 for 0.02, life not rescaled to 50 Hz, -1/30 for -0.04, 0.1 for 0.12, 0.05 for 0.06, life 10..20 for 8..17, 0.0016667 for 0.0024). */

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} __attribute__((aligned(16))) S_38C110v;
    f32 w;
typedef struct { u8 pad[0x2f]; u8 player; } State_0035C620;
extern State_0035C620 item_weapon_rows_us;
typedef struct { u8 pad0; u8 active; u8 pad2[238]; } Row_0035C620;
typedef struct { u8 pad[0xd4]; u8 *id; u8 pad2[0xac]; u8 *textures; } Tex_0035C620;
extern f32 hero_gravity_down_us[];
extern Row_0035C620 weapon_table_l01_us[];
extern Tex_0035C620 particle_type_textures_us;
/* localdecomp:start func_L01_0035C620 */
extern f32 func_00388770(void *);
extern void func_00388830(void *,void *,f32);
extern f32 rand_range_signed(f32,f32);
extern f32 func_0037E250(f32,f32);
extern void func_003886E8(void *,void *,f32);
extern s32 func_0037E208(s32,s32);
extern s32 func_0013D3E0(void);
extern void vec_copy_unless_flag(void *,void *);
extern u8 *particle_spawn_ember_us(void *,void *,s32,s32,u32,s32,f32,f32,f32,f32,f32);
extern s32 func_0037E1D8(s32);
extern void func_003BF6A8(void *,f32);
extern u8 *particle_spawn_fire_puff_us(void *,void *,u32,s32,s32,s32,s32,s32,s32,f32);
void n60_bullet_ember_trail(u8 *m, s128 *from, s128 *to) {
    S_38C110v a,b,vel,pos,step,last;
    void *vars;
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
    *(s128 *)&a=*from;
    vars=*(void **)(m+0x68);
    *(s128 *)&b=*to;
    if (!vars) return;
    speed=func_00388770(vars);
    pieces=(s32)(speed/0.1f);
    *(s128 *)&pos=*(s128 *)&b;
    vec_sub_ab(&step, &a, &b);
    func_00388830(&step,&step,speed/(f32)pieces);
    for (i=0;i<pieces;i++) {
        tex=(s32)rand_range_signed(1.0f,3.0f);
        scale=func_0037E250(0.1f,0.3f);
        func_003886E8(&vel,hero_gravity_down_us,-(scale*0.0166666675f));
        life=func_0037E208(3,6);
        if (func_0013D3E0()&2) {
            mode=64;
            c=0x407fff;
        } else {
            c=0x4040ff;
            mode=96;
        }
        off=item_weapon_rows_us.player*sizeof(Row_0035C620);
        type=((Row_0035C620 *)(off+(s32)weapon_table_l01_us))->active;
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
            if (func_0037E1D8(2)) p[2]=particle_type_textures_us.textures[4]; else p[2]=particle_type_textures_us.textures[5];
            if (mode==64) p[3]=72; else p[3]=68;
        }
    }
    if (((Row_0035C620 *)(item_weapon_rows_us.player*sizeof(Row_0035C620)+(s32)weapon_table_l01_us))->active) {
        func_003886E8(&last,vars,-0.0333333351f);
        colour=0x7f80dfff;
        func_003BF6A8(&last,0.100000009f);
        last.z+=0.0500000045f;
        if (func_0037E1D8(2)) colour=0x7f407fff;
        switch (((Row_0035C620 *)(item_weapon_rows_us.player*sizeof(Row_0035C620)+(s32)weapon_table_l01_us))->active) {
        case 2: colour=0x7f1010af; break;
        case 3: colour=0x7f1010af; break;
        }
        vec_copy_unless_flag(&last,&last);
        life=func_0037E208(10,20);
        q=particle_spawn_fire_puff_us(m+0x10,&last,colour,255,life,0,-1,-1,0,94500.0f);
        if (q) {
            *(f32 *)(q+0x2c)=0.00166666671f;
            q[2]=particle_type_textures_us.id[0];
        }
    }
}
/* localdecomp:end func_L01_0035D358 */
