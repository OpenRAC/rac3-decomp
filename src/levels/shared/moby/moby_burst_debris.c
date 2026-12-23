#include "common.h"

/* localdecomp:start func_L41_00491978 */
/* signature: void * params as L41_0041B308.c declares them; the 10th is u8 (retail lbu), see .decl */
/* log: first draft 166 diff (sd saves, gp/lui of D_001D7C04_sda); .extern hint for the sda slot + --as ps2as;
   --flags=-fno-opt-stack gives sq $s saves but $ra stays sd in the lowest slot (sq_ra class);
   bit test written ((maskB >> i) ^ 1) & 1 for retail xori/andi/bnez (!(...&1), ~maskB, != 1 all fail).
   Best: 20 diff with --as ps2as --flags=-fno-opt-stack, all 20 in the save/restore layout only
   (same at level_42, level_45, level_51). */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00491978;
typedef struct {
    u8 pad0[0x10];
    V_00491978 x10;
    u8 pad20[0x5C];
    s16 x7C;
    u8 pad7E[0x1A];
    s32 x98;
    u8 pad9C[0xE];
    s16 xAA;
    u8 padAC[0x14];
    V_00491978 xC0;
    u8 padD0[0x20];
    V_00491978 xF0;
} M_00491978;
typedef struct { u8 pad[0x64]; s32 x64; } S_00491978;

__asm__(".extern D_001D7C04_sda, 4");
extern s32 D_001D7C04_sda;
extern s32 D_L41_0024112C;
extern s32 D_L41_00248818;
extern void func_L01_00439880(void *, s32 *, s32 *);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern S_00491978 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
/* moby_burst_debris: throws the pieces (bangles) of a moby apart: for each piece of the class (func_L01_00439880) whose bit is set in piece_mask (and not skip_piece) it throws a drop (drop_spawn) with a random speed in the six-float range (the x and y components may be negative with flags 2 and 4, flags 8 keeps the world frame),
 * size and life from the two ranges; pieces in big_mask become the second kind. Plays sound_id first when it is not -1; the 10th argument is a colour byte and the last, when set, goes into the drop (+0x64).
 * @param moby_arg the moby that breaks
 * @param speed_range six floats: minimum x,y,z then maximum x,y,z (with a stride of four)
 * @param sound_id class sound or -1 */
void func_L41_00491978(void *moby_arg, void *speed_range, void *size_range, void *life_range, s32 big_mask, s32 sound_id, s32 skip_piece, s32 flags,
                       s32 piece_mask, u8 colour_byte, s32 extra) {
    M_00491978 *moby = moby_arg;
    f32 *speed = speed_range;
    f32 *size = size_range;
    f32 *life = life_range;
    s32 i;
    s32 bangle_info;
    s32 piece_count;
    f32 piece_life;
    f32 piece_size;
    V_00491978 velocity;
    S_00491978 *drop;

    if (D_001D7C04_sda != D_L41_0024112C) {
        D_001D7C04_sda = D_L41_0024112C;
        D_L41_00248818 = 0;
    }
    D_L41_00248818++;
    if (moby == 0) {
        return;
    }
    moby->x7C = 0;
    moby->x98 = 0;
    func_L01_00439880(moby, &bangle_info, &piece_count);
    if (sound_id != -1) {
        func_L39_005F33E0(sound_id, 0, moby);
    }
    for (i = 0; i < piece_count; i++) {
        if (skip_piece == i) {
            continue;
        }
        if (((piece_mask >> i) ^ 1) & 1) {
            continue;
        }
        piece_life = func_L39_005B4410(life[0], life[1]);
        piece_size = func_L39_005B4410(size[0], size[1]);
        if (flags & 2) {
            velocity.x = func_L39_005B4468(speed[0], speed[4]) * 0.020000001f;
        } else {
            velocity.x = func_L39_005B4410(speed[0], speed[4]) * 0.020000001f;
        }
        if (flags & 4) {
            velocity.y = func_L39_005B4468(speed[1], speed[5]) * 0.020000001f;
        } else {
            velocity.y = func_L39_005B4410(speed[1], speed[5]) * 0.020000001f;
        }
        velocity.z = func_L39_005B4410(speed[2], speed[6]) * 0.020000001f;
        if (!(flags & 8)) {
            func_0038D000(&velocity, &velocity, &moby->xC0);
        }
        if ((big_mask >> i) & 1) {
            drop = func_L01_003F79D8(moby, 2, moby->xAA, i, &moby->x10, &moby->xF0, &velocity, colour_byte, piece_size, piece_life, 0xB4, 0, 0x80);
        } else {
            drop = func_L01_003F79D8(moby, 1, moby->xAA, i, &moby->x10, &moby->xF0, &velocity, colour_byte, piece_size, piece_life, 0xB4, 0, 0x80);
        }
        if (drop != 0 && extra != 0) {
            drop->x64 = extra;
        }
    }
}
/* localdecomp:end func_L41_00491978 */
