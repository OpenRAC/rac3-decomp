#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

extern void moby_point_position_us(u8 *a0, s32 a1, u8 *a2);

/* localdecomp:start func_L20_003FCEE8 */
/* from `soldier_bot_fire` (src/levels/shared/gameplay/soldier_bot_face_point.c) */
#include "vu0.h"
extern f32 D_001DF664_sda;
__asm__(".extern D_001DF664_sda, 4");
extern f32 D_001DF66C_sda;
__asm__(".extern D_001DF66C_sda, 4");
extern f32 D_001DF670_sda;
__asm__(".extern D_001DF670_sda, 4");
extern s32 rand_below_us(s32);
extern s32 soldier_bot_has_line_of_fire(u8 *);
extern void vec_random_direction_length(void *, f32, f32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void projectile_1c33_spawn_us(void *, void *, void *, void *, f32);
extern void moby_play_sound_us(s32, s32, void *);

/*
 * Fires one projectile from the held gun at the target point. One time in four, without a clear
 * line of fire, the point is moved at random.
 */
void enemy_pair_fire_us(struct Moby *moby)
{
    struct EnemyPairFireRecord *v;
    vu0_v4 p;
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 t;
    vu0_v4 r;
    vu0_v4 m[4];

    v = moby->pvar;
    t = v->target_info.position;
    if (rand_below_us(4) == 0 && soldier_bot_has_line_of_fire(moby) == 0) {
        vec_random_direction_length(&r, D_001DF66C_sda, D_001DF670_sda);
        if (rand_below_us(2)) {
            r.x = -r.x;
        }
        if (rand_below_us(2)) {
            r.y = -r.y;
        }
        vec_add_ab(&t, &t, &r);
    }
    moby_point_position_us(v->unk_3EC, 0, (u8 *)&p);
    moby_joint_matrix_us(v->unk_3EC, 0, m);
    vec_set_length_us(&a, m, 0.1f);
    vec_add_ab(&p, &p, &a);
    vec_sub_ab(&d, &t, &p);
    vec_set_length_us(&d, &d, D_001DF664_sda * 0.01666666754f);
    projectile_1c33_spawn_us(moby, v->target_info.target, &p, &d, v->damage.damage);
    moby_play_sound_us(3, 0, moby);
}
/* localdecomp:end func_L20_003FCEE8 */
