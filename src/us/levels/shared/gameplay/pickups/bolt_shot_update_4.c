#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
/* localdecomp:start func_L01_003CCE70 */
extern struct Moby *moby_spawn_us(int,int);
extern void moby_set_state(void *,int,int);
extern float vec_length_xy_us(void *);
extern float fast_atan2_us(float,float);
extern void mat3_from_euler_vu0_us(void *,void *);
extern float strip_shot_start_intensity_us;
extern int strip_shot_shrink_delay_us;
__asm__(".extern D_L01_001DF218,4");
__asm__(".extern D_L01_001DF230,4");
typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ int unk_10;
    /* 0x14 */ float unk_14;
    /* 0x18 */ int unk_18;
    /* 0x1C */ int x1c;
    /* 0x20 */ float unk_20;
    /* 0x24 */ float unk_24;
    /* 0x28 */ int unk_28;
    /* 0x2C */ int x2c;
} StripShotVars;
/* Spawns a projectile (moby class 0x1B62) at position, turned to face its velocity, with a life
   timer of 600 frames. damage is what it deals; the two colors are stored but the draw callback
   overwrites them. Returns the moby, or 0 if none could be spawned. */
struct Moby *strip_shot_spawn_us(void *parent,void *position,struct StripShotSpawnDirection *direction,int kind,int other,float scale) {
    struct Moby *m;
    struct StripShotVars *d;
    float speed; int color;
    m=moby_spawn_us(0x1B62,0x80);
    if(m) {
        m->parent=parent;
        m->mode_flags|=1;
        m->in_view=0;
        d=m->pvar;
        m->update_dist=255;
        moby_set_state(m,1,-1);
        *(vu0_q *)&m->position=*(vu0_q *)position;
        m->rotation.y=-fast_atan2_us(vec_length_xy_us(direction),direction->unk_08);
        m->rotation.z=fast_atan2_us(*(float *)direction,direction->unk_04);
        mat3_from_euler_vu0_us(m->matrix,&m->rotation);
        *(vu0_q *)&d->unk_00=*(vu0_q *)direction;
        d->damage=scale;
        speed=strip_shot_start_intensity_us;
        color=strip_shot_shrink_delay_us;
        d->intensity=speed;
        d->shrink_delay=color;
        d->size_share=1.0f;
        d->life_timer=600;
        d->color0=kind;
        d->color1=other;
    }
    return m;
}
/* localdecomp:end func_L01_003CCE70 */
