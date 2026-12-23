#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"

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
} BurstDebrisMoby;
typedef struct { u8 pad[0x64]; s32 x64; } BurstDrop;

__asm__(".extern D_001D7C04_sda, 4");
extern s32 D_001D7C04_sda;
extern s32 frame_counter;
extern s32 moby_burst_debris_frame_count;
extern void moby_class_bangles(void *, s32 *, s32 *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern BurstDrop *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
/* moby_burst_debris: throws the pieces (bangles) of a moby apart: for each piece of the class (`moby_class_bangles`) whose bit is set in piece_mask (and not skip_piece) it throws a drop (drop_spawn) with a random speed in the six-float range (the x and y components may be negative with flags 2 and 4, flags 8 keeps the world frame),
 * size and life from the two ranges; pieces in big_mask become the second kind. Plays sound_id first when it is not -1; the 10th argument is a colour byte and the last, when set, goes into the drop (+0x64).
 * @param moby_arg the moby that breaks
 * @param speed_range six floats: minimum x,y,z then maximum x,y,z (with a stride of four)
 * @param sound_id class sound or -1 */
void moby_burst_debris(void *moby_arg, void *speed_range, void *size_range, void *life_range, s32 big_mask, s32 sound_id, s32 skip_piece, s32 flags,
                       s32 piece_mask, u8 colour_byte, s32 extra) {
    BurstDebrisMoby *moby = moby_arg;
    f32 *speed = speed_range;
    f32 *size = size_range;
    f32 *life = life_range;
    s32 i;
    s32 bangle_info;
    s32 piece_count;
    f32 piece_life;
    f32 piece_size;
    V_00491978 velocity;
    BurstDrop *drop;

    if (D_001D7C04_sda != frame_counter) {
        D_001D7C04_sda = frame_counter;
        moby_burst_debris_frame_count = 0;
    }
    moby_burst_debris_frame_count++;
    if (moby == 0) {
        return;
    }
    moby->x7C = 0;
    moby->x98 = 0;
    moby_class_bangles(moby, &bangle_info, &piece_count);
    if (sound_id != -1) {
        moby_play_sound_mp(sound_id, 0, moby);
    }
    for (i = 0; i < piece_count; i++) {
        if (skip_piece == i) {
            continue;
        }
        if (((piece_mask >> i) ^ 1) & 1) {
            continue;
        }
        piece_life = rand_range_mp(life[0], life[1]);
        piece_size = rand_range_mp(size[0], size[1]);
        if (flags & 2) {
            velocity.x = rand_range_signed_mp(speed[0], speed[4]) * 0.020000001f;
        } else {
            velocity.x = rand_range_mp(speed[0], speed[4]) * 0.020000001f;
        }
        if (flags & 4) {
            velocity.y = rand_range_signed_mp(speed[1], speed[5]) * 0.020000001f;
        } else {
            velocity.y = rand_range_mp(speed[1], speed[5]) * 0.020000001f;
        }
        velocity.z = rand_range_mp(speed[2], speed[6]) * 0.020000001f;
        if (!(flags & 8)) {
            vec_rotate_by_matrix(&velocity, &velocity, &moby->xC0);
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
