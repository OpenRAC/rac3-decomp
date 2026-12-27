#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"
#include "structs/vidcomic_unnamed_records.h"
/* localdecomp:start func_L30_00347AF8 */
extern void vidcomic_turret_boss_init(void *);
extern int point_in_cuboid_us(void *,int,int);
extern unsigned char hero_position_us[];
extern struct Moby *D_L30_001DF71C_00347AF8;
typedef struct {
    /* 0x00 */ unsigned char pad[0x20];
    /* 0x20 */ float unk_20;
    /* 0x24 */ int unk_24;
    /* 0x28 */ int unk_28;
    /* 0x2C */ int unk_2C;
} Data30;
extern Data30 D_L30_001E22C0_00347AF8;
extern unsigned char vidcomic_level_request[];
extern void vidcomic_turret_boss_set_camera(void *,int);
extern int moby_state_entered(void *);
extern int vidcomic_turret_boss_attack_busy(void *,int,int);
extern int vidcomic_turret_boss_start_random_attack(void *);
extern void vidcomic_turret_boss_pick_idle_aim(void *);
extern void moby_set_state(void *,int,int);
extern void moby_anim_blend_us(void *,int,int,int);
extern int timer_tick_us(void *);
extern void vidcomic_turret_boss_part_position(void *,int,void *);
extern float rand_range_us(float,float);
extern void explosion_l04_spawn_us(void *,int,int,int,int,int,int,int,int,int,int,int,float,float);
extern void vidcomic_turret_boss_update_droppers(void *);
extern void vidcomic_turret_boss_steer_head(void *);
extern void vidcomic_turret_boss_rest_turrets(void *);
extern void vidcomic_turret_boss_take_hits(void *);

/* Moby state machine for a multi-stage encounter: waits for the hero in a box, then runs three
 * phases that keep refreshing its parts and count down a value, and finally plays an animation,
 * spawns bursts and sets a global flag. */
void vidcomic_turret_boss_update_us(struct Moby *m) {
    struct VidcomicTurretBossVars *p=m->pvar;
    int i,j,k;
    int *v;
    struct Moby *objects;
    float pos[4] __attribute__((aligned(16)));
    switch(m->state) {
    case 0:
        vidcomic_turret_boss_init(m); moby_set_state(m,1,-1); break;
    case 1:
        if (point_in_cuboid_us(hero_position_us,p->cuboid_index,0)) {
            objects=D_L30_001DF71C_00347AF8;
            objects[p->unk_90].mode_flags&=0xFFBE;
            objects[p->unk_90].mode_flags|=((struct VidcomicTurretBossData *)*(u8 **)&objects[p->unk_90].pclass)->unk_44&0x1000;
            objects[p->unk_90].collision=((struct VidcomicTurretBossData *)*(u8 **)&objects[p->unk_90].pclass)->collision;
            vidcomic_turret_boss_set_camera(m,1);moby_set_state(m,3,-1);
        }
        break;
    case 3:
        moby_state_entered(m);
        v=(int *)&p->attacks;i=0;
        do { if (!vidcomic_turret_boss_attack_busy(m,*v,1)) *v=vidcomic_turret_boss_start_random_attack(m); i--; v++; } while (i>=0);
        if (!vidcomic_turret_boss_attack_busy(m,0,0)) vidcomic_turret_boss_pick_idle_aim(m);
        if (p->unk_B0<=p->unk_B4) moby_set_state(m,4,-1);
        break;
    case 4:
        if (moby_state_entered(m)) { D_L30_001E22C0_00347AF8.unk_20=2.0f;D_L30_001E22C0_00347AF8.unk_28=30;D_L30_001E22C0_00347AF8.unk_2C=0; }
        v=(int *)&p->attacks;j=1;
        do { if (!vidcomic_turret_boss_attack_busy(m,*v,1)) *v=vidcomic_turret_boss_start_random_attack(m); j--; v++; } while (j>=0);
        if (!vidcomic_turret_boss_attack_busy(m,0,0)) vidcomic_turret_boss_pick_idle_aim(m);
        if (p->unk_B0<=p->unk_B8) moby_set_state(m,5,-1);
        break;
    case 5:
        if (moby_state_entered(m)) { D_L30_001E22C0_00347AF8.unk_20=2.0f;D_L30_001E22C0_00347AF8.unk_28=30;D_L30_001E22C0_00347AF8.unk_2C=0; }
        v=(int *)&p->attacks;k=2;
        do { if (!vidcomic_turret_boss_attack_busy(m,*v,1)) *v=vidcomic_turret_boss_start_random_attack(m); k--; v++; } while (k>=0);
        if (!vidcomic_turret_boss_attack_busy(m,0,0)) vidcomic_turret_boss_pick_idle_aim(m);
        if (p->unk_B0<=0) moby_set_state(m,6,-1);
        break;
    case 6:
        if (moby_state_entered(m)) {
            p->timer_D0=30;p->duration_F0=600;
            if (m->cur_seq!=1) moby_anim_blend_us(m,1,0,10);
        }
        if (timer_tick_us(&p->timer_D0)) {
            vidcomic_turret_boss_part_position(m,0,pos);
            pos[0]+=rand_range_us(-1.5f,1.5f);
            p->timer_D0=30;
            explosion_l04_spawn_us(pos,1,25,20,20,20,45,1,1,1,0,0,1.0f,20.0f);
        }
        if (timer_tick_us(&p->duration_F0)) vidcomic_level_request[0]=1;
        break;
    }
    vidcomic_turret_boss_update_droppers(m);vidcomic_turret_boss_steer_head(m);vidcomic_turret_boss_rest_turrets(m);vidcomic_turret_boss_take_hits(m);
}
/* localdecomp:end func_L30_00347AF8 */
