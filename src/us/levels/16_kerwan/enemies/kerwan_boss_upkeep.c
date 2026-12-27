#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/kerwan_records.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"


#include "vu0.h"
#include "structs/enemies_types.h"
extern f32 dist2_xy(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 moby_set_state(void *, s32, s32);
extern s32 kerwan_boss_upkeep_us(void *);
extern struct Hero hero_us;
extern s32 frame_counter_kerwan_us;
extern u8 *moby_array_base_kerwan_us;
#define HX D_001A4BE0.pos.x
#define HY D_001A4BE0.pos.y
#define NODE(st, s, i) (*(s16 *)((u8 *)st + s) != 0 ? moby_array_base_kerwan_us + (((struct KerwanBossVars *)(st))->second_anchors[*(s16 *)((u8 *)st + i)] << 8) \
                                        : moby_array_base_kerwan_us + (((struct KerwanBossVars *)(st))->first_anchors[*(s16 *)((u8 *)st + i)] << 8))


/* localdecomp:start func_L16_003C9AA0 */
#include "vu0.h"
extern u8 D_001DE9B0_sda;
__asm__(".extern D_001DE9B0_sda, 1");
extern s32 D_001DE9AC_sda;
__asm__(".extern D_001DE9AC_sda, 4");
extern u8 *D_001E015C_sda;
__asm__(".extern D_001E015C_sda, 4");
extern KerwanBossUpkeepKerwanBossHealthBar kerwan_boss_health_bar_us;

typedef struct {
    /* 0x000 */ u8 pad_00[0x240];
    /* 0x240 */ vu0_q unk_240;
} KerwanBossUpkeepDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} KerwanBossUpkeepData;


/* Shared upkeep of the Kerwan boss each frame: initializes it, applies hits (with a flinch once
   enough damage has built up), sends it back to an anchor moby when it has strayed far, sets the
   fight phase from its health, shows the boss health bar, and tracks which anchor mobys the hero
   and the boss are on. */
s32 kerwan_boss_upkeep_us(void *arg) {
    extern void kerwan_boss_init(void *);
    extern KerwanBossHit *damage_queue_get(void *, s32, s32);
    extern s32 moby_weapon_item(void *);
    extern void func_003BF4F8(void *, void *);
    extern s32 moby_set_state(void *, s32, s32);
    extern s32 moby_killed_us(void *, s32, s32);
    extern void hud_l01_health_gauge_show(s32, s32, f32);
    extern void moby_colour_pulse_update_us(void *, void *);
    extern void moby_set_colour_packed(void *, s32);
    extern void enemy_roster_add(void *, s32);
    extern u8 *moby_moving_collision_us(void *);
    struct Moby *a = arg;
    KerwanBossUpkeepVarsData *st = a->pvar;
    struct KerwanBossUpkeepRecord *e;
    KerwanBossUpkeepData *e2;
    s32 i, j, side, index, state, node;
    s32 *path, *path2, *path3, *path4;
    f32 d, best, health;
    if (a->state == 0) kerwan_boss_init(a);
    if (!D_001DE9B0_sda && a->behavior) { D_001DE9B0_sda=1; D_001DE9AC_sda++; }
    e=(struct KerwanBossUpkeepRecord *)damage_queue_get(a,-1,0);
    if (e) {
        if (frame_counter_kerwan_us >= st->f19c && a->state!=11 && a->behavior!=3 && a->behavior!=0) {
            if (e->moby) st->damage.weapon=moby_weapon_item(e->moby);
            st->damage.health-=e->damage;
            st->f19c=frame_counter_kerwan_us+10;
            st->unk_37=255;
            func_003BF4F8(a,(u8 *)st+0x30);
            st->f1a0+=e->damage;
            if (st->f1a0 >= (f32)st->damage.max_health/10.0f) {
                moby_set_state(a,11,-1);
                st->f1a0=-1000.0f;
            }
        }
        a->hit=255;
    }
    if ((frame_counter_kerwan_us&31)==(((s32)a>>8)&31) && a->state!=8 && a->state!=9) {
        side=-1; index=-1; best=1000000.0f;
        for(i=0;i<3;i++) {
            d=dist2_xy(&a->position,moby_array_base_kerwan_us+(st->f1f0[i]<<8)+0x10);
            if(d<best) {best=d;side=0;index=i;}
            d=dist2_xy(&a->position,moby_array_base_kerwan_us+(st->f1fc[i]<<8)+0x10);
            if(d<best) {best=d;side=1;index=i;}
        }
        if(best>400.0f) {st->unk_218=side;st->best_index=index;moby_set_state(a,6,-1);}
    }
    health=st->damage.health/(f32)st->damage.max_health;
    if(health<=0.0f) {
        if(st->f1bc==0) {
            if(a->behavior!=3) moby_killed_us(a,0x200,3);
            moby_set_state(a,12,3);
        } else moby_set_state(a,4,-1);
    }
    if(health>0.666f) st->unk_190=1; else if(health>0.333f) st->unk_190=2; else st->unk_190=3;
    if(st->f1bc==2) {
        if(st->unk_218) e=D_001E015C_sda+(st->f1fc[st->best_index]<<8);
        else e=D_001E015C_sda+(st->f1f0[st->best_index]<<8);
        vec_rotate_by_matrix_us((u8 *)st+0x260,(u8 *)st+0x250,&e->unk_C0);
        vec_add_ba((u8 *)st+0x260,(u8 *)st+0x260,&e->unk_10);
    }
    if(hero_us.health<st->health && st->f1e4<=0) st->unk_224=1;
    st->health=hero_us.health;
    if(a->behavior && a->behavior!=3) {
        hud_l01_health_gauge_show(4,0,health<0.0f?0.0f:health);
        if(!kerwan_boss_health_bar_us.owner) {kerwan_boss_health_bar_us.owner=a;kerwan_boss_health_bar_us.timer=0;}
    } else if(kerwan_boss_health_bar_us.owner==a) kerwan_boss_health_bar_us.owner=0;
    moby_colour_pulse_update_us(a,(u8 *)st+0x30);
    if(!st->unk_30) moby_set_colour_packed(a,st->colour);
    enemy_roster_add(a,3);
    qzero((u8 *)st+0x2D0);qzero((u8 *)st+0x350);
    st->target_info.target=(s32)hero_us.body_moby;
    st->target_info.valid=1;
    if(st->walker.ground_moby) st->f1a4=st->walker.ground_moby;
    if(st->f1a4) {
        for(j=0;j<3;j++) {
            if((void *)hero_us.ground_moby==moby_array_base_kerwan_us+(st->f1f0[j]<<8)) {st->unk_214=0;st->unk_216=j;}
            else if((void *)hero_us.ground_moby==moby_array_base_kerwan_us+(st->f1fc[j]<<8)) {st->unk_214=1;st->unk_216=j;}
            if(st->f1a4==moby_array_base_kerwan_us+(st->f1f0[j]<<8)) {st->unk_210=0;st->best_index2=j;}
            else if(st->f1a4==moby_array_base_kerwan_us+(st->f1fc[j]<<8)) {st->unk_210=1;st->best_index2=j;}
        }
        if(st->best_index==-1) st->best_index=st->best_index2;
        if(st->unk_218==-1) st->unk_218=st->unk_210;
        e2=moby_moving_collision_us(st->f1a4);
        if(e2) ((KerwanBossUpkeepDataView *)st)->unk_240=e2->unk_10;
        if(st->f1a8!=st->f1a4) {st->f1a8=st->f1a4;st->f1ac=0;}
    }
}
/* localdecomp:end func_L16_003C9AA0 */
