#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"
typedef int U64 __attribute__((mode(DI)));
typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ u8 a,b;
    /* 0x32 */ short c;
    /* 0x34 */ u16 flags;
    /* 0x36 */ u16 pad36;
    /* 0x38 */ U64 data;
} M;
/* localdecomp:start func_L09_0034FFC0 */
extern struct Moby *moby_spawn_us(int,int);
extern void mat3_from_euler_vu0_us(void *,void *);
extern float rand_range_us(float,float);
extern u8 *particle_spawn_sparkle(void *,int,int,int,int,void *,float,float,float,int);
extern u8 D_L09_001D66B0_0034FFC0[8];

/* Spawns a moby (class 0xF7A) from the owner at the given position, copying the owner's rotation
 * and data, sets its flags and a velocity, and emits two sparkle particles. Returns it. */
struct Moby *enemy_streak_shot_spawn_us(struct Moby *owner, vu0_q *v, vu0_q *pos, float value) {
    struct Moby *m=moby_spawn_us(0xF7A,0x80);
    struct EnemyStreakShotVars *p;
    float scale;
    u16 flags;
    if(m) {
        m->update_dist=255;
        m->draw_dist=255;
        m->in_view=1;
        m->state=0;
        flags=m->mode_flags|0x41;
        ((M *)m)->data=((M *)owner)->data;
        p=m->pvar;
        *(vu0_q *)&m->position=*pos;
        m->mode_flags=flags;
        *(vu0_q *)&p->unk_00=*v;
        p->owner=owner;
        p->damage=value;
        p->unk_20=0.15f;
        m->mode_flags|=0x208;
        m->rotation=owner->rotation;
        mat3_from_euler_vu0_us(m->matrix,&m->rotation);
        m->mode_flags|=0x100;
        m->opacity=128;
        m->scale=0.0001f;
        p->unk_24=0;
        scale=rand_range_us(4.0f,6.0f);
        particle_spawn_sparkle(&m->position,15,0x80103080,0,10,D_L09_001D66B0_0034FFC0,scale*0.3f,scale,0.0f,0);
        particle_spawn_sparkle(&m->position,15,-1,1,-10,D_L09_001D66B0_0034FFC0,scale*0.04f,scale*0.4f,0.0f,0);
    }
    return m;
}
/* localdecomp:end func_L09_0034FFC0 */
