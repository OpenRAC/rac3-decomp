#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/19_thran_asteroid_belt/moby/moby_burst_debris_thran.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x7C];
    /* 0x7C */ s16 bangle_mask;
    /* 0x7E */ u8 unk_7E[0x1A];
    /* 0x98 */ s32 unk_98;
} S_44BFC8_O;

extern void bolts_drop_level(void *, s32, f32);
extern void moby_class_bangles(void *, u16 *, s32 *);
extern void moby_play_sound(s32, s32, void *);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void vec_rotate_by_matrix(float *, float *, void *);
extern MobyBurstDebrisThranView *debris_moby_spawn(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);

/* localdecomp:start func_L19_0044BFC8 */
extern s32 D_001D7BF4_sda;
__asm__(".extern D_001D7BF4_sda, 4");
extern s32 debris_bursts_this_frame_thran_sda;
__asm__(".extern D_001DF918_sda, 4");
extern s32 frame_counter;
__asm__(".extern D_L19_001DF240, 16");
extern s32 debris_bursts_this_frame_thran;
__asm__(".extern D_L19_001DF918, 16");

/* Throws the pieces (bangles) of a moby apart: clears its bangle mask and spawns a debris drop
   for each piece set in piece_mask except skip_piece, with a random velocity, spin and gravity
   taken from the given ranges. It first drops the level's bolts unless flags bit 0 is set (more
   of them with 0x10 or 0x20), plays sound_id unless it is -1, and counts its calls in the
   current frame. */
void moby_burst_debris_thran(S_44BFC8_O *moby, struct MobyBurstDebrisVelocityRange *velocity_range, f32 *spin_range, f32 *gravity_range, s32 second_kind_mask, s32 sound_id, s32 skip_piece, s32 flags, s32 piece_mask, u8 sound, s32 extra) {
    f32 velocity[4];
    u16 bangle_info;
    s32 piece_count;
    s32 i;
    f32 gravity;
    f32 spin;
    MobyBurstDebrisThranView *drop;

    if (D_001D7BF4_sda != frame_counter) {
        D_001D7BF4_sda = frame_counter;
        debris_bursts_this_frame_thran = 0;
    }
    debris_bursts_this_frame_thran_sda = debris_bursts_this_frame_thran + 1;
    if (moby == 0) {
        return;
    }
    moby->bangle_mask = 0;
    moby->unk_98 = 0;
    if ((flags ^ 1) & 1) {
        bolts_drop_level(moby, 1, 0.0f);
    }
    if (flags & 0x10) {
        bolts_drop_level(moby, 9, 0.0f);
    } else if (flags & 0x20) {
        bolts_drop_level(moby, 2, 0.0f);
    }
    moby_class_bangles(moby, &bangle_info, &piece_count);
    if (sound_id != -1) {
        moby_play_sound(sound_id, 0, moby);
    }
    for (i = 0; i < piece_count; i++) {
        if (skip_piece == i) {
            continue;
        }
        if (((piece_mask >> i) ^ 1) & 1) {
            continue;
        }
        gravity = rand_range(gravity_range[0], gravity_range[1]);
        spin = rand_range(spin_range[0], spin_range[1]);
        /* Flags: 2 and 4 give x and y a random sign; 8 leaves the velocity unrotated by the
           moby's matrix. */
        if (flags & 2) {
            velocity[0] = rand_range_signed(velocity_range->unk_00, velocity_range->unk_10) * 0.020000001f;
        } else {
            velocity[0] = rand_range(velocity_range->unk_00, velocity_range->unk_10) * 0.020000001f;
        }
        if (flags & 4) {
            velocity[1] = rand_range_signed(velocity_range->unk_04, velocity_range->unk_14) * 0.020000001f;
        } else {
            velocity[1] = rand_range(velocity_range->unk_04, velocity_range->unk_14) * 0.020000001f;
        }
        velocity[2] = rand_range(velocity_range->unk_08, velocity_range->unk_18) * 0.020000001f;
        if (!(flags & 8)) {
            vec_rotate_by_matrix(velocity, velocity, (u8 *)moby + 0xC0);
        }
        if ((second_kind_mask >> i) & 1) {
            drop = debris_moby_spawn(moby, 2, ((struct Moby *)moby)->oclass, i, (u8 *)moby + 0x10, (u8 *)moby + 0xF0, velocity, sound, spin, gravity, 0xB4, 0, 0x80);
        } else {
            drop = debris_moby_spawn(moby, 1, ((struct Moby *)moby)->oclass, i, (u8 *)moby + 0x10, (u8 *)moby + 0xF0, velocity, sound, spin, gravity, 0xB4, 0, 0x80);
        }
        if (drop != 0) {
            if (extra != 0) {
                drop->unk_64 = extra;
            }
        }
    }
}
/* localdecomp:end func_L19_0044BFC8 */
