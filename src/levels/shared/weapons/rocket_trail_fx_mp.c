#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} T_0054A250;
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern T_0054A250 mp_weapon_table[];
typedef int u128_0054C2B0 __attribute__((mode(TI)));
extern void vec_scale(u128_0054C2B0 *, u128_0054C2B0 *, f32);

/* localdecomp:start func_L39_0054C400 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[2];
    f32 f24;
    u8 pad28[0x58];
} RocketTrailWeaponRowMp;
typedef struct {
    u8 pad0[0x58];
    u8 *p58;
    f32 f5C;
} RocketTrailVarsMp;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x48];
    RocketTrailVarsMp *p68;
} RocketTrailMobyMp;
extern u8 zero_vector[8];
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns flame particles along the stretch the rocket moved this frame, from from_pos to its
   position. detail 2 and 3 thin them out for rockets far from the camera. */
void rocket_trail_fx_mp(RocketTrailMobyMp *rocket, vu0_v4 *from_pos, s32 detail) {
    vu0_v4 base;
    vu0_v4 *base_ptr = &base;
    vu0_v4 point;
    vu0_v4 offset;
    vu0_v4 spawn_pos;
    vu0_v4 step;
    RocketTrailVarsMp *pvars;
    s32 h = 4;
    f32 speed;
    f32 count_f;
    f32 size;
    s32 count;
    s32 i;
    s32 spin;

    *base_ptr = *from_pos;
    pvars = rocket->p68;
    speed = (hero_weapon_upgraded_mp(pvars->p58, h) ? &((RocketTrailWeaponRowMp *)mp_weapon_table)[((RocketTrailWeaponRowMp *)mp_weapon_table)[h].b21] : &((RocketTrailWeaponRowMp *)mp_weapon_table)[h])->f24 *
          0.020000001f;
    count = speed / 0.1f;
    switch (detail) {
    case 2:
        count = count * 0.6f;
        break;
    case 3:
        count = count * 0.3f;
        break;
    }
    count_f = count;
    point = *base_ptr;
    vec_sub_ab(&offset, &rocket->pos, base_ptr);
    vec_set_length(&offset, &offset, speed / count_f);
    vec_scale((u128_0054C2B0 *)&step, (u128_0054C2B0 *)&offset, 1.0f / count_f);
    for (i = 0; i < count; i++) {
        size = rand_range_mp(0.1f, 0.3f) * pvars->f5C;
        spin = rand_below_mp(0xFF);
        vec_random_direction_length(&spawn_pos, 0.0f, 0.1f);
        vec_add_ab(&spawn_pos, &spawn_pos, &point);
        particle_spawn_flame(&spawn_pos, zero_vector, 0xC, 0x80FFFFFF, spin, 0x20, 0, size * 210000.0f, size * 0.2f * 210000.0f, 0.0f, 0);
        vec_add_ab(&point, &point, &step);
    }
}
/* localdecomp:end func_L39_0054C400 */
