#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "structs/moby.h"


void func_L01_0031C770(u8 *a0, u8 *a1, s8 *a2, s32 a3);
#define CHK(m) ((m) != 0 && ((struct Moby *)(m))->pclass != 0 && ((struct Moby *)(m))->pclass->kind == 18)
/* localdecomp:start func_L01_0031CDB8 */
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern u8 *particle_spawn_smoke_us(f32, f32, f32, f32, u8 *, s32, f32 *, u32, s32);
extern void vec_set_length_us(f32 *, s32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern u8 bouncer_muzzle_light_template_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 unk_0A;
} BouncerMuzzleData;


/*
 * Spawns 20 smoke particles with random size and tint at a1, sets their life and fade fields, then
 * spawns a light moby at a vector scaled by 1.5 from a2.
 */
void bouncer_muzzle_us(u8 *a0, u8 *a1, u8 *a2)
{
    f32 local[4];
    f32 f;
    s32 i;
    u32 v;
    u32 w;
    u32 x;
    u8 *r;

    for (i = 19; i >= 0; i--) {
        rand_below_us(2);
        rand_below_us(2);
        f = rand_range_us(70000.0f, 150000.0f);
        v = rand_int_us(10, 127);
        w = (v << 8) | 0x7f000000U;
        x = (v << 16) | w;
        v = x | v;
        vec_random_direction_length(local, 1.66666687e-05f, 0.00666666729f);
        r = particle_spawn_smoke_us(0.3f, 1.0f, 1.01f, f, a1, 0, local, v, 1);
        if (r != 0) {
            struct BouncerMuzzleSmokeVars *q = r + 32;

            ((BouncerMuzzleData *)r)->unk_0A = 120;
            q->unk_04 = 2;
            q->unk_0A = 127;
            q->unk_0B = *(u8 *)&((BouncerMuzzleData *)r)->unk_0A;
        }
    }
    vec_set_length_us((f32 *)bouncer_muzzle_light_template_us, (s32)a2, 1.5f);
    light_moby_spawn(bouncer_muzzle_light_template_us, a1, 0, 0);
}
/* localdecomp:end func_L01_0031CDB8 */
