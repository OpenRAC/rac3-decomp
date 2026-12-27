#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L41_00491978 */

__asm__(".extern D_001D7C04_sda, 4");
extern s32 D_001D7C04_sda;
extern s32 frame_counter;
extern s32 moby_burst_debris_frame_count;
extern void moby_class_bangles(void *, s32 *, s32 *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern BurstDrop *debris_moby_spawn(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
/*
 * Throws the pieces (bangles) of a moby apart: for each piece of the class (`moby_class_bangles`)
 * whose bit is set in piece_mask (and not skip_piece) it throws a drop (drop_spawn) with a random
 * speed in the six-float range (the x and y components may be negative with flags 2 and 4, flags 8
 * keeps the world frame), size and life from the two ranges; pieces in big_mask become the second
 * kind. Plays sound_id first when it is not -1; the 10th argument is a colour byte and the last,
 * when set, goes into the drop.
 * @param moby_arg the moby that breaks
 * @param speed_range six floats: minimum x,y,z then maximum x,y,z (with a stride of four)
 * @param sound_id class sound or -1.
 */
void moby_burst_debris(void *moby_arg, void *speed_range, void *size_range, void *life_range, s32 big_mask, s32 sound_id, s32 skip_piece, s32 flags,
                       s32 piece_mask, u8 colour_byte, s32 extra) {
    struct Moby *moby = moby_arg;
    struct MobyBurstDebrisRecord *speed = speed_range;
    f32 *size = size_range;
    f32 *life = life_range;
    s32 i;
    s32 bangle_info;
    s32 piece_count;
    f32 piece_life;
    f32 piece_size;
    vu0_v4 velocity;
    BurstDrop *drop;

    if (D_001D7C04_sda != frame_counter) {
        D_001D7C04_sda = frame_counter;
        moby_burst_debris_frame_count = 0;
    }
    moby_burst_debris_frame_count++;
    if (moby == 0) {
        return;
    }
    *(s16 *)&moby->bangles = 0;
    moby->collision = 0;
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
            velocity.x = rand_range_signed_mp(speed->minimum_0, speed->maximum_10) * 0.020000001f;
        } else {
            velocity.x = rand_range_mp(speed->minimum_0, speed->maximum_10) * 0.020000001f;
        }
        if (flags & 4) {
            velocity.y = rand_range_signed_mp(speed->minimum_4, speed->maximum_14) * 0.020000001f;
        } else {
            velocity.y = rand_range_mp(speed->minimum_4, speed->maximum_14) * 0.020000001f;
        }
        velocity.z = rand_range_mp(speed->minimum_8, speed->maximum_18) * 0.020000001f;
        if (!(flags & 8)) {
            vec_rotate_by_matrix(&velocity, &velocity, &moby->matrix[0]);
        }
        if ((big_mask >> i) & 1) {
            drop = debris_moby_spawn(moby, 2, moby->oclass, i, &moby->position, &moby->rotation, &velocity, colour_byte, piece_size, piece_life, 0xB4, 0, 0x80);
        } else {
            drop = debris_moby_spawn(moby, 1, moby->oclass, i, &moby->position, &moby->rotation, &velocity, colour_byte, piece_size, piece_life, 0xB4, 0, 0x80);
        }
        if (drop != 0 && extra != 0) {
            drop->unk_64 = extra;
        }
    }
}
/* localdecomp:end func_L41_00491978 */
