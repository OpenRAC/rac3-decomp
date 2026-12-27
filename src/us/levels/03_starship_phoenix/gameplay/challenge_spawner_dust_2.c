#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/*
 * NTSC-U version of `challenge_spawner_dust` in
 * src/levels/03_starship_phoenix/gameplay/challenge_spawner_dust.c: 1/60 s step instead of 0.02.
 */
/* localdecomp:start func_L03_00398858 */
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 pad20[0x48];
    /* 0x68 */ u8 *unk_68;
} A_00398858;
extern u8 *particle_texture_lists_l03_us[];
extern f32 rand_angle_us(void);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ f32 unk_44;
} ChallengeSpawnerDust2Data;


/* Spawns three particles around the foot of a rising spawner, taller the further it has risen. */
void challenge_spawner_dust_us(void *arg) {
    A_00398858 *a = arg;
    ChallengeSpawnerDust2Data *s = a->unk_68;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 dir;
    int i;
    for (i = 2; i >= 0; i--) {
        s32 n;
        f32 z;
        u8 *p;
        {
            f32 ang = rand_angle_us();
            vu0_v4 t;
            *(vu0_q *)&t = 0;
            t.x = fast_sin_us(ang);
            t.y = fast_cos_us(ang);
            dir = t;
        }
        vec_set_length_us(&vel, &dir, rand_range_us(2.0f, 4.0f) * 0.016666668f);
        n = rand_int_us(0x3C, 0x78);
        {
            f32 h = a->pos.z - s->unk_44;
            if (h > 1.0f) h = 1.0f;
            z = rand_range_us(h * 0.5f, h);
        }
        vec_set_length_us(&dir, &dir, 1.7f);
        vec_add_ba(&pos, &a->pos, &dir);
        pos.z = s->unk_44 + z * 0.5f;
        {
            s32 sign = rand_below_us(2) != 0 ? -2 : 2;
            p = ((u8 *(*)(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32))particle_spawn_flame)(
                &pos, &vel, n, 0x7FFFFFFF, sign, 0x7F, 0x20, z * 210000.0f, 0.0f, 0.0f, 0);
        }
        if (p != 0) {
            p[2] = particle_texture_lists_l03_us[23][0];
            p[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L03_00398858 */
