#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `challenge_spawner_flame`. Constants changed from PAL to NTSC-U: 0.002 ->
 * 0.00138889; 0.02 -> 0.0166667.
 */
/* localdecomp:start func_L03_00398650 */
#include "vu0.h"
extern u8 *particle_texture_lists_l03_us[];
extern f32 rand_angle_us(void);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);

/* the unit vector at angle ang in the xy plane */
static __inline__ vu0_v4 angle_dir_00399D30(f32 ang) {
    vu0_v4 t;
    *(vu0_q *)&t = 0;
    t.x = fast_sin_us(ang);
    t.y = fast_cos_us(ang);
    return t;
}

/* Spawns one rising flame particle around the moby. */
void challenge_spawner_flame_us(void *arg) {
    ChallengeSpawnerDustView *a = arg;
    vu0_v4 vel;
    vu0_v4 pos;
    int i;
    for (i = 0; i >= 0; i--) {
        s32 n;
        u8 *p;
        {
            vu0_v4 dir;
            dir = angle_dir_00399D30(rand_angle_us());
            {
                f32 sp = rand_range_us(4.0f, 6.0f) * NTSC_FRAME_TIME;
                f32 life = (sp + sp) / 0.00138888892f;
                f32 k = rand_range_us(0.8f, 1.6f);
                n = life;
                vec_set_length_us(&vel, &dir, (1.2f - k) / life * 0.5f);
                vel.z = sp;
                vec_set_length_us(&dir, &dir, k);
            }
            vec_add_ba(&pos, &a->pos, &dir);
        }
        {
            f32 z = rand_range_us(0.5f, 1.5f);
            s32 sign = rand_below_us(2) != 0 ? -2 : 2;
            z *= 210000.0f;
            p = ((u8 *(*)(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32))particle_spawn_flame)(
                &pos, &vel, n, 0x7FFFFFFF, sign, 0x7F, 0x7F, z, z, 0.00138888892f, 0);
        }
        if (p != 0) {
            p[2] = particle_texture_lists_l03_us[23][0];
            p[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L03_00398650 */
