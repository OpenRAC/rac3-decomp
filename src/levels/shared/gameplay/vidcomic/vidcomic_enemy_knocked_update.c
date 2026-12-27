#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ u8 centre[0x20];
    /* 0x50 */ s32 timer;
    /* 0x54 */ u8 pad54[0x6C - 0x54];
    /* 0x6C */ f32 radius;
    /* 0x70 */ u8 pad70[8];
    /* 0x78 */ f32 unk_78;
} VidcomicEnemyVars;

/* localdecomp:start func_L30_003A2FA8 */
extern s32 vidcomic_enemy_knocked_ticks_max;
extern s32 vidcomic_enemy_knocked_ticks_min;
extern f32 vidcomic_enemy_knocked_spin_step;
extern u8 zero_vector[];
extern u8 sphere_move_surround_hit[];
extern s32 moby_state_entered(struct Moby *);
extern s32 rand_int(s32, s32);
extern void sphere_move_collide(struct Moby *, void *, void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern int timer_tick(void *);
extern void vidcomic_enemy_set_state(struct Moby *, s32);
/* State 6 of the vid-comic enemy (knocked flying): moves it as a colliding sphere while it
   spins, and kills it on a wall hit or when its random timer runs out. */
void vidcomic_enemy_knocked_update(struct Moby *moby) {
    VidcomicEnemyVars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        pvars->timer = rand_int(vidcomic_enemy_knocked_ticks_min, vidcomic_enemy_knocked_ticks_max);
    }
    sphere_move_collide(moby, pvars->centre, pvars, zero_vector, 1, 0, 0, 1, pvars->radius, 0.0f, pvars->unk_78, pvars->unk_78, 0.0f, 0.0f);
    moby->rotation.x = angle_add(moby->rotation.x, vidcomic_enemy_knocked_spin_step);
    if (sphere_move_surround_hit[0] != 0 || timer_tick(&pvars->timer)) {
        vidcomic_enemy_set_state(moby, 66);
    }
}
/* localdecomp:end func_L30_003A2FA8 */
