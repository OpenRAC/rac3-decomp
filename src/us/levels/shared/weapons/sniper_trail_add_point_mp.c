#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/shared_weapons_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `sniper_trail_add_point_mp` in
 * src/levels/shared/weapons/sniper_shot_effects_update_mp.c. Constants changed from PAL to NTSC-U:
 * 0.02 -> 0.0166667.
 */
/* localdecomp:start func_L39_00550D60 */

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    f32 angle;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
} R_005516B0;

extern u8 sniper_trail_points_mp_us[];
extern void sniper_trail_place_point_mp(u8 *rec, s32 index);
extern f32 angle_wrap(f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} SniperTrailAddPointMpOff;


/* Appends a point to the shot's trail at the given position, with a starting angle that follows
   its index, a random spin and drift, and radius 0.25. */
void sniper_trail_add_point_mp_us(struct Moby *a0, vu0_q *a1) {
    struct SniperTrailAddPointVars *st = a0->pvar;
    s32 i = st->counter;
    s32 b = st->slot;
    s32 off;
    R_005516B0 *r;
    f32 v;

    off = b * 0x12C0 + i * 0x30;
    *(vu0_q *)&((SniperTrailAddPointMpOff *)(sniper_trail_points_mp_us + off))->unk_10 = *a1;
    v = angle_wrap((f32)i * DEG_TO_RAD(40.0f));
    off = b * 0x12C0;
    r = (R_005516B0 *)(sniper_trail_points_mp_us + (i * 0x30 + off));
    r->angle = v;
    /* BUG: both limits are the same, so this is always 3.0. */
    r->unk_28 = rand_range_mp_us(3.0f, 3.0f) * DEG_TO_RAD(1.0f);
    r->unk_24 = 0.25f;
    r->unk_2C = rand_range_signed_mp_us(0.01f, 0.2f) * NTSC_FRAME_TIME;
    sniper_trail_place_point_mp(sniper_trail_points_mp_us + off, i);
    st->counter += 1;
}
/* localdecomp:end func_L39_00550D60 */
