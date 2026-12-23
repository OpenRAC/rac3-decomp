#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0054C400 (src/levels/shared/L39_0054C400.c): 0.02 -> 0.0166667; 12 -> 15 */
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} BombWeaponRow;
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern BombWeaponRow mp_weapon_table_us[];
typedef int u128_0054C2B0 __attribute__((mode(TI)));
extern void func_003886E8(u128_0054C2B0 *, u128_0054C2B0 *, f32);

/* localdecomp:start func_L39_0054BAE8 */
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
extern u8 zero_vector_mp_us[8];
extern void func_00388830(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

void rocket_trail_fx_mp(RocketTrailMobyMp *m, vu0_v4 *from, s32 mode) {
    vu0_v4 base;
    vu0_v4 *bp = &base;
    vu0_v4 cur;
    vu0_v4 d;
    vu0_v4 r;
    vu0_v4 step;
    RocketTrailVarsMp *p;
    s32 h = 4;
    f32 len;
    f32 fn;
    f32 t;
    s32 n;
    s32 i;
    s32 c;

    *bp = *from;
    p = m->p68;
    len = (hero_weapon_upgraded_mp(p->p58, h) ? &((RocketTrailWeaponRowMp *)mp_weapon_table_us)[((RocketTrailWeaponRowMp *)mp_weapon_table_us)[h].b21] : &((RocketTrailWeaponRowMp *)mp_weapon_table_us)[h])->f24 *
          0.0166666675f;
    n = len / 0.1f;
    switch (mode) {
    case 2:
        n = n * 0.6f;
        break;
    case 3:
        n = n * 0.3f;
        break;
    }
    fn = n;
    cur = *bp;
    vec_sub_ab(&d, &m->pos, bp);
    func_00388830(&d, &d, len / fn);
    func_003886E8((u128_0054C2B0 *)&step, (u128_0054C2B0 *)&d, 1.0f / fn);
    for (i = 0; i < n; i++) {
        t = rand_range_mp_us(0.1f, 0.3f) * p->f5C;
        c = rand_below_mp_us(0xFF);
        vec_random_direction_length(&r, 0.0f, 0.1f);
        vec_add_ab(&r, &r, &cur);
        particle_spawn_flame(&r, zero_vector_mp_us, 0xF, 0x80FFFFFF, c, 0x20, 0, t * 210000.0f, t * 0.2f * 210000.0f, 0.0f, 0);
        vec_add_ab(&cur, &cur, &step);
    }
}
/* localdecomp:end func_L39_0054BAE8 */
