#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L30_00347AF8 */
extern void vidcomic_turret_boss_init(void *);
extern int func_0037E0F0(void *,int,int);
extern unsigned char hero_position_us[];
typedef struct { unsigned char pad0[0x24]; unsigned char *data; unsigned char pad28[0xC]; unsigned short flags; unsigned char pad36[0x62]; int f98; unsigned char pad9C[0x64]; } Moby30;
extern Moby30 *D_L30_001DF71C_00347AF8;
typedef struct { unsigned char pad[0x20]; float f20; int f24,f28,f2C; } Data30;
extern Data30 D_L30_001E22C0_00347AF8;
extern unsigned char vidcomic_level_request[];
extern void vidcomic_turret_boss_set_camera(void *,int);
extern int moby_state_entered(void *);
extern int vidcomic_turret_boss_attack_busy(void *,int,int);
extern int vidcomic_turret_boss_start_random_attack(void *);
extern void vidcomic_turret_boss_pick_idle_aim(void *);
extern void moby_set_state(void *,int,int);
extern void func_003BE4F0(void *,int,int,int);
extern int func_00388398(void *);
extern void vidcomic_turret_boss_part_position(void *,int,void *);
extern float func_0037E250(float,float);
extern void explosion_l04_spawn(void *,int,int,int,int,int,int,int,int,int,int,int,float,float);
extern void vidcomic_turret_boss_update_droppers(void *);
extern void vidcomic_turret_boss_steer_head(void *);
extern void vidcomic_turret_boss_rest_turrets(void *);
extern void vidcomic_turret_boss_take_hits(void *);

/* Moby state machine for a multi-stage encounter: waits for the hero in a box, then runs three
 * phases that keep refreshing its parts and count down a value, and finally plays an animation,
 * spawns bursts and sets a global flag. */
void vidcomic_turret_boss_update(unsigned char *m) {
    unsigned char *p=*(unsigned char **)(m+0x68);
    int i,j,k;
    int *v;
    Moby30 *objects;
    float pos[4] __attribute__((aligned(16)));
    switch(m[0x20]) {
    case 0:
        vidcomic_turret_boss_init(m); moby_set_state(m,1,-1); break;
    case 1:
        if (func_0037E0F0(hero_position_us,*(int *)(p+0x98),0)) {
            objects=D_L30_001DF71C_00347AF8;
            objects[*(int *)(p+0x90)].flags&=0xFFBE;
            objects[*(int *)(p+0x90)].flags|=*(unsigned short *)(objects[*(int *)(p+0x90)].data+0x44)&0x1000;
            objects[*(int *)(p+0x90)].f98=*(int *)(objects[*(int *)(p+0x90)].data+0x10);
            vidcomic_turret_boss_set_camera(m,1);moby_set_state(m,3,-1);
        }
        break;
    case 3:
        moby_state_entered(m);
        v=(int *)(p+0x9C);i=0;
        do { if (!vidcomic_turret_boss_attack_busy(m,*v,1)) *v=vidcomic_turret_boss_start_random_attack(m); i--; v++; } while (i>=0);
        if (!vidcomic_turret_boss_attack_busy(m,0,0)) vidcomic_turret_boss_pick_idle_aim(m);
        if (*(int *)(p+0xB0)<=*(int *)(p+0xB4)) moby_set_state(m,4,-1);
        break;
    case 4:
        if (moby_state_entered(m)) { D_L30_001E22C0_00347AF8.f20=2.0f;D_L30_001E22C0_00347AF8.f28=30;D_L30_001E22C0_00347AF8.f2C=0; }
        v=(int *)(p+0x9C);j=1;
        do { if (!vidcomic_turret_boss_attack_busy(m,*v,1)) *v=vidcomic_turret_boss_start_random_attack(m); j--; v++; } while (j>=0);
        if (!vidcomic_turret_boss_attack_busy(m,0,0)) vidcomic_turret_boss_pick_idle_aim(m);
        if (*(int *)(p+0xB0)<=*(int *)(p+0xB8)) moby_set_state(m,5,-1);
        break;
    case 5:
        if (moby_state_entered(m)) { D_L30_001E22C0_00347AF8.f20=2.0f;D_L30_001E22C0_00347AF8.f28=30;D_L30_001E22C0_00347AF8.f2C=0; }
        v=(int *)(p+0x9C);k=2;
        do { if (!vidcomic_turret_boss_attack_busy(m,*v,1)) *v=vidcomic_turret_boss_start_random_attack(m); k--; v++; } while (k>=0);
        if (!vidcomic_turret_boss_attack_busy(m,0,0)) vidcomic_turret_boss_pick_idle_aim(m);
        if (*(int *)(p+0xB0)<=0) moby_set_state(m,6,-1);
        break;
    case 6:
        if (moby_state_entered(m)) {
            *(int *)(p+0xD0)=30;*(int *)(p+0xF0)=600;
            if (m[0x43]!=1) func_003BE4F0(m,1,0,10);
        }
        if (func_00388398(p+0xD0)) {
            vidcomic_turret_boss_part_position(m,0,pos);
            pos[0]+=func_0037E250(-1.5f,1.5f);
            *(int *)(p+0xD0)=30;
            explosion_l04_spawn(pos,1,25,20,20,20,45,1,1,1,0,0,1.0f,20.0f);
        }
        if (func_00388398(p+0xF0)) vidcomic_level_request[0]=1;
        break;
    }
    vidcomic_turret_boss_update_droppers(m);vidcomic_turret_boss_steer_head(m);vidcomic_turret_boss_rest_turrets(m);vidcomic_turret_boss_take_hits(m);
}
/* localdecomp:end func_L30_00347AF8 */
