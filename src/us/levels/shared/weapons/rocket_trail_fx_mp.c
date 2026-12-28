#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `rocket_trail_fx_mp`. Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667;
 * 12 -> 15.
 */
extern s32 hero_weapon_upgraded_mp_us(void *, s32);
extern struct MpWeaponTable mp_weapon_table_us[];
extern void vec_scale_us(vu0_q *, vu0_q *, f32);

/* localdecomp:start func_L39_0054BAE8 */
#include "vu0.h"
extern u8 zero_vector_mp_us[8];
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns flame particles along the stretch the rocket moved this frame, from from_pos to its
   position. detail 2 and 3 thin them out for rockets far from the camera. */
void rocket_trail_fx_mp_us(struct Moby *m, vu0_v4 *from, s32 mode) {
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
    p = m->pvar;
    len = (hero_weapon_upgraded_mp_us(p->ratchet, h) ? &((RocketTrailWeaponRowMp *)mp_weapon_table_us)[((RocketTrailWeaponRowMp *)mp_weapon_table_us)[h].mp_weapon_index] : &((RocketTrailWeaponRowMp *)mp_weapon_table_us)[h])->unk_24 *
          NTSC_FRAME_TIME;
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
    vec_sub_ab(&d, &m->position, bp);
    vec_set_length_us(&d, &d, len / fn);
    vec_scale_us((vu0_q *)&step, (vu0_q *)&d, 1.0f / fn);
    for (i = 0; i < n; i++) {
        t = rand_range_mp_us(0.1f, 0.3f) * p->unk_5C;
        c = rand_below_mp_us(0xFF);
        vec_random_direction_length(&r, 0.0f, 0.1f);
        vec_add_ab(&r, &r, &cur);
        particle_spawn_flame(&r, zero_vector_mp_us, 0xF, 0x80FFFFFF, c, 0x20, 0, t * 210000.0f, t * 0.2f * 210000.0f, 0.0f, 0);
        vec_add_ab(&cur, &cur, &step);
    }
}
/* localdecomp:end func_L39_0054BAE8 */
