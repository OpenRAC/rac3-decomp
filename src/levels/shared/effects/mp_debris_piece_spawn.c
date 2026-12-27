#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L39_0051AE58 */
typedef struct {
    char _p0[0x10];
    f32 angle;
    f32 angle2;
    f32 unk_18;
    char _p1C[0x1C - 0x1C];
    s32 unk_1C;
    f32 unk_20;
    s32 unk_24;
    f32 unk_28;
    f32 unk_2C;
} MpDebrisPieceVars;
typedef struct {
    char _p0[0x10];
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    char _p1C[0x20 - 0x1C];
    u8 unk_20;
    char _p21[0x2C - 0x21];
    f32 unk_2C;
    u8 unk_30;
    u8 unk_31;
    s16 f32;
    u16 unk_34;
    char _p36[0x68 - 0x36];
    MpDebrisPieceVars *pvars;
    char _p6C[0xBC - 0x6C];
    u8 unk_BC;
    char _pBD[0xD0 - 0xBD];
    f32 unk_D0[4];
    char _pE0[0xF0 - 0xE0];
    f32 unk_F0;
    f32 unk_F4;
    f32 angle;
} MpDebrisPieceMoby;

extern void *moby_spawn(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern s32 mp_rand(void);
extern f32 rand_angle_mp(void);
extern s32 rand_int_mp(s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_update_bounds(void *);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 mp_debris_piece_life_frames;
extern f32 mp_debris_piece_scale;
__asm__(".extern D_L39_0024A83C, 4");
__asm__(".extern D_L39_0024A838, 4");

/* Spawns a small class 0x1AC piece at pos with a random spin, size, lifetime and launch speed
   based on vel; returns it, or 0 if none is free. */
MpDebrisPieceMoby *mp_debris_piece_spawn(void *unused_owner, void *pos, f32 *vel) {
    MpDebrisPieceMoby *moby;
    MpDebrisPieceVars *pvars;

    moby = moby_spawn(0x1AC, 0x80);
    if (moby != 0) {
        moby->unk_30 = 0x40;
        moby->f32 = 0x20;
        moby->unk_31 = 1;
        moby->unk_34 |= 0x1000;
        moby->unk_20 = 0;
        moby->unk_BC = 0;
        *(vu0_q *)&moby->unk_10 = *(vu0_q *)pos;
        pvars = moby->pvars;
        moby->unk_18 += rand_range_mp(0.2f, 0.7f);
        moby->unk_10 += vel[0] * 3.0f;
        moby->unk_14 += vel[1] * 3.0f;
        *(vu0_q *)pvars = *(vu0_q *)vel;
        moby->unk_F4 = rand_range_signed_mp(0.17453292f, 0.5235988f);
        moby->unk_F0 = rand_range_mp(0.17453292f, 0.7853982f);
        pvars->unk_2C = rand_range_mp(200.0f, 370.0f) * 0.017453292f * 0.020000001f;
        pvars->unk_24 = -1;
        if (mp_rand() & 1) {
            pvars->unk_24 = 1;
            moby->unk_F4 = -moby->unk_F4;
        }
        moby->angle = rand_angle_mp();
        pvars->unk_28 = -(rand_range_mp(200.0f, 550.0f) * 0.017453292f * 0.020000001f);
        pvars->angle = rand_angle_mp();
        pvars->angle2 = rand_angle_mp();
        pvars->unk_1C = (rand_int_mp((f32)mp_debris_piece_life_frames * 0.7f, (f32)mp_debris_piece_life_frames * 1.2f) * 5 + 2) / 6;
        moby->unk_2C *= mp_debris_piece_scale;
        pvars->unk_20 = rand_range_mp(-1.2f, -0.4f) * 0.020000001f;
        vec_scale(moby->unk_D0, moby->unk_D0, 0.5f);
        moby_update_bounds(moby);
        moby_set_colour(moby, 0x90, 0x90, 0);
    }
    return moby;
}
/* localdecomp:end func_L39_0051AE58 */
