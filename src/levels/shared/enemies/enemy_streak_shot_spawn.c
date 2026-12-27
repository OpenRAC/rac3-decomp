#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/enemy_streak_shot_spawn.h"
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

/* localdecomp:start func_L09_00350968 */
extern struct Moby *moby_spawn(int,int);
extern void mat3_from_euler_vu0(void *,void *);
extern float rand_range(float,float);
extern u8 *particle_spawn_sparkle(void *,int,int,int,int,void *,float,float,float,int);
extern u8 zero_vector[8];
/* Spawns the shot moby (class 0xF7A) for an owner with a velocity, start position and damage
   value, lit like the owner, and throws two bursts of sparkles. Returns the moby, or 0 if none
   was free. */
struct Moby *enemy_streak_shot_spawn(struct Moby *owner, vu0_q *velocity, vu0_q *position, float damage) {
    struct Moby *moby=moby_spawn(0xF7A,0x80);
    struct EnemyStreakShotVars *pvars;
    float flash_size;
    u16 flags;
    if(moby) {
        moby->update_dist=255;
        moby->draw_dist=255;
        moby->in_view=1;
        moby->state=0;
        flags=moby->mode_flags|0x41;
        ((M *)moby)->data=((M *)owner)->data;
        pvars=moby->pvar;
        *(vu0_q *)&moby->position=*position;
        moby->mode_flags=flags;
        *(vu0_q *)&pvars->unk_00=*velocity;
        pvars->owner=owner;
        pvars->damage=damage;
        pvars->unk_20=0.15f;
        moby->mode_flags|=0x208;
        moby->rotation=owner->rotation;
        mat3_from_euler_vu0(moby->matrix,&moby->rotation);
        moby->mode_flags|=0x100;
        moby->opacity=128;
        moby->scale=0.0001f;
        pvars->unk_24=0;
        flash_size=rand_range(4.0f,6.0f);
        particle_spawn_sparkle(&moby->position,12,0x80103080,0,10,zero_vector,flash_size*0.3f,flash_size,0.0f,0);
        particle_spawn_sparkle(&moby->position,12,-1,1,-10,zero_vector,flash_size*0.04f,flash_size*0.4f,0.0f,0);
    }
    return moby;
}
/* localdecomp:end func_L09_00350968 */

/* localdecomp:start func_L09_00350B30 */
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern void enemy_streak_shot_draw(u8 *, s32, f32, s32, f32, f32, s32, s32, struct Moby *);

/* Draw callback of the shot: calls `enemy_streak_shot_draw` twice, first in color 0x80103080 at a size
   taken from the moby's scale, then in white at half that size. */
void enemy_streak_shot_draw_callback(struct Moby *moby) {
    f32 size = moby->scale * 90.0f;
    enemy_streak_shot_draw(&moby->position, 0x80103080, size, rand_int(0x5F, 0x6F), rand_angle(), 1.0f, 0x1C, 2, moby);
    {
        f32 half_size = moby->scale * 90.0f * 0.5f;
        enemy_streak_shot_draw(&moby->position, -1, half_size, rand_int(0x6F, 0x7F), rand_angle(), 1.0f, 8, 2, moby);
    }
}
/* localdecomp:end func_L09_00350B30 */
