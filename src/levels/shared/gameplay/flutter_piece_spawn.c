#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_003002A8 */

typedef struct {
    s128 velocity;
    f32 f10;
    f32 f14;
    u8 pad18[4];
    s32 life_frames;
    f32 min_fall_speed;
    s32 swing_direction;
    f32 yaw_spin;
    f32 swing_speed;
} FlutterSpawnVars;

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[4];
    u8 state;
    u8 pad21[0x0B];
    f32 f2C;
    u8 b30;
    u8 b31;
    s16 h32;
    u16 mode_flags;
    u8 pad36[0x68 - 0x36];
    FlutterSpawnVars *pvars;
    u8 pad6C[0xBC - 0x6C];
    u8 bBC;
    u8 padBD[0xD0 - 0xBD];
    f32 vD0[4];
    u8 padE0[0xF0 - 0xE0];
    f32 roll;
    f32 pitch;
    f32 yaw;
} FlutterSpawnMoby;

extern s32 flutter_piece_lifetime_frames;
extern f32 flutter_piece_scale_factor;
__asm__(".extern D_L01_001DC458, 4");
__asm__(".extern D_L01_001DC454, 4");

extern u8 *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern s32 func_0013D3E0(void);
extern void vec_scale(void *, void *, f32);
extern void moby_update_bounds(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);

/* Spawns a small yellow piece (class 0x1AC) a little above pos, thrown along vel, with random
   tilt, spin and lifetime. Returns it, or 0 when no moby is free. The first argument is not
   read. */
FlutterSpawnMoby *flutter_piece_spawn(s32 unused, s128 *pos, f32 *vel) {
    FlutterSpawnMoby *moby;
    FlutterSpawnVars *pvars;

    moby = (FlutterSpawnMoby *)moby_spawn(0x1AC, 0x80);
    if (moby != 0) {
        moby->b30 = 0x40;
        moby->h32 = 0x20;
        moby->b31 = 1;
        moby->mode_flags |= 0x1000;
        moby->state = 0;
        moby->bBC = 0;
        *(s128 *)&moby->x = *pos;
        pvars = moby->pvars;
        moby->z += rand_range(0.2f, 0.7f);
        moby->x += vel[0] * 3.0f;
        moby->y += vel[1] * 3.0f;
        *(s128 *)pvars = *(s128 *)vel;
        moby->pitch = rand_range_signed(0.17453292f, 0.523598790f);
        moby->roll = rand_range(0.17453292f, 0.785398185f);
        pvars->swing_speed = rand_range(200.0f, 370.0f) * 0.0174532924f * 0.020000001f;
        pvars->swing_direction = -1;
        if (func_0013D3E0() & 1) {
            pvars->swing_direction = 1;
            moby->pitch = -moby->pitch;
        }
        moby->yaw = rand_angle();
        pvars->yaw_spin = -(rand_range(200.0f, 550.0f) * 0.0174532924f * 0.020000001f);
        pvars->f10 = rand_angle();
        pvars->f14 = rand_angle();
        pvars->life_frames = rand_int((s32)((f32)flutter_piece_lifetime_frames * 0.7f), (s32)((f32)flutter_piece_lifetime_frames * 1.2f));
        pvars->life_frames = (pvars->life_frames * 5 + 2) / 6;
        moby->f2C = moby->f2C * flutter_piece_scale_factor;
        pvars->min_fall_speed = rand_range(-1.2f, -0.4f) * 0.020000001f;
        vec_scale(moby->vD0, moby->vD0, 0.5f);
        moby_update_bounds((u8 *)moby);
        moby_set_colour((u8 *)moby, 0x90, 0x90, 0);
    }
    return moby;
}
/* localdecomp:end func_L01_003002A8 */

/* localdecomp:start func_L01_00300550 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00300550;
typedef struct {
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u8 padC[0x1C - 0xC];
    s32 life_frames;
    f32 min_fall_speed;
    s32 swing_direction;
    f32 yaw_spin;
    f32 swing_speed;
} FlutterPieceVars;
typedef struct {
    u8 pad0[0x10];
    V_00300550 pos;
    u8 pad20[3];
    u8 opacity;
    u8 pad24[0x31 - 0x24];
    u8 b31;
    u8 pad32[0x68 - 0x32];
    FlutterPieceVars *pvars;
    u8 pad6C[0xF0 - 0x6C];
    f32 roll;
    u8 padF4[4];
    f32 yaw;
} FlutterPieceMoby;

extern f32 flutter_piece_drag;
__asm__(".extern D_L01_001DC45C, 4");
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);
extern s32 fast_subtract_rotations_cf(void *);
extern void moby_remove(u8 *);

/* Update of a fluttering piece: moves it with drag and gravity up to a top fall speed, spins it
   and swings it side to side. It is removed when its lifetime ends, when its opacity (counted
   down over the last 25 frames) runs out, or when +0x31 is 0. */
void flutter_piece_update(FlutterPieceMoby *moby) {
    FlutterPieceVars *pvars = moby->pvars;
    f32 roll;

    vec_add_ab(&moby->pos, &moby->pos, pvars);
    pvars->velocity_z = pvars->velocity_z - 0.004f;
    pvars->velocity_x = pvars->velocity_x * flutter_piece_drag;
    pvars->velocity_y = pvars->velocity_y * flutter_piece_drag;
    if (pvars->velocity_z < pvars->min_fall_speed) {
        pvars->velocity_z = pvars->min_fall_speed;
    }
    moby->yaw = angle_add(moby->yaw, pvars->yaw_spin);
    roll = angle_add(moby->roll, pvars->swing_speed * (f32)pvars->swing_direction);
    moby->roll = roll;
    if (0.7853982f < fabs_asm(roll)) {
        pvars->swing_direction = -pvars->swing_direction;
    }
    if (timer_tick(&pvars->life_frames) != 0 || moby->b31 == 0) {
        moby_remove((u8 *)moby);
        return;
    }
    if (pvars->life_frames < 25 && fast_subtract_rotations_cf(&moby->opacity) != 0) {
        moby_remove((u8 *)moby);
    }
}
/* localdecomp:end func_L01_00300550 */
