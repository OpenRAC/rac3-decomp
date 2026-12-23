#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004DF428 (src/levels/shared/L01_004DF428.c). */
#include "common.h"

typedef struct { u8 pad[0xB0]; } JointSpringBytes;
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} HeroBlock;
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_004DB748 */
#include "vu0.h"
typedef struct { u8 a[0x10]; u128_t pos; u8 b[0x14]; u16 flags; u8 c[0x2c]; u8 flag62; u8 d[0x47]; s16 type; u8 e[0x14]; u128_t rot[4]; } HeroResetMoby;

typedef struct {
 u8 pad0[0x80];
 u128_t f80;
 u128_t f90;
 u8 padA0[0xB58];
 u8 * fBF8;
 u8 padBFC[0x294];
 f32 fE90;
 f32 fE94;
 f32 fE98;
 u8 padE9C[0x2E4];
 s32 f1180;
 f32 f1184;
 f32 f1188;
 u8 pad118C[0x9C];
 struct { s32 value; u8 pad[0x4c]; } saved[7];
 u8 pad1458[0x1168];
 HeroResetMoby * f25C0;
 u8 pad25C4[0x1C8];
 s32 reset[9];
 u8 pad27B0[0x5C];
 s32 f280C;
 u8 pad2810[0x14];
 f32 f2824;
 f32 f2828;
 u8 pad282C[0x24];
 s32 f2850;
 s32 f2854;
 s16 f2858;
 u8 pad285A[0x2A];
 s16 f2884;
 u8 tail[0x5A];
} Hero_004DF428;
extern HeroBlock hero_us;
typedef struct { u8 pad0[8]; s32 count; u8 padC[0x34]; s16 state; u8 pad42[0x36]; s32 next; } PlayerSaveState;
extern PlayerSaveState player_bolts_us;
typedef struct { u128_t pos; u8 pad10[0x2534]; u8 mode; } HeroGravityPoint;
extern HeroGravityPoint hero_gravity_center;
extern u128_t level_gravity_point_us[] __attribute__((section(".sdata")));
extern s32 level_custom_gravity_us;
extern u8 *moby_array_base_veldin_us, *moby_array_end_veldin_us;
typedef struct { u128_t pos, rot; } PosRotPair;
extern PosRotPair hero_spawn_transform_us;
extern short coll_hit_point_us_l01[];
extern s32 equipped_gun_us;
extern JointSpringBytes hero_joint_springs_us[];
typedef struct { u8 b0,active; u8 pad2[0x3E]; u128_t f40,f50,f60,f70,f80,f90; u8 padA0[0x10]; } Effect_004DF428;
typedef struct { u8 a,b,enabled; } Flag_004DF428;
extern Flag_004DF428 item_new_us[], item_owned_us[];
void hero_reset_us(void) {
    extern void armor_change(s32);
    extern void func_00388440(void *, s32, s32);
    extern void func_00388BD0(void *,void *);
    extern void func_00388830(void *, void *, f32);
    extern int func_003CE740(char *, char *, int, int, int);
    extern void func_L01_004EBA68_004DB748(void);
    extern void hero_body_moby_sync(void);
    extern void hero_anim_cut(s32,s32);
    extern void xp_level_check_us(void);
    extern s32 func_0037E208(s32,s32);
    extern void func_00399F90(void);
    extern s32 hero_camera_allowed(void);
    extern void camera_hero_copy(s32);
    extern void camera_reset_follow(s32,s32);
    s32 saved[7];
    /* vu0_v4 structs: their stack slots are fixed at the declaration (v1 at 0x20, v2 at 0x30),
     * so &v2 is formed on its own and hoisted out of the moby loop first, as retail has it. */
    vu0_v4 v1, v2;
    s32 i;
    HeroResetMoby *p;

    if (player_bolts_us.state==4 && player_bolts_us.next!=4) {
        player_bolts_us.state=(s16)player_bolts_us.next;
        armor_change(player_bolts_us.next);
    }
    for(i=0;i<7;i++) saved[i]=((Hero_004DF428 *)&hero_us)->saved[i].value;
    func_00388440(&hero_us,0,0x28e0);
    for(i=0;i<7;i++) saved[i]=((Hero_004DF428 *)&hero_us)->saved[i].value;
    if(level_custom_gravity_us) {
        hero_gravity_center.pos=level_gravity_point_us[0];
        hero_gravity_center.mode=2;
    }
    for(i=0;&((HeroResetMoby *)moby_array_base_veldin_us)[i]<(HeroResetMoby *)moby_array_end_veldin_us;i++) {
        p=&((HeroResetMoby *)moby_array_base_veldin_us)[i];
        if(p->type==0) {
            HeroResetMoby *m;
            ((Hero_004DF428 *)&hero_us)->f25C0=p;
            func_00388BD0(&p->rot[0],&p->rot[3]);
            ((Hero_004DF428 *)&hero_us)->f90=((Hero_004DF428 *)&hero_us)->f25C0->rot[3];
            func_00388830(&v2,&((Hero_004DF428 *)&hero_us)->f25C0->rot[2],-3.0f);
            func_00388830(&v1,&((Hero_004DF428 *)&hero_us)->f25C0->rot[2],1.0f);
            m=((Hero_004DF428 *)&hero_us)->f25C0;
            vec_add_ab(&v1, &v1, (vu0_v4 *)&m->pos);
            vec_add_ab(&v2, &v2, (vu0_v4 *)&m->pos);
            if(func_003CE740((char *)&v1,(char *)&v2,2,(s32)m,0))
                ((Hero_004DF428 *)&hero_us)->f25C0->pos=*(u128_t *)coll_hit_point_us_l01;
            ((Hero_004DF428 *)&hero_us)->f25C0->flags|=2;
            ((Hero_004DF428 *)&hero_us)->fBF8=(u8 *)((Hero_004DF428 *)&hero_us)->f25C0;
            ((Hero_004DF428 *)&hero_us)->f80=((Hero_004DF428 *)&hero_us)->f25C0->pos;
            func_L01_004EBA68_004DB748();
            hero_body_moby_sync();
            hero_anim_cut(0,0);
            hero_spawn_transform_us.pos=((Hero_004DF428 *)&hero_us)->f80;
            hero_spawn_transform_us.rot=((Hero_004DF428 *)&hero_us)->f90;
            break;
        }
    }
    ((Hero_004DF428 *)&hero_us)->f25C0->flag62=255;
    if(!equipped_gun_us) equipped_gun_us=9;
    for(i=0;i<43;i++) {
        Effect_004DF428 *r=(Effect_004DF428 *)&hero_joint_springs_us[i];
        ((Effect_004DF428 *)hero_joint_springs_us)[i].active=0;
        qzero(&((Effect_004DF428 *)hero_joint_springs_us)[i].f60);qzero(&((Effect_004DF428 *)hero_joint_springs_us)[i].f40);qzero(&((Effect_004DF428 *)hero_joint_springs_us)[i].f50);
        qzero(&((Effect_004DF428 *)hero_joint_springs_us)[i].f90);qzero(&((Effect_004DF428 *)hero_joint_springs_us)[i].f70);qzero(&((Effect_004DF428 *)hero_joint_springs_us)[i].f80);
    }
    { s32 m1=-1; for(i=8;i>=0;i--) ((Hero_004DF428 *)&hero_us)->reset[i]=m1; }
    ((Hero_004DF428 *)&hero_us)->f2824=2.125f;
    ((Hero_004DF428 *)&hero_us)->f2828=1.25f;
    if(player_bolts_us.count<10) player_bolts_us.count=10;
    if(!player_bolts_us.count) xp_level_check_us();
    ((Hero_004DF428 *)&hero_us)->f2850=player_bolts_us.count;
    ((Hero_004DF428 *)&hero_us)->f2854=4;
    ((Hero_004DF428 *)&hero_us)->f2858=(s16)((Hero_004DF428 *)&hero_us)->f2850;
    ((Hero_004DF428 *)&hero_us)->f1180=func_0037E208(180, 300);
    ((Hero_004DF428 *)&hero_us)->f1184=0.007f;
    ((Hero_004DF428 *)&hero_us)->f1188=0.3f;
    ((Hero_004DF428 *)&hero_us)->fE90=1.15f;
    ((Hero_004DF428 *)&hero_us)->fE94=*(f32 *)(((u8 *)&hero_us)+0x88);
    ((Hero_004DF428 *)&hero_us)->fE98=0.12f;
    item_owned_us[0].enabled=1;
    item_new_us[0].enabled=1;
    func_00399F90();
    ((Hero_004DF428 *)&hero_us)->f2884=0;
    if(hero_camera_allowed() && ((Hero_004DF428 *)&hero_us)->f280C!=4 && ((Hero_004DF428 *)&hero_us)->f280C!=81)
        ((Hero_004DF428 *)&hero_us)->f280C=32;
    else if(((Hero_004DF428 *)&hero_us)->f280C==32) ((Hero_004DF428 *)&hero_us)->f280C=0;
    camera_hero_copy(0);
    camera_reset_follow(0,1);
}
/* localdecomp:end func_L01_004DB748 */
