#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/globals_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"
#include "structs/moby.h"


/* localdecomp:start func_L01_004DB748 */
#include "vu0.h"

extern struct Hero hero_us;
extern struct PlayerBolts player_bolts_us;
extern struct HeroGravityCenter hero_gravity_center;
extern vu0_q level_gravity_point_us[] __attribute__((section(".sdata")));
extern s32 level_custom_gravity_us;
extern u8 *moby_array_base_veldin_us, *moby_array_end_veldin_us;
extern struct HeroSpawnTransform hero_spawn_transform_us;
extern short coll_hit_point_us_l01[];
extern s32 equipped_gun_us;
extern struct HeroJointSpring hero_joint_springs_us[];
extern Flag item_new_us[], item_owned_us[];

/*
 * Resets the hero: restores kept armor, clears the hero block, finds the moby of class 0 and drops
 * it onto the ground, then restores defaults (wrench in hand, full health of at least 10, empty
 * joint springs and sound slots) and copies him into camera 0.
 */
void hero_reset_us(void) {
    extern void armor_change(s32);
    extern void fill_words_us(void *, s32, s32);
    extern void mat3_from_euler_vu0_us(void *,void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern int coll_line_us(char *, char *, int, int, int);
    extern void func_L01_004EBA68_004DB748(void);
    extern void hero_body_moby_sync(void);
    extern void hero_anim_cut(s32,s32);
    extern void xp_level_check_us(void);
    extern s32 rand_int_us(s32,s32);
    extern void objectives_refresh_all_us(void);
    extern s32 hero_camera_allowed(void);
    extern void camera_hero_copy(s32);
    extern void camera_reset_follow(s32,s32);
    s32 saved[7];
    /* vu0_v4 structs: their stack slots are fixed at the declaration (v1 at 0x20, v2 at 0x30),
     * so &v2 is formed on its own and hoisted out of the moby loop first, as retail has it. */
    vu0_v4 v1, v2;
    s32 i;
    struct Moby *p;

    if (player_bolts_us.worn_armor==4 && *(s32 *)&player_bolts_us.kept_armor!=4) {
        player_bolts_us.worn_armor=(s16)*(s32 *)&player_bolts_us.kept_armor;
        armor_change(*(s32 *)&player_bolts_us.kept_armor);
    }
    for(i=0;i<7;i++) saved[i]=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->saved[i].value;
    fill_words_us(&(*(HeroResetHeroBlock *)&hero_us),0,0x28e0);
    for(i=0;i<7;i++) saved[i]=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->saved[i].value;
    if(level_custom_gravity_us) {
        hero_gravity_center.pos=level_gravity_point_us[0];
        hero_gravity_center.unk_2544=2;
    }
    for(i=0;&((struct Moby *)moby_array_base_veldin_us)[i]<(struct Moby *)moby_array_end_veldin_us;i++) {
        p=&((struct Moby *)moby_array_base_veldin_us)[i];
        if(p->oclass==0) {
            struct Moby *m;
            ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->body_moby=p;
            mat3_from_euler_vu0_us(&*(vu0_q *)&p->matrix[0],&*(vu0_q *)&p->rotation);
            ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->rot=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->body_moby->rot[3];
            vec_set_length_us(&v2,&((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->body_moby->rot[2],-3.0f);
            vec_set_length_us(&v1,&((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->body_moby->rot[2],1.0f);
            m=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->body_moby;
            vec_add_ab(&v1, &v1, &*(vu0_q *)&m->position);
            vec_add_ab(&v2, &v2, &*(vu0_q *)&m->position);
            if(coll_line_us((char *)&v1,(char *)&v2,2,(s32)m,0))
                ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->body_moby->pos=*(vu0_q *)coll_hit_point_us_l01;
            ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->body_moby->flags|=2;
            ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->own_moby=(u8 *)((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->body_moby;
            ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->pos=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->body_moby->pos;
            func_L01_004EBA68_004DB748();
            hero_body_moby_sync();
            hero_anim_cut(0,0);
            hero_spawn_transform_us.pos=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->pos;
            hero_spawn_transform_us.rot=((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->rot;
            break;
        }
    }
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->body_moby->flag62=255;
    if(!equipped_gun_us) equipped_gun_us=9;
    for(i=0;i<43;i++) {
        HeroResetEffect *r=(HeroResetEffect *)&hero_joint_springs_us[i];
        ((HeroResetEffect *)hero_joint_springs_us)[i].active=0;
        qzero(&((HeroResetEffect *)hero_joint_springs_us)[i].unk_60);qzero(&((HeroResetEffect *)hero_joint_springs_us)[i].unk_40);qzero(&((HeroResetEffect *)hero_joint_springs_us)[i].unk_50);
        qzero(&((HeroResetEffect *)hero_joint_springs_us)[i].unk_90);qzero(&((HeroResetEffect *)hero_joint_springs_us)[i].unk_70);qzero(&((HeroResetEffect *)hero_joint_springs_us)[i].unk_80);
    }
    { s32 m1=-1; for(i=8;i>=0;i--) ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->reset[i]=m1; }
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->pickup_reach=2.125f;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->pickup_reach_up=1.25f;
    if(player_bolts_us.max_health<10) player_bolts_us.max_health=10;
    if(!player_bolts_us.max_health) xp_level_check_us();
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->count=player_bolts_us.max_health;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->health_clank=4;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->count2=(s16)((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->count;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->idle_timer=rand_int_us(180, 300);
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->glance_gain=0.007f;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->glance_damping=0.3f;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->unk_E90=1.15f;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->unk_E94=(&(*(HeroResetHeroBlock *)&hero_us))->unk_88;
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->unk_E98=0.12f;
    item_owned_us[0].enabled=1;
    item_new_us[0].enabled=1;
    objectives_refresh_all_us();
    ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->pack_moves_locked=0;
    if(hero_camera_allowed() && ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->camera_request!=4 && ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->camera_request!=81)
        ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->camera_request=32;
    else if(((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->camera_request==32) ((HeroResetHero *)&(*(HeroResetHeroBlock *)&hero_us))->camera_request=0;
    camera_hero_copy(0);
    camera_reset_follow(0,1);
}
/* localdecomp:end func_L01_004DB748 */
